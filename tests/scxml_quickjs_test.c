#include <scxml/scxml.h>
#include "scxml_quickjs.h"
#include "tinytest.h"
#include <cstl/typed.h>
#include <cmeta/data_reflect.h>
#include <threads/threads.h>

#include <string.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct quickjs_test_state {
    int value;
    int marker;
} quickjs_test_state;

typedef struct quickjs_view_state { int value; } quickjs_view_state;
cmeta_reflect_data(quickjs_view_state, "test.scxml.quickjs.view-state",
    cmeta_field(int, value)
);
typedef struct quickjs_view_parent { quickjs_view_state child; } quickjs_view_parent;
cmeta_reflect_value(quickjs_view_parent, "test.scxml.quickjs.view-parent",
    cmeta_data_field(quickjs_view_state, child, cmeta_reflected_data(quickjs_view_state),
        cmeta_reflected_storage(quickjs_view_state))
);

static const cmeta_type_identity quickjs_test_identity =
    CMETA_TYPE_ID_ATOM_INIT("test.scxml.quickjs.state");
static const cmeta_type_traits quickjs_test_traits = {
    .flags = CMETA_TRAIT_TRIVIAL_COPY | CMETA_TRAIT_TRIVIAL_DESTROY
};
static const cmeta_type_desc quickjs_test_type = {
    .name = "quickjs_test_state",
    .size = sizeof(quickjs_test_state),
    .align = _Alignof(quickjs_test_state),
    .kind = CMETA_T_OBJECT,
    .traits = &quickjs_test_traits,
    .identity = &quickjs_test_identity
};
static const cmeta_field_desc quickjs_test_layout_fields[] = {
    {"value", "int", offsetof(quickjs_test_state, value), sizeof(int),
     _Alignof(int), &cmeta_type_int, NULL},
    {"marker", "int", offsetof(quickjs_test_state, marker), sizeof(int),
     _Alignof(int), &cmeta_type_int, NULL}
};
static const cmeta_struct_desc quickjs_test_layout = {
    "quickjs_test_state", sizeof(quickjs_test_state),
    _Alignof(quickjs_test_state), quickjs_test_layout_fields, 2u
};
static const cmeta_data_field_desc quickjs_test_data_fields[] = {
    {"test.scxml.quickjs.state.value", "value",
     offsetof(quickjs_test_state, value), &cmeta_data_int},
    {"test.scxml.quickjs.state.marker", "marker",
     offsetof(quickjs_test_state, marker), &cmeta_data_int}
};
static const cmeta_data_reflection_shape quickjs_test_shape = {
    .structure = { &quickjs_test_layout, quickjs_test_data_fields, 2u},
    .struct_size = sizeof(cmeta_data_reflection_shape),
    .mode = CMETA_DATA_REFLECTION_VALUE};
static const cmeta_data_desc quickjs_test_data = {
    .struct_size = sizeof(cmeta_data_desc),
    .abi_version = CMETA_DATA_DESC_REFLECTION_ABI_VERSION,
    .stable_id = "test.scxml.quickjs.state",
    .display_name = "quickjs_test_state",
    .kind = CMETA_DATA_STRUCT,
    .storage_type = &quickjs_test_type,
    .shape = &quickjs_test_shape
};

typedef struct quickjs_nested_state {
    quickjs_test_state nested;
} quickjs_nested_state;

static const cmeta_type_identity quickjs_nested_identity =
    CMETA_TYPE_ID_ATOM_INIT("test.scxml.quickjs.nested-state");
static const cmeta_type_desc quickjs_nested_type = {
    .name = "quickjs_nested_state",
    .size = sizeof(quickjs_nested_state),
    .align = _Alignof(quickjs_nested_state),
    .kind = CMETA_T_OBJECT,
    .traits = &quickjs_test_traits,
    .identity = &quickjs_nested_identity};
static const cmeta_field_desc quickjs_nested_layout_fields[] = {
    {"nested", "quickjs_test_state", offsetof(quickjs_nested_state, nested),
     sizeof(quickjs_test_state), _Alignof(quickjs_test_state),
     &quickjs_test_type, NULL}};
static const cmeta_struct_desc quickjs_nested_layout = {
    "quickjs_nested_state", sizeof(quickjs_nested_state),
    _Alignof(quickjs_nested_state), quickjs_nested_layout_fields, 1u};
static const cmeta_data_field_desc quickjs_nested_fields[] = {
    {"test.scxml.quickjs.nested-state.nested", "nested",
     offsetof(quickjs_nested_state, nested), &quickjs_test_data}};
static const cmeta_data_reflection_shape quickjs_nested_shape = {
    .structure = { &quickjs_nested_layout, quickjs_nested_fields, 1u},
    .struct_size = sizeof(cmeta_data_reflection_shape),
    .mode = CMETA_DATA_REFLECTION_VALUE};
static const cmeta_data_desc quickjs_nested_data = {
    .struct_size = sizeof(cmeta_data_desc),
    .abi_version = CMETA_DATA_DESC_REFLECTION_ABI_VERSION,
    .stable_id = "test.scxml.quickjs.nested-state",
    .display_name = "quickjs_nested_state",
    .kind = CMETA_DATA_STRUCT,
    .storage_type = &quickjs_nested_type,
    .shape = &quickjs_nested_shape};

enum {
    QUICKJS_SLOW_TEXT_CAPACITY = 16u,
    QUICKJS_SLOW_ASSIGN_MILLISECONDS = 250u,
    QUICKJS_TEST_DEADLINE_MILLISECONDS = 100u
};

typedef struct quickjs_slow_text {
    char data[QUICKJS_SLOW_TEXT_CAPACITY + 1u];
    size_t size;
} quickjs_slow_text;

typedef struct quickjs_slow_state {
    quickjs_slow_text text;
    int marker;
} quickjs_slow_state;

static const cmeta_type_identity quickjs_slow_text_identity =
    CMETA_TYPE_ID_ATOM_INIT("test.scxml.quickjs.slow-text");
static const cmeta_type_desc quickjs_slow_text_type = {
    .name = "quickjs_slow_text",
    .size = sizeof(quickjs_slow_text),
    .align = _Alignof(quickjs_slow_text),
    .kind = CMETA_T_OBJECT,
    .traits = &quickjs_test_traits,
    .identity = &quickjs_slow_text_identity};

static bool quickjs_slow_text_is_zero(const void *object) {
    const quickjs_slow_text *text = (const quickjs_slow_text *)object;
    return text != NULL && text->size == 0u;
}

static cmeta_status quickjs_slow_text_assign(
    void *object, const unsigned char *data, size_t size, size_t max_bytes) {
    quickjs_slow_text *text = (quickjs_slow_text *)object;
    if (text == NULL || (size != 0u && data == NULL))
        return CMETA_INVALID_ARGUMENT;
    if (size > max_bytes || size > QUICKJS_SLOW_TEXT_CAPACITY)
        return CMETA_CAPACITY_EXCEEDED;
    if (size == sizeof("changed") - 1u &&
        memcmp(data, "changed", size) == 0)
        sleep_ms(QUICKJS_SLOW_ASSIGN_MILLISECONDS);
    if (size != 0u) memcpy(text->data, data, size);
    text->data[size] = '\0';
    text->size = size;
    return CMETA_OK;
}

static void quickjs_slow_text_restore_zero(void *object) {
    if (object != NULL) memset(object, 0, sizeof(quickjs_slow_text));
}

static cmeta_status quickjs_slow_text_init_zero(void *object) {
    if (object == NULL) return CMETA_INVALID_ARGUMENT;
    quickjs_slow_text_restore_zero(object);
    return CMETA_OK;
}

static void quickjs_slow_text_move(
    void *destination, void *source) {
    quickjs_slow_text *out =
        (quickjs_slow_text *)destination;
    quickjs_slow_text *in =
        (quickjs_slow_text *)source;
    if (out == NULL || in == NULL) return;
    *out = *in;
    memset(in, 0, sizeof(*in));
}

static cmeta_status quickjs_slow_text_read(
    const void *object, const unsigned char **out_data, size_t *out_size) {
    const quickjs_slow_text *text = (const quickjs_slow_text *)object;
    if (text == NULL || out_data == NULL || out_size == NULL ||
        text->size > QUICKJS_SLOW_TEXT_CAPACITY)
        return CMETA_INVALID_ARGUMENT;
    *out_data = (const unsigned char *)text->data;
    *out_size = text->size;
    return CMETA_OK;
}

static const cmeta_data_buffer_shape quickjs_slow_text_shape = {
    .ownership = CMETA_DATA_BUFFER_OWNED};
static const cmeta_data_buffer_ops quickjs_slow_text_ops = {
    .struct_size = sizeof(cmeta_data_buffer_ops),
    .abi_version = CMETA_DATA_BUFFER_OPS_ABI_VERSION,
    .storage_type = &quickjs_slow_text_type,
    .ownership = CMETA_DATA_BUFFER_OWNED,
    .is_zero = quickjs_slow_text_is_zero,
    .assign = quickjs_slow_text_assign,
    .restore_zero = quickjs_slow_text_restore_zero,
    .read = quickjs_slow_text_read,
    .init_zero = quickjs_slow_text_init_zero,
    .move = quickjs_slow_text_move};
static const cmeta_data_desc quickjs_slow_text_data = {
    .struct_size = sizeof(cmeta_data_desc),
    .abi_version = CMETA_DATA_DESC_ABI_VERSION,
    .stable_id = "test.scxml.quickjs.slow-text",
    .display_name = "quickjs_slow_text",
    .kind = CMETA_DATA_STRING,
    .storage_type = &quickjs_slow_text_type,
    .shape = &quickjs_slow_text_shape,
    .buffer_ops = &quickjs_slow_text_ops};

static const cmeta_type_identity quickjs_slow_state_identity =
    CMETA_TYPE_ID_ATOM_INIT("test.scxml.quickjs.slow-state");
static const cmeta_type_desc quickjs_slow_state_type = {
    .name = "quickjs_slow_state",
    .size = sizeof(quickjs_slow_state),
    .align = _Alignof(quickjs_slow_state),
    .kind = CMETA_T_OBJECT,
    .traits = &quickjs_test_traits,
    .identity = &quickjs_slow_state_identity};
static const cmeta_field_desc quickjs_slow_state_layout_fields[] = {
    {"text", "quickjs_slow_text", offsetof(quickjs_slow_state, text),
     sizeof(quickjs_slow_text), _Alignof(quickjs_slow_text),
     &quickjs_slow_text_type, NULL},
    {"marker", "int", offsetof(quickjs_slow_state, marker), sizeof(int),
     _Alignof(int), &cmeta_type_int, NULL}};
static const cmeta_struct_desc quickjs_slow_state_layout = {
    "quickjs_slow_state", sizeof(quickjs_slow_state),
    _Alignof(quickjs_slow_state), quickjs_slow_state_layout_fields, 2u};
static const cmeta_data_field_desc quickjs_slow_state_fields[] = {
    {"test.scxml.quickjs.slow-state.text", "text",
     offsetof(quickjs_slow_state, text), &quickjs_slow_text_data},
    {"test.scxml.quickjs.slow-state.marker", "marker",
     offsetof(quickjs_slow_state, marker), &cmeta_data_int}};
static const cmeta_data_reflection_shape quickjs_slow_state_shape = {
    .structure = { &quickjs_slow_state_layout, quickjs_slow_state_fields, 2u},
    .struct_size = sizeof(cmeta_data_reflection_shape),
    .mode = CMETA_DATA_REFLECTION_VALUE};
static const cmeta_data_desc quickjs_slow_state_data = {
    .struct_size = sizeof(cmeta_data_desc),
    .abi_version = CMETA_DATA_DESC_REFLECTION_ABI_VERSION,
    .stable_id = "test.scxml.quickjs.slow-state",
    .display_name = "quickjs_slow_state",
    .kind = CMETA_DATA_STRUCT,
    .storage_type = &quickjs_slow_state_type,
    .shape = &quickjs_slow_state_shape};

Enum(quickjs_test_mode,
    (QUICKJS_TEST_MODE_ONE, 1, "one"),
    (QUICKJS_TEST_MODE_TWO, 2, "two")
);

typedef struct quickjs_numeric_state {
    int64_t signed_value;
    quickjs_test_mode mode;
    int marker;
} quickjs_numeric_state;

static const cmeta_type_identity quickjs_int64_identity =
    CMETA_TYPE_ID_ATOM_INIT("test.scxml.quickjs.int64");
static const cmeta_type_desc quickjs_int64_type = {
    .name = "int64_t",
    .size = sizeof(int64_t),
    .align = _Alignof(int64_t),
    .kind = CMETA_T_INTEGER,
    .traits = &quickjs_test_traits,
    .identity = &quickjs_int64_identity};
static const cmeta_data_integer_shape quickjs_int64_shape = {64u};
static const cmeta_data_desc quickjs_int64_data = {
    .struct_size = sizeof(cmeta_data_desc),
    .abi_version = CMETA_DATA_DESC_ABI_VERSION,
    .stable_id = "test.scxml.quickjs.int64",
    .display_name = "int64_t",
    .kind = CMETA_DATA_SINT,
    .storage_type = &quickjs_int64_type,
    .shape = &quickjs_int64_shape};

static const cmeta_type_identity quickjs_mode_identity =
    CMETA_TYPE_ID_ATOM_INIT("test.scxml.quickjs.mode");
static const cmeta_type_desc quickjs_mode_type = {
    .name = "quickjs_test_mode",
    .size = sizeof(quickjs_test_mode),
    .align = _Alignof(quickjs_test_mode),
    .kind = CMETA_T_INTEGER,
    .traits = &quickjs_test_traits,
    .identity = &quickjs_mode_identity};

static bool quickjs_mode_is_zero(const void *object) {
    quickjs_test_mode value;
    if (object == NULL) return false;
    memcpy(&value, object, sizeof(value));
    return value == (quickjs_test_mode)0;
}

static cmeta_status quickjs_mode_read(const void *object, int64_t *out) {
    quickjs_test_mode value;
    if (object == NULL || out == NULL) return CMETA_INVALID_ARGUMENT;
    memcpy(&value, object, sizeof(value));
    *out = (int64_t)value;
    return CMETA_OK;
}

static cmeta_status quickjs_mode_assign(void *object, int64_t value) {
    const quickjs_test_mode native = (quickjs_test_mode)value;
    if (object == NULL) return CMETA_INVALID_ARGUMENT;
    memcpy(object, &native, sizeof(native));
    return CMETA_OK;
}

static void quickjs_mode_restore_zero(void *object) {
    const quickjs_test_mode value = (quickjs_test_mode)0;
    if (object != NULL) memcpy(object, &value, sizeof(value));
}

static cmeta_status quickjs_mode_init_zero(void *object) {
    if (object == NULL) return CMETA_INVALID_ARGUMENT;
    quickjs_mode_restore_zero(object);
    return CMETA_OK;
}

static void quickjs_mode_move(void *destination, void *source) {
    memcpy(destination, source, sizeof(quickjs_test_mode));
    quickjs_mode_restore_zero(source);
}

static const cmeta_data_construct_ops quickjs_mode_construct_ops = {
    .struct_size = sizeof(cmeta_data_construct_ops),
    .abi_version = CMETA_DATA_CONSTRUCT_OPS_ABI_VERSION,
    .storage_type = &quickjs_mode_type,
    .init_zero = quickjs_mode_init_zero,
    .restore_zero = quickjs_mode_restore_zero,
    .move = quickjs_mode_move,
    .flags = CMETA_LIFECYCLE_INIT_NOFAIL | CMETA_LIFECYCLE_TRIVIAL_ZERO |
        CMETA_LIFECYCLE_TRIVIAL_CLEANUP | CMETA_LIFECYCLE_MOVABLE};

static const cmeta_data_enum_shape quickjs_mode_shape = {
    .meta = EnumMeta(quickjs_test_mode)};
static const cmeta_data_enum_ops quickjs_mode_ops = {
    .struct_size = sizeof(cmeta_data_enum_ops),
    .abi_version = CMETA_DATA_ENUM_OPS_ABI_VERSION,
    .storage_type = &quickjs_mode_type,
    .is_zero = quickjs_mode_is_zero,
    .read = quickjs_mode_read,
    .assign = quickjs_mode_assign,
    .restore_zero = quickjs_mode_restore_zero};
static const cmeta_data_desc quickjs_mode_data = {
    .struct_size = sizeof(cmeta_data_desc),
    .abi_version = CMETA_DATA_DESC_ABI_VERSION,
    .stable_id = "test.scxml.quickjs.mode",
    .display_name = "quickjs_test_mode",
    .kind = CMETA_DATA_ENUM,
    .storage_type = &quickjs_mode_type,
    .shape = &quickjs_mode_shape,
    .enum_ops = &quickjs_mode_ops,
    .construct_ops = &quickjs_mode_construct_ops};

static const cmeta_type_identity quickjs_numeric_identity =
    CMETA_TYPE_ID_ATOM_INIT("test.scxml.quickjs.numeric-state");
static const cmeta_type_desc quickjs_numeric_type = {
    .name = "quickjs_numeric_state",
    .size = sizeof(quickjs_numeric_state),
    .align = _Alignof(quickjs_numeric_state),
    .kind = CMETA_T_OBJECT,
    .traits = &quickjs_test_traits,
    .identity = &quickjs_numeric_identity};
static const cmeta_field_desc quickjs_numeric_layout_fields[] = {
    {"signed_value", "int64_t", offsetof(quickjs_numeric_state, signed_value),
     sizeof(int64_t), _Alignof(int64_t), &quickjs_int64_type, NULL},
    {"mode", "quickjs_test_mode", offsetof(quickjs_numeric_state, mode),
     sizeof(quickjs_test_mode), _Alignof(quickjs_test_mode),
     &quickjs_mode_type, NULL},
    {"marker", "int", offsetof(quickjs_numeric_state, marker), sizeof(int),
     _Alignof(int), &cmeta_type_int, NULL}};
static const cmeta_struct_desc quickjs_numeric_layout = {
    "quickjs_numeric_state", sizeof(quickjs_numeric_state),
    _Alignof(quickjs_numeric_state), quickjs_numeric_layout_fields, 3u};
static const cmeta_data_field_desc quickjs_numeric_fields[] = {
    {"test.scxml.quickjs.numeric.signed", "signed_value",
     offsetof(quickjs_numeric_state, signed_value), &quickjs_int64_data},
    {"test.scxml.quickjs.numeric.mode", "mode",
     offsetof(quickjs_numeric_state, mode), &quickjs_mode_data},
    {"test.scxml.quickjs.numeric.marker", "marker",
     offsetof(quickjs_numeric_state, marker), &cmeta_data_int}};
static const cmeta_data_reflection_shape quickjs_numeric_shape = {
    .structure = { &quickjs_numeric_layout, quickjs_numeric_fields, 3u},
    .struct_size = sizeof(cmeta_data_reflection_shape),
    .mode = CMETA_DATA_REFLECTION_VALUE};
static const cmeta_data_desc quickjs_numeric_data = {
    .struct_size = sizeof(cmeta_data_desc),
    .abi_version = CMETA_DATA_DESC_REFLECTION_ABI_VERSION,
    .stable_id = "test.scxml.quickjs.numeric-state",
    .display_name = "quickjs_numeric_state",
    .kind = CMETA_DATA_STRUCT,
    .storage_type = &quickjs_numeric_type,
    .shape = &quickjs_numeric_shape};

cmeta_type(Vec, QuickjsIntVec, int);
cmeta_type(Vec, QuickjsNestedVec, QuickjsIntVec,
    &QuickjsIntVec_cmeta_type, &QuickjsIntVec_collection_data);

typedef struct quickjs_sequence_state {
    QuickjsIntVec values;
    int value;
} quickjs_sequence_state;

typedef struct quickjs_nested_sequence_state {
    QuickjsNestedVec values;
} quickjs_nested_sequence_state;

cmeta_reflect_value(quickjs_nested_sequence_state,
    "test.scxml.quickjs.nested-sequence",
    cmeta_data_field(QuickjsNestedVec, values,
        &QuickjsNestedVec_collection_data, &QuickjsNestedVec_cmeta_type)
);

static const cmeta_data_desc quickjs_sequence_state_data;
CMETA_DEFINE_DATA_TRAITS(quickjs_sequence_state, &quickjs_sequence_state_data);
static const cmeta_type_identity quickjs_sequence_state_identity =
    CMETA_TYPE_ID_ATOM_INIT("test.scxml.quickjs.sequence.state");

static const cmeta_type_desc quickjs_sequence_state_type = {
    .name = "quickjs_sequence_state",
    .size = sizeof(quickjs_sequence_state),
    .align = _Alignof(quickjs_sequence_state),
    .kind = CMETA_T_OBJECT,
    .traits = &cmeta_traits_quickjs_sequence_state,
    .identity = &quickjs_sequence_state_identity};

static const cmeta_data_field_desc quickjs_sequence_state_fields[] = {
    {"test.scxml.quickjs.sequence.values", "values",
     offsetof(quickjs_sequence_state, values), &QuickjsIntVec_collection_data},
    {"test.scxml.quickjs.sequence.value", "value",
     offsetof(quickjs_sequence_state, value), &cmeta_data_int}};

static const cmeta_field_desc quickjs_sequence_layout_fields[] = {
    {"values", "QuickjsIntVec", offsetof(quickjs_sequence_state, values),
     sizeof(QuickjsIntVec), _Alignof(QuickjsIntVec), &QuickjsIntVec_cmeta_type, NULL},
    {"value", "int", offsetof(quickjs_sequence_state, value),
     sizeof(int), _Alignof(int), &cmeta_type_int, NULL}
};
static const cmeta_struct_desc quickjs_sequence_layout = {
    .name = "quickjs_sequence_state",
    .size = sizeof(quickjs_sequence_state),
    .align = _Alignof(quickjs_sequence_state),
    .fields = quickjs_sequence_layout_fields,
    .field_count = 2u
};
static const cmeta_data_reflection_shape quickjs_sequence_state_shape = {
    .structure = {
        .layout = &quickjs_sequence_layout,
    .fields = quickjs_sequence_state_fields,
    .field_count = sizeof(quickjs_sequence_state_fields) /
                   sizeof(quickjs_sequence_state_fields[0])},
    .struct_size = sizeof(cmeta_data_reflection_shape),
    .mode = CMETA_DATA_REFLECTION_VALUE};

static const cmeta_data_desc quickjs_sequence_state_data = {
    .struct_size = sizeof(cmeta_data_desc),
    .abi_version = CMETA_DATA_DESC_REFLECTION_ABI_VERSION,
    .stable_id = "test.scxml.quickjs.sequence.state",
    .display_name = "QuickJS sequence state",
    .kind = CMETA_DATA_STRUCT,
    .storage_type = &quickjs_sequence_state_type,
    .shape = &quickjs_sequence_state_shape};

typedef struct quickjs_data_state {
    QuickjsIntVec values;
    QuickjsIntVec loadedValues;
    quickjs_slow_text text;
    quickjs_slow_text loadedText;
} quickjs_data_state;

static const cmeta_data_desc quickjs_data_state_data;
CMETA_DEFINE_DATA_TRAITS(quickjs_data_state, &quickjs_data_state_data);
static const cmeta_type_identity quickjs_data_identity =
    CMETA_TYPE_ID_ATOM_INIT("test.scxml.quickjs.data");
static const cmeta_type_desc quickjs_data_type = {
    .name = "quickjs_data_state", .size = sizeof(quickjs_data_state),
    .align = _Alignof(quickjs_data_state), .kind = CMETA_T_OBJECT,
    .traits = &cmeta_traits_quickjs_data_state, .identity = &quickjs_data_identity};
static const cmeta_data_field_desc quickjs_data_fields[] = {
    {"test.data.values", "values", offsetof(quickjs_data_state, values),
     &QuickjsIntVec_collection_data},
    {"test.data.loadedValues", "loadedValues", offsetof(quickjs_data_state, loadedValues),
     &QuickjsIntVec_collection_data},
    {"test.data.text", "text", offsetof(quickjs_data_state, text), &quickjs_slow_text_data},
    {"test.data.loadedText", "loadedText", offsetof(quickjs_data_state, loadedText),
     &quickjs_slow_text_data}};
static const cmeta_field_desc quickjs_data_layout_fields[] = {
    {"values", "QuickjsIntVec", offsetof(quickjs_data_state, values),
     sizeof(QuickjsIntVec), _Alignof(QuickjsIntVec), &QuickjsIntVec_cmeta_type, NULL},
    {"loadedValues", "QuickjsIntVec", offsetof(quickjs_data_state, loadedValues),
     sizeof(QuickjsIntVec), _Alignof(QuickjsIntVec), &QuickjsIntVec_cmeta_type, NULL},
    {"text", "quickjs_slow_text", offsetof(quickjs_data_state, text),
     sizeof(quickjs_slow_text), _Alignof(quickjs_slow_text), &quickjs_slow_text_type, NULL},
    {"loadedText", "quickjs_slow_text", offsetof(quickjs_data_state, loadedText),
     sizeof(quickjs_slow_text), _Alignof(quickjs_slow_text), &quickjs_slow_text_type, NULL}};
static const cmeta_struct_desc quickjs_data_layout = {
    .name = "quickjs_data_state", .size = sizeof(quickjs_data_state),
    .align = _Alignof(quickjs_data_state),
    .fields = quickjs_data_layout_fields, .field_count = 4u};
static const cmeta_data_reflection_shape quickjs_data_shape = {
    .structure = {&quickjs_data_layout, quickjs_data_fields, 4u},
    .struct_size = sizeof(cmeta_data_reflection_shape), .mode = CMETA_DATA_REFLECTION_VALUE};
static const cmeta_data_desc quickjs_data_state_data = {
    .struct_size = sizeof(cmeta_data_desc), .abi_version = CMETA_DATA_DESC_REFLECTION_ABI_VERSION,
    .stable_id = "test.scxml.quickjs.data", .display_name = "QuickJS data state",
    .kind = CMETA_DATA_STRUCT, .storage_type = &quickjs_data_type, .shape = &quickjs_data_shape};

typedef struct quickjs_text_probe {
    const char *source;
    scxml_resource_status status;
    size_t open_count;
    size_t close_count;
    const char *expected_uri;
    size_t expected_limit;
    size_t source_size;
} quickjs_text_probe;

static scxml_resource_status quickjs_text_open(
    void *user, const char *uri, size_t uri_size, size_t max_bytes,
    scxml_text_resource *out) {
    quickjs_text_probe *probe = (quickjs_text_probe *)user;
    if (probe == NULL || out == NULL || uri == NULL || uri_size == 0u)
        return SCXML_RESOURCE_FAILED;
    ++probe->open_count;
    if (probe->expected_uri != NULL &&
        (strlen(probe->expected_uri) != uri_size ||
         memcmp(uri, probe->expected_uri, uri_size) != 0 ||
         probe->expected_limit != max_bytes))
        return SCXML_RESOURCE_FAILED;
    if (probe->status != SCXML_RESOURCE_OK) return probe->status;
    *out = (scxml_text_resource){
        probe->source, probe->source_size != 0u ? probe->source_size : strlen(probe->source), probe};
    return SCXML_RESOURCE_OK;
}

static void quickjs_text_close(
    void *user, scxml_text_resource *resource) {
    quickjs_text_probe *probe = (quickjs_text_probe *)user;
    if (probe != NULL && resource != NULL && resource->lease == probe)
        ++probe->close_count;
}

static const scxml_text_resource_adapter_v1 quickjs_text_adapter = {
    SCXML_TEXT_RESOURCE_ADAPTER_ABI_V1,
    sizeof(scxml_text_resource_adapter_v1),
    quickjs_text_open,
    quickjs_text_close
};

#if TURBOSCXML_HAS_QUICKJS
static cflow_statechart_instance_stats quickjs_run_session(
    const char *source,
    const scxml_quickjs_compile_options_v1 *compile_options,
    const scxml_quickjs_session_options_v2 *session_options,
    cflow_statechart_instance_status *out_init_status,
    const scxml_ioprocessor_descriptor *ioprocessors,
    size_t ioprocessor_count, scxml_data_resource_diagnostic *resource_error) {
    scxml_program program = {0};
    scxml_diagnostic diagnostic = {0};
    scxml_session session = {0};
    cflow_executor executor = {0};
    cflow_statechart_instance_stats stats = {0};
    scxml_session_config config = {
        .program = &program,
        .executor = &executor,
        .external_event_capacity = 2u,
        .internal_event_capacity = 4u,
        .completion_capacity = 2u,
        .microstep_limit = 32u,
        .effect_capacity = 2u,
        .max_storage_bytes = 64u * 1024u,
        .ioprocessors = ioprocessors,
        .ioprocessor_count = ioprocessor_count};

    {
        const scxml_status compile_status = scxml_compile_quickjs(
            &program, source, strlen(source), NULL, compile_options,
            &diagnostic);
        info("QuickJS compile diagnostic: %s", diagnostic.message);
        check_equal(compile_status, SCXML_OK);
    }
    check_true(cflow_executor_serial_init(&executor));
    *out_init_status =
        scxml_session_init_quickjs(&session, &config, session_options);
    if (*out_init_status == CFLOW_STATECHART_INSTANCE_OK) {
        check_true(cflow_executor_wait_idle(&executor));
        check_true(scxml_session_get_stats(&session, &stats));
        if (resource_error != NULL)
            check_true(scxml_session_copy_data_resource_diagnostic(&session, resource_error));
        check_equal(
            scxml_session_destroy(&session), CFLOW_STATECHART_INSTANCE_OK);
    }
    cflow_executor_destroy(&executor);
    scxml_program_destroy(&program);
    return stats;
}

static cflow_statechart_instance_stats quickjs_run_to_idle_with_options(
    const char *source, const scxml_quickjs_compile_options_v1 *compile_options,
    const void *initial, cflow_statechart_instance_status *out_init_status,
    const scxml_ioprocessor_descriptor *ioprocessors, size_t ioprocessor_count) {
    const scxml_quickjs_session_options_v2 options = {
        .abi_version = SCXML_QUICKJS_SESSION_OPTIONS_ABI_V2,
        .struct_size = sizeof(options), .initial_state = initial};
    return quickjs_run_session(source, compile_options, &options, out_init_status,
                               ioprocessors, ioprocessor_count, NULL);
}

static cflow_statechart_instance_stats quickjs_run_to_idle_with_root(
    const char *source, const cmeta_data_desc *root, const void *initial,
    cflow_statechart_instance_status *out_init_status) {
    const scxml_quickjs_compile_options_v1 compile_options =
        scxml_quickjs_default_compile_options(root);
    return quickjs_run_to_idle_with_options(
        source, &compile_options, initial, out_init_status, NULL, 0u);
}

static cflow_statechart_instance_stats quickjs_run_to_idle(
    const char *source, quickjs_test_state initial,
    cflow_statechart_instance_status *out_init_status) {
    return quickjs_run_to_idle_with_root(
        source, &quickjs_test_data, &initial, out_init_status);
}

static char *quickjs_read_w3c_fixture(
    const char *fixture, size_t *out_size) {
    char path[512];
    const int written = fixture != NULL
        ? snprintf(path, sizeof(path), "%s/%s",
                   SCXML_W3C_FIXTURE_DIR, fixture)
        : -1;
    if (written < 0 || (size_t)written >= sizeof(path)) return NULL;
    return tt_read_file(path, out_size);
}
#endif

spec("SCXML optional QuickJS sandbox profile") {
#if !TURBOSCXML_HAS_QUICKJS
    it("rejects the QuickJS profile when it is not built") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'><state id='s'/></scxml>";
        scxml_program program = {0};
        scxml_diagnostic diagnostic = {0};
        scxml_quickjs_compile_options_v1 options =
            scxml_quickjs_default_compile_options(&quickjs_test_data);

        check_equal(
            scxml_compile_quickjs(
                &program, source, strlen(source), NULL, &options,
                &diagnostic),
            SCXML_UNSUPPORTED_FEATURE);
        check_null(program.impl);
        check_not_null(strstr(diagnostic.message, "without quickjs-sandbox"));
    }
#endif

#if TURBOSCXML_HAS_QUICKJS
    it("rejects roots without native Statechart lifecycle before loading scripts") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'><script src='memory:test'/>"
            "<state id='s'/></scxml>";
        cmeta_type_desc traitless_storage = quickjs_test_type;
        cmeta_data_desc traitless_root = quickjs_test_data;
        traitless_storage.traits = NULL;
        traitless_root.storage_type = &traitless_storage;
        const cmeta_data_desc *roots[] = {
            &traitless_root, cmeta_reflected_data(quickjs_view_state)};
        for (size_t index = 0u; index < sizeof(roots) / sizeof(roots[0]); ++index) {
            quickjs_text_probe probe = {.source = "value = 2;"};
            scxml_quickjs_compile_options_v1 options =
                scxml_quickjs_default_compile_options(roots[index]);
            scxml_program program = {0};
            scxml_diagnostic diagnostic = {0};
            options.script_resources = &quickjs_text_adapter;
            options.script_resource_user = &probe;
            const scxml_status status = scxml_compile_quickjs(
                &program, source, sizeof(source) - 1u, NULL, &options, &diagnostic);
            const bool empty = program.impl == NULL;
            scxml_program_destroy(&program);
            check_equal(status, SCXML_INVALID_ARGUMENT);
            check_true(empty);
            check_equal(diagnostic.status, SCXML_INVALID_ARGUMENT);
            check_contains(diagnostic.message, "native state lifecycle");
            check_equal(probe.open_count, (size_t)0u);
            check_equal(probe.close_count, (size_t)0u);
        }
    }

    it("rejects non-owning reflection despite native Statechart traits before loading scripts") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'><script src='memory:test'/>"
            "<state id='s'/></scxml>";
        const cmeta_data_desc *roots[] = {
            cmeta_reflected_data(quickjs_view_state),
            cmeta_reflected_data(quickjs_view_parent)};
        for (size_t index = 0u; index < sizeof(roots) / sizeof(roots[0]); ++index) {
            /* Native storage ownership does not change reflection VIEW permissions. */
            cmeta_type_desc storage = *roots[index]->storage_type;
            cmeta_data_desc root = *roots[index];
            storage.traits = &quickjs_test_traits;
            root.storage_type = &storage;
            check_true(cmeta_data_desc_valid(&root));
            check_false(cmeta_data_value_traits_supported(&root));
            quickjs_text_probe probe = {.source = "value = 2;"};
            scxml_quickjs_compile_options_v1 options = scxml_quickjs_default_compile_options(&root);
            scxml_program program = {0};
            scxml_diagnostic diagnostic = {0};
            options.script_resources = &quickjs_text_adapter;
            options.script_resource_user = &probe;
            const scxml_status status = scxml_compile_quickjs(
                &program, source, sizeof(source) - 1u, NULL, &options, &diagnostic);
            const bool empty = program.impl == NULL;
            scxml_program_destroy(&program);
            check_equal(status, SCXML_INVALID_ARGUMENT);
            check_true(empty);
            check_equal(diagnostic.status, SCXML_INVALID_ARGUMENT);
            check_contains(diagnostic.message, "snapshot lifecycle");
            check_equal(probe.open_count, (size_t)0u);
            check_equal(probe.close_count, (size_t)0u);
        }
    }

    it("keeps the caller-owned initial value unchanged when executing a reflected root script") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'><script>value = value + 1;</script>"
            "<state id='start'><transition cond='value == 8' target='pass'/>"
            "<transition target='fail'/></state>"
            "<final id='pass'/><state id='fail'/></scxml>";
        const quickjs_test_state initial = {.value = 7};
        cflow_statechart_instance_status init_status = CFLOW_STATECHART_INSTANCE_INVALID_ARGUMENT;
        check_true(cmeta_data_desc_valid(&quickjs_test_data));
        check_true(cmeta_data_value_traits_supported(&quickjs_test_data));
        const cflow_statechart_instance_stats stats = quickjs_run_to_idle_with_root(
            source, &quickjs_test_data, &initial, &init_status);
        check_equal(init_status, CFLOW_STATECHART_INSTANCE_OK);
        check_true(stats.done);
        check_false(stats.errored);
        check_equal(initial.value, 7);
    }

    it("admits root and executable scripts with compile-time source loading") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'><script>var loaded=1;</script>"
            "<state id='s'><onentry><script src='memory:test'/></onentry>"
            "<transition cond='value == 2' target='done'/>"
            "</state><final id='done'/></scxml>";
        quickjs_text_probe probe = {.source = "value = 2;"};
        scxml_quickjs_compile_options_v1 options =
            scxml_quickjs_default_compile_options(&quickjs_test_data);
        scxml_program program = {0};
        scxml_diagnostic diagnostic = {0};
        scxml_session session = {0};
        cflow_executor executor = {0};
        cflow_statechart_instance_stats stats = {0};
        const quickjs_test_state initial = {0};
        scxml_quickjs_session_options_v2 session_options = {
            .abi_version = SCXML_QUICKJS_SESSION_OPTIONS_ABI_V2,
            .struct_size = sizeof(session_options), .initial_state = &initial};
        const scxml_session_config config = {
            .program = &program, .executor = &executor,
            .external_event_capacity = 2u, .internal_event_capacity = 4u,
            .completion_capacity = 2u, .microstep_limit = 32u,
            .effect_capacity = 2u, .max_storage_bytes = 64u * 1024u};
        options.script_resources = &quickjs_text_adapter;
        options.script_resource_user = &probe;

        options.struct_size = sizeof(options) + 1u;
        check_equal(scxml_compile_quickjs(
                        &program, source, strlen(source), NULL, &options,
                        &diagnostic), SCXML_INVALID_ARGUMENT);
        check_null(program.impl);
        check_equal(probe.open_count, (size_t)0u);
        options.struct_size = sizeof(options);
        check_equal(scxml_compile_quickjs(
                        &program, source, strlen(source), NULL, &options,
                        &diagnostic),
                    SCXML_OK);
        check_not_null(program.impl);
        check_equal(probe.open_count, (size_t)1u);
        check_equal(probe.close_count, (size_t)1u);
        check_true(cflow_executor_serial_init(&executor));
        session_options.struct_size = sizeof(session_options) + 1u;
        check_equal(scxml_session_init_quickjs(&session, &config, &session_options),
                    CFLOW_STATECHART_INSTANCE_INVALID_ARGUMENT);
        check_null(session.impl);
        session_options.struct_size = sizeof(session_options);
        check_equal(scxml_session_init_quickjs(&session, &config, &session_options),
                    CFLOW_STATECHART_INSTANCE_OK);
        check_true(cflow_executor_wait_idle(&executor));
        check_true(scxml_session_get_stats(&session, &stats));
        check_true(stats.done);
        check_false(stats.errored);
        check_equal(scxml_session_destroy(&session), CFLOW_STATECHART_INSTANCE_OK);
        cflow_executor_destroy(&executor);
        scxml_program_destroy(&program);
    }

    it("rejects bad or unavailable script source before publication") {
        static const char syntax_error[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'><script>if (</script>"
            "<state id='s'/></scxml>";
        static const char missing_source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'><script src='memory:missing'/>"
            "<state id='s'/></scxml>";
        quickjs_text_probe probe = {.status = SCXML_RESOURCE_NOT_FOUND};
        scxml_quickjs_compile_options_v1 options =
            scxml_quickjs_default_compile_options(&quickjs_test_data);
        scxml_program program = {0};
        scxml_diagnostic diagnostic = {0};

        check_equal(scxml_compile_quickjs(
                        &program, syntax_error, strlen(syntax_error), NULL,
                        &options, &diagnostic),
                    SCXML_INVALID_STRUCTURE);
        check_null(program.impl);
        options.script_resources = &quickjs_text_adapter;
        options.script_resource_user = &probe;
        check_equal(scxml_compile_quickjs(
                        &program, missing_source, strlen(missing_source), NULL,
                        &options, &diagnostic),
                    SCXML_INVALID_STRUCTURE);
        check_null(program.impl);
        check_equal(probe.open_count, (size_t)1u);
        check_equal(probe.close_count, (size_t)0u);
    }

    it("executes root script after data initialization and before configuration") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'>"
            "<datamodel><data id='value' expr='1'/></datamodel>"
            "<script>value = value + 1;</script>"
            "<state id='start'>"
            "<transition cond='value == 2' target='pass'/>"
            "<transition target='fail'/></state>"
            "<final id='pass'/><state id='fail'/></scxml>";
        cflow_statechart_instance_status init_status =
            CFLOW_STATECHART_INSTANCE_INVALID_ARGUMENT;
        const cflow_statechart_instance_stats stats = quickjs_run_to_idle(
            source, (quickjs_test_state){0}, &init_status);

        check_equal(init_status, CFLOW_STATECHART_INSTANCE_OK);
        check_true(stats.done);
        check_false(stats.errored);
    }

    it("uses ECMAScript truthiness in guards and executable conditions") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'><state id='start'><onentry>"
            "<if cond='0'><assign location='value' expr='-1'/>"
            "<elseif cond='[]'/><assign location='value' expr='1'/></if></onentry>"
            "<transition cond='undefined' target='fail'/>"
            "<transition cond='NaN' target='fail'/>"
            "<transition cond='null' target='fail'/>"
            "<transition cond='&quot;&quot;' target='fail'/>"
            "<transition cond='value' target='second'/>"
            "<transition target='fail'/></state>"
            "<state id='second'><transition cond='value === 1 &amp;&amp; &quot;false&quot;' "
            "target='pass'/><transition target='fail'/></state>"
            "<final id='pass'/><state id='fail'/></scxml>";
        cflow_statechart_instance_status status =
            CFLOW_STATECHART_INSTANCE_INVALID_ARGUMENT;
        const cflow_statechart_instance_stats stats = quickjs_run_to_idle(
            source, (quickjs_test_state){0}, &status);
        check_equal(status, CFLOW_STATECHART_INSTANCE_OK);
        check_true(stats.done);
        check_false(stats.errored);
    }

    it("evaluates ECMAScript data and guards with read-only SCXML system values") {
        static const scxml_ioprocessor_descriptor basic_http = {
            .name = "basichttp",
            .name_size = sizeof("basichttp") - 1u,
            .type = "http://www.w3.org/TR/scxml/#BasicHTTPEventProcessor",
            .type_size = sizeof(
                "http://www.w3.org/TR/scxml/#BasicHTTPEventProcessor") - 1u,
            .location = "http://127.0.0.1:43123/scxml/session-a",
            .location_size = sizeof(
                "http://127.0.0.1:43123/scxml/session-a") - 1u};
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "name='sandbox-machine' datamodel='quickjs-sandbox'>"
            "<datamodel><data id='value' "
            "expr='[1,2,3].map(x =&gt; x * 2)[1]'/></datamodel>"
            "<script>_name=0; _ioprocessors.scxml.location=0; "
            "_ioprocessors.basichttp.location=0; "
            "if(_name === 0 || "
            "_ioprocessors.scxml.location === 0 || "
            "_ioprocessors.basichttp.location === 0) throw 1;"
            "</script>"
            "<state id='start'><transition "
            "cond='value === 4 &amp;&amp; _name === &quot;sandbox-machine&quot; "
            "&amp;&amp; typeof _sessionid === &quot;string&quot; "
            "&amp;&amp; _sessionid.length &gt; 0 "
            "&amp;&amp; typeof _event === &quot;undefined&quot; "
            "&amp;&amp; Array.isArray(_ioprocessors) "
            "&amp;&amp; _ioprocessors.scxml.location.indexOf(&quot;#_scxml_&quot;) === 0 "
            "&amp;&amp; _ioprocessors.basichttp.location === "
            "&quot;http://127.0.0.1:43123/scxml/session-a&quot; "
            "&amp;&amp; In(&quot;start&quot;) &amp;&amp; !In(&quot;fail&quot;) "
            "&amp;&amp; !In(&quot;absent&quot;)' target='pass'/>"
            "<transition target='fail'/></state>"
            "<final id='pass'/><state id='fail'/></scxml>";
        cflow_statechart_instance_status init_status =
            CFLOW_STATECHART_INSTANCE_INVALID_ARGUMENT;
        const quickjs_test_state initial = {0};
        const scxml_quickjs_compile_options_v1 compile_options =
            scxml_quickjs_default_compile_options(&quickjs_test_data);
        const cflow_statechart_instance_stats stats =
            quickjs_run_to_idle_with_options(
                source, &compile_options, &initial, &init_status,
                &basic_http, 1u);

        check_equal(init_status, CFLOW_STATECHART_INSTANCE_OK);
        check_true(stats.done);
        check_false(stats.errored);
    }

    it("rejects a processor name colliding with the ECMAScript array length") {
        const scxml_ioprocessor_descriptor processor = {
            .name = "length", .name_size = 6u, .type = "urn:test", .type_size = 8u,
            .location = "here", .location_size = 4u};
        const scxml_quickjs_compile_options_v1 options =
            scxml_quickjs_default_compile_options(&quickjs_test_data);
        const quickjs_test_state initial = {0};
        cflow_statechart_instance_status status = CFLOW_STATECHART_INSTANCE_OK;
        quickjs_run_to_idle_with_options(
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'><final id='done'/></scxml>",
            &options, &initial, &status, &processor, 1u);
        check_equal(status, CFLOW_STATECHART_INSTANCE_INVALID_ARGUMENT);
    }

    it("isolates successful script globals between working contexts") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'>"
            "<script>globalThis.Hidden = 9;</script>"
            "<state id='start'><onentry><script>"
            "value = globalThis.Hidden ? 0 : 1;"
            "</script></onentry>"
            "<transition cond='value === 1' target='pass'/>"
            "<transition target='fail'/></state>"
            "<final id='pass'/><state id='fail'/></scxml>";
        cflow_statechart_instance_status init_status =
            CFLOW_STATECHART_INSTANCE_INVALID_ARGUMENT;
        const cflow_statechart_instance_stats stats = quickjs_run_to_idle(
            source, (quickjs_test_state){0}, &init_status);

        check_equal(init_status, CFLOW_STATECHART_INSTANCE_OK);
        check_true(stats.done);
        check_false(stats.errored);
    }

    it("rejects missing, nested or multiply declared empty QuickJS fields") {
        static const struct {
            const char *declarations;
            const cmeta_data_desc *root;
        } cases[] = {
            {"<data id='missing'/>", &quickjs_test_data},
            {"<data id='_event'/>", &quickjs_test_data},
            {"<data id='nested'/>", &quickjs_nested_data},
            {"<data id='nested.value'/>", &quickjs_nested_data},
            {"<data id='value'/><data id='value' expr='2'/>", &quickjs_test_data},
            {"<data id='value' expr='2'/><data id='value'/>", &quickjs_test_data}};
        for (size_t i = 0u; i < sizeof(cases) / sizeof(cases[0]); ++i) {
            char source[256];
            const int size = snprintf(
                source, sizeof(source),
                "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
                "datamodel='quickjs-sandbox'><datamodel>%s</datamodel>"
                "<state id='start'/></scxml>", cases[i].declarations);
            scxml_quickjs_compile_options_v1 options =
                scxml_quickjs_default_compile_options(cases[i].root);
            scxml_diagnostic diagnostic = {0};
            scxml_program program = {0};
            check_true(size > 0 && (size_t)size < sizeof(source));
            check_equal(scxml_compile_quickjs(
                &program, source, (size_t)size, NULL, &options, &diagnostic),
                SCXML_INVALID_STRUCTURE);
            check_null(program.impl);
        }
    }

    it("charges undefined binding metadata against the script snapshot limit") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'><datamodel><data id='value'/></datamodel>"
            "<state id='start'><onentry><script>value = 42;</script></onentry>"
            "<transition event='error.execution' cond='value === undefined' target='pass'/>"
            "<transition event='*' target='fail'/></state>"
            "<final id='pass'/><state id='fail'/></scxml>";
        scxml_quickjs_compile_options_v1 options =
            scxml_quickjs_default_compile_options(&quickjs_test_data);
        options.max_snapshot_bytes = sizeof(quickjs_test_state);
        const quickjs_test_state initial = {7, 0};
        cflow_statechart_instance_status status;
        const cflow_statechart_instance_stats stats =
            quickjs_run_to_idle_with_options(source, &options, &initial, &status, NULL, 0u);
        check_equal(status, CFLOW_STATECHART_INSTANCE_OK);
        check_true(stats.done);
        check_false(stats.errored);
    }

    it("distinguishes undefined from a host value, zero and later script assignments") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'><datamodel><data id='value'/>"
            "<data id='marker' expr='value === undefined ? 10 : 99'/></datamodel>"
            "<state id='start'><onentry><script>if(value !== undefined) throw 1;</script>"
            "<assign location='value' expr='0'/>"
            "<script>if(value !== 0) throw 2; value = undefined;</script>"
            "<assign location='value' expr='value === undefined ? marker + 1 : -1'/>"
            "</onentry><transition cond='value === 11' target='clear'/>"
            "<transition target='fail'/></state>"
            "<state id='clear'><onentry><assign location='value' expr='undefined'/>"
            "<script>if(value !== undefined) throw 3; value = 42;</script></onentry>"
            "<transition cond='value === 42' target='pass'/><transition target='fail'/></state>"
            "<final id='pass'/><state id='fail'/></scxml>";
        cflow_statechart_instance_status status;
        const cflow_statechart_instance_stats stats =
            quickjs_run_to_idle(source, (quickjs_test_state){7, 8}, &status);
        check_equal(status, CFLOW_STATECHART_INSTANCE_OK);
        check_true(stats.done);
        check_false(stats.errored);
    }

    it("initializes late empty data once and preserves assigned values on reentry") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox' binding='late' initial='outside'>"
            "<state id='outside'><transition cond='value === undefined' target='inside'/>"
            "<transition target='fail'/></state>"
            "<state id='inside'><datamodel><data id='value'/></datamodel>"
            "<onentry><if cond='marker === 0 &amp;&amp; value === undefined'>"
            "<assign location='value' expr='21'/><assign location='marker' expr='1'/>"
            "<raise event='again'/><else/><raise event='check'/></if></onentry>"
            "<transition event='again' target='inside'/>"
            "<transition event='check' cond='value === 21' target='pass'/>"
            "<transition event='*' target='fail'/></state>"
            "<final id='pass'/><state id='fail'/></scxml>";
        cflow_statechart_instance_status status;
        const cflow_statechart_instance_stats stats =
            quickjs_run_to_idle(source, (quickjs_test_state){7, 0}, &status);
        check_equal(status, CFLOW_STATECHART_INSTANCE_OK);
        check_true(stats.done);
        check_false(stats.errored);
    }

    it("rolls back both directions of an undefined binding change on block failure") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'><datamodel><data id='value'/></datamodel>"
            "<state id='initial'><onentry><assign location='value' expr='4'/>"
            "<assign location='marker' expr='1.5'/></onentry>"
            "<transition event='error.execution' cond='value === undefined' target='set'/>"
            "<transition event='*' target='fail'/></state>"
            "<state id='set'><onentry><script>value = 17;</script></onentry>"
            "<transition target='clear'/></state>"
            "<state id='clear'><onentry><script>value = undefined;</script>"
            "<assign location='marker' expr='missing()'/></onentry>"
            "<transition event='error.execution' cond='value === 17 &amp;&amp; marker === 2' target='pass'/>"
            "<transition event='*' target='fail'/></state>"
            "<final id='pass'/><state id='fail'/></scxml>";
        cflow_statechart_instance_status status;
        const cflow_statechart_instance_stats stats =
            quickjs_run_to_idle(source, (quickjs_test_state){7, 2}, &status);
        check_equal(status, CFLOW_STATECHART_INSTANCE_OK);
        check_true(stats.done);
        check_false(stats.errored);
    }

    it("keeps undefined fields out of typed sends and isolates event assignments") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'><datamodel><data id='value'/></datamodel>"
            "<state id='start'><onentry>"
            "<send event='leak' target='#_internal' namelist='value'/></onentry>"
            "<transition event='error.execution' cond='value === undefined' target='recover'/>"
            "<transition event='*' target='fail'/></state>"
            "<state id='recover'><onentry><send event='sample' target='#_internal'>"
            "<param name='value' expr='value === undefined &amp;&amp; marker === 8 ? 42 : 9'/>"
            "</send></onentry><transition event='sample' "
            "cond='_event.data.value === 42 &amp;&amp; value === undefined' target='pass'/>"
            "<transition event='*' target='fail'/></state>"
            "<final id='pass'/><state id='fail'/></scxml>";
        cflow_statechart_instance_status status;
        const cflow_statechart_instance_stats stats =
            quickjs_run_to_idle(source, (quickjs_test_state){7, 8}, &status);
        check_equal(status, CFLOW_STATECHART_INSTANCE_OK);
        check_true(stats.done);
        check_false(stats.errored);
    }

    it("rejects foreach on undefined and publishes assigned array and loop item") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'><datamodel><data id='values'/><data id='value'/>"
            "</datamodel><state id='start'><onentry>"
            "<foreach array='values' item='value'><raise event='bad'/></foreach>"
            "</onentry><transition event='error.execution' cond='values === undefined' "
            "target='recover'/><transition event='*' target='fail'/></state>"
            "<state id='recover'><onentry><assign location='values' expr='[1,2,3]'/>"
            "<foreach array='values' item='value'>"
            "<assign location='value' expr='value + 1'/></foreach><raise event='ready'/>"
            "</onentry><transition event='ready' "
            "cond='value === 4 &amp;&amp; values.length === 3' target='pass'/>"
            "<transition event='*' target='fail'/></state>"
            "<final id='pass'/><state id='fail'/></scxml>";
        cflow_statechart_instance_status status;
        quickjs_sequence_state initial = {0};
        check_equal(QuickjsIntVec_construct_init_zero(&initial.values), CMETA_OK);
        check_equal(QuickjsIntVec_init(&initial.values, 4u), STL_OK);
        check_equal(QuickjsIntVec_push(&initial.values, 77), STL_OK);
        const cflow_statechart_instance_stats stats =
            quickjs_run_to_idle_with_root(source, &quickjs_sequence_state_data, &initial, &status);
        cmeta_data_trait_destroy(&quickjs_sequence_state_data, &initial);
        check_equal(status, CFLOW_STATECHART_INSTANCE_OK);
        check_true(stats.done);
        check_false(stats.errored);
    }

    it("rolls back a failed early initializer and continues its siblings") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'>"
            "<datamodel><data id='value' expr='missingName()'/>"
            "<data id='marker' expr='21 * 2'/></datamodel>"
            "<state id='start'><transition event='error.execution' "
            "cond='value == 7 &amp;&amp; marker == 42' target='pass'/>"
            "<transition event='error.execution' target='fail'/></state>"
            "<final id='pass'/><state id='fail'/></scxml>";
        cflow_statechart_instance_status init_status =
            CFLOW_STATECHART_INSTANCE_INVALID_ARGUMENT;
        const cflow_statechart_instance_stats stats = quickjs_run_to_idle(
            source, (quickjs_test_state){.value = 7}, &init_status);

        check_equal(init_status, CFLOW_STATECHART_INSTANCE_OK);
        check_true(stats.done);
        check_false(stats.errored);
    }

    it("executes nested script in its executable block") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'>"
            "<state id='start'><onentry><script>value = 2;</script>"
            "</onentry><transition cond='value == 2' target='pass'/>"
            "<transition target='fail'/></state>"
            "<final id='pass'/><state id='fail'/></scxml>";
        cflow_statechart_instance_status init_status =
            CFLOW_STATECHART_INSTANCE_INVALID_ARGUMENT;
        const cflow_statechart_instance_stats stats = quickjs_run_to_idle(
            source, (quickjs_test_state){0}, &init_status);

        check_equal(init_status, CFLOW_STATECHART_INSTANCE_OK);
        check_true(stats.done);
        check_false(stats.errored);
    }

    it("uses a script variable as an SCXML assignment location") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'><script>var Var1 = 1;</script>"
            "<state id='start'><onentry>"
            "<assign location='Var1' expr='2'/></onentry>"
            "<transition cond='Var1 == 2' target='pass'/>"
            "<transition target='fail'/></state>"
            "<final id='pass'/><state id='fail'/></scxml>";
        cflow_statechart_instance_status init_status =
            CFLOW_STATECHART_INSTANCE_INVALID_ARGUMENT;
        const cflow_statechart_instance_stats stats = quickjs_run_to_idle(
            source, (quickjs_test_state){0}, &init_status);

        check_equal(init_status, CFLOW_STATECHART_INSTANCE_OK);
        check_true(stats.done);
        check_false(stats.errored);
    }

    it("commits nested data and functions together and rolls back an aborted block") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'><datamodel>"
            "<data id='obj' expr='({nested:{count:1}})'/>"
            "<data id='inc' expr='function(x){return x + value;}'/>"
            "</datamodel><state id='start'><onentry>"
            "<assign location='obj.nested.count' expr='inc(1)'/>"
            "<script>obj.nested.count += 2;</script><raise event='ready'/></onentry>"
            "<transition event='ready' cond='obj.nested.count === 5' target='change'/>"
            "<transition event='*' target='fail'/></state>"
            "<state id='change'><onentry>"
            "<assign location='obj.nested.count' expr='99'/>"
            "<script>obj.nested.count = 42; value = 100; throw Error();</script></onentry>"
            "<transition event='error.execution' "
            "cond='obj.nested.count === 5 &amp;&amp; inc(1) === 3' target='pass'/>"
            "<transition event='*' target='fail'/></state>"
            "<final id='pass'/><state id='fail'/></scxml>";
        cflow_statechart_instance_status status;
        const cflow_statechart_instance_stats stats =
            quickjs_run_to_idle(source, (quickjs_test_state){2, 0}, &status);
        check_equal(status, CFLOW_STATECHART_INSTANCE_OK);
        check_true(stats.done);
        check_false(stats.errored);
    }

    it("leaves dynamic data intact when values cannot be safely snapshotted") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'><datamodel><data id='obj' expr='({n:7})'/>"
            "</datamodel><state id='start'><onentry>"
            "<assign location='obj' expr='({get n(){return 42;}})'/></onentry>"
            "<transition event='error.execution' cond='obj.n === 7' target='hidden'/>"
            "<transition event='*' target='fail'/></state>"
            "<state id='hidden'><onentry>"
            "<assign location='obj' expr='Object.defineProperty({}, &quot;n&quot;, {value:1})'/>"
            "</onentry><transition event='error.execution' cond='obj.n === 7' target='closure'/>"
            "<transition event='*' target='fail'/></state>"
            "<state id='closure'><onentry>"
            "<assign location='obj' expr='(x => function(){return x;})(1)'/></onentry>"
            "<transition event='error.execution' cond='obj.n === 7' target='limit'/>"
            "<transition event='*' target='fail'/></state>"
            "<state id='limit'><onentry><assign location='obj.n' expr='[1,2,3]'/></onentry>"
            "<transition event='error.execution' cond='obj.n === 7' target='pass'/>"
            "<transition event='*' target='fail'/></state>"
            "<final id='pass'/><state id='fail'/></scxml>";
        const quickjs_test_state initial = {0};
        scxml_quickjs_compile_options_v1 options =
            scxml_quickjs_default_compile_options(&quickjs_test_data);
        options.max_array_items = 2u;
        cflow_statechart_instance_status status;
        const cflow_statechart_instance_stats stats =
            quickjs_run_to_idle_with_options(source, &options, &initial, &status, NULL, 0u);
        check_equal(status, CFLOW_STATECHART_INSTANCE_OK);
        check_true(stats.done);
        check_false(stats.errored);
    }

    it("admits exact replacements and rejects growth before a binding makes the scope unreadable") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'><datamodel>"
            "<data id='doc'><root xmlns=''/></data><data id='obj' expr='({n:1})'/>"
            "</datamodel><state id='start'><onentry>"
            "<assign location='obj' expr='({n:2})'/><raise event='next'/></onentry>"
            "<transition event='next' cond='obj.n === 2' target='assign'/>"
            "<transition event='*' target='fail'/></state>"
            "<state id='assign'><onentry><assign location='obj.extra' expr='3'/>"
            "<raise event='bad'/></onentry>"
            "<transition event='error.execution' "
            "cond='obj.n === 2 &amp;&amp; obj.extra === undefined' target='script'/>"
            "<transition event='*' target='fail'/></state>"
            "<state id='script'><onentry><script>value = 42; obj.extra = 3;</script>"
            "<raise event='bad'/></onentry>"
            "<transition event='error.execution' cond=\"obj.n === 2 &amp;&amp; value === 7 "
            "&amp;&amp; obj.extra === undefined &amp;&amp; doc.documentElement.nodeName === 'root'\" "
            "target='pass'/><transition event='*' target='fail'/></state>"
            "<final id='pass'/><state id='fail'/></scxml>";
        const quickjs_test_state initial = {7, 0};
        scxml_quickjs_compile_options_v1 options =
            scxml_quickjs_default_compile_options(&quickjs_test_data);
        /* Two native fields, two global slots, an XML element and its xmlns, and obj.n. */
        options.max_properties = 7u;
        cflow_statechart_instance_status status;
        const cflow_statechart_instance_stats stats =
            quickjs_run_to_idle_with_options(source, &options, &initial, &status, NULL, 0u);
        check_equal(status, CFLOW_STATECHART_INSTANCE_OK);
        check_true(stats.done);
        check_false(stats.errored);
    }

    it("charges previously bound JSON and XML before accepting an inline data value") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'><datamodel>"
            "<data id='doc'><root xmlns=''/></data><data id='obj'>{\"n\":7}</data>"
            "<data id='items'>[1,2]</data><data id='last'>42</data></datamodel>"
            "<state id='start'><transition event='error.execution' "
            "cond='items === undefined &amp;&amp; obj.n === 7 &amp;&amp; last === 42' "
            "target='recover'/><transition event='*' target='fail'/></state>"
            "<state id='recover'><onentry><assign location='items' expr='[obj.n]'/>"
            "<raise event='ready'/></onentry>"
            "<transition event='ready' cond='items[0] === 7' target='pass'/>"
            "<transition event='*' target='fail'/></state>"
            "<final id='pass'/><state id='fail'/></scxml>";
        const quickjs_test_state initial = {0};
        scxml_quickjs_compile_options_v1 options =
            scxml_quickjs_default_compile_options(&quickjs_test_data);
        /* Six variables, two XML nodes and obj.n leave room for one array element. */
        options.max_properties = 10u;
        cflow_statechart_instance_status status;
        const cflow_statechart_instance_stats stats =
            quickjs_run_to_idle_with_options(source, &options, &initial, &status, NULL, 0u);
        check_equal(status, CFLOW_STATECHART_INSTANCE_OK);
        check_true(stats.done);
        check_false(stats.errored);
    }

    it("counts unique script variables against the configured bound") {
        static const char duplicate[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'><script>var A=1; var A=1;</script>"
            "<state id='s'/></scxml>";
        static const char overflow[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'><script>var A=1; var B=2;</script>"
            "<state id='s'/></scxml>";
        scxml_quickjs_compile_options_v1 options =
            scxml_quickjs_default_compile_options(&quickjs_test_data);
        scxml_program program = {0};
        scxml_diagnostic diagnostic = {0};
        options.max_script_variables = 1u;

        check_equal(
            scxml_compile_quickjs(
                &program, duplicate, sizeof(duplicate) - 1u,
                NULL, &options, &diagnostic),
            SCXML_OK);
        scxml_program_destroy(&program);
        check_equal(
            scxml_compile_quickjs(
                &program, overflow, sizeof(overflow) - 1u,
                NULL, &options, &diagnostic),
            SCXML_LIMIT_EXCEEDED);
        check_null(program.impl);
    }

    it("rejects a statically impossible property budget") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'><script>var Extra=1;</script>"
            "<state id='s'/></scxml>";
        scxml_quickjs_compile_options_v1 options =
            scxml_quickjs_default_compile_options(&quickjs_test_data);
        scxml_program program = {0};
        scxml_diagnostic diagnostic = {0};
        options.max_properties = 2u;

        {
            scxml_quickjs_compile_options_v1 nested_options =
                scxml_quickjs_default_compile_options(&quickjs_nested_data);
            nested_options.max_properties = 2u;
            check_equal(
                scxml_compile_quickjs(
                    &program, source, sizeof(source) - 1u,
                    NULL, &nested_options, &diagnostic),
                SCXML_INVALID_ARGUMENT);
            check_null(program.impl);
        }

        check_equal(
            scxml_compile_quickjs(
                &program, source, sizeof(source) - 1u,
                NULL, &options, &diagnostic),
            SCXML_LIMIT_EXCEEDED);
        check_null(program.impl);
    }

    it("rejects nested concrete collection shapes during admission") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'><state id='s'/></scxml>";
        const cmeta_data_desc *root = cmeta_reflected_data(quickjs_nested_sequence_state);
        const scxml_quickjs_compile_options_v1 options =
            scxml_quickjs_default_compile_options(root);
        scxml_program program = {0};
        scxml_diagnostic diagnostic = {0};

        check_true(cmeta_data_desc_valid(root));
        check_false(scxml_quickjs_limits_valid(&options));
        check_equal(scxml_compile_quickjs(
            &program, source, sizeof(source) - 1u,
            NULL, &options, &diagnostic), SCXML_INVALID_ARGUMENT);
        check_null(program.impl);
    }

    it("exposes only selected event fields and preserves values when param order changes") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' datamodel='quickjs-sandbox'>"
            "<state id='first'><onentry>"
            "<send target='#_internal' event='sample'><param name='marker' expr='17'/></send>"
            "</onentry><transition event='sample' cond='Object.keys(_event.data).length === 1 "
            "&amp;&amp; _event.data.marker === 17 &amp;&amp; _event.data.value === undefined' target='second'/>"
            "</state><state id='second'><onentry>"
            "<send target='#_internal' event='again'>"
            "<param name='marker' expr='23'/><param name='value' expr='42'/></send>"
            "</onentry><transition event='again' cond='_event.data.marker === 23 "
            "&amp;&amp; _event.data.value === 42 &amp;&amp; value === 9 &amp;&amp; marker === 8' "
            "target='pass'/></state><final id='pass'/></scxml>";
        cflow_statechart_instance_status init_status = CFLOW_STATECHART_INSTANCE_INVALID_ARGUMENT;
        const cflow_statechart_instance_stats stats =
            quickjs_run_to_idle(source, (quickjs_test_state){9, 8}, &init_status);
        check_equal(init_status, CFLOW_STATECHART_INSTANCE_OK);
        check_true(stats.done);
        check_false(stats.errored);
    }

    it("charges projected event fields against the remaining QuickJS property budget") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' datamodel='quickjs-sandbox'>"
            "<state id='first'><onentry>"
            "<send target='#_internal' event='sample'><param name='marker' expr='17'/></send>"
            "</onentry><transition event='sample' cond='_event.data.marker === 17' target='fail'/>"
            "<transition event='error.execution' target='pass'/></state>"
            "<state id='fail'/><final id='pass'/></scxml>";
        const quickjs_test_state initial = {9, 8};
        scxml_quickjs_compile_options_v1 options =
            scxml_quickjs_default_compile_options(&quickjs_test_data);
        options.max_properties = 2u;
        cflow_statechart_instance_status init_status = CFLOW_STATECHART_INSTANCE_INVALID_ARGUMENT;
        const cflow_statechart_instance_stats stats = quickjs_run_to_idle_with_options(
            source, &options, &initial, &init_status, NULL, 0u);
        check_equal(init_status, CFLOW_STATECHART_INSTANCE_OK);
        check_true(stats.done);
        check_false(stats.errored);
    }

    it("normalizes completion text and keeps a projected donedata param separate from root state") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' datamodel='quickjs-sandbox'>"
            "<state id='message'><final id='text'><donedata><content>  left\t \n right   </content>"
            "</donedata></final><transition event='done.state.message' "
            "cond='_event.data === &quot;left right&quot;' target='result'/>"
            "<transition event='*' target='fail'/></state>"
            "<state id='result'><final id='number'><donedata><param name='marker' expr='13'/>"
            "</donedata></final><transition event='done.state.result' "
            "cond='_event.data.marker === 13 &amp;&amp; _event.data.value === undefined "
            "&amp;&amp; marker === 8' target='pass'/><transition event='*' target='fail'/>"
            "</state><final id='pass'/><state id='fail'/></scxml>";
        cflow_statechart_instance_status init_status = CFLOW_STATECHART_INSTANCE_INVALID_ARGUMENT;
        const cflow_statechart_instance_stats stats =
            quickjs_run_to_idle(source, (quickjs_test_state){9, 8}, &init_status);
        check_equal(init_status, CFLOW_STATECHART_INSTANCE_OK);
        check_true(stats.done);
        check_false(stats.errored);
    }

    it("distinguishes JSON completion data, non-JSON text and typed event strings") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' datamodel='quickjs-sandbox'>"
            "<state id='result'><final id='ready'><donedata><content>"
            " [null,true,{\"text\":\"x  &amp;  y\"}] </content></donedata></final>"
            "<transition event='done.state.result' cond='Array.isArray(_event.data) "
            "&amp;&amp; _event.data[0] === null &amp;&amp; _event.data[1] === true "
            "&amp;&amp; _event.data[2].text === &quot;x  &amp;  y&quot;' target='text'/>"
            "<transition event='*' target='fail'/>"
            "</state><state id='text'><onentry>"
            "<send event='plain' target='#_internal'><content> {bad   json} </content></send>"
            "</onentry><transition event='plain' cond='_event.data === &quot;{bad json}&quot;' target='typed'/>"
            "<transition event='*' target='fail'/>"
            "</state><state id='typed'><onentry><send event='str' target='#_internal'>"
            "<content expr='&quot;[1,  2]&quot;'/></send></onentry>"
            "<transition event='str' cond='_event.data === &quot;[1,  2]&quot;' target='pass'/>"
            "<transition event='*' target='fail'/></state><final id='pass'/><state id='fail'/></scxml>";
        cflow_statechart_instance_status init_status;
        const cflow_statechart_instance_stats stats =
            quickjs_run_to_idle(source, (quickjs_test_state){0}, &init_status);
        check_equal(init_status, CFLOW_STATECHART_INSTANCE_OK);
        check_true(stats.done);
        check_false(stats.errored);
    }

    it("keeps external JSON bytes through stabilization and clears text mode on reuse") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' datamodel='quickjs-sandbox'>"
            "<state id='receive'><transition event='go' "
            "cond='_event.data.label === &quot;A  &amp;amp; B&quot;' target='check'/>"
            "<transition event='*' target='fail'/></state>"
            "<state id='check'><transition cond='_event.data.n === 42' target='typed'/>"
            "<transition target='fail'/></state>"
            "<state id='typed'><transition event='go' cond='_event.data === &quot;[1]&quot;' "
            "target='pass'/><transition event='*' target='fail'/></state>"
            "<state id='fail'/><final id='pass'/></scxml>";
        char payload[] = "{\"label\":\"A  &amp; B\",\"n\":42}";
        scxml_event_metadata metadata = {
            .abi_version = SCXML_EVENT_METADATA_ABI, .struct_size = sizeof(metadata),
            .data = {.kind = SCXML_CONTENT_TEXT_UTF8, .bytes = payload,
                     .byte_count = sizeof(payload) - 1u}};
        const quickjs_test_state initial = {0};
        const scxml_quickjs_compile_options_v1 options =
            scxml_quickjs_default_compile_options(&quickjs_test_data);
        const scxml_quickjs_session_options_v2 data = {
            .abi_version = SCXML_QUICKJS_SESSION_OPTIONS_ABI_V2,
            .struct_size = sizeof(data), .initial_state = &initial};
        scxml_program program = {0};
        scxml_session session = {0};
        cflow_executor executor = {0};
        cflow_statechart_instance_stats stats = {0};
        const scxml_session_config config = {
            .program = &program, .executor = &executor, .external_event_capacity = 1u,
            .internal_event_capacity = 4u, .completion_capacity = 2u, .microstep_limit = 32u,
            .effect_capacity = 2u, .max_storage_bytes = 64u * 1024u};
        check_equal(scxml_compile_quickjs(
            &program, source, sizeof(source) - 1u, NULL, &options, NULL), SCXML_OK);
        check_true(cflow_executor_serial_init(&executor));
        check_equal(scxml_session_init_quickjs(&session, &config, &data),
                    CFLOW_STATECHART_INSTANCE_OK);
        check_equal(scxml_session_try_send_named_with_metadata(
            &session, "go", 2u, &metadata), CFLOW_MAILBOX_OK);
        memset(payload, 0, sizeof(payload));
        check_true(cflow_executor_wait_idle(&executor));
        metadata.data = (scxml_content_view){
            .kind = SCXML_CONTENT_SCALAR,
            .scalar = {.kind = SCXML_PAYLOAD_VALUE_STRING, .data.string = {"[1]", 3u}}};
        check_equal(scxml_session_try_send_named_with_metadata(
            &session, "go", 2u, &metadata), CFLOW_MAILBOX_OK);
        check_true(cflow_executor_wait_idle(&executor));
        check_true(scxml_session_get_stats(&session, &stats));
        check_true(stats.done);
        check_false(stats.errored);
        check_equal(scxml_session_destroy(&session), CFLOW_STATECHART_INSTANCE_OK);
        cflow_executor_destroy(&executor);
        scxml_program_destroy(&program);
    }

    it("raises execution errors for JSON beyond the remaining conversion budgets") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' datamodel='quickjs-sandbox'>"
            "<state id='receive'><onentry><send target='#_internal' event='sample'>"
            "<content>{\"items\":[\"long text\", 2]}</content></send></onentry>"
            "<transition event='sample' cond='_event.data' target='fail'/>"
            "<transition event='error.execution' target='pass'/></state>"
            "<state id='fail'/><final id='pass'/></scxml>";
        const quickjs_test_state initial = {0};
        scxml_quickjs_compile_options_v1 options[4];
        for (size_t i = 0; i < 4u; ++i)
            options[i] = scxml_quickjs_default_compile_options(&quickjs_test_data);
        options[0].max_properties = 4u;
        options[1].max_array_items = 1u;
        options[2].max_conversion_depth = 2u;
        options[3].max_string_bytes = 6u;
        for (size_t i = 0; i < 4u; ++i) {
            cflow_statechart_instance_status init_status;
            info("JSON limit case %zu", i);
            const cflow_statechart_instance_stats stats = quickjs_run_to_idle_with_options(
                source, &options[i], &initial, &init_status, NULL, 0u);
            check_equal(init_status, CFLOW_STATECHART_INSTANCE_OK);
            check_true(stats.done);
            check_false(stats.errored);
        }
    }

    it("rejects the unavailable external script in W3C assertion 301") {
        size_t source_size = 0u;
        char *source = quickjs_read_w3c_fixture(
            "test301.scxml", &source_size);
        quickjs_text_probe probe = {.status = SCXML_RESOURCE_TIMEOUT};
        scxml_quickjs_compile_options_v1 options =
            scxml_quickjs_default_compile_options(&quickjs_test_data);
        scxml_program program = {0};
        scxml_diagnostic diagnostic = {0};

        check_not_null(source);
        options.script_resources = &quickjs_text_adapter;
        options.script_resource_user = &probe;
        check_equal(
            scxml_compile_quickjs(
                &program, source, source_size, NULL, &options, &diagnostic),
            SCXML_INVALID_STRUCTURE);
        check_null(program.impl);
        check_equal(probe.open_count, (size_t)1u);
        check_equal(probe.close_count, (size_t)0u);
        free(source);
    }

    it("completes W3C-derived script and ECMAScript assertions in QuickJS") {
        static const char *const runnable[] = {
            "test278.scxml", "test302.scxml", "test303.scxml", "test304.scxml",
            "test444.scxml", "test445.scxml", "test448.scxml", "test449.scxml", "test451.scxml",
            "test452.scxml", "test453.scxml", "test456.scxml",
            "test560.scxml", "test561.scxml", "test562.scxml", "test569.scxml",
            "test578.scxml"};
        size_t index;
        for (index = 0u;
             index < sizeof(runnable) / sizeof(runnable[0]); ++index) {
            cflow_statechart_instance_status init_status =
                CFLOW_STATECHART_INSTANCE_INVALID_ARGUMENT;
            cflow_statechart_instance_stats stats;
            size_t source_size = 0u;
            info("W3C fixture %s", runnable[index]);
            char *source = quickjs_read_w3c_fixture(
                runnable[index], &source_size);
            check_not_null(source);
            stats = quickjs_run_to_idle(
                source, (quickjs_test_state){0}, &init_status);
            check_equal(init_status, CFLOW_STATECHART_INSTANCE_OK);
            check_true(stats.done);
            check_false(stats.errored);
            free(source);
        }
    }

    it("binds both inline and authorized external data in W3C 446, 557 and 558") {
        static const struct {
            const char *document, *uri, *response;
            bool xml;
        } fixtures[] = {
            {"test446.scxml", "memory:test446.txt", "[1,2,3]", false},
            {"test557.scxml", "memory:test557.txt",
             "<books xmlns=\"\"><book title=\"title1\"/><book title=\"title2\"/></books>", true},
            {"test558.scxml", "memory:test558.txt", "this  is\na string", false}};
        for (size_t i = 0u; i < sizeof(fixtures) / sizeof(fixtures[0]); ++i) {
            quickjs_data_state initial = {0};
            cflow_statechart_instance_status status;
            size_t size = 0u;
            char *source = quickjs_read_w3c_fixture(fixtures[i].document, &size);
            quickjs_text_probe probe = {
                .source = fixtures[i].response, .expected_uri = fixtures[i].uri,
                .expected_limit = strlen(fixtures[i].response)};
            const scxml_quickjs_session_options_v2 data = {
                .abi_version = SCXML_QUICKJS_SESSION_OPTIONS_ABI_V2,
                .struct_size = sizeof(data), .initial_state = &initial,
                .data_resources = &quickjs_text_adapter, .data_resource_user = &probe,
                .max_data_resource_bytes = strlen(probe.source),
                .allow_data_xml_dom = fixtures[i].xml};
            const scxml_quickjs_compile_options_v1 options =
                scxml_quickjs_default_compile_options(&quickjs_data_state_data);
            info("W3C fixture %s", fixtures[i].document);
            check_not_null(source);
            check_equal(QuickjsIntVec_construct_init_zero(&initial.values), CMETA_OK);
            check_equal(QuickjsIntVec_construct_init_zero(&initial.loadedValues), CMETA_OK);
            check_equal(QuickjsIntVec_init(&initial.values, 4u), STL_OK);
            check_equal(QuickjsIntVec_init(&initial.loadedValues, 4u), STL_OK);
            const cflow_statechart_instance_stats stats =
                quickjs_run_session(source, &options, &data, &status, NULL, 0u, NULL);
            cmeta_data_trait_destroy(&quickjs_data_state_data, &initial);
            free(source);
            check_equal(status, CFLOW_STATECHART_INSTANCE_OK);
            check_equal(probe.open_count, 1u);
            check_equal(probe.close_count, 1u);
            check_true(stats.done);
            check_false(stats.errored);
        }
    }

    it("keeps inline and event XML separate and read-only through eventless steps") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'><datamodel>"
            "<data id='doc'><book xmlns='' title='local'/></data></datamodel>"
            "<state id='start'><onentry><send event='read' target='#_internal'>"
            "<content><book xmlns='' title='event'><script>value = 1;</script></book></content>"
            "</send></onentry><transition event='read' target='check'/>"
            "<transition event='*' target='fail'/></state>"
            "<state id='check'><onentry><script>"
            "try { _event.data.documentElement.setAttribute('title', 'changed'); }"
            "catch (e) { if (e.code === DOMException.NO_MODIFICATION_ALLOWED_ERR) marker = 1; }"
            "</script></onentry>"
            "<transition cond=\"marker === 1 &amp;&amp; value === 0 &amp;&amp; "
            "doc.documentElement.getAttribute('title') === 'local' &amp;&amp; "
            "_event.data.documentElement.getAttribute('title') === 'event' &amp;&amp; "
            "_event.data.getElementsByTagName('script')[0].firstChild.data === 'value = 1;'\" "
            "target='pass'/><transition target='fail'/></state>"
            "<final id='pass'/><state id='fail'/></scxml>";
        cflow_statechart_instance_status status;
        const cflow_statechart_instance_stats stats =
            quickjs_run_to_idle(source, (quickjs_test_state){0}, &status);
        check_equal(status, CFLOW_STATECHART_INSTANCE_OK);
        check_true(stats.done);
        check_false(stats.errored);
    }

    it("keeps external XML undefined without a grant or after XML validation fails") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'><datamodel><data id='doc' src='memory:xml'/>"
            "<data id='local'><book xmlns='' title='A &amp; B'/></data></datamodel>"
            "<state id='start'><transition event='error.execution' "
            "cond=\"doc === undefined &amp;&amp; "
            "local.documentElement.getAttribute('title') === 'A &amp; B'\" target='pass'/>"
            "<transition event='*' target='fail'/></state>"
            "<final id='pass'/><state id='fail'/></scxml>";
        static const struct {
            const char *response;
            bool grant;
            scxml_resource_status expected;
        } cases[] = {
            {"\xef\xbb\xbf \r\n<book/>", false, SCXML_RESOURCE_DENIED},
            {"<books><book/></wrong>", true, SCXML_RESOURCE_INVALID_DATA},
            {"<!DOCTYPE books><books/>", true, SCXML_RESOURCE_INVALID_DATA},
            {"<books>&unknown;</books>", true, SCXML_RESOURCE_INVALID_DATA},
            {"<books><a/><b/><c/><d/><e/><f/><g/><h/><i/><j/><k/><l/></books>",
             true, SCXML_RESOURCE_LIMIT_EXCEEDED},
            /* Nine nodes fit alone, but two fields and two slots already consume four. */
            {"<books><a/><b/><c/><d/><e/><f/><g/><h/></books>",
             true, SCXML_RESOURCE_LIMIT_EXCEEDED}};
        const quickjs_test_state initial = {0};
        scxml_quickjs_compile_options_v1 options =
            scxml_quickjs_default_compile_options(&quickjs_test_data);
        options.max_properties = 12u;
        for (size_t i = 0u; i < sizeof(cases) / sizeof(cases[0]); ++i) {
            info("XML binding case %zu", i);
            quickjs_text_probe probe = {.source = cases[i].response,
                .expected_uri = "memory:xml", .expected_limit = 128u};
            const scxml_quickjs_session_options_v2 data = {
                .abi_version = SCXML_QUICKJS_SESSION_OPTIONS_ABI_V2,
                .struct_size = sizeof(data), .initial_state = &initial,
                .data_resources = &quickjs_text_adapter, .data_resource_user = &probe,
                .max_data_resource_bytes = probe.expected_limit,
                .allow_data_xml_dom = cases[i].grant};
            scxml_data_resource_diagnostic diagnostic = {0};
            cflow_statechart_instance_status status;
            const cflow_statechart_instance_stats stats =
                quickjs_run_session(source, &options, &data, &status, NULL, 0u, &diagnostic);
            check_equal(status, CFLOW_STATECHART_INSTANCE_OK);
            check_equal(probe.open_count, 1u);
            check_equal(probe.close_count, 1u);
            check_true(stats.done);
            check_false(stats.errored);
            check_equal(diagnostic.stage, SCXML_DATA_RESOURCE_DIAGNOSTIC_NATIVE_BIND);
            check_equal(diagnostic.resource_status, cases[i].expected);
        }
    }

    it("rejects an external XML snapshot that would displace an existing document") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'><datamodel>"
            "<data id='local'><book xmlns='' title='local'/></data>"
            "<data id='remote' src='memory:xml'/></datamodel><state id='start'>"
            "<transition event='error.execution' cond=\"remote === undefined &amp;&amp; "
            "local.documentElement.getAttribute('title') === 'local'\" target='pass'/>"
            "<transition event='*' target='fail'/></state>"
            "<final id='pass'/><state id='fail'/></scxml>";
        const quickjs_test_state initial = {0};
        quickjs_text_probe probe = {.source = "<book title='external'/>",
            .expected_uri = "memory:xml", .expected_limit = 64u};
        const scxml_quickjs_session_options_v2 data = {
            .abi_version = SCXML_QUICKJS_SESSION_OPTIONS_ABI_V2,
            .struct_size = sizeof(data), .initial_state = &initial,
            .data_resources = &quickjs_text_adapter, .data_resource_user = &probe,
            .max_data_resource_bytes = probe.expected_limit, .allow_data_xml_dom = true};
        scxml_quickjs_compile_options_v1 options =
            scxml_quickjs_default_compile_options(&quickjs_test_data);
        /* Each document fits individually. Their combined XML exceeds 48 bytes. */
        options.max_snapshot_bytes = 48u;
        scxml_data_resource_diagnostic diagnostic = {0};
        cflow_statechart_instance_status status;
        const cflow_statechart_instance_stats stats =
            quickjs_run_session(source, &options, &data, &status, NULL, 0u, &diagnostic);
        check_equal(status, CFLOW_STATECHART_INSTANCE_OK);
        check_equal(probe.open_count, 1u);
        check_equal(probe.close_count, 1u);
        check_equal(diagnostic.resource_status, SCXML_RESOURCE_LIMIT_EXCEEDED);
        check_true(stats.done);
        check_false(stats.errored);
    }

    it("isolates late XML grants and script snapshots across two live sessions of one program") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox' binding='late'>"
            "<state id='idle'><transition event='load' target='loaded'/></state>"
            "<state id='loaded'><datamodel><data id='doc' src='memory:xml'/>"
            "<data id='obj' expr='({owner:value})'/>"
            "<data id='owner' expr='function(){return obj.owner;}'/></datamodel>"
            "<transition event='error.execution' cond='value === 2 &amp;&amp; doc === undefined'>"
            "<assign location='marker' expr='1'/></transition>"
            "<transition event='check' cond=\"owner() === value &amp;&amp; "
            "((value === 1 &amp;&amp; marker === 0 &amp;&amp; "
            "doc.documentElement.getAttribute('title') === 'granted') || "
            "(value === 2 &amp;&amp; marker === 1 &amp;&amp; doc === undefined))\" target='pass'/>"
            "<transition event='*' target='fail'/></state>"
            "<final id='pass'/><state id='fail'/></scxml>";
        const scxml_quickjs_compile_options_v1 options =
            scxml_quickjs_default_compile_options(&quickjs_test_data);
        const quickjs_test_state initial[] = {{1, 0}, {2, 0}};
        char response[][32] = {"<book title='granted'/>", "<book title='private'/>"};
        scxml_program program = {0};
        scxml_session sessions[2] = {0};
        cflow_executor executor = {0};
        quickjs_text_probe providers[2] = {0};
        const scxml_session_config config = {
            .program = &program, .executor = &executor, .external_event_capacity = 1u,
            .internal_event_capacity = 4u, .completion_capacity = 2u, .microstep_limit = 32u,
            .effect_capacity = 4u, .max_storage_bytes = 64u * 1024u};
        const scxml_event_metadata metadata = {
            .abi_version = SCXML_EVENT_METADATA_ABI, .struct_size = sizeof(metadata),
            .data = {.kind = SCXML_CONTENT_TEXT_UTF8, .bytes = "ok", .byte_count = 2u}};
        check_equal(scxml_compile_quickjs(
            &program, source, sizeof(source) - 1u, NULL, &options, NULL), SCXML_OK);
        check_true(cflow_executor_serial_init(&executor));
        for (size_t i = 0u; i < 2u; ++i) {
            providers[i] = (quickjs_text_probe){
                .source = response[i], .expected_uri = "memory:xml", .expected_limit = 32u};
            const scxml_quickjs_session_options_v2 data = {
                .abi_version = SCXML_QUICKJS_SESSION_OPTIONS_ABI_V2,
                .struct_size = sizeof(data), .initial_state = &initial[i],
                .data_resources = &quickjs_text_adapter, .data_resource_user = &providers[i],
                .max_data_resource_bytes = providers[i].expected_limit, .allow_data_xml_dom = i == 0u};
            check_equal(scxml_session_init_quickjs(&sessions[i], &config, &data),
                        CFLOW_STATECHART_INSTANCE_OK);
        }
        check_true(cflow_executor_wait_idle(&executor));
        for (size_t i = 0u; i < 2u; ++i) {
            check_equal(providers[i].open_count, 0u);
            check_equal(scxml_session_try_send_named_with_metadata(
                &sessions[i], "load", 4u, &metadata), CFLOW_MAILBOX_OK);
        }
        check_true(cflow_executor_wait_idle(&executor));
        scxml_data_resource_diagnostic diagnostic = {0};
        check_false(scxml_session_copy_data_resource_diagnostic(&sessions[0], &diagnostic));
        check_true(scxml_session_copy_data_resource_diagnostic(&sessions[1], &diagnostic));
        check_equal(diagnostic.resource_status, SCXML_RESOURCE_DENIED);
        for (size_t i = 0u; i < 2u; ++i) {
            check_equal(providers[i].open_count, 1u);
            check_equal(providers[i].close_count, 1u);
        }
        /* The provider owns these bytes again. Destroy the denied session first. */
        memset(response, 0, sizeof(response));
        for (size_t i = 2u; i > 0u; --i) {
            scxml_session *session = &sessions[i - 1u];
            cflow_statechart_instance_stats stats = {0};
            check_equal(scxml_session_try_send_named_with_metadata(
                session, "check", 5u, &metadata), CFLOW_MAILBOX_OK);
            check_true(cflow_executor_wait_idle(&executor));
            check_true(scxml_session_get_stats(session, &stats));
            check_true(stats.done);
            check_false(stats.errored);
            check_equal(scxml_session_destroy(session), CFLOW_STATECHART_INSTANCE_OK);
        }
        cflow_executor_destroy(&executor);
        scxml_program_destroy(&program);
    }

    it("requires separate data authorization and a bounded V2 configuration") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'><datamodel><data id='value' src='memory:data'/>"
            "</datamodel><state id='start'/></scxml>";
        const quickjs_test_state initial = {7, 8};
        quickjs_text_probe script = {.source = "42"};
        scxml_quickjs_compile_options_v1 options =
            scxml_quickjs_default_compile_options(&quickjs_test_data);
        options.script_resources = &quickjs_text_adapter;
        options.script_resource_user = &script;
        for (size_t i = 0u; i < 8u; ++i) {
            scxml_text_resource_adapter_v1 adapter = quickjs_text_adapter;
            scxml_quickjs_session_options_v2 data = {
                .abi_version = SCXML_QUICKJS_SESSION_OPTIONS_ABI_V2,
                .struct_size = sizeof(data), .initial_state = &initial,
                .data_resources = &adapter, .data_resource_user = &script,
                .max_data_resource_bytes = 64u};
            cflow_statechart_instance_status status;
            if (i == 0u) data.data_resources = NULL;
            if (i == 1u) data.abi_version = 1u;
            if (i == 2u) data.struct_size = offsetof(scxml_quickjs_session_options_v2, data_resources);
            if (i == 3u) data.max_data_resource_bytes = 0u;
            if (i == 4u) data.max_data_resource_bytes = SIZE_MAX;
            if (i == 5u) adapter.close = NULL;
            if (i == 6u) {
                data.data_resources = NULL;
                data.max_data_resource_bytes = 0u;
                data.data_resource_user = NULL;
                data.allow_data_xml_dom = true;
            }
            if (i == 7u)
                data.struct_size = offsetof(scxml_quickjs_session_options_v2, allow_data_xml_dom);
            quickjs_run_session(source, &options, &data, &status, NULL, 0u, NULL);
            check_equal(status, CFLOW_STATECHART_INSTANCE_INVALID_ARGUMENT);
            check_equal(script.open_count, 0u);
            check_equal(script.close_count, 0u);
        }
    }

    it("reads a counted data lease only on first late entry and never evaluates it") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox' binding='late'><state id='outside'>"
            "<transition target='inside'/></state><state id='inside'>"
            "<datamodel><data id='text' src='memory:a&amp;b'/></datamodel>"
            "<onentry><if cond='marker === 0 &amp;&amp; text === &quot;marker=99&quot;'>"
            "<assign location='marker' expr='1'/><assign location='text' expr='&quot;kept&quot;'/>"
            "<raise event='again'/><else/><raise event='check'/></if></onentry>"
            "<transition event='again' target='inside'/>"
            "<transition event='check' cond='marker === 1 &amp;&amp; text === &quot;kept&quot;' "
            "target='pass'/><transition event='*' target='fail'/></state>"
            "<final id='pass'/><state id='fail'/></scxml>";
        static const char response[] = {'m','a','r','k','e','r','=','9','9'};
        quickjs_text_probe probe = {
            .source = response, .source_size = sizeof(response),
            .expected_uri = "memory:a&b", .expected_limit = sizeof(response)};
        const quickjs_slow_state initial = {0};
        const scxml_quickjs_session_options_v2 data = {
            .abi_version = SCXML_QUICKJS_SESSION_OPTIONS_ABI_V2,
            .struct_size = sizeof(data), .initial_state = &initial,
            .data_resources = &quickjs_text_adapter, .data_resource_user = &probe,
            .max_data_resource_bytes = sizeof(response)};
        const scxml_quickjs_compile_options_v1 options =
            scxml_quickjs_default_compile_options(&quickjs_slow_state_data);
        cflow_statechart_instance_status status;
        const cflow_statechart_instance_stats stats =
            quickjs_run_session(source, &options, &data, &status, NULL, 0u, NULL);
        check_equal(status, CFLOW_STATECHART_INSTANCE_OK);
        check_equal(probe.open_count, 1u);
        check_equal(probe.close_count, 1u);
        check_true(stats.done);
        check_false(stats.errored);
    }

    it("decodes inline XML entities once and preserves spaces inside JSON strings") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'><datamodel><data id='text'>"
            "&quot;a  &amp;amp; b&quot;</data><data id='marker'>42</data></datamodel>"
            "<state id='start'><transition cond='text === &quot;a  &amp;amp; b&quot; "
            "&amp;&amp; marker === 42' target='pass'/><transition target='fail'/></state>"
            "<final id='pass'/><state id='fail'/></scxml>";
        const quickjs_slow_state initial = {0};
        cflow_statechart_instance_status status;
        const cflow_statechart_instance_stats stats =
            quickjs_run_to_idle_with_root(source, &quickjs_slow_state_data, &initial, &status);
        check_equal(status, CFLOW_STATECHART_INSTANCE_OK);
        check_true(stats.done);
        check_false(stats.errored);
    }

    it("leaves invalid inline data undefined and reads external JSON without XML decoding") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'><datamodel><data id='marker'>[1,2]</data>"
            "<data id='text' src='memory:text'/></datamodel><state id='start'>"
            "<transition event='error.execution' cond='marker === undefined "
            "&amp;&amp; text === &quot;x  &amp;amp; y&quot;' target='pass'/>"
            "<transition event='*' target='fail'/></state>"
            "<final id='pass'/><state id='fail'/></scxml>";
        const quickjs_slow_state initial = {.marker = 17};
        quickjs_text_probe probe = {
            .source = "\xef\xbb\xbf\"x  &amp; y\"", .expected_uri = "memory:text",
            .expected_limit = 16u};
        const scxml_quickjs_session_options_v2 data = {
            .abi_version = SCXML_QUICKJS_SESSION_OPTIONS_ABI_V2,
            .struct_size = sizeof(data), .initial_state = &initial,
            .data_resources = &quickjs_text_adapter, .data_resource_user = &probe,
            .max_data_resource_bytes = probe.expected_limit};
        const scxml_quickjs_compile_options_v1 options =
            scxml_quickjs_default_compile_options(&quickjs_slow_state_data);
        cflow_statechart_instance_status status;
        const cflow_statechart_instance_stats stats =
            quickjs_run_session(source, &options, &data, &status, NULL, 0u, NULL);
        check_equal(status, CFLOW_STATECHART_INSTANCE_OK);
        check_equal(probe.open_count, 1u);
        check_equal(probe.close_count, 1u);
        check_true(stats.done);
        check_false(stats.errored);
    }

    it("hides stale host data, continues sibling initializers and permits recovery after errors") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'><datamodel><data id='values' src='memory:items'/>"
            "<data id='value'>42</data></datamodel><state id='start'>"
            "<transition event='error.execution' "
            "cond='values === undefined &amp;&amp; value === 42' "
            "target='recover'/><transition event='*' target='fail'/></state>"
            "<state id='recover'><onentry><assign location='values' expr='[8,9]'/>"
            "</onentry><transition cond='values.length === 2 &amp;&amp; values[1] === 9' "
            "target='pass'/><transition target='fail'/></state>"
            "<final id='pass'/><state id='fail'/></scxml>";
        static const struct {
            const char *response;
            size_t count;
            scxml_resource_status open_status;
            scxml_resource_status expected;
            scxml_data_resource_diagnostic_stage stage;
        } cases[] = {
            {NULL, 0u, SCXML_RESOURCE_DENIED, SCXML_RESOURCE_DENIED,
             SCXML_DATA_RESOURCE_DIAGNOSTIC_ACQUIRE},
            {NULL, 0u, SCXML_RESOURCE_TIMEOUT, SCXML_RESOURCE_TIMEOUT,
             SCXML_DATA_RESOURCE_DIAGNOSTIC_ACQUIRE},
            {NULL, 1u, SCXML_RESOURCE_OK, SCXML_RESOURCE_INVALID_DATA,
             SCXML_DATA_RESOURCE_DIAGNOSTIC_ACQUIRE},
            {"[1,2,3,4]", 0u, SCXML_RESOURCE_OK, SCXML_RESOURCE_LIMIT_EXCEEDED,
             SCXML_DATA_RESOURCE_DIAGNOSTIC_ACQUIRE},
            {"[1,1.5]", 0u, SCXML_RESOURCE_OK, SCXML_RESOURCE_INVALID_DATA,
             SCXML_DATA_RESOURCE_DIAGNOSTIC_NATIVE_BIND},
            {"[1,2,3]", 0u, SCXML_RESOURCE_OK, SCXML_RESOURCE_LIMIT_EXCEEDED,
             SCXML_DATA_RESOURCE_DIAGNOSTIC_NATIVE_BIND},
            {"[7]\0x", 5u, SCXML_RESOURCE_OK, SCXML_RESOURCE_INVALID_DATA,
             SCXML_DATA_RESOURCE_DIAGNOSTIC_NATIVE_BIND},
            {"[\xff]", 0u, SCXML_RESOURCE_OK, SCXML_RESOURCE_INVALID_DATA,
             SCXML_DATA_RESOURCE_DIAGNOSTIC_NATIVE_BIND},
            {" <x/>", 0u, SCXML_RESOURCE_OK, SCXML_RESOURCE_INVALID_DATA,
             SCXML_DATA_RESOURCE_DIAGNOSTIC_NATIVE_BIND}};
        for (size_t i = 0u; i < sizeof(cases) / sizeof(cases[0]); ++i) {
            quickjs_sequence_state initial = {0};
            quickjs_text_probe probe = {
                .source = cases[i].response, .source_size = cases[i].count,
                .status = cases[i].open_status, .expected_uri = "memory:items",
                .expected_limit = 8u};
            const scxml_quickjs_session_options_v2 data = {
                .abi_version = SCXML_QUICKJS_SESSION_OPTIONS_ABI_V2,
                .struct_size = sizeof(data), .initial_state = &initial,
                .data_resources = &quickjs_text_adapter, .data_resource_user = &probe,
                .max_data_resource_bytes = probe.expected_limit};
            scxml_quickjs_compile_options_v1 options =
                scxml_quickjs_default_compile_options(&quickjs_sequence_state_data);
            options.max_array_items = 2u;
            scxml_data_resource_diagnostic diagnostic = {0};
            cflow_statechart_instance_status status;
            info("data resource case %zu", i);
            check_equal(QuickjsIntVec_construct_init_zero(&initial.values), CMETA_OK);
            check_equal(QuickjsIntVec_init(&initial.values, 4u), STL_OK);
            check_equal(QuickjsIntVec_push(&initial.values, 77), STL_OK);
            const cflow_statechart_instance_stats stats =
                quickjs_run_session(source, &options, &data, &status, NULL, 0u, &diagnostic);
            cmeta_data_trait_destroy(&quickjs_sequence_state_data, &initial);
            check_equal(status, CFLOW_STATECHART_INSTANCE_OK);
            check_equal(probe.open_count, 1u);
            check_equal(probe.close_count, cases[i].open_status == SCXML_RESOURCE_OK ? 1u : 0u);
            check_true(stats.done);
            check_false(stats.errored);
            check_equal(diagnostic.stage, cases[i].stage);
            check_equal(diagnostic.resource_status, cases[i].expected);
            check_true(strcmp(diagnostic.uri, "memory:items") == 0);
            check_false(diagnostic.has_format);
            check_true(diagnostic.message[0] != '\0');
        }
    }

    it("rejects inline XML instead of reinterpreting markup as script data") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'><datamodel><data id='text'><entry/></data>"
            "</datamodel><state id='start'/></scxml>";
        const scxml_quickjs_compile_options_v1 options =
            scxml_quickjs_default_compile_options(&quickjs_slow_state_data);
        scxml_program program = {0};
        scxml_diagnostic diagnostic = {0};
        check_equal(scxml_compile_quickjs(&program, source, sizeof(source) - 1u,
                                          NULL, &options, &diagnostic),
                    SCXML_UNSUPPORTED_FEATURE);
        check_null(program.impl);
    }

    it("runs W3C array binding, order and snapshot assertions on managed sequences") {
        static const char *const fixtures[] = {
            "test457.scxml", "test459.scxml", "test460.scxml"};
        for (size_t i = 0u; i < sizeof(fixtures) / sizeof(fixtures[0]); ++i) {
            quickjs_sequence_state initial = {0};
            cflow_statechart_instance_status init_status;
            size_t size = 0u;
            char *source = quickjs_read_w3c_fixture(fixtures[i], &size);
            info("W3C fixture %s", fixtures[i]);
            check_not_null(source);
            check_equal(QuickjsIntVec_construct_init_zero(&initial.values), CMETA_OK);
            check_equal(QuickjsIntVec_init(&initial.values, 4u), STL_OK);
            const cflow_statechart_instance_stats stats = quickjs_run_to_idle_with_root(
                source, &quickjs_sequence_state_data, &initial, &init_status);
            check_equal(init_status, CFLOW_STATECHART_INSTANCE_OK);
            check_true(stats.done);
            check_false(stats.errored);
            cmeta_data_trait_destroy(&quickjs_sequence_state_data, &initial);
            free(source);
        }
    }

    it("enforces the QuickJS array limit before binding a foreach item") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'><state id='start'><onentry>"
            "<foreach array='values' item='current'><raise event='visited'/></foreach>"
            "<raise event='empty'/></onentry>"
            "<transition event='error.execution' target='pass'/>"
            "<transition event='*' target='fail'/></state>"
            "<final id='pass'/><state id='fail'/></scxml>";
        quickjs_sequence_state initial = {0};
        scxml_quickjs_compile_options_v1 options =
            scxml_quickjs_default_compile_options(&quickjs_sequence_state_data);
        cflow_statechart_instance_status init_status;
        options.max_array_items = 1u;
        check_equal(QuickjsIntVec_construct_init_zero(&initial.values), CMETA_OK);
        check_equal(QuickjsIntVec_init(&initial.values, 2u), STL_OK);
        check_equal(QuickjsIntVec_push(&initial.values, 1), STL_OK);
        check_equal(QuickjsIntVec_push(&initial.values, 2), STL_OK);
        const cflow_statechart_instance_stats stats = quickjs_run_to_idle_with_options(
            source, &options, &initial, &init_status, NULL, 0u);
        check_equal(init_status, CFLOW_STATECHART_INSTANCE_OK);
        check_true(stats.done);
        check_false(stats.errored);
        cmeta_data_trait_destroy(&quickjs_sequence_state_data, &initial);
    }

    it("preserves live arrays on conversion, getter, length and property failures") {
        static const struct {
            const char *expression;
            size_t max_properties;
        } cases[] = {
            {"[8, 2.5]", 0u}, {"({0:7,length:1})", 0u}, {"[8,9,10]", 0u},
            {"Object.defineProperty([8,9],1,{get(){throw 7}})", 0u},
            /* Two root fields and one imported element leave one output item. */
            {"[8,9]", 4u},
            {"Object.defineProperty([8,9],1,{get(){for(;;){}}})", 0u}};
        for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); ++i) {
            char source[1024];
            quickjs_sequence_state initial = {0};
            scxml_quickjs_compile_options_v1 options =
                scxml_quickjs_default_compile_options(&quickjs_sequence_state_data);
            cflow_statechart_instance_status init_status;
            const int written = snprintf(source, sizeof(source),
                "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
                "datamodel='quickjs-sandbox'><state id='start'><onentry>"
                "<assign location='values' expr='%s'/><raise event='bad'/>"
                "</onentry><transition event='error.execution' "
                "cond='values.length === 1 &amp;&amp; values[0] === 42' target='recover'/>"
                "<transition event='*' target='fail'/></state>"
                "<state id='recover'><onentry><assign location='values' expr='[]'/>"
                "<raise event='ready'/></onentry>"
                "<transition event='ready' cond='values.length === 0' target='pass'/>"
                "<transition event='*' target='fail'/></state>"
                "<final id='pass'/><state id='fail'/></scxml>", cases[i].expression);
            info("array expression %s", cases[i].expression);
            check_true(written > 0 && (size_t)written < sizeof(source));
            options.max_array_items = 2u;
            if (cases[i].max_properties != 0u)
                options.max_properties = cases[i].max_properties;
            check_equal(QuickjsIntVec_construct_init_zero(&initial.values), CMETA_OK);
            check_equal(QuickjsIntVec_init(&initial.values, 4u), STL_OK);
            check_equal(QuickjsIntVec_push(&initial.values, 42), STL_OK);
            const cflow_statechart_instance_stats stats = quickjs_run_to_idle_with_options(
                source, &options, &initial, &init_status, NULL, 0u);
            check_equal(init_status, CFLOW_STATECHART_INSTANCE_OK);
            check_true(stats.done);
            check_false(stats.errored);
            cmeta_data_trait_destroy(&quickjs_sequence_state_data, &initial);
        }
    }

    it("rolls back state when a nested script throws") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'><script>var Var1 = 3;</script>"
            "<state id='start'><onentry><script>globalThis.Hidden = 9; "
            "value = 9; Var1 = 9; throw 1;</script></onentry>"
            "<transition event='error.execution' target='recover'/></state>"
            "<state id='recover'><onentry>"
            "<script>value = globalThis.Hidden || 3;</script></onentry>"
            "<transition "
            "cond='value == 3 &amp;&amp; Var1 == 3' "
            "target='pass'/></state><final id='pass'/></scxml>";
        cflow_statechart_instance_status init_status =
            CFLOW_STATECHART_INSTANCE_INVALID_ARGUMENT;
        const cflow_statechart_instance_stats stats = quickjs_run_to_idle(
            source, (quickjs_test_state){3}, &init_status);

        check_equal(init_status, CFLOW_STATECHART_INSTANCE_OK);
        check_true(stats.done);
        check_false(stats.errored);
    }

    it("bounds accessor export and rebuilds the runtime for recovery") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'><state id='start'><onentry>"
            "<script>(function(){Object.defineProperty(globalThis,'value',"
            "{get:function(){while(true){}}});})()</script></onentry>"
            "<transition event='error.execution' target='recover'/></state>"
            "<state id='recover'><onentry><script>value=2;</script></onentry>"
            "<transition cond='value===2' target='pass'/></state>"
            "<final id='pass'/></scxml>";
        cflow_statechart_instance_status init_status =
            CFLOW_STATECHART_INSTANCE_INVALID_ARGUMENT;
        const cflow_statechart_instance_stats stats = quickjs_run_to_idle(
            source, (quickjs_test_state){.value = 7}, &init_status);

        check_equal(init_status, CFLOW_STATECHART_INSTANCE_OK);
        check_true(stats.done);
        check_false(stats.errored);
    }

    it("rejects a transaction whose CMeta export crosses the deadline") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'><state id='start'><onentry>"
            "<script>text='changed'; marker=9;</script></onentry>"
            "<transition event='error.execution' target='pass'/>"
            "</state><final id='pass'/></scxml>";
        const quickjs_slow_state initial = {0};
        scxml_quickjs_compile_options_v1 options =
            scxml_quickjs_default_compile_options(&quickjs_slow_state_data);
        cflow_statechart_instance_status init_status =
            CFLOW_STATECHART_INSTANCE_INVALID_ARGUMENT;
        cflow_statechart_instance_stats stats;
        options.max_eval_milliseconds = QUICKJS_TEST_DEADLINE_MILLISECONDS;

        stats = quickjs_run_to_idle_with_options(
            source, &options, &initial, &init_status, NULL, 0u);
        check_equal(init_status, CFLOW_STATECHART_INSTANCE_OK);
        check_true(stats.done);
        check_false(stats.errored);
    }

    it("rejects fractional signed writes without publishing them") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'><state id='start'><onentry>"
            "<script>value=1.5;</script></onentry>"
            "<transition event='error.execution' cond='value===7' "
            "target='pass'/></state><final id='pass'/></scxml>";
        cflow_statechart_instance_status init_status =
            CFLOW_STATECHART_INSTANCE_INVALID_ARGUMENT;
        const cflow_statechart_instance_stats stats = quickjs_run_to_idle(
            source, (quickjs_test_state){.value = 7}, &init_status);

        check_equal(init_status, CFLOW_STATECHART_INSTANCE_OK);
        check_true(stats.done);
        check_false(stats.errored);
    }

    it("round trips safe signed boundaries and CMeta enums exactly") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'><script>"
            "signed_value=-9007199254740991; mode=2;</script>"
            "<state id='start'><transition "
            "cond='signed_value===-9007199254740991 &amp;&amp; mode===2' "
            "target='pass'/></state><final id='pass'/></scxml>";
        const quickjs_numeric_state initial = {
            INT64_C(9007199254740991), QUICKJS_TEST_MODE_ONE, 0};
        cflow_statechart_instance_status init_status =
            CFLOW_STATECHART_INSTANCE_INVALID_ARGUMENT;
        const cflow_statechart_instance_stats stats =
            quickjs_run_to_idle_with_root(
                source, &quickjs_numeric_data, &initial, &init_status);

        check_equal(init_status, CFLOW_STATECHART_INSTANCE_OK);
        check_true(stats.done);
        check_false(stats.errored);
    }

    it("reports signed state outside the safe integer range") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'><script>marker=1;</script>"
            "<state id='start'><transition event='error.execution' "
            "target='pass'/></state><final id='pass'/></scxml>";
        const quickjs_numeric_state initial = {
            INT64_C(9007199254740992), QUICKJS_TEST_MODE_ONE, 0};
        cflow_statechart_instance_status init_status =
            CFLOW_STATECHART_INSTANCE_INVALID_ARGUMENT;
        const cflow_statechart_instance_stats stats =
            quickjs_run_to_idle_with_root(
                source, &quickjs_numeric_data, &initial, &init_status);

        check_equal(init_status, CFLOW_STATECHART_INSTANCE_OK);
        check_true(stats.done);
        check_false(stats.errored);
    }

    it("rebuilds the session runtime after a QuickJS heap failure") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'><state id='start'><onentry><script>"
            "(function(){const held=[]; for(let i=0;i!==1000000;++i) "
            "held.push({index:i,copy:i});})()</script></onentry>"
            "<transition event='error.execution' target='recover'/></state>"
            "<state id='recover'><onentry><script>value=2;</script></onentry>"
            "<transition cond='value===2' target='pass'/></state>"
            "<final id='pass'/></scxml>";
        const quickjs_test_state initial = {0};
        scxml_quickjs_compile_options_v1 options =
            scxml_quickjs_default_compile_options(&quickjs_test_data);
        cflow_statechart_instance_status init_status =
            CFLOW_STATECHART_INSTANCE_INVALID_ARGUMENT;
        cflow_statechart_instance_stats stats;
        options.max_heap_bytes = 2u * 1024u * 1024u;
        options.max_eval_milliseconds = 5000u;

        stats = quickjs_run_to_idle_with_options(
            source, &options, &initial, &init_status, NULL, 0u);
        check_equal(init_status, CFLOW_STATECHART_INSTANCE_OK);
        check_true(stats.done);
        check_false(stats.errored);
    }

    it("round trips a managed sequence between ordered scripts") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'><state id='start'><onentry>"
            "<script>values[0] = 5; values.push(7);</script>"
            "<script>value = values[0] + values[2];</script>"
            "</onentry><transition cond='value == 12' target='pass'/>"
            "<transition target='fail'/></state>"
            "<final id='pass'/><state id='fail'/></scxml>";
        quickjs_sequence_state initial = {0};
        const int first = 1;
        const int second = 2;
        scxml_quickjs_compile_options_v1 compile_options =
            scxml_quickjs_default_compile_options(
                &quickjs_sequence_state_data);
        scxml_quickjs_session_options_v2 session_options = {
            .abi_version = SCXML_QUICKJS_SESSION_OPTIONS_ABI_V2,
            .struct_size = sizeof(session_options), .initial_state = &initial};
        scxml_program program = {0};
        scxml_diagnostic diagnostic = {0};
        scxml_session session = {0};
        cflow_executor executor = {0};
        cflow_statechart_instance_stats stats = {0};
        scxml_session_config config = {
            .program = &program,
            .executor = &executor,
            .external_event_capacity = 2u,
            .internal_event_capacity = 4u,
            .completion_capacity = 2u,
            .microstep_limit = 32u,
            .effect_capacity = 2u,
            .max_storage_bytes = 64u * 1024u};

        check_equal(QuickjsIntVec_construct_init_zero(&initial.values), CMETA_OK);
        check_equal(QuickjsIntVec_init(&initial.values, 8u), STL_OK);
        check_equal(QuickjsIntVec_push(&initial.values, first), STL_OK);
        check_equal(QuickjsIntVec_push(&initial.values, second), STL_OK);
        {
            const scxml_status status = scxml_compile_quickjs(
                &program, source, sizeof(source) - 1u, NULL,
                &compile_options, &diagnostic);
            if (status != SCXML_OK)
                info("managed sequence compile: %s", diagnostic.message);
            check_equal(status, SCXML_OK);
        }
        check_true(cflow_executor_serial_init(&executor));
        check_equal(
            scxml_session_init_quickjs(
                &session, &config, &session_options),
            CFLOW_STATECHART_INSTANCE_OK);
        check_true(cflow_executor_wait_idle(&executor));
        check_true(scxml_session_get_stats(&session, &stats));
        check_true(stats.done);
        check_false(stats.errored);
        check_equal(
            scxml_session_destroy(&session),
            CFLOW_STATECHART_INSTANCE_OK);
        cflow_executor_destroy(&executor);
        scxml_program_destroy(&program);
        cmeta_data_trait_destroy(&quickjs_sequence_state_data, &initial);
    }

    it("bounds a sequence Proxy length trap during export") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'><state id='start'><onentry><script>"
            "values=new Proxy(values,{get:function(target,key){"
            "if(key==='length'){for(;;){}} return target[key];}});"
            "</script></onentry><transition event='error.execution' "
            "target='recover'/></state><state id='recover'><onentry>"
            "<script>value=2;</script></onentry>"
            "<transition cond='value===2' target='pass'/></state>"
            "<final id='pass'/></scxml>";
        quickjs_sequence_state initial = {0};
        const int item = 1;
        cflow_statechart_instance_status init_status =
            CFLOW_STATECHART_INSTANCE_INVALID_ARGUMENT;
        cflow_statechart_instance_stats stats;

        check_equal(QuickjsIntVec_construct_init_zero(&initial.values), CMETA_OK);
        check_equal(QuickjsIntVec_init(&initial.values, 4u), STL_OK);
        check_equal(QuickjsIntVec_push(&initial.values, item), STL_OK);
        stats = quickjs_run_to_idle_with_root(
            source, &quickjs_sequence_state_data, &initial, &init_status);
        check_equal(init_status, CFLOW_STATECHART_INSTANCE_OK);
        check_true(stats.done);
        check_false(stats.errored);
        cmeta_data_trait_destroy(&quickjs_sequence_state_data, &initial);
    }

    it("isolates QuickJS globals between sessions of one program") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='quickjs-sandbox'>"
            "<datamodel><data id='value'/></datamodel>"
            "<script>if (value !== undefined) throw 1; var SessionCounter = "
            "(globalThis.SessionCounter || 0) + 1; "
            "value=SessionCounter;</script>"
            "<state id='start'><transition cond='value == 1' target='pass'/>"
            "<transition target='fail'/></state>"
            "<final id='pass'/><state id='fail'/></scxml>";
        const quickjs_test_state initial = {7, 0};
        scxml_quickjs_compile_options_v1 compile_options =
            scxml_quickjs_default_compile_options(&quickjs_test_data);
        const scxml_quickjs_session_options_v2 session_options = {
            .abi_version = SCXML_QUICKJS_SESSION_OPTIONS_ABI_V2,
            .struct_size = sizeof(session_options), .initial_state = &initial};
        scxml_program program = {0};
        scxml_diagnostic diagnostic = {0};
        size_t iteration;

        {
            const scxml_status status = scxml_compile_quickjs(
                &program, source, sizeof(source) - 1u, NULL,
                &compile_options, &diagnostic);
            if (status != SCXML_OK)
                info("session isolation compile: %s", diagnostic.message);
            check_equal(status, SCXML_OK);
        }
        for (iteration = 0u; iteration < 2u; ++iteration) {
            scxml_session session = {0};
            cflow_executor executor = {0};
            cflow_statechart_instance_stats stats = {0};
            scxml_session_config config = {
                .program = &program,
                .executor = &executor,
                .external_event_capacity = 2u,
                .internal_event_capacity = 4u,
                .completion_capacity = 2u,
                .microstep_limit = 32u,
                .effect_capacity = 2u,
                .max_storage_bytes = 64u * 1024u};

            check_true(cflow_executor_serial_init(&executor));
            if (iteration == 0u) {
                config.effect_capacity = 0u;
                check_equal(scxml_session_init_quickjs(&session, &config, &session_options),
                            CFLOW_STATECHART_INSTANCE_INVALID_ARGUMENT);
                config.effect_capacity = 2u;
                config.max_storage_bytes = 1u;
                check_equal(scxml_session_init_quickjs(&session, &config, &session_options),
                            CFLOW_STATECHART_INSTANCE_LIMIT_EXCEEDED);
                config.max_storage_bytes = 64u * 1024u;
            }
            check_equal(
                scxml_session_init_quickjs(
                    &session, &config, &session_options),
                CFLOW_STATECHART_INSTANCE_OK);
            check_true(cflow_executor_wait_idle(&executor));
            check_true(scxml_session_get_stats(&session, &stats));
            check_true(stats.done);
            check_false(stats.errored);
            check_equal(
                scxml_session_destroy(&session),
                CFLOW_STATECHART_INSTANCE_OK);
            cflow_executor_destroy(&executor);
        }
        scxml_program_destroy(&program);
    }

    it("installs only bounded non-host intrinsics") {
        scxml_quickjs_compile_options_v1 options =
            scxml_quickjs_default_compile_options(&quickjs_test_data);
        scxml_quickjs_runtime runtime = {0};
        char diagnostic[SCXML_DIAGNOSTIC_CAPACITY] = {0};
        static const char absence[] =
            "if (typeof fetch !== 'undefined' || typeof std !== 'undefined' ||"
            "typeof os !== 'undefined' || typeof process !== 'undefined' ||"
            "typeof require !== 'undefined' || typeof Function !== 'undefined' ||"
            "typeof eval !== 'undefined') throw new Error('host API exposed');";
        static const char dynamic_escape[] =
            "(function(){}).constructor('return globalThis')();";

        {
            scxml_quickjs_status status = scxml_quickjs_runtime_init(
                &runtime, &options, diagnostic, sizeof(diagnostic));
            if (status != SCXML_QUICKJS_OK)
                (void)fprintf(stderr, "sandbox init: %s\n", diagnostic);
            check_equal(status, SCXML_QUICKJS_OK);
        }
        check_equal(scxml_quickjs_runtime_eval(
                        &runtime, absence, sizeof(absence) - 1u,
                        "absence.js", options.max_eval_milliseconds,
                        diagnostic, sizeof(diagnostic)),
                    SCXML_QUICKJS_OK);
        check_equal(scxml_quickjs_runtime_eval(
                        &runtime, dynamic_escape,
                        sizeof(dynamic_escape) - 1u, "escape.js",
                        options.max_eval_milliseconds,
                        diagnostic, sizeof(diagnostic)),
                    SCXML_QUICKJS_EXCEPTION);
        scxml_quickjs_runtime_destroy(&runtime);
    }

    it("validates repeated expressions in isolated compiler runtimes") {
        scxml_quickjs_compile_options_v1 options =
            scxml_quickjs_default_compile_options(&quickjs_test_data);
        char diagnostic[SCXML_DIAGNOSTIC_CAPACITY] = {0};
        static const char expression[] = "value == 2";
        size_t iteration;

        for (iteration = 0u; iteration < 100u; ++iteration) {
            const scxml_quickjs_status status =
                scxml_quickjs_validate_expression(
                    &options, expression, sizeof(expression) - 1u,
                    diagnostic, sizeof(diagnostic));
            if (status != SCXML_QUICKJS_OK)
                info("validation iteration %zu: %s", iteration, diagnostic);
            check_equal(status, SCXML_QUICKJS_OK);
        }
    }

    it("fails an allocation that exceeds the configured QuickJS heap") {
        scxml_quickjs_compile_options_v1 options =
            scxml_quickjs_default_compile_options(&quickjs_test_data);
        scxml_quickjs_runtime runtime = {0};
        char diagnostic[SCXML_DIAGNOSTIC_CAPACITY] = {0};
        static const char exhaust[] =
            "(function(){const held=[]; for(let i=0;i<1000000;++i) "
            "held.push({index:i, copy:i});})()";
        options.max_heap_bytes = 2u * 1024u * 1024u;
        options.max_eval_milliseconds = 5000u;

        check_equal(
            scxml_quickjs_runtime_init(
                &runtime, &options, diagnostic, sizeof(diagnostic)),
            SCXML_QUICKJS_OK);
        check_equal(
            scxml_quickjs_runtime_eval(
                &runtime, exhaust, sizeof(exhaust) - 1u, "heap-limit.js",
                options.max_eval_milliseconds,
                diagnostic, sizeof(diagnostic)),
            SCXML_QUICKJS_EXCEPTION);
        scxml_quickjs_runtime_destroy(&runtime);
    }

    it("keeps max_instructions as compiler IR budget instead of a QuickJS runtime quota") {
        scxml_quickjs_compile_options_v1 options =
            scxml_quickjs_default_compile_options(&quickjs_test_data);
        scxml_quickjs_runtime runtime = {0};
        char diagnostic[SCXML_DIAGNOSTIC_CAPACITY] = {0};
        static const char finite_loop[] =
            "let total=0; for(let i=0;i<1000;++i){total+=i;}";

        /*
         * The field remains required because it bounds TurboSCXML's own
         * expression/compiler IR. It is deliberately not forwarded to the
         * QuickJS sandbox runtime as a bytecode instruction counter.
         */
        options.max_instructions = 1u;
        check_equal(
            scxml_quickjs_runtime_init(
                &runtime, &options, diagnostic, sizeof(diagnostic)),
            SCXML_QUICKJS_OK);
        check_equal(
            scxml_quickjs_runtime_eval(
                &runtime,
                finite_loop, sizeof(finite_loop) - 1u,
                "finite-loop.js",
                options.max_eval_milliseconds,
                diagnostic, sizeof(diagnostic)),
            SCXML_QUICKJS_OK);
        scxml_quickjs_runtime_destroy(&runtime);
    }

    it("interrupts an evaluation at its positive deadline") {
        scxml_quickjs_compile_options_v1 options =
            scxml_quickjs_default_compile_options(&quickjs_test_data);
        scxml_quickjs_runtime runtime = {0};
        char diagnostic[SCXML_DIAGNOSTIC_CAPACITY] = {0};
        static const char loop[] = "for(;;){}";

        {
            scxml_quickjs_status status = scxml_quickjs_runtime_init(
                &runtime, &options, diagnostic, sizeof(diagnostic));
            if (status != SCXML_QUICKJS_OK)
                (void)fprintf(stderr, "sandbox init: %s\n", diagnostic);
            check_equal(status, SCXML_QUICKJS_OK);
        }
        check_equal(scxml_quickjs_runtime_eval(
                        &runtime, loop, sizeof(loop) - 1u, "timeout.js", 5u,
                        diagnostic, sizeof(diagnostic)),
                    SCXML_QUICKJS_LIMIT_EXCEEDED);
        check_not_null(strstr(diagnostic, "deadline"));
        scxml_quickjs_runtime_destroy(&runtime);
    }
#endif
}
