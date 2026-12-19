#include "quickjs_cmeta_bridge.h"

#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#if TURBOSCXML_HAS_QUICKJS
#include <bindings/quickjs/cmeta.h>
#endif

static const int64_t quickjs_cmeta_max_safe_integer =
    INT64_C(9007199254740991);
static const int64_t quickjs_cmeta_min_safe_integer =
    -INT64_C(9007199254740991);

typedef struct quickjs_cmeta_aligned_storage {
    void *allocation;
    void *value;
} quickjs_cmeta_aligned_storage;

static bool quickjs_cmeta_aligned_storage_init(
    quickjs_cmeta_aligned_storage *storage,
    const cmeta_type_desc *type) {
    uintptr_t address;
    uintptr_t aligned;
    size_t allocation_size;
    if (storage == NULL || storage->allocation != NULL ||
        storage->value != NULL || !cmeta_type_desc_valid(type) ||
        type->size == 0u || type->align == 0u ||
        (type->align & (type->align - 1u)) != 0u ||
        type->size > SIZE_MAX - (type->align - 1u))
        return false;
    allocation_size = type->size + type->align - 1u;
    storage->allocation = calloc(1u, allocation_size);
    if (storage->allocation == NULL) return false;
    address = (uintptr_t)storage->allocation;
    if (address > UINTPTR_MAX - (type->align - 1u)) {
        free(storage->allocation);
        memset(storage, 0, sizeof(*storage));
        return false;
    }
    aligned = (address + type->align - 1u) &
        ~((uintptr_t)type->align - 1u);
    storage->value = (void *)aligned;
    return true;
}

static void quickjs_cmeta_aligned_storage_destroy(
    quickjs_cmeta_aligned_storage *storage,
    const cmeta_data_desc *data,
    bool live) {
    if (storage == NULL) return;
    if (live && storage->value != NULL && data != NULL)
        (void)cmeta_data_value_restore_zero(data, storage->value);
    free(storage->allocation);
    memset(storage, 0, sizeof(*storage));
}

bool quickjs_cmeta_limits_valid(
    const quickjs_cmeta_limits *limits) {
    return limits != NULL &&
        limits->max_conversion_depth != 0u &&
        limits->max_properties != 0u &&
        limits->max_array_items != 0u &&
        limits->max_snapshot_bytes != 0u &&
        limits->max_string_bytes != 0u;
}

static bool quickjs_cmeta_property_budget(
    quickjs_cmeta_bridge *bridge) {
    return bridge != NULL &&
        bridge->properties < bridge->limits.max_properties &&
        ++bridge->properties <= bridge->limits.max_properties;
}

static bool quickjs_cmeta_schema_supported_impl(
    const cmeta_data_desc *descriptor,
    size_t depth,
    const quickjs_cmeta_limits *limits,
    bool inside_collection,
    size_t *properties) {
    if (!cmeta_data_desc_valid(descriptor) ||
        depth > limits->max_conversion_depth ||
        descriptor->storage_type == NULL)
        return false;
    switch (descriptor->kind) {
    case CMETA_DATA_BOOL:
        return descriptor->storage_type->size == sizeof(bool);
    case CMETA_DATA_SINT:
    case CMETA_DATA_UINT:
        return descriptor->storage_type->size == sizeof(uint8_t) ||
            descriptor->storage_type->size == sizeof(uint16_t) ||
            descriptor->storage_type->size == sizeof(uint32_t) ||
            descriptor->storage_type->size == sizeof(uint64_t);
    case CMETA_DATA_FLOAT:
        return descriptor->storage_type->size == sizeof(float) ||
            descriptor->storage_type->size == sizeof(double);
    case CMETA_DATA_STRING:
        return cmeta_data_buffer_ops_of(descriptor) != NULL;
    case CMETA_DATA_ENUM:
        return cmeta_data_enum_ops_of(descriptor) != NULL ||
            descriptor->enum_bits_ops != NULL;
    case CMETA_DATA_STRUCT: {
        const cmeta_data_struct_shape *shape =
            (const cmeta_data_struct_shape *)descriptor->shape;
        size_t index;
        if (shape == NULL || shape->layout == NULL ||
            shape->fields == NULL ||
            shape->field_count != shape->layout->field_count ||
            shape->field_count > limits->max_properties)
            return false;
        for (index = 0u; index < shape->field_count; ++index) {
            const cmeta_data_field_desc *field = &shape->fields[index];
            const cmeta_field_desc *layout_field =
                cmeta_struct_field(shape->layout, index);
            if (field->name == NULL || field->value == NULL ||
                layout_field == NULL ||
                layout_field->offset != field->offset ||
                (!inside_collection &&
                 (*properties >= limits->max_properties ||
                  ++*properties > limits->max_properties)) ||
                (inside_collection &&
                 field->value->kind == CMETA_DATA_SEQUENCE) ||
                !cmeta_type_equal(field->value->storage_type, layout_field->type) ||
                !quickjs_cmeta_schema_supported_impl(
                    field->value, depth + 1u, limits,
                    inside_collection, properties))
                return false;
        }
        return true;
    }
    case CMETA_DATA_SEQUENCE: {
        const cmeta_data_collection_ops *ops =
            cmeta_data_collection_ops_of(descriptor);
        const cmeta_data_desc *element =
            cmeta_data_collection_element_data(descriptor);
        return ops != NULL && ops->borrow != NULL &&
            (ops->flags & CMETA_DATA_COLLECTION_ORDERED) != 0u &&
            element != NULL && element->kind != CMETA_DATA_SEQUENCE &&
            quickjs_cmeta_schema_supported_impl(
                element, depth + 1u, limits, true, properties);
    }
    default:
        return false;
    }
}

bool quickjs_cmeta_schema_supported(
    const cmeta_data_desc *root,
    const quickjs_cmeta_limits *limits,
    size_t supplemental_properties) {
    size_t properties = supplemental_properties;
    if (!quickjs_cmeta_limits_valid(limits) ||
        !cmeta_data_desc_valid(root) ||
        root->kind != CMETA_DATA_STRUCT ||
        root->storage_type == NULL ||
        supplemental_properties > limits->max_properties)
        return false;
    return quickjs_cmeta_schema_supported_impl(
        root, 0u, limits, false, &properties);
}

bool quickjs_cmeta_value_schema_supported(
    const cmeta_data_desc *descriptor,
    size_t depth,
    const quickjs_cmeta_limits *limits,
    size_t *properties) {
    if (!quickjs_cmeta_limits_valid(limits) || properties == NULL ||
        *properties > limits->max_properties)
        return false;
    return quickjs_cmeta_schema_supported_impl(
        descriptor, depth, limits, false, properties);
}

bool quickjs_cmeta_bridge_init(
    quickjs_cmeta_bridge *bridge,
    quickjs_sandbox_runtime *runtime,
    const cmeta_data_desc *root,
    const quickjs_cmeta_limits *limits) {
    if (bridge == NULL || runtime == NULL ||
        runtime->context == NULL ||
        !quickjs_cmeta_schema_supported(
            root, limits, 0u))
        return false;
    memset(bridge, 0, sizeof(*bridge));
#if TURBOSCXML_HAS_QUICKJS
    bridge->context = (JSContext *)runtime->context;
#endif
    bridge->limits = *limits;
    bridge->root = root;
    return true;
}

#if TURBOSCXML_HAS_QUICKJS

/* Salts projects 64-bit integers as BigInt and enums as symbols. The
 * interpreter profiles require exact Number values for both. Float imports
 * also retain the profiles' IEEE-754 semantics. */
static bool binding_scalar(const cmeta_data_desc *data) {
    return data->kind == CMETA_DATA_BOOL || data->kind == CMETA_DATA_STRING ||
        ((data->kind == CMETA_DATA_SINT || data->kind == CMETA_DATA_UINT) &&
         data->storage_type->size <= sizeof(uint32_t));
}

static JSValue push_binding_value(
    quickjs_cmeta_bridge *bridge, const cmeta_data_desc *data,
    const void *object, size_t properties) {
    const salts_quickjs_limits limits = {
        .max_depth = 1u,
        .max_items = bridge->limits.max_properties - bridge->properties,
        .max_bytes = bridge->limits.max_string_bytes};
    JSValue result = JS_UNDEFINED;
    if (salts_quickjs_push_cmeta(bridge->context, data, object, limits, &result) != CMETA_OK)
        return JS_EXCEPTION;
    bridge->properties += properties;
    return result;
}

static bool quickjs_cmeta_write_signed(
    const cmeta_data_desc *descriptor,
    void *object,
    int64_t value) {
    const size_t size = descriptor->storage_type->size;
    const cmeta_data_integer_shape *shape =
        (const cmeta_data_integer_shape *)descriptor->shape;
    const uint8_t bits =
        shape != NULL ? shape->bits : (uint8_t)(size * 8u);
    if (bits == 0u || bits > 64u ||
        (bits < 64u &&
         (value < -(INT64_C(1) << (bits - 1u)) ||
          value > (INT64_C(1) << (bits - 1u)) - 1)))
        return false;
    if (size == sizeof(int8_t)) {
        const int8_t native = (int8_t)value;
        memcpy(object, &native, size);
    } else if (size == sizeof(int16_t)) {
        const int16_t native = (int16_t)value;
        memcpy(object, &native, size);
    } else if (size == sizeof(int32_t)) {
        const int32_t native = (int32_t)value;
        memcpy(object, &native, size);
    } else if (size == sizeof(int64_t)) {
        memcpy(object, &value, size);
    } else {
        return false;
    }
    return true;
}

static bool quickjs_cmeta_write_unsigned(
    const cmeta_data_desc *descriptor,
    void *object,
    uint64_t value) {
    const size_t size = descriptor->storage_type->size;
    const cmeta_data_integer_shape *shape =
        (const cmeta_data_integer_shape *)descriptor->shape;
    const uint8_t bits =
        shape != NULL ? shape->bits : (uint8_t)(size * 8u);
    if (bits == 0u || bits > 64u ||
        (bits < 64u && value > (UINT64_C(1) << bits) - 1u))
        return false;
    if (size == sizeof(uint8_t)) {
        const uint8_t native = (uint8_t)value;
        memcpy(object, &native, size);
    } else if (size == sizeof(uint16_t)) {
        const uint16_t native = (uint16_t)value;
        memcpy(object, &native, size);
    } else if (size == sizeof(uint32_t)) {
        const uint32_t native = (uint32_t)value;
        memcpy(object, &native, size);
    } else if (size == sizeof(uint64_t)) {
        memcpy(object, &value, size);
    } else {
        return false;
    }
    return true;
}

static JSValue quickjs_cmeta_import_collection(
    quickjs_cmeta_bridge *bridge, const cmeta_data_desc *descriptor,
    const void *object, size_t depth);

static bool quickjs_cmeta_export_collection(
    quickjs_cmeta_bridge *bridge, const cmeta_data_desc *descriptor,
    JSValueConst value, void *object, size_t depth);

/* A read-only event can project or reorder fields over the original
 * storage layout. Use the physical offset, including for aliased data
 * names. Ordinary ordered shapes resolve in constant time per field. */
static const cmeta_field_desc *import_layout_field(
    const cmeta_data_struct_shape *shape, size_t index) {
    const size_t offset = shape->fields[index].offset;
    const cmeta_field_desc *field = cmeta_struct_field(shape->layout, index);
    if (field != NULL && field->offset == offset) return field;
    for (size_t i = 0u; i < shape->layout->field_count; ++i) {
        field = cmeta_struct_field(shape->layout, i);
        if (field->offset == offset) return field;
    }
    return NULL;
}

JSValue quickjs_cmeta_import_value(
    quickjs_cmeta_bridge *bridge,
    const cmeta_data_desc *descriptor,
    const cmeta_type_desc *storage_type,
    const void *object,
    size_t depth) {
    JSContext *context;
    if (bridge == NULL || descriptor == NULL ||
        object == NULL || bridge->context == NULL ||
        depth > bridge->limits.max_conversion_depth)
        return JS_EXCEPTION;
    context = bridge->context;
    if (!cmeta_type_equal(descriptor->storage_type, storage_type) ||
        bridge->properties > bridge->limits.max_properties)
        return JS_EXCEPTION;
    if (binding_scalar(descriptor))
        return push_binding_value(bridge, descriptor, object, 0u);
    switch (descriptor->kind) {
    case CMETA_DATA_SINT: {
        int64_t value;
        if (storage_type->size != sizeof(value)) return JS_EXCEPTION;
        memcpy(&value, object, sizeof(value));
        if (value < quickjs_cmeta_min_safe_integer ||
            value > quickjs_cmeta_max_safe_integer)
            return JS_EXCEPTION;
        return JS_NewFloat64(context, (double)value);
    }
    case CMETA_DATA_UINT: {
        uint64_t value;
        if (storage_type->size != sizeof(value)) return JS_EXCEPTION;
        memcpy(&value, object, sizeof(value));
        if (value > UINT64_C(9007199254740991))
            return JS_EXCEPTION;
        return JS_NewFloat64(context, (double)value);
    }
    case CMETA_DATA_ENUM: {
        int64_t value;
        if (cmeta_data_enum_read(descriptor, object, &value) != CMETA_OK ||
            value < quickjs_cmeta_min_safe_integer ||
            value > quickjs_cmeta_max_safe_integer)
            return JS_EXCEPTION;
        return JS_NewFloat64(context, (double)value);
    }
    case CMETA_DATA_FLOAT: {
        double value;
        if (descriptor->storage_type->size == sizeof(float)) {
            float native;
            memcpy(&native, object, sizeof(native));
            value = native;
        } else if (descriptor->storage_type->size == sizeof(double)) {
            memcpy(&value, object, sizeof(value));
        } else {
            return JS_EXCEPTION;
        }
        return JS_NewFloat64(context, value);
    }
    case CMETA_DATA_STRUCT: {
        const cmeta_data_struct_shape *shape =
            (const cmeta_data_struct_shape *)descriptor->shape;
        JSValue result;
        size_t index;
        if (shape == NULL || shape->layout == NULL ||
            shape->fields == NULL ||
            shape->field_count > shape->layout->field_count ||
            shape->field_count > bridge->limits.max_properties - bridge->properties ||
            depth == bridge->limits.max_conversion_depth)
            return JS_EXCEPTION;
        /* Charge the entire flat projection against the shared budget.
         * Containers and profile-specific values need recursive accounting. */
        bool flat = true;
        for (index = 0u; index < shape->field_count; ++index) {
            const cmeta_data_field_desc *field = &shape->fields[index];
            const cmeta_field_desc *layout = import_layout_field(shape, index);
            if (field->name == NULL || field->value == NULL || layout == NULL ||
                !cmeta_type_equal(field->value->storage_type, layout->type))
                return JS_EXCEPTION;
            if (!binding_scalar(field->value)) flat = false;
        }
        if (flat) return push_binding_value(bridge, descriptor, object, shape->field_count);
        result = JS_NewObject(context);
        if (JS_IsException(result)) return result;
        for (index = 0u; index < shape->field_count; ++index) {
            const cmeta_data_field_desc *field =
                &shape->fields[index];
            JSValue value;
            if (!quickjs_cmeta_property_budget(bridge)) {
                JS_FreeValue(context, result);
                return JS_EXCEPTION;
            }
            value = quickjs_cmeta_import_value(
                bridge, field->value,
                field->value->storage_type,
                (const unsigned char *)object + field->offset,
                depth + 1u);
            if (JS_IsException(value) ||
                JS_SetPropertyStr(
                    context, result, field->name, value) < 0) {
                if (JS_IsException(value))
                    JS_FreeValue(context, value);
                JS_FreeValue(context, result);
                return JS_EXCEPTION;
            }
        }
        return result;
    }
    case CMETA_DATA_SEQUENCE:
        return quickjs_cmeta_import_collection(
            bridge, descriptor, object, depth);
    default:
        return JS_EXCEPTION;
    }
}

bool quickjs_cmeta_export_value(
    quickjs_cmeta_bridge *bridge,
    const cmeta_data_desc *descriptor,
    const cmeta_type_desc *storage_type,
    JSValueConst value,
    void *object,
    size_t depth) {
    JSContext *context;
    if (bridge == NULL || descriptor == NULL ||
        object == NULL || bridge->context == NULL ||
        !cmeta_type_desc_valid(storage_type) ||
        !cmeta_type_equal(descriptor->storage_type, storage_type) ||
        depth > bridge->limits.max_conversion_depth)
        return false;
    context = bridge->context;
    switch (descriptor->kind) {
    case CMETA_DATA_BOOL: {
        const int native = JS_ToBool(context, value);
        const bool result = native != 0;
        if (native < 0 || !JS_IsBool(value)) return false;
        memcpy(object, &result, sizeof(result));
        return true;
    }
    case CMETA_DATA_SINT: {
        double number;
        int64_t native;
        if (!JS_IsNumber(value) ||
            JS_ToFloat64(context, &number, value) != 0 ||
            !isfinite(number) ||
            number < (double)quickjs_cmeta_min_safe_integer ||
            number > (double)quickjs_cmeta_max_safe_integer ||
            number != (double)(native = (int64_t)number))
            return false;
        return quickjs_cmeta_write_signed(
            descriptor, object, native);
    }
    case CMETA_DATA_UINT: {
        double number;
        uint64_t native;
        if (!JS_IsNumber(value) ||
            JS_ToFloat64(context, &number, value) != 0 ||
            !isfinite(number) || number < 0.0 ||
            number > (double)quickjs_cmeta_max_safe_integer ||
            number != (double)(native = (uint64_t)number))
            return false;
        return quickjs_cmeta_write_unsigned(
            descriptor, object, native);
    }
    case CMETA_DATA_ENUM: {
        double number;
        int64_t native;
        if (!JS_IsNumber(value) ||
            JS_ToFloat64(context, &number, value) != 0 ||
            !isfinite(number) ||
            number < (double)quickjs_cmeta_min_safe_integer ||
            number > (double)quickjs_cmeta_max_safe_integer ||
            number != (double)(native = (int64_t)number) ||
            cmeta_data_enum_restore_zero(
                descriptor, object) != CMETA_OK)
            return false;
        return cmeta_data_enum_assign(
            descriptor, object, native) == CMETA_OK;
    }
    case CMETA_DATA_FLOAT: {
        double number;
        if (!JS_IsNumber(value) ||
            JS_ToFloat64(context, &number, value) != 0)
            return false;
        if (descriptor->storage_type->size == sizeof(float)) {
            const float native = (float)number;
            memcpy(object, &native, sizeof(native));
            return true;
        }
        if (descriptor->storage_type->size == sizeof(double)) {
            memcpy(object, &number, sizeof(number));
            return true;
        }
        return false;
    }
    case CMETA_DATA_STRING: {
        const char *text;
        size_t size;
        cmeta_status status;
        if (!JS_IsString(value)) return false;
        text = JS_ToCStringLen(context, &size, value);
        if (text == NULL) return false;
        /* Export destinations are caller-owned transaction scratch. CMeta
         * buffer assign constructs into zero state; it does not replace an
         * existing owner copied from the committed value. */
        status = size > bridge->limits.max_string_bytes
            ? CMETA_CAPACITY_EXCEEDED
            : cmeta_data_buffer_restore_zero(descriptor, object);
        if (status == CMETA_OK)
            status = cmeta_data_buffer_assign(
                descriptor, object,
                (const unsigned char *)text, size,
                bridge->limits.max_string_bytes);
        JS_FreeCString(context, text);
        return status == CMETA_OK;
    }
    case CMETA_DATA_STRUCT: {
        const cmeta_data_struct_shape *shape =
            (const cmeta_data_struct_shape *)descriptor->shape;
        size_t index;
        if (!JS_IsObject(value) || shape == NULL ||
            shape->layout == NULL || shape->fields == NULL ||
            shape->field_count != shape->layout->field_count)
            return false;
        for (index = 0u; index < shape->field_count; ++index) {
            const cmeta_data_field_desc *field =
                &shape->fields[index];
            const cmeta_field_desc *layout_field =
                cmeta_struct_field(shape->layout, index);
            JSValue property;
            bool ok;
            if (field->name == NULL || field->value == NULL ||
                layout_field == NULL ||
                layout_field->offset != field->offset ||
                !quickjs_cmeta_property_budget(bridge))
                return false;
            property = JS_GetPropertyStr(
                context, value, field->name);
            if (JS_IsException(property)) return false;
            ok = quickjs_cmeta_export_value(
                bridge, field->value,
                layout_field->type,
                property,
                (unsigned char *)object + field->offset,
                depth + 1u);
            JS_FreeValue(context, property);
            if (!ok) return false;
        }
        return true;
    }
    case CMETA_DATA_SEQUENCE:
        return quickjs_cmeta_export_collection(
            bridge, descriptor, value, object, depth);
    default:
        return false;
    }
}

bool quickjs_cmeta_import_root(
    quickjs_cmeta_bridge *bridge,
    const void *state) {
    const cmeta_data_struct_shape *shape;
    JSValue global;
    size_t index;
    bool ok;
    if (bridge == NULL || state == NULL ||
        bridge->root == NULL ||
        bridge->root->kind != CMETA_DATA_STRUCT)
        return false;
    shape =
        (const cmeta_data_struct_shape *)bridge->root->shape;
    if (shape == NULL || shape->layout == NULL ||
        shape->fields == NULL ||
        shape->field_count != shape->layout->field_count)
        return false;
    global = JS_GetGlobalObject(bridge->context);
    ok = !JS_IsException(global);
    for (index = 0u; ok && index < shape->field_count; ++index) {
        const cmeta_data_field_desc *field =
            &shape->fields[index];
        const cmeta_field_desc *layout_field =
            cmeta_struct_field(shape->layout, index);
        JSValue value;
        if (field->name == NULL || field->value == NULL ||
            layout_field == NULL ||
            layout_field->offset != field->offset ||
            !quickjs_cmeta_property_budget(bridge)) {
            ok = false;
            break;
        }
        if (bridge->root_fields != NULL && bridge->root_fields[index].optional &&
            !bridge->root_fields[index].defined)
            value = JS_UNDEFINED;
        else
            value = quickjs_cmeta_import_value(
                bridge, field->value, layout_field->type,
                (const unsigned char *)state + field->offset, 1u);
        if (JS_IsException(value) ||
            JS_SetPropertyStr(
                bridge->context, global,
                field->name, value) < 0) {
            if (JS_IsException(value))
                JS_FreeValue(bridge->context, value);
            ok = false;
        }
    }
    JS_FreeValue(bridge->context, global);
    return ok;
}

bool quickjs_cmeta_export_root(
    quickjs_cmeta_bridge *bridge,
    void *state) {
    const cmeta_data_struct_shape *shape;
    JSValue global;
    size_t index;
    bool ok;
    if (bridge == NULL || state == NULL ||
        bridge->root == NULL ||
        bridge->root->kind != CMETA_DATA_STRUCT)
        return false;
    shape =
        (const cmeta_data_struct_shape *)bridge->root->shape;
    if (shape == NULL || shape->layout == NULL ||
        shape->fields == NULL ||
        shape->field_count != shape->layout->field_count)
        return false;
    global = JS_GetGlobalObject(bridge->context);
    ok = !JS_IsException(global);
    for (index = 0u; ok && index < shape->field_count; ++index) {
        const cmeta_data_field_desc *field =
            &shape->fields[index];
        const cmeta_field_desc *layout_field =
            cmeta_struct_field(shape->layout, index);
        JSValue value;
        if (field->name == NULL || field->value == NULL ||
            layout_field == NULL ||
            layout_field->offset != field->offset ||
            !quickjs_cmeta_property_budget(bridge)) {
            ok = false;
            break;
        }
        value = JS_GetPropertyStr(
            bridge->context, global, field->name);
        if (JS_IsException(value)) {
            ok = false;
            break;
        }
        if (bridge->root_fields != NULL && bridge->root_fields[index].optional) {
            bridge->root_fields[index].defined = !JS_IsUndefined(value);
            if (JS_IsUndefined(value)) continue;
        }
        ok = quickjs_cmeta_export_value(
            bridge, field->value,
            layout_field->type,
            value,
            (unsigned char *)state + field->offset,
            1u);
        JS_FreeValue(bridge->context, value);
    }
    JS_FreeValue(bridge->context, global);
    return ok;
}

static JSValue quickjs_cmeta_import_collection(
    quickjs_cmeta_bridge *bridge, const cmeta_data_desc *descriptor,
    const void *object, size_t depth) {
    cmeta_data_collection_borrow_cursor cursor = {0};
    const cmeta_data_desc *element;
    JSValue result;
    size_t length = 0u;
    size_t index = 0u;
    cmeta_status status;
    if (bridge == NULL || descriptor == NULL ||
        object == NULL ||
        cmeta_data_collection_ops_of(descriptor) == NULL)
        return JS_EXCEPTION;
    element = cmeta_data_collection_element_data(descriptor);
    if (element == NULL || element->storage_type == NULL)
        return JS_EXCEPTION;
    status = cmeta_data_collection_borrow_begin(
        descriptor, object, &cursor);
    if (status != CMETA_OK ||
        cmeta_data_collection_borrow_size(
            &cursor, &length) != CMETA_OK ||
        length > UINT32_MAX || length > bridge->limits.max_array_items)
        return JS_EXCEPTION;
    result = JS_NewArray(bridge->context);
    if (JS_IsException(result)) return result;
    for (;;) {
        const void *value = NULL;
        cmeta_gen_status generated =
            cmeta_data_collection_borrow_next(
                &cursor, &value);
        JSValue js_value;
        if (generated == CMETA_GEN_DONE) break;
        if ((generated != CMETA_GEN_VALUE &&
             generated != CMETA_GEN_VALUE_AND_DONE) ||
            value == NULL || index >= length ||
            !quickjs_cmeta_property_budget(bridge)) {
            JS_FreeValue(bridge->context, result);
            return JS_EXCEPTION;
        }
        js_value = quickjs_cmeta_import_value(
            bridge, element, element->storage_type,
            value, depth + 1u);
        if (JS_IsException(js_value) ||
            JS_SetPropertyUint32(
                bridge->context, result,
                (uint32_t)index, js_value) < 0) {
            if (JS_IsException(js_value))
                JS_FreeValue(bridge->context, js_value);
            JS_FreeValue(bridge->context, result);
            return JS_EXCEPTION;
        }
        ++index;
        if (generated == CMETA_GEN_VALUE_AND_DONE) break;
    }
    if (index != length) {
        JS_FreeValue(bridge->context, result);
        return JS_EXCEPTION;
    }
    return result;
}

static bool quickjs_cmeta_export_collection(
    quickjs_cmeta_bridge *bridge, const cmeta_data_desc *descriptor,
    JSValueConst value, void *object, size_t depth) {
    const cmeta_data_desc *element;
    quickjs_cmeta_aligned_storage scratch = {0};
    cmeta_collector collector = {0};
    int64_t length_value = 0;
    uint32_t length = 0u;
    uint32_t index;
    bool element_live = false;
    bool begun = false;
    bool ok = false;
    if (bridge == NULL || descriptor == NULL ||
        object == NULL || !JS_IsArray(value))
        return false;
    element = cmeta_data_collection_element_data(descriptor);
    if (element == NULL || element->storage_type == NULL ||
        cmeta_data_value_restore_zero(
            descriptor, object) != CMETA_OK ||
        cmeta_data_collection_collector(
            descriptor, object,
            bridge->limits.max_array_items,
            &collector) != CMETA_OK ||
        !quickjs_cmeta_aligned_storage_init(
            &scratch, element->storage_type))
        goto cleanup;
    if (JS_GetLength(
            bridge->context, value,
            &length_value) != 0 ||
        length_value < 0 ||
        (uint64_t)length_value > UINT32_MAX ||
        (uint64_t)length_value >
            bridge->limits.max_array_items)
        goto cleanup;
    length = (uint32_t)length_value;
    if (cmeta_collector_begin(&collector) != CMETA_OK)
        goto cleanup;
    begun = true;
    for (index = 0u; index < length; ++index) {
        JSValue item;
        if (!quickjs_cmeta_property_budget(bridge) ||
            cmeta_data_value_init_zero(
                element, scratch.value) != CMETA_OK)
            goto cleanup;
        element_live = true;
        item = JS_GetPropertyUint32(
            bridge->context, value, index);
        if (JS_IsException(item) ||
            !quickjs_cmeta_export_value(
                bridge, element, element->storage_type,
                item, scratch.value, depth + 1u)) {
            if (!JS_IsException(item))
                JS_FreeValue(bridge->context, item);
            goto cleanup;
        }
        JS_FreeValue(bridge->context, item);
        if (cmeta_data_collection_accept(
                descriptor, &collector,
                element, scratch.value) != CMETA_OK)
            goto cleanup;
        if (cmeta_data_value_restore_zero(
                element, scratch.value) != CMETA_OK)
            goto cleanup;
        element_live = false;
    }
    if (cmeta_collector_finish(&collector) != CMETA_OK)
        goto cleanup;
    begun = false;
    ok = true;

cleanup:
    if (begun) cmeta_collector_abort(&collector);
    quickjs_cmeta_aligned_storage_destroy(
        &scratch, element, element_live);
    if (!ok)
        (void)cmeta_data_value_restore_zero(
            descriptor, object);
    return ok;
}

#endif

/* CMeta validates the semantic lifecycle, including nested VIEW rejection.
 * Require complete current reflection for every record in an owning value:
 * an old native projection does not attest complete field coverage. */
static bool quickjs_cmeta_complete_value_schema(const cmeta_data_desc *value) {
    if (value->kind == CMETA_DATA_STRUCT) {
        if (value->abi_version != CMETA_DATA_DESC_REFLECTION_ABI_VERSION)
            return false;
        const cmeta_data_struct_shape *shape = value->shape;
        for (size_t i = 0u; i < shape->field_count; ++i)
            if (!quickjs_cmeta_complete_value_schema(shape->fields[i].value))
                return false;
    } else if (value->kind == CMETA_DATA_SEQUENCE) {
        return quickjs_cmeta_complete_value_schema(
            cmeta_data_collection_element_data(value));
    }
    return true;
}

bool quickjs_cmeta_value_lifecycle_supported(const cmeta_data_desc *value) {
    return cmeta_data_value_traits_supported(value) &&
        quickjs_cmeta_complete_value_schema(value);
}

bool quickjs_cmeta_state_lifecycle_supported(const cmeta_data_desc *root) {
    return root != NULL && root->kind == CMETA_DATA_STRUCT &&
        quickjs_cmeta_value_lifecycle_supported(root);
}

static bool quickjs_cmeta_value_snapshot_impl(
    quickjs_cmeta_state_scratch *scratch,
    const cmeta_data_desc *root,
    const cmeta_type_desc *native_owner,
    const void *committed,
    size_t max_snapshot_bytes, bool zero) {
    const cmeta_type_desc *type;
    uintptr_t address;
    uintptr_t aligned;
    size_t allocation_size;
    if (scratch == NULL || scratch->allocation != NULL ||
        scratch->value != NULL || (!zero && committed == NULL) ||
        max_snapshot_bytes == 0u)
        return false;
    if (!quickjs_cmeta_value_lifecycle_supported(root)) return false;
    type = native_owner != NULL ? native_owner : root->storage_type;
    if (type->size > max_snapshot_bytes ||
        type->align == 0u ||
        (type->align & (type->align - 1u)) != 0u ||
        type->size > SIZE_MAX - (type->align - 1u))
        return false;
    allocation_size = type->size + type->align - 1u;
    scratch->allocation = calloc(1u, allocation_size);
    if (scratch->allocation == NULL) return false;
    address = (uintptr_t)scratch->allocation;
    if (address > UINTPTR_MAX - (type->align - 1u)) {
        free(scratch->allocation);
        memset(scratch, 0, sizeof(*scratch));
        return false;
    }
    aligned = (address + type->align - 1u) &
        ~((uintptr_t)type->align - 1u);
    scratch->value = (void *)aligned;
    if (zero) {
        if (cmeta_data_value_init_zero(root, scratch->value) != CMETA_OK) {
            free(scratch->allocation);
            memset(scratch, 0, sizeof(*scratch));
            return false;
        }
    } else {
        const bool copied = native_owner != NULL
            ? native_owner->traits->copy_construct(scratch->value, committed)
            : cmeta_data_trait_copy_construct(root, scratch->value, committed);
        if (!copied) {
            free(scratch->allocation);
            memset(scratch, 0, sizeof(*scratch));
            return false;
        }
    }
    scratch->descriptor = root;
    scratch->native_owner = native_owner;
    scratch->live = true;
    return true;
}

bool quickjs_cmeta_state_snapshot(
    quickjs_cmeta_state_scratch *scratch,
    const cmeta_data_desc *root,
    const cmeta_type_desc *native_owner,
    const void *committed,
    size_t max_snapshot_bytes) {
    return root != NULL && root->kind == CMETA_DATA_STRUCT &&
        quickjs_cmeta_value_snapshot_impl(
            scratch, root, native_owner, committed, max_snapshot_bytes, false);
}

bool quickjs_cmeta_value_snapshot(
    quickjs_cmeta_state_scratch *scratch, const cmeta_data_desc *value,
    const void *source, size_t max_snapshot_bytes) {
    return quickjs_cmeta_value_snapshot_impl(scratch, value, NULL, source, max_snapshot_bytes, false);
}

bool quickjs_cmeta_value_zero_snapshot(
    quickjs_cmeta_state_scratch *scratch, const cmeta_data_desc *value,
    size_t max_snapshot_bytes) {
    return quickjs_cmeta_value_snapshot_impl(scratch, value, NULL, NULL, max_snapshot_bytes, true);
}

static void quickjs_cmeta_destroy_owned(
    const quickjs_cmeta_state_scratch *scratch, void *object) {
    if (scratch->native_owner != NULL)
        scratch->native_owner->traits->destroy(object);
    else
        cmeta_data_trait_destroy(scratch->descriptor, object);
}

void quickjs_cmeta_value_move_construct(
    void *destination, quickjs_cmeta_state_scratch *scratch) {
    if (scratch->native_owner != NULL)
        scratch->native_owner->traits->move_construct(destination, scratch->value);
    else
        cmeta_data_trait_move_construct(scratch->descriptor, destination, scratch->value);
    scratch->live = false;
}

void quickjs_cmeta_state_scratch_destroy(
    quickjs_cmeta_state_scratch *scratch) {
    if (scratch == NULL) return;
    if (scratch->live)
        quickjs_cmeta_destroy_owned(scratch, scratch->value);
    free(scratch->allocation);
    memset(scratch, 0, sizeof(*scratch));
}

void quickjs_cmeta_state_publish(
    void *committed, quickjs_cmeta_state_scratch *scratch) {
    quickjs_cmeta_destroy_owned(scratch, committed);
    quickjs_cmeta_value_move_construct(committed, scratch);
}
