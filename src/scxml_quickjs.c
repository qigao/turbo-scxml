#include "scxml_quickjs.h"
#include "scxml_analyze.h"
#include "scxml_program.h"
#include <cmeta/core_data.h>

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if TURBOSCXML_HAS_QUICKJS
#include "quickjs_dom.h"
#include "scxml_xml_decode.h"
#include <core/vstr.h>
#include <quickjs.h>
#endif

enum {
    SCXML_QUICKJS_DEFAULT_HEAP_BYTES = 8u * 1024u * 1024u,
    SCXML_QUICKJS_DEFAULT_STACK_BYTES = 256u * 1024u,
    SCXML_QUICKJS_DEFAULT_EVAL_MILLISECONDS = 50u,
    SCXML_QUICKJS_DEFAULT_MAX_CONVERSION_DEPTH = 32u,
    SCXML_QUICKJS_DEFAULT_MAX_PROPERTIES = 4096u,
    SCXML_QUICKJS_DEFAULT_MAX_ARRAY_ITEMS = 4096u,
    SCXML_QUICKJS_DEFAULT_MAX_SCRIPT_VARIABLES = 256u,
    SCXML_QUICKJS_DEFAULT_MAX_SNAPSHOT_BYTES = 4u * 1024u * 1024u
};

static scxml_status quickjs_fail(
    scxml_diagnostic *diagnostic, scxml_status status,
    const char *message) {
    if (diagnostic != NULL) {
        memset(diagnostic, 0, sizeof(*diagnostic));
        diagnostic->status = status;
        (void)snprintf(
            diagnostic->message, sizeof(diagnostic->message), "%s", message);
    }
    return status;
}

static void quickjs_diagnostic(
    char *diagnostic, size_t capacity, const char *message) {
    if (diagnostic == NULL || capacity == 0u) return;
    (void)snprintf(diagnostic, capacity, "%s", message != NULL ? message : "");
}

static quickjs_sandbox_options quickjs_sandbox_options_from_scxml(
    const scxml_quickjs_compile_options_v1 *options) {
    return (quickjs_sandbox_options){
        .max_source_bytes =
            options != NULL ? options->max_source_bytes : 0u,
        .max_string_bytes =
            options != NULL ? options->max_string_bytes : 0u,
        .max_heap_bytes =
            options != NULL ? options->max_heap_bytes : 0u,
        .max_stack_bytes =
            options != NULL ? options->max_stack_bytes : 0u,
        .max_eval_milliseconds =
            options != NULL ? options->max_eval_milliseconds : 0u};
}

static scxml_quickjs_status quickjs_sandbox_status_to_scxml(
    quickjs_sandbox_status status) {
    switch (status) {
    case QUICKJS_SANDBOX_OK:
        return SCXML_QUICKJS_OK;
    case QUICKJS_SANDBOX_INVALID_ARGUMENT:
        return SCXML_QUICKJS_INVALID_ARGUMENT;
    case QUICKJS_SANDBOX_ALLOCATION_FAILED:
        return SCXML_QUICKJS_ALLOCATION_FAILED;
    case QUICKJS_SANDBOX_LIMIT_EXCEEDED:
        return SCXML_QUICKJS_LIMIT_EXCEEDED;
    case QUICKJS_SANDBOX_EXCEPTION:
        return SCXML_QUICKJS_EXCEPTION;
    default:
        return SCXML_QUICKJS_INVALID_ARGUMENT;
    }
}

static quickjs_cmeta_limits quickjs_cmeta_limits_from_scxml(
    const scxml_quickjs_compile_options_v1 *options) {
    return (quickjs_cmeta_limits){
        .max_conversion_depth =
            options != NULL ? options->max_conversion_depth : 0u,
        .max_properties =
            options != NULL ? options->max_properties : 0u,
        .max_array_items =
            options != NULL ? options->max_array_items : 0u,
        .max_snapshot_bytes =
            options != NULL ? options->max_snapshot_bytes : 0u,
        .max_string_bytes =
            options != NULL ? options->max_string_bytes : 0u};
}

bool scxml_quickjs_static_property_budget_valid(
    const scxml_quickjs_compile_options_v1 *options,
    size_t supplemental_properties) {
    const quickjs_cmeta_limits limits =
        quickjs_cmeta_limits_from_scxml(options);
    return options != NULL &&
        supplemental_properties <=
            options->max_properties &&
        quickjs_cmeta_schema_supported(
            options->root, &limits, supplemental_properties);
}

bool scxml_quickjs_limits_valid(
    const scxml_quickjs_compile_options_v1 *options) {
    return options != NULL &&
        options->abi_version == SCXML_QUICKJS_COMPILE_OPTIONS_ABI_V1 &&
        options->struct_size == sizeof(*options) &&
        cmeta_data_desc_valid(options->root) &&
        options->root->kind == CMETA_DATA_STRUCT &&
        options->root->storage_type != NULL &&
        options->max_source_bytes != 0u &&
        options->max_instructions != 0u &&
        options->max_operands != 0u &&
        options->max_expression_depth != 0u &&
        options->max_path_depth != 0u &&
        options->max_literal_bytes != 0u &&
        options->max_string_bytes != 0u &&
        options->max_iterations != 0u &&
        options->max_script_variables != 0u &&
        options->max_heap_bytes != 0u &&
        options->max_stack_bytes != 0u &&
        options->max_eval_milliseconds != 0u &&
        options->max_conversion_depth != 0u &&
        options->max_properties != 0u &&
        options->max_array_items != 0u &&
        options->max_snapshot_bytes != 0u &&
        scxml_quickjs_static_property_budget_valid(options, 0u);
}

#if TURBOSCXML_HAS_QUICKJS
static const int64_t quickjs_max_safe_integer =
    INT64_C(9007199254740991);
static const int64_t quickjs_min_safe_integer =
    -INT64_C(9007199254740991);

static bool quickjs_deadline_expired(
    scxml_quickjs_runtime *runtime) {
    return quickjs_sandbox_deadline_expired(&runtime->core);
}

static bool quickjs_deadline_begin(
    scxml_quickjs_runtime *runtime, uint64_t milliseconds) {
    return quickjs_sandbox_deadline_begin(&runtime->core, milliseconds);
}

static void quickjs_deadline_end(
    scxml_quickjs_runtime *runtime, bool owned) {
    quickjs_sandbox_deadline_end(&runtime->core, owned);
}

static scxml_quickjs_status quickjs_exception(
    scxml_quickjs_runtime *runtime,
    char *diagnostic, size_t diagnostic_capacity) {
    return quickjs_sandbox_status_to_scxml(
        quickjs_sandbox_exception(&runtime->core, diagnostic, diagnostic_capacity));
}

static void quickjs_context_destroy(
    scxml_quickjs_runtime *runtime) {
    quickjs_sandbox_context_destroy(&runtime->core);
}

static scxml_quickjs_status quickjs_context_recreate(
    scxml_quickjs_runtime *runtime,
    char *diagnostic, size_t diagnostic_capacity) {
    return quickjs_sandbox_status_to_scxml(
        quickjs_sandbox_context_recreate(&runtime->core, diagnostic, diagnostic_capacity));
}
#endif

scxml_quickjs_status scxml_quickjs_runtime_init(
    scxml_quickjs_runtime *runtime,
    const scxml_quickjs_compile_options_v1 *options,
    char *diagnostic, size_t diagnostic_capacity) {
    quickjs_sandbox_options sandbox;
    if (runtime == NULL || runtime->core.runtime != NULL ||
        runtime->core.context != NULL ||
        !scxml_quickjs_limits_valid(options)) {
        quickjs_diagnostic(
            diagnostic, diagnostic_capacity,
            "invalid QuickJS runtime options");
        return SCXML_QUICKJS_INVALID_ARGUMENT;
    }
#if !TURBOSCXML_HAS_QUICKJS
    quickjs_diagnostic(
        diagnostic, diagnostic_capacity,
        "TurboSCXML was built without quickjs-sandbox support");
    return SCXML_QUICKJS_INVALID_ARGUMENT;
#else
    sandbox = quickjs_sandbox_options_from_scxml(options);
    return quickjs_sandbox_status_to_scxml(
        quickjs_sandbox_runtime_init(&runtime->core, &sandbox,
            diagnostic, diagnostic_capacity));
#endif
}

scxml_quickjs_status scxml_quickjs_runtime_eval(
    scxml_quickjs_runtime *runtime,
    const char *source, size_t source_size,
    const char *filename,
    uint64_t max_eval_milliseconds,
    char *diagnostic, size_t diagnostic_capacity) {
#if !TURBOSCXML_HAS_QUICKJS
    (void)runtime;
    (void)source;
    (void)source_size;
    (void)filename;
    (void)max_eval_milliseconds;
    quickjs_diagnostic(
        diagnostic, diagnostic_capacity,
        "TurboSCXML was built without quickjs-sandbox support");
    return SCXML_QUICKJS_INVALID_ARGUMENT;
#else
    return quickjs_sandbox_status_to_scxml(
        quickjs_sandbox_runtime_eval(&runtime->core, source, source_size, filename,
            max_eval_milliseconds,
            diagnostic, diagnostic_capacity));
#endif
}

void scxml_quickjs_runtime_destroy(
    scxml_quickjs_runtime *runtime) {
#if TURBOSCXML_HAS_QUICKJS
    quickjs_sandbox_runtime_destroy(&runtime->core);
#else
    if (runtime != NULL)
        memset(runtime, 0, sizeof(*runtime));
#endif
}

scxml_quickjs_status scxml_quickjs_validate_source(
    const scxml_quickjs_compile_options_v1 *options,
    const char *source, size_t source_size,
    char *diagnostic, size_t diagnostic_capacity) {
    quickjs_sandbox_options sandbox;
    if (!scxml_quickjs_limits_valid(options) ||
        source == NULL ||
        source_size > options->max_source_bytes) {
        quickjs_diagnostic(
            diagnostic, diagnostic_capacity,
            "invalid or oversized QuickJS source");
        return source_size > 0u && options != NULL &&
                       source_size > options->max_source_bytes
            ? SCXML_QUICKJS_LIMIT_EXCEEDED
            : SCXML_QUICKJS_INVALID_ARGUMENT;
    }
#if !TURBOSCXML_HAS_QUICKJS
    return SCXML_QUICKJS_INVALID_ARGUMENT;
#else
    sandbox = quickjs_sandbox_options_from_scxml(options);
    return quickjs_sandbox_status_to_scxml(
        quickjs_sandbox_validate_source(
            &sandbox, source, source_size,
            "<scxml-script>",
            diagnostic, diagnostic_capacity));
#endif
}

scxml_quickjs_status scxml_quickjs_validate_expression(
    const scxml_quickjs_compile_options_v1 *options,
    const char *source, size_t source_size,
    char *diagnostic, size_t diagnostic_capacity) {
    quickjs_sandbox_options sandbox;
    if (!scxml_quickjs_limits_valid(options) ||
        source == NULL || source_size == 0u ||
        source_size > options->max_source_bytes) {
        quickjs_diagnostic(
            diagnostic, diagnostic_capacity,
            "invalid or oversized QuickJS expression");
        return source_size > 0u && options != NULL &&
                       source_size > options->max_source_bytes
            ? SCXML_QUICKJS_LIMIT_EXCEEDED
            : SCXML_QUICKJS_INVALID_ARGUMENT;
    }
#if !TURBOSCXML_HAS_QUICKJS
    return SCXML_QUICKJS_INVALID_ARGUMENT;
#else
    sandbox = quickjs_sandbox_options_from_scxml(options);
    return quickjs_sandbox_status_to_scxml(
        quickjs_sandbox_validate_expression(
            &sandbox, source, source_size,
            "<scxml-expression>",
            diagnostic, diagnostic_capacity));
#endif
}

/* A translation-unit-local descriptor separates script snapshots from
 * normal tstr fields. Scope ownership uses the SDK's binary-safe traits. */
const cmeta_data_desc *scxml_quickjs_dynamic_type(void) {
    return CMETA_TSTR_DATA_REF;
}

static bool quickjs_identifier_start(unsigned char value) {
    return (value >= (unsigned char)'A' && value <= (unsigned char)'Z') ||
           (value >= (unsigned char)'a' && value <= (unsigned char)'z') ||
           value == (unsigned char)'_';
}

static bool quickjs_identifier_continue(unsigned char value) {
    return quickjs_identifier_start(value) ||
           (value >= (unsigned char)'0' && value <= (unsigned char)'9');
}

quickjs_cmeta_presence *scxml_quickjs_optional_field(
    const scxml_expr_system_values *values, size_t offset) {
    if (values == NULL || values->quickjs_fields == NULL) return NULL;
    const scxml_session_impl *session = values->datamodel_user;
    const cmeta_data_struct_shape *shape = session->program->cmeta_root->shape;
    for (size_t i = 0; i < shape->field_count; ++i)
        if (shape->fields[i].offset == offset && values->quickjs_fields[i].optional)
            return &values->quickjs_fields[i];
    return NULL;
}

bool scxml_quickjs_binding_name_valid(const char *name, size_t size) {
    /* The sandbox admits the same ASCII identifier subset as script vars.
     * Foreach names never pass through the ECMAScript declaration parser. */
    static const char *const reserved[] = {
        "break", "case", "catch", "class", "const", "continue", "debugger",
        "default", "delete", "do", "else", "enum", "export", "extends",
        "false", "finally", "for", "function", "if", "import", "in",
        "instanceof", "new", "null", "return", "super", "switch", "this",
        "throw", "true", "try", "typeof", "var", "void", "while", "with",
        "In", "Infinity", "NaN", "undefined"};
    if (size == 0u || !quickjs_identifier_start((unsigned char)name[0]))
        return false;
    for (size_t i = 1u; i < size; ++i)
        if (!quickjs_identifier_continue((unsigned char)name[i])) return false;
    for (size_t i = 0; i < sizeof(reserved) / sizeof(reserved[0]); ++i)
        if (size == strlen(reserved[i]) && memcmp(name, reserved[i], size) == 0)
            return false;
    return true;
}

static size_t quickjs_skip_space(
    const char *source, size_t source_size, size_t offset) {
    while (offset < source_size &&
           (source[offset] == ' ' || source[offset] == '\t' ||
            source[offset] == '\r' || source[offset] == '\n'))
        ++offset;
    return offset;
}

static const cmeta_data_desc *quickjs_root_field(
    const cmeta_data_desc *root, const char *name, size_t name_size) {
    const cmeta_data_struct_shape *shape;
    size_t index;
    if (root == NULL || root->kind != CMETA_DATA_STRUCT ||
        root->shape == NULL)
        return NULL;
    shape = (const cmeta_data_struct_shape *)root->shape;
    for (index = 0u; index < shape->field_count; ++index) {
        const cmeta_data_field_desc *field = &shape->fields[index];
        if (field->name != NULL && strlen(field->name) == name_size &&
            memcmp(field->name, name, name_size) == 0)
            return field->value;
    }
    return NULL;
}

static const cmeta_data_desc *quickjs_infer_variable_data(
    const cmeta_data_desc *root, const char *source, size_t source_size,
    size_t offset) {
    const size_t start = quickjs_skip_space(source, source_size, offset);
    size_t end = start;
    bool floating = false;
    if (start >= source_size || source[start] != '=')
        return &cmeta_data_int;
    offset = quickjs_skip_space(source, source_size, start + 1u);
    if (offset >= source_size) return &cmeta_data_int;
    if (source_size - offset >= 4u &&
        memcmp(source + offset, "true", 4u) == 0 &&
        (offset + 4u == source_size ||
         !quickjs_identifier_continue((unsigned char)source[offset + 4u])))
        return &cmeta_data_bool;
    if (source_size - offset >= 5u &&
        memcmp(source + offset, "false", 5u) == 0 &&
        (offset + 5u == source_size ||
         !quickjs_identifier_continue((unsigned char)source[offset + 5u])))
        return &cmeta_data_bool;
    if (source[offset] == '+' || source[offset] == '-') ++offset;
    if (offset < source_size && source[offset] >= '0' &&
        source[offset] <= '9') {
        for (end = offset; end < source_size; ++end) {
            const char value = source[end];
            if (value == '.' || value == 'e' || value == 'E')
                floating = true;
            if (!(value >= '0' && value <= '9') && value != '.' &&
                value != 'e' && value != 'E' && value != '+' && value != '-')
                break;
        }
        return floating ? &cmeta_data_double : &cmeta_data_int;
    }
    if (quickjs_identifier_start((unsigned char)source[offset])) {
        const cmeta_data_desc *field;
        end = offset + 1u;
        while (end < source_size &&
               quickjs_identifier_continue((unsigned char)source[end]))
            ++end;
        field = quickjs_root_field(root, source + offset, end - offset);
        if (field != NULL) return field;
    }
    return &cmeta_data_double;
}

scxml_quickjs_status scxml_quickjs_collect_script_variables(
    scxml_scope_schema *scope, const cmeta_data_desc *root,
    const char *source, size_t source_size,
    size_t max_variables, size_t *variable_count,
    char *diagnostic, size_t diagnostic_capacity) {
    size_t offset = 0u;
    size_t brace_depth = 0u;
    char quote = '\0';
    bool escaped = false;
    bool line_comment = false;
    bool block_comment = false;
    if (scope == NULL || !cmeta_data_desc_valid(root) || source == NULL ||
        source_size == 0u || max_variables == 0u || variable_count == NULL) {
        quickjs_diagnostic(
            diagnostic, diagnostic_capacity,
            "invalid QuickJS script-variable scan context");
        return SCXML_QUICKJS_INVALID_ARGUMENT;
    }
    while (offset < source_size) {
        const char value = source[offset];
        if (line_comment) {
            if (value == '\r' || value == '\n') line_comment = false;
            ++offset;
            continue;
        }
        if (block_comment) {
            if (value == '*' && offset + 1u < source_size &&
                source[offset + 1u] == '/') {
                block_comment = false;
                offset += 2u;
            } else {
                ++offset;
            }
            continue;
        }
        if (quote != '\0') {
            if (escaped) {
                escaped = false;
            } else if (value == '\\') {
                escaped = true;
            } else if (value == quote) {
                quote = '\0';
            }
            ++offset;
            continue;
        }
        if (value == '/' && offset + 1u < source_size) {
            if (source[offset + 1u] == '/') {
                line_comment = true;
                offset += 2u;
                continue;
            }
            if (source[offset + 1u] == '*') {
                block_comment = true;
                offset += 2u;
                continue;
            }
        }
        if (value == '\'' || value == '"' || value == '`') {
            quote = value;
            ++offset;
            continue;
        }
        if (value == '{') {
            ++brace_depth;
            ++offset;
            continue;
        }
        if (value == '}') {
            if (brace_depth != 0u) --brace_depth;
            ++offset;
            continue;
        }
        const bool named_function = brace_depth == 0u &&
            source_size - offset > 8u && memcmp(source + offset, "function", 8u) == 0 &&
            quickjs_skip_space(source, source_size, offset + 8u) > offset + 8u &&
            offset == quickjs_skip_space(source, source_size, 0u);
        if (named_function || (brace_depth == 0u && source_size - offset >= 3u &&
            memcmp(source + offset, "var", 3u) == 0 &&
            (offset == 0u ||
             !quickjs_identifier_continue((unsigned char)source[offset - 1u])) &&
            (offset + 3u == source_size ||
             !quickjs_identifier_continue((unsigned char)source[offset + 3u])))) {
            const cmeta_data_desc *value_data;
            const cmeta_data_desc *root_data;
            size_t name_start = quickjs_skip_space(
                source, source_size, offset + (named_function ? 8u : 3u));
            size_t name_end;
            size_t slot = SIZE_MAX;
            bool conflict = false;
            if (name_start >= source_size ||
                !quickjs_identifier_start(
                    (unsigned char)source[name_start])) {
                quickjs_diagnostic(
                    diagnostic, diagnostic_capacity,
                    "global var must declare an SCXML-compatible identifier");
                return SCXML_QUICKJS_INVALID_ARGUMENT;
            }
            name_end = name_start + 1u;
            while (name_end < source_size &&
                   quickjs_identifier_continue(
                       (unsigned char)source[name_end]))
                ++name_end;
            if (source[name_start] == '_') {
                quickjs_diagnostic(
                    diagnostic, diagnostic_capacity,
                    "global var cannot shadow an SCXML system variable");
                return SCXML_QUICKJS_INVALID_ARGUMENT;
            }
            root_data = quickjs_root_field(
                root, source + name_start, name_end - name_start);
            if (root_data == NULL) {
                const scxml_scope_slot *existing;
                value_data = named_function ? scxml_quickjs_dynamic_type()
                    : quickjs_infer_variable_data(root, source, source_size, name_end);
                existing = scxml_scope_find(
                    scope, source + name_start,
                    name_end - name_start, NULL);
                if (existing != NULL && named_function) {
                    quickjs_diagnostic(diagnostic, diagnostic_capacity,
                                       "QuickJS function conflicts with a declared variable");
                    return SCXML_QUICKJS_INVALID_ARGUMENT;
                }
                if (existing == NULL &&
                    *variable_count >= max_variables) {
                    quickjs_diagnostic(
                        diagnostic, diagnostic_capacity,
                        "QuickJS script-variable limit exceeded");
                    return SCXML_QUICKJS_LIMIT_EXCEEDED;
                }
                {
                    const size_t before = scope->slot_count;
                    if (!scxml_scope_register(
                            scope, source + name_start,
                            name_end - name_start, value_data,
                            &slot, &conflict)) {
                        quickjs_diagnostic(
                            diagnostic, diagnostic_capacity,
                            conflict
                                ? "QuickJS script variable has conflicting types"
                                : "QuickJS script variable could not be retained");
                        return conflict ? SCXML_QUICKJS_INVALID_ARGUMENT
                                        : SCXML_QUICKJS_ALLOCATION_FAILED;
                    }
                    if (scope->slot_count != before) ++*variable_count;
                }
            }
            offset = name_end;
            continue;
        }
        ++offset;
    }
    quickjs_diagnostic(diagnostic, diagnostic_capacity, "");
    return SCXML_QUICKJS_OK;
}

#if TURBOSCXML_HAS_QUICKJS
typedef struct quickjs_conversion {
    JSContext *context;
    scxml_quickjs_runtime *runtime;
    const xml_limits *xml;
    JSValue dom_factory;
    JSClassID object_class;
    const scxml_quickjs_compile_options_v1 *limits;
    const cmeta_data_desc *root;
    size_t properties;
    quickjs_cmeta_bridge bridge;
} quickjs_conversion;

static bool quickjs_charge_properties(quickjs_conversion *conversion, size_t count) {
    if (count > conversion->limits->max_properties - conversion->properties)
        return false;
    conversion->properties += count;
    return true;
}


static bool quickjs_conversion_init(
    quickjs_conversion *conversion,
    scxml_quickjs_runtime *runtime,
    const scxml_program_impl *program) {
    quickjs_cmeta_limits limits;
    if (conversion == NULL || runtime == NULL || program == NULL ||
        program->cmeta_root == NULL || runtime->core.context == NULL)
        return false;
    memset(conversion, 0, sizeof(*conversion));
    conversion->runtime = runtime;
    conversion->xml = &program->quickjs_xml_limits;
    conversion->dom_factory = JS_UNDEFINED;
    conversion->context = (JSContext *)runtime->core.context;
    conversion->limits = &program->quickjs_options;
    conversion->root = program->cmeta_root;
    limits = quickjs_cmeta_limits_from_scxml(conversion->limits);
    return quickjs_cmeta_bridge_init(
        &conversion->bridge, &runtime->core,
        conversion->root, &limits);
}

static bool quickjs_xml_characters(const char *text, size_t size) {
    if (!vstr_utf8_valid(vstr_from_buf(text, size))) return false;
    for (size_t i = 0u; i < size; ++i) {
        const unsigned char ch = (unsigned char)text[i];
        if (ch < 0x20u && ch != '\t' && ch != '\r' && ch != '\n') return false;
        if (ch == 0xefu && size - i >= 3u && (unsigned char)text[i + 1u] == 0xbfu &&
            (unsigned char)text[i + 2u] >= 0xbeu) return false;
    }
    return true;
}

static bool quickjs_dom_decode(
    xml_string_view text, char *out, size_t capacity, size_t *size) {
    return scxml_xml_decode_attribute_entities(
               text.data, text.size, out, capacity, size) == SCXML_XML_DECODE_OK &&
           quickjs_xml_characters(out, *size);
}

static const quickjs_dom_ops scxml_dom_ops = {malloc, realloc, free, quickjs_dom_decode};

static JSValue quickjs_xml_document(quickjs_conversion *conversion,
                                    scxml_expr_string_view text, scxml_expr_status *error) {
    const xml_limits *limits = conversion->xml;
    if (text.size > limits->max_input_bytes ||
        text.size > conversion->limits->max_snapshot_bytes) {
        if (error != NULL) *error = SCXML_EXPR_LIMIT_EXCEEDED;
        return JS_EXCEPTION;
    }
    if (text.data == NULL || !quickjs_xml_characters(text.data, text.size)) return JS_EXCEPTION;
    quickjs_dom_document doc = {0};
    size_t remaining = conversion->limits->max_properties - conversion->properties;
    if (remaining > limits->max_nodes) remaining = limits->max_nodes;
    JSValue result = JS_EXCEPTION;
    const xml_status status = quickjs_dom_parse(
        &doc, text.data, text.size, limits, remaining, &scxml_dom_ops);
    if (status == SALTS_XML_OK) {
        conversion->properties += doc.count;
        if (JS_IsUndefined(conversion->dom_factory))
            conversion->dom_factory = quickjs_dom_factory(conversion->context);
        if (!JS_IsException(conversion->dom_factory))
            result = quickjs_dom_build(&conversion->runtime->core, &doc,
                                       conversion->dom_factory, NULL, 0u);
    } else if (error != NULL) {
        if (status == SALTS_XML_LIMIT_EXCEEDED) *error = SCXML_EXPR_LIMIT_EXCEEDED;
        if (status == SALTS_XML_ALLOCATION_FAILED) *error = SCXML_EXPR_ALLOCATION_FAILED;
    }
    quickjs_dom_destroy(&doc, &scxml_dom_ops);
    return result;
}

static void quickjs_conversion_to_bridge(
    quickjs_conversion *conversion) {
    conversion->bridge.properties = conversion->properties;
}

static void quickjs_conversion_from_bridge(
    quickjs_conversion *conversion) {
    conversion->properties = conversion->bridge.properties;
}

static JSValue quickjs_import_value(
    quickjs_conversion *conversion,
    const cmeta_data_desc *descriptor,
    const void *object, size_t depth) {
    JSValue result;
    if (conversion == NULL || descriptor == NULL)
        return JS_EXCEPTION;
    quickjs_conversion_to_bridge(conversion);
    result = quickjs_cmeta_import_value(
        &conversion->bridge,
        descriptor, descriptor->storage_type, object, depth);
    quickjs_conversion_from_bridge(conversion);
    return result;
}

static bool quickjs_export_value(
    quickjs_conversion *conversion,
    const cmeta_data_desc *descriptor,
    const cmeta_type_desc *storage_type,
    JSValueConst value, void *object, size_t depth) {
    bool result;
    if (conversion == NULL) return false;
    quickjs_conversion_to_bridge(conversion);
    result = quickjs_cmeta_export_value(
        &conversion->bridge,
        descriptor, storage_type, value, object, depth);
    quickjs_conversion_from_bridge(conversion);
    return result;
}

static bool quickjs_import_root(
    quickjs_conversion *conversion,
    const cmeta_data_desc *root,
    const void *state) {
    bool result;
    if (conversion == NULL || root != conversion->root)
        return false;
    quickjs_conversion_to_bridge(conversion);
    result = quickjs_cmeta_import_root(
        &conversion->bridge, state);
    quickjs_conversion_from_bridge(conversion);
    return result;
}

static bool quickjs_export_root(
    quickjs_conversion *conversion,
    const cmeta_data_desc *root,
    void *state) {
    bool result;
    if (conversion == NULL || root != conversion->root)
        return false;
    quickjs_conversion_to_bridge(conversion);
    result = quickjs_cmeta_export_root(
        &conversion->bridge, state);
    quickjs_conversion_from_bridge(conversion);
    return result;
}


static bool quickjs_scope_property_set(
    quickjs_conversion *conversion, JSValueConst global,
    const scxml_scope_slot *slot, JSValue value) {
    JSAtom atom;
    int result;
    atom = JS_NewAtomLen(
        conversion->context, slot->name, slot->name_size);
    if (atom == JS_ATOM_NULL) {
        JS_FreeValue(conversion->context, value);
        return false;
    }
    result = JS_SetProperty(conversion->context, global, atom, value);
    JS_FreeAtom(conversion->context, atom);
    return result >= 0;
}

static JSValue quickjs_scope_property_get(
    quickjs_conversion *conversion, JSValueConst global,
    const scxml_scope_slot *slot) {
    JSAtom atom;
    JSValue value;
    atom = JS_NewAtomLen(
        conversion->context, slot->name, slot->name_size);
    if (atom == JS_ATOM_NULL) return JS_EXCEPTION;
    value = JS_GetProperty(conversion->context, global, atom);
    JS_FreeAtom(conversion->context, atom);
    return value;
}

/* Dynamic bindings reuse the managed supplemental scope. The discriminator
 * is private to this translation unit. No provider can supply serialized
 * engine objects or executable source through a data resource. */
enum { DYNAMIC_VALUE = 1, DYNAMIC_FUNCTION, DYNAMIC_XML };
/* A snapshot carries its own validated descendant count so scope copies,
 * publication and rollback keep payload and quota together. The slot name
 * itself is charged separately. The buffer has no alignment guarantee. */
enum { SNAPSHOT_HEADER_SIZE = 1u + sizeof(size_t) };

static size_t quickjs_snapshot_properties(tstr snapshot) {
    size_t properties = 0u;
    if (snapshot != NULL) memcpy(&properties, snapshot + 1, sizeof(properties));
    return properties;
}

static tstr quickjs_snapshot(const scxml_scope_view *scope, size_t index) {
    if (scope->bound[index] == 0u) return NULL;
    return *(const tstr *)(scope->storage + scope->schema->slots[index].offset);
}

static scxml_expr_status quickjs_save_snapshot(
    scxml_scope_view *scope, size_t index, size_t budget, char kind,
    const void *bytes, size_t size, size_t properties) {
    for (size_t i = 0u; i < scope->schema->slot_count; ++i) {
        if (i == index || scope->schema->slots[i].value != scxml_quickjs_dynamic_type())
            continue;
        tstr current = quickjs_snapshot(scope, i);
        if (current == NULL) continue;
        const size_t used = tstr_len(current);
        if (used > budget) return SCXML_EXPR_LIMIT_EXCEEDED;
        budget -= used;
    }
    if (budget < SNAPSHOT_HEADER_SIZE || size > budget - SNAPSHOT_HEADER_SIZE)
        return SCXML_EXPR_LIMIT_EXCEEDED;
    tstr copy = tstr_new_len(NULL, SNAPSHOT_HEADER_SIZE + size);
    if (copy == NULL) return SCXML_EXPR_ALLOCATION_FAILED;
    copy[0] = kind;
    memcpy(copy + 1, &properties, sizeof(properties));
    memcpy(copy + SNAPSHOT_HEADER_SIZE, bytes, size);
    const bool ok = scxml_scope_view_assign(scope, index, &copy);
    tstr_free(copy);
    return ok ? SCXML_EXPR_OK : SCXML_EXPR_ALLOCATION_FAILED;
}

static scxml_expr_status quickjs_capture_value(
    quickjs_conversion *conversion, scxml_scope_view *scope, size_t index,
    size_t budget, JSValueConst value, const char *source, size_t source_size);

static JSValue quickjs_restore_value(quickjs_conversion *conversion, tstr snapshot) {
    if (snapshot == NULL) return JS_UNDEFINED;
    const size_t size = tstr_len(snapshot) - SNAPSHOT_HEADER_SIZE;
    const char *bytes = snapshot + SNAPSHOT_HEADER_SIZE;
    JSContext *ctx = conversion->context;
    switch (snapshot[0]) {
        case DYNAMIC_VALUE:
            if (!quickjs_charge_properties(conversion, quickjs_snapshot_properties(snapshot)))
                return JS_EXCEPTION;
            return JS_ReadObject(ctx, (const uint8_t *)bytes, size, JS_READ_OBJ_REFERENCE);
        case DYNAMIC_FUNCTION:
            return JS_Eval(ctx, bytes, size, "<scxml-function>", JS_EVAL_TYPE_GLOBAL);
        case DYNAMIC_XML:
            return quickjs_xml_document(conversion, (scxml_expr_string_view){bytes, size}, NULL);
        default:
            return JS_EXCEPTION;
    }
}

static bool quickjs_import_scope(
    quickjs_conversion *conversion, const scxml_scope_view *scope,
    const scxml_expr_external_output *initializer) {
    JSValue global;
    size_t index;
    bool ok;
    if (!scxml_scope_view_valid(scope) ||
        !quickjs_charge_properties(conversion, scope->schema->slot_count)) return false;
    global = JS_GetGlobalObject(conversion->context);
    ok = !JS_IsException(global);
    for (index = 0u; ok && index < scope->schema->slot_count; ++index) {
        const scxml_scope_slot *slot = &scope->schema->slots[index];
        const cmeta_data_desc *descriptor;
        const void *object;
        JSValue value;
        if (slot->value == scxml_quickjs_dynamic_type()) {
            tstr snapshot = quickjs_snapshot(scope, index);
            /* A data initializer needs the remaining quota, without
             * re-evaluating functions or rebuilding sibling XML trees. */
            if (initializer != NULL) {
                if (initializer->dynamic_slot == NULL || *initializer->dynamic_slot != index)
                    ok = quickjs_charge_properties(conversion, quickjs_snapshot_properties(snapshot));
                continue;
            }
            JSContext *ctx = conversion->context;
            const JSAtom atom = JS_NewAtomLen(ctx, slot->name, slot->name_size);
            if (atom == JS_ATOM_NULL || JS_HasProperty(ctx, global, atom) != 0) {
                JS_FreeAtom(ctx, atom);
                ok = false;
                break;
            }
            value = quickjs_restore_value(conversion, snapshot);
            const int flags = snapshot != NULL && snapshot[0] == DYNAMIC_XML
                ? JS_PROP_ENUMERABLE : JS_PROP_C_W_E;
            ok = !JS_IsException(value) &&
                 JS_DefinePropertyValue(ctx, global, atom, value, flags) > 0;
            JS_FreeAtom(ctx, atom);
            continue;
        }
        if (!scxml_scope_view_read(
                scope, index, &descriptor, &object))
            continue;
        value = quickjs_import_value(
            conversion, descriptor, object, 1u);
        if (JS_IsException(value) ||
            !quickjs_scope_property_set(conversion, global, slot, value)) {
            if (JS_IsException(value))
                JS_FreeValue(conversion->context, value);
            ok = false;
        }
    }
    JS_FreeValue(conversion->context, global);
    return ok;
}

static bool quickjs_export_scope(
    quickjs_conversion *conversion, scxml_scope_view *scope,
    size_t budget, const char *source, size_t source_size) {
    JSValue global;
    size_t index;
    bool ok;
    if (!scxml_scope_view_valid(scope) ||
        !quickjs_charge_properties(conversion, scope->schema->slot_count)) return false;
    global = JS_GetGlobalObject(conversion->context);
    ok = !JS_IsException(global);
    for (index = 0u; ok && index < scope->schema->slot_count; ++index) {
        const scxml_scope_slot *slot = &scope->schema->slots[index];
        JSValue value;
        void *object;
        value = quickjs_scope_property_get(conversion, global, slot);
        if (JS_IsException(value)) {
            ok = false;
            break;
        }
        if (slot->value == scxml_quickjs_dynamic_type()) {
            tstr snapshot = quickjs_snapshot(scope, index);
            if (snapshot != NULL && snapshot[0] == DYNAMIC_XML)
                ok = quickjs_charge_properties(conversion, quickjs_snapshot_properties(snapshot));
            else
                ok = quickjs_capture_value(conversion, scope, index, budget, value,
                                           source, source_size) == SCXML_EXPR_OK;
            JS_FreeValue(conversion->context, value);
            continue;
        }
        if (JS_IsUndefined(value)) {
            JS_FreeValue(conversion->context, value);
            continue;
        }
        object = scope->storage + slot->offset;
        if (scope->bound[index] == 0u && slot->managed) {
            JS_FreeValue(conversion->context, value);
            ok = false;
            break;
        }
        ok = quickjs_export_value(
            conversion, slot->value, slot->value->storage_type,
            value, object, 1u);
        JS_FreeValue(conversion->context, value);
        if (ok) scope->bound[index] = 1u;
    }
    JS_FreeValue(conversion->context, global);
    return ok;
}

typedef struct quickjs_active_context {
    const scxml_session_impl *session;
    scxml_expr_is_active_fn is_active;
    void *active_user;
} quickjs_active_context;

static int quickjs_define_read_only(
    JSContext *context, JSValueConst object,
    const char *name, JSValue value) {
    const int flags = JS_PROP_HAS_VALUE | JS_PROP_HAS_WRITABLE |
                      JS_PROP_HAS_CONFIGURABLE | JS_PROP_HAS_ENUMERABLE |
                      JS_PROP_ENUMERABLE;
    return JS_DefinePropertyValueStr(context, object, name, value, flags);
}

static JSValue quickjs_system_string(
    JSContext *context, scxml_expr_string_view value) {
    return value.data != NULL
        ? JS_NewStringLen(context, value.data, value.size)
        : JS_UNDEFINED;
}

static JSValue quickjs_in_state(
    JSContext *context, JSValueConst this_value,
    int argument_count, JSValueConst *arguments) {
    quickjs_active_context *active =
        (quickjs_active_context *)JS_GetContextOpaque(context);
    const char *wanted;
    size_t wanted_size;
    size_t index;
    bool enabled = false;
    (void)this_value;
    if (active == NULL || active->session == NULL ||
        active->session->program == NULL || active->is_active == NULL ||
        argument_count != 1 || !JS_IsString(arguments[0]))
        return JS_ThrowTypeError(context, "In() requires one state id string");
    wanted = JS_ToCStringLen(context, &wanted_size, arguments[0]);
    if (wanted == NULL) return JS_EXCEPTION;
    for (index = 0u;
         index < active->session->program->state_name_count; ++index) {
        const scxml_program_name *candidate =
            &active->session->program->state_names[index];
        if (candidate->size == wanted_size &&
            memcmp(candidate->name, wanted, wanted_size) == 0) {
            if (!active->is_active(
                    active->active_user,
                    (cflow_machine_state_id)candidate->id, &enabled)) {
                JS_FreeCString(context, wanted);
                return JS_ThrowInternalError(
                    context, "In() state query failed");
            }
            JS_FreeCString(context, wanted);
            return JS_NewBool(context, enabled);
        }
    }
    JS_FreeCString(context, wanted);
    return JS_FALSE;
}

/* Inspect data properties without invoking getters. Depth and the cumulative
 * property budget bound traversal even on a cyclic script result. */
static scxml_expr_status quickjs_check_value(
    quickjs_conversion *conversion, JSValueConst value, size_t depth) {
    JSContext *context = conversion->context;
    const scxml_quickjs_compile_options_v1 *limits = conversion->limits;
    JSPropertyEnum *properties = NULL;
    uint32_t count = 0u;
    scxml_expr_status status = SCXML_EXPR_OK;
    if (depth > limits->max_conversion_depth) return SCXML_EXPR_LIMIT_EXCEEDED;
    if (JS_IsString(value)) {
        size_t size;
        const char *text = JS_ToCStringLen(context, &size, value);
        if (text == NULL) return SCXML_EXPR_EVALUATION_ERROR;
        JS_FreeCString(context, text);
        return size <= limits->max_string_bytes ? SCXML_EXPR_OK : SCXML_EXPR_LIMIT_EXCEEDED;
    }
    if (!JS_IsObject(value))
        return JS_IsSymbol(value) || JS_IsBigInt(value) ? SCXML_EXPR_TYPE_MISMATCH : SCXML_EXPR_OK;
    /* Only ordinary objects and dense arrays can be checked through their
     * data properties. An engine collection could hide items from quotas. */
    const bool array = JS_IsArray(value);
    int64_t length = 0;
    if (!array) {
        if (conversion->object_class == 0u) {
            JSValue ordinary = JS_NewObject(context);
            if (JS_IsException(ordinary)) return SCXML_EXPR_ALLOCATION_FAILED;
            conversion->object_class = JS_GetClassID(ordinary);
            JS_FreeValue(context, ordinary);
        }
        if (JS_GetClassID(value) != conversion->object_class) return SCXML_EXPR_TYPE_MISMATCH;
    } else {
        if (JS_GetLength(context, value, &length) < 0)
            return SCXML_EXPR_EVALUATION_ERROR;
        if (length < 0 || (uint64_t)length > limits->max_array_items)
            return SCXML_EXPR_LIMIT_EXCEEDED;
    }
    if (JS_GetOwnPropertyNames(context, &properties, &count, value,
                               JS_GPN_STRING_MASK | JS_GPN_SYMBOL_MASK | JS_GPN_SET_ENUM) < 0)
        return SCXML_EXPR_EVALUATION_ERROR;
    /* The data serializer would silently omit non-enumerable fields, symbol
     * keys and extra array members. Reject those shapes before publishing. */
    if (array && (uint64_t)count != (uint64_t)length + 1u)
        status = SCXML_EXPR_TYPE_MISMATCH;
    for (uint32_t i = 0u; status == SCXML_EXPR_OK && i < count; ++i) {
        const JSAtom key = properties[i].atom;
        if (array) {
            const JSAtom expected = i == length ? JS_NewAtom(context, "length")
                                                : JS_NewAtomUInt32(context, i);
            if (expected == JS_ATOM_NULL) {
                status = SCXML_EXPR_ALLOCATION_FAILED;
                break;
            }
            JS_FreeAtom(context, expected);
            if (key != expected) {
                status = SCXML_EXPR_TYPE_MISMATCH;
                break;
            }
            if (i == length) continue;
        }
        if (!properties[i].is_enumerable) {
            status = SCXML_EXPR_TYPE_MISMATCH;
            break;
        }
        if (!quickjs_charge_properties(conversion, 1u)) {
            status = SCXML_EXPR_LIMIT_EXCEEDED;
            break;
        }
        if (!array) {
            size_t size;
            JSValue field = JS_AtomToValue(context, key);
            if (!JS_IsString(field)) {
                status = JS_IsException(field) ? SCXML_EXPR_ALLOCATION_FAILED
                                               : SCXML_EXPR_TYPE_MISMATCH;
                JS_FreeValue(context, field);
                break;
            }
            const char *name = JS_ToCStringLen(context, &size, field);
            JS_FreeValue(context, field);
            if (name == NULL) {
                status = SCXML_EXPR_EVALUATION_ERROR;
                break;
            }
            JS_FreeCString(context, name);
            if (size > limits->max_string_bytes) {
                status = SCXML_EXPR_LIMIT_EXCEEDED;
                break;
            }
        }
        JSPropertyDescriptor property;
        if (JS_GetOwnProperty(context, &property, value, key) != 1) {
            status = SCXML_EXPR_EVALUATION_ERROR;
            break;
        }
        status = (property.flags & JS_PROP_GETSET) != 0 ? SCXML_EXPR_TYPE_MISMATCH
            : quickjs_check_value(conversion, property.value, depth + 1u);
        JS_FreeValue(context, property.value);
        JS_FreeValue(context, property.getter);
        JS_FreeValue(context, property.setter);
    }
    JS_FreePropertyEnum(context, properties, count);
    return status;
}

/* Functions may refer to the SCXML global scope. Only a complete function
 * literal/declaration from the compiled document can become a callable
 * snapshot. Never promote a returned string or an arbitrary closure. */
static scxml_expr_status quickjs_capture_function(
    JSContext *ctx, scxml_scope_view *scope, size_t index, size_t budget,
    JSValueConst value, const char *source, size_t size) {
    if (source == NULL || JS_IsProxy(value) || JS_IsAsyncFunction(value))
        return SCXML_EXPR_TYPE_MISMATCH;
    JSValue proto = JS_GetFunctionProto(ctx);
    JSValue method = JS_GetPropertyStr(ctx, proto, "toString");
    JS_FreeValue(ctx, proto);
    if (JS_IsException(method)) return SCXML_EXPR_EVALUATION_ERROR;
    JSValue code = JS_Call(ctx, method, value, 0, NULL);
    JS_FreeValue(ctx, method);
    if (JS_IsException(code)) return SCXML_EXPR_EVALUATION_ERROR;
    size_t length = 0u;
    const char *literal = JS_ToCStringLen(ctx, &length, code);
    JS_FreeValue(ctx, code);
    if (literal == NULL) return SCXML_EXPR_EVALUATION_ERROR;
    tstr prior = quickjs_snapshot(scope, index);
    scxml_expr_status status = SCXML_EXPR_TYPE_MISMATCH;
    const size_t start = quickjs_skip_space(source, size, 0u);
    while (size > start && strchr(" \t\r\n;", source[size - 1u]) != NULL) --size;
    if (prior != NULL && prior[0] == DYNAMIC_FUNCTION &&
        tstr_len(prior) - SNAPSHOT_HEADER_SIZE - 2u == length &&
        memcmp(prior + SNAPSHOT_HEADER_SIZE + 1u, literal, length) == 0) {
        status = SCXML_EXPR_OK;
    } else if (size - start == length && length >= 8u && length <= SIZE_MAX - 3u &&
               memcmp(literal, "function", 8u) == 0 &&
               memcmp(source + start, literal, length) == 0) {
        char *wrapped = malloc(length + 2u);
        if (wrapped == NULL) status = SCXML_EXPR_ALLOCATION_FAILED;
        else {
            wrapped[0] = '(';
            memcpy(wrapped + 1, source + start, length);
            wrapped[length + 1u] = ')';
            status = quickjs_save_snapshot(scope, index, budget, DYNAMIC_FUNCTION,
                                           wrapped, length + 2u, 0u);
            free(wrapped);
        }
    }
    JS_FreeCString(ctx, literal);
    return status;
}

static scxml_expr_status quickjs_save_data_value(
    JSContext *ctx, scxml_scope_view *scope, size_t index, size_t budget,
    JSValueConst value, size_t properties) {
    size_t size;
    uint8_t *bytes = JS_WriteObject(ctx, &size, value, JS_WRITE_OBJ_REFERENCE);
    if (bytes == NULL) return SCXML_EXPR_EVALUATION_ERROR;
    const scxml_expr_status status = quickjs_save_snapshot(
        scope, index, budget, DYNAMIC_VALUE, bytes, size, properties);
    js_free(ctx, bytes);
    return status;
}

static scxml_expr_status quickjs_capture_value(
    quickjs_conversion *conversion, scxml_scope_view *scope, size_t index,
    size_t budget, JSValueConst value, const char *source, size_t source_size) {
    JSContext *ctx = conversion->context;
    if (JS_IsFunction(ctx, value))
        return quickjs_capture_function(ctx, scope, index, budget, value, source, source_size);
    if (JS_IsUndefined(value)) {
        const tstr empty = NULL;
        return scxml_scope_view_assign(scope, index, &empty)
            ? SCXML_EXPR_OK : SCXML_EXPR_ALLOCATION_FAILED;
    }
    const size_t before = conversion->properties;
    const scxml_expr_status status = quickjs_check_value(conversion, value, 1u);
    if (status != SCXML_EXPR_OK) return status;
    return quickjs_save_data_value(ctx, scope, index, budget, value,
                                   conversion->properties - before);
}

/* The path was admitted as a list of identifiers. Only write the destination
 * in the working context, then publish the entire owning object at once. */
static scxml_expr_status quickjs_assign_dynamic(
    quickjs_conversion *conversion, scxml_scope_view *scope, size_t index,
    const char *path, size_t budget, JSValueConst result,
    const char *source, size_t source_size) {
    if (path == NULL)
        return quickjs_capture_value(conversion, scope, index, budget, result,
                                     source, source_size);
    JSContext *ctx = conversion->context;
    JSValue global = JS_GetGlobalObject(ctx);
    JSValue root = quickjs_scope_property_get(conversion, global, &scope->schema->slots[index]);
    JS_FreeValue(ctx, global);
    JSValue target = JS_DupValue(ctx, root);
    scxml_expr_status status = SCXML_EXPR_TYPE_MISMATCH;
    while (JS_IsObject(target) && !JS_IsProxy(target) && !JS_IsFunction(ctx, target)) {
        const char *dot = strchr(path, '.');
        if (dot == NULL) {
            if (JS_SetPropertyStr(ctx, target, path, JS_DupValue(ctx, result)) > 0)
                status = quickjs_capture_value(conversion, scope, index, budget,
                                               root, NULL, 0u);
            break;
        }
        JSAtom key = JS_NewAtomLen(ctx, path, (size_t)(dot - path));
        if (key == JS_ATOM_NULL) break;
        JSPropertyDescriptor member;
        const int found = JS_GetOwnProperty(ctx, &member, target, key);
        JS_FreeAtom(ctx, key);
        if (found != 1) break;
        JS_FreeValue(ctx, member.getter);
        JS_FreeValue(ctx, member.setter);
        JS_FreeValue(ctx, target);
        target = member.value;
        path = dot + 1;
    }
    JS_FreeValue(ctx, target);
    JS_FreeValue(ctx, root);
    return status;
}

/* Input has a trailing NUL. Scratch has room for text.size + 1 bytes and
 * may alias the input because normalization only removes characters. */
static JSValue quickjs_text_value(
    quickjs_conversion *conversion, scxml_expr_string_view text,
    char *normalized, const char *source_name, scxml_expr_status *error) {
    JSContext *context = conversion->context;
    /* Preserve whitespace inside JSON strings. */
    JSValue data = JS_ParseJSON(context, text.data, text.size, source_name);
    if (!JS_IsException(data)) {
        const scxml_expr_status status = quickjs_check_value(conversion, data, 1u);
        if (status == SCXML_EXPR_OK) return data;
        if (error != NULL) *error = status;
        JS_FreeValue(context, data);
        return JS_EXCEPTION;
    }
    /* B.2.1 and B.2.8.1 classify plain text as a string. Heap, stack and other
     * runtime errors must still fail the evaluation. */
    JSValue exception = JS_GetException(context);
    JSValue name = JS_IsError(exception)
        ? JS_GetPropertyStr(context, exception, "name") : JS_UNDEFINED;
    const char *kind = JS_IsString(name) ? JS_ToCString(context, name) : NULL;
    const bool syntax_error = kind != NULL && strcmp(kind, "SyntaxError") == 0;
    if (kind != NULL) JS_FreeCString(context, kind);
    JS_FreeValue(context, name);
    JS_FreeValue(context, exception);
    if (!syntax_error) return JS_EXCEPTION;
    const size_t size = scxml_analyze_normalize_text(normalized, text.data, text.size);
    if (size > conversion->limits->max_string_bytes) {
        if (error != NULL) *error = SCXML_EXPR_LIMIT_EXCEEDED;
        return JS_EXCEPTION;
    }
    return JS_NewStringLen(context, normalized, size);
}

static JSValue quickjs_event_text(
    quickjs_conversion *conversion, scxml_expr_string_view text) {
    char normalized[SCXML_EVENT_METADATA_CAPACITY + 1u];
    if (text.data == NULL || text.size > SCXML_EVENT_METADATA_CAPACITY)
        return JS_EXCEPTION;
    const size_t start = quickjs_skip_space(text.data, text.size, 0u);
    if (start < text.size && text.data[start] == '<')
        return quickjs_xml_document(conversion, text, NULL);
    return quickjs_text_value(conversion, text, normalized, "<scxml-event>", NULL);
}

static bool quickjs_install_system_values(
    quickjs_conversion *conversion,
    const scxml_expr_system_values *values,
    quickjs_active_context *active) {
    JSContext *context = conversion->context;
    JSValue global = JS_GetGlobalObject(context);
    JSValue event = JS_UNDEFINED;
    JSValue processors = JS_UNDEFINED;
    JSValue processor = JS_UNDEFINED;
    JSValue in_function = JS_UNDEFINED;
    size_t processor_index;
    bool ok = false;
    if (JS_IsException(global) || values == NULL || active == NULL)
        goto cleanup;
    JS_SetContextOpaque(context, active);
    if (quickjs_define_read_only(
            context, global, "_name",
            quickjs_system_string(context, values->name)) < 0 ||
        quickjs_define_read_only(
            context, global, "_sessionid",
            quickjs_system_string(context, values->session_id)) < 0)
        goto cleanup;
    if (values->event_name.data != NULL && values->event_name.size != 0u) {
        event = JS_NewObject(context);
        if (JS_IsException(event) ||
            quickjs_define_read_only(
                context, event, "name",
                quickjs_system_string(context, values->event_name)) < 0 ||
            quickjs_define_read_only(
                context, event, "type",
                quickjs_system_string(context, values->event_type)) < 0 ||
            quickjs_define_read_only(
                context, event, "sendid",
                quickjs_system_string(context, values->event_send_id)) < 0 ||
            quickjs_define_read_only(
                context, event, "origin",
                quickjs_system_string(context, values->event_origin)) < 0 ||
            quickjs_define_read_only(
                context, event, "origintype",
                quickjs_system_string(context, values->event_origin_type)) < 0 ||
            quickjs_define_read_only(
                context, event, "invokeid",
                quickjs_system_string(context, values->event_invoke_id)) < 0)
            goto cleanup;
        JSValue data;
        if (values->event_data_schema != NULL &&
            values->event_data_object != NULL) {
            data = quickjs_import_value(
                conversion, values->event_data_schema,
                values->event_data_object, 1u);
        } else if (values->event_data_kind == SCXML_CONTENT_XML_UTF8) {
            data = quickjs_xml_document(conversion, values->event_data, NULL);
        } else if (values->event_data_kind == SCXML_CONTENT_TEXT_UTF8) {
            data = quickjs_event_text(conversion, values->event_data);
        } else {
            data = quickjs_system_string(context, values->event_data);
        }
        if (JS_IsException(data) ||
            quickjs_define_read_only(context, event, "data", data) < 0) {
            goto cleanup;
        }
    }
    {
        const int defined =
            quickjs_define_read_only(context, global, "_event", event);
        event = JS_UNDEFINED;
        if (defined < 0) goto cleanup;
    }
    processors = JS_NewArray(context);
    if (JS_IsException(processors) ||
        (values->ioprocessor_count != 0u &&
         values->ioprocessors == NULL))
        goto cleanup;
    for (processor_index = 0u;
         processor_index < values->ioprocessor_count;
         ++processor_index) {
        const scxml_ioprocessor_descriptor *descriptor =
            &values->ioprocessors[processor_index];
        const scxml_expr_string_view location = {
            descriptor->location, descriptor->location_size};
        processor = JS_NewObject(context);
        if (JS_IsException(processor) || descriptor->name == NULL ||
            quickjs_define_read_only(
                context, processor, "location",
                quickjs_system_string(context, location)) < 0)
            goto cleanup;
        {
            const int defined = quickjs_define_read_only(
                context, processors, descriptor->name, processor);
            processor = JS_UNDEFINED;
            if (defined < 0) goto cleanup;
        }
    }
    {
        const int defined = quickjs_define_read_only(
            context, global, "_ioprocessors", processors);
        processors = JS_UNDEFINED;
        if (defined < 0) goto cleanup;
    }
    in_function = JS_NewCFunction(context, quickjs_in_state, "In", 1);
    if (JS_IsException(in_function))
        goto cleanup;
    {
        const int defined =
            quickjs_define_read_only(context, global, "In", in_function);
        in_function = JS_UNDEFINED;
        if (defined < 0) goto cleanup;
    }
    ok = true;
cleanup:
    if (!JS_IsUndefined(event)) JS_FreeValue(context, event);
    if (!JS_IsUndefined(processors)) JS_FreeValue(context, processors);
    if (!JS_IsUndefined(processor)) JS_FreeValue(context, processor);
    if (!JS_IsUndefined(in_function)) JS_FreeValue(context, in_function);
    JS_FreeValue(context, global);
    return ok;
}

static bool quickjs_import_environment(
    quickjs_conversion *conversion, const void *state, const scxml_scope_view *scope,
    const scxml_expr_system_values *values, quickjs_active_context *active) {
    const bool ok = quickjs_import_root(conversion, conversion->root, state) &&
        quickjs_import_scope(conversion, scope, NULL) &&
        quickjs_install_system_values(conversion, values, active);
    JS_FreeValue(conversion->context, conversion->dom_factory);
    conversion->dom_factory = JS_UNDEFINED;
    return ok;
}

static scxml_expr_status quickjs_expression_report(
    scxml_expr_diagnostic *diagnostic, scxml_expr_status status,
    const char *message) {
    if (diagnostic != NULL) {
        memset(diagnostic, 0, sizeof(*diagnostic));
        diagnostic->status = status;
        (void)snprintf(diagnostic->message, sizeof(diagnostic->message),
                       "%s", message != NULL ? message : "");
    }
    return status;
}

static scxml_expr_status quickjs_stage_field(
    quickjs_conversion *conversion, const cmeta_data_desc *type,
    JSValueConst result, quickjs_cmeta_state_scratch *staged) {
    if (type->storage_type->size > conversion->limits->max_snapshot_bytes)
        return SCXML_EXPR_LIMIT_EXCEEDED;
    if (!quickjs_cmeta_value_zero_snapshot(
            staged, type, conversion->limits->max_snapshot_bytes))
        return SCXML_EXPR_ALLOCATION_FAILED;
    return quickjs_export_value(
        conversion, type, type->storage_type, result, staged->value, 1u)
        ? SCXML_EXPR_OK : SCXML_EXPR_TYPE_MISMATCH;
}

static scxml_expr_status quickjs_finish_evaluation(
    scxml_session_impl *session, bool owns_deadline, JSValue result,
    scxml_expr_status status, const char *message, scxml_expr_diagnostic *diagnostic) {
    scxml_quickjs_runtime *runtime = session->quickjs_runtime;
    if (runtime->core.interrupted && status != SCXML_EXPR_OK) {
        status = SCXML_EXPR_LIMIT_EXCEEDED;
        message = "QuickJS transaction deadline exceeded";
    }
    quickjs_deadline_end(runtime, owns_deadline);
    if (runtime->core.context != NULL) {
        JS_SetContextOpaque((JSContext *)runtime->core.context, NULL);
        JS_FreeValue((JSContext *)runtime->core.context, result);
        quickjs_context_destroy(runtime);
    }
    if (status != SCXML_EXPR_OK) {
        scxml_quickjs_runtime_destroy(runtime);
        if (scxml_quickjs_runtime_init(
                runtime, &session->program->quickjs_options, NULL, 0u) != SCXML_QUICKJS_OK) {
            message = "QuickJS runtime recovery failed";
            status = SCXML_EXPR_EVALUATION_ERROR;
        }
    }
    return quickjs_expression_report(
        diagnostic, status, status == SCXML_EXPR_OK ? NULL : message);
}

static bool quickjs_convert_scalar_result(
    scxml_quickjs_runtime *runtime, JSValueConst result,
    scxml_expr_value_kind expected_kind,
    scxml_expr_value *out_value) {
    JSContext *context = (JSContext *)runtime->core.context;
    scxml_expr_value value = {0};
    if (expected_kind == SCXML_EXPR_VALUE_INVALID) {
        if (JS_IsBool(result)) expected_kind = SCXML_EXPR_VALUE_BOOL;
        else if (JS_IsNumber(result)) expected_kind = SCXML_EXPR_VALUE_FLOAT;
        else if (JS_IsString(result)) expected_kind = SCXML_EXPR_VALUE_STRING;
        else return false;
    }
    value.kind = expected_kind;
    if (expected_kind == SCXML_EXPR_VALUE_BOOL) {
        const int boolean = JS_ToBool(context, result);
        if (!JS_IsBool(result) || boolean < 0) return false;
        value.data.boolean = boolean != 0;
    } else if (expected_kind == SCXML_EXPR_VALUE_SINT) {
        int64_t number;
        double exact;
        if (!JS_IsNumber(result) ||
            JS_ToInt64(context, &number, result) != 0 ||
            JS_ToFloat64(context, &exact, result) != 0 ||
            !isfinite(exact) ||
            exact < (double)quickjs_min_safe_integer ||
            exact > (double)quickjs_max_safe_integer ||
            exact != (double)number)
            return false;
        value.data.sint = number;
    } else if (expected_kind == SCXML_EXPR_VALUE_UINT) {
        double number;
        uint64_t converted;
        if (!JS_IsNumber(result) ||
            JS_ToFloat64(context, &number, result) != 0 ||
            !isfinite(number) || number < 0.0 ||
            number > (double)quickjs_max_safe_integer ||
            number != (double)(converted = (uint64_t)number))
            return false;
        value.data.uint = converted;
    } else if (expected_kind == SCXML_EXPR_VALUE_FLOAT) {
        if (!JS_IsNumber(result) ||
            JS_ToFloat64(context, &value.data.number, result) != 0)
            return false;
    } else if (expected_kind == SCXML_EXPR_VALUE_STRING) {
        const char *text;
        size_t size;
        if (!JS_IsString(result)) return false;
        text = JS_ToCStringLen(context, &size, result);
        if (text == NULL || size >= runtime->core.result_string_capacity) {
            if (text != NULL) JS_FreeCString(context, text);
            return false;
        }
        memcpy(runtime->core.result_string, text, size);
        runtime->core.result_string[size] = '\0';
        JS_FreeCString(context, text);
        value.data.string.data = runtime->core.result_string;
        value.data.string.size = size;
    } else {
        return false;
    }
    *out_value = value;
    return true;
}
#endif

scxml_expr_status scxml_quickjs_bind_data(
    const scxml_expr_system_values *values, const void *state,
    scxml_expr_string_view text, scxml_expr_external_output output,
    bool external, scxml_expr_diagnostic *diagnostic) {
#if !TURBOSCXML_HAS_QUICKJS
    (void)values;
    (void)state;
    (void)text;
    (void)output;
    (void)external;
    (void)diagnostic;
    return SCXML_EXPR_EVALUATION_ERROR;
#else
    scxml_session_impl *session = values != NULL ? values->datamodel_user : NULL;
    scxml_scope_view *scope = values != NULL ? values->supplemental : NULL;
    const size_t *dynamic_slot = output.dynamic_slot;
    if (session == NULL || session->quickjs_runtime == NULL || state == NULL ||
        !scxml_scope_view_valid(scope) ||
        (dynamic_slot == NULL ? output.typed == NULL || output.destination == NULL :
            *dynamic_slot >= scope->schema->slot_count) ||
        text.data == NULL || text.size == SIZE_MAX)
        return quickjs_expression_report(diagnostic, SCXML_EXPR_INVALID_ARGUMENT,
                                         "Invalid QuickJS data binding");
    if (memchr(text.data, '\0', text.size) != NULL ||
        !vstr_utf8_valid(vstr_from_buf(text.data, text.size)))
        return quickjs_expression_report(diagnostic, SCXML_EXPR_EVALUATION_ERROR,
                                         "QuickJS data requires UTF-8 without NUL");
    if (text.size >= 3u && memcmp(text.data, "\xef\xbb\xbf", 3u) == 0) {
        text.data += 3u;
        text.size -= 3u;
    }
    /* Providers return counted views. JS_ParseJSON requires a sentinel.
     * This buffer also holds normalized text after a syntax mismatch. */
    char *bytes = malloc(text.size + 1u);
    if (bytes == NULL)
        return quickjs_expression_report(diagnostic, SCXML_EXPR_ALLOCATION_FAILED,
                                         "QuickJS data allocation failed");
    memcpy(bytes, text.data, text.size);
    bytes[text.size] = '\0';
    const bool xml = bytes[strspn(bytes, " \r\n\t")] == '<';
    if (xml && dynamic_slot == NULL) {
        free(bytes);
        return quickjs_expression_report(diagnostic, SCXML_EXPR_EVALUATION_ERROR,
                                         "QuickJS XML requires a script-owned data variable");
    }
    if (xml && external && !session->allow_data_xml_dom) {
        free(bytes);
        return quickjs_expression_report(diagnostic, SCXML_EXPR_ACCESS_DENIED,
                                         "QuickJS external XML access denied");
    }
    scxml_quickjs_runtime *runtime = session->quickjs_runtime;
    const scxml_quickjs_compile_options_v1 *options = &session->program->quickjs_options;
    quickjs_conversion conversion;
    quickjs_cmeta_state_scratch staged = {0};
    JSValue result = JS_UNDEFINED;
    bool owns_deadline = false;
    scxml_expr_status status = SCXML_EXPR_EVALUATION_ERROR;
    const char *message = "QuickJS data context creation failed";
    if (quickjs_context_recreate(runtime, NULL, 0u) != SCXML_QUICKJS_OK ||
        !quickjs_conversion_init(&conversion, runtime, session->program))
        goto cleanup;
    owns_deadline = quickjs_deadline_begin(runtime, options->max_eval_milliseconds);
    conversion.bridge.root_fields = values->quickjs_fields;
    if (!quickjs_import_root(&conversion, conversion.root, state) ||
        !quickjs_import_scope(&conversion, scope, &output)) {
        message = "QuickJS data binding environment import failed";
        goto cleanup;
    }
    const size_t before = conversion.properties;
    const scxml_expr_string_view input = {bytes, text.size};
    result = xml ? quickjs_xml_document(&conversion, input, &status)
                 : quickjs_text_value(&conversion, input, bytes, "<scxml-data>", &status);
    JS_FreeValue(conversion.context, conversion.dom_factory);
    if (JS_IsException(result)) {
        message = "QuickJS data parsing failed or exceeded conversion limits";
        goto cleanup;
    }
    if (dynamic_slot != NULL) {
        const size_t parsed_properties = conversion.properties - before;
        status = xml
            ? quickjs_save_snapshot(scope, *dynamic_slot, session->quickjs_dynamic_limit,
                                    DYNAMIC_XML, bytes, text.size, parsed_properties)
            : quickjs_save_data_value(conversion.context, scope, *dynamic_slot,
                                      session->quickjs_dynamic_limit, result, parsed_properties);
    } else {
        /* Native export traverses the parsed value again. Charge it once. */
        conversion.properties = before;
        status = quickjs_stage_field(&conversion, output.typed, result, &staged);
    }
    if (status != SCXML_EXPR_OK) {
        message = "QuickJS data is incompatible or exceeds conversion limits";
        goto cleanup;
    }
    if (quickjs_deadline_expired(runtime)) {
        status = SCXML_EXPR_LIMIT_EXCEEDED;
        message = "QuickJS data transaction deadline exceeded";
        goto cleanup;
    }
    if (staged.live) quickjs_cmeta_state_publish(output.destination, &staged);
cleanup:
    quickjs_cmeta_state_scratch_destroy(&staged);
    free(bytes);
    return quickjs_finish_evaluation(session, owns_deadline, result, status, message, diagnostic);
#endif
}

scxml_expr_status scxml_quickjs_evaluate_expression(
    const char *source, size_t source_size,
    scxml_expr_value_kind expected_kind, bool condition,
    const void *root_object,
    scxml_expr_is_active_fn is_active, void *active_user,
    const scxml_expr_system_values *system_values,
    scxml_expr_external_output output,
    scxml_expr_diagnostic *diagnostic) {
#if !TURBOSCXML_HAS_QUICKJS
    (void)source;
    (void)source_size;
    (void)expected_kind;
    (void)condition;
    (void)root_object;
    (void)is_active;
    (void)active_user;
    (void)system_values;
    (void)output;
    if (diagnostic != NULL) {
        memset(diagnostic, 0, sizeof(*diagnostic));
        diagnostic->status = SCXML_EXPR_EVALUATION_ERROR;
        (void)snprintf(
            diagnostic->message, sizeof(diagnostic->message), "%s",
            "quickjs-sandbox is not available");
    }
    return SCXML_EXPR_EVALUATION_ERROR;
#else
    static const char prefix[] = "(\n";
    static const char suffix[] = "\n)";
    scxml_session_impl *session = system_values != NULL
        ? (scxml_session_impl *)system_values->datamodel_user : NULL;
    const scxml_program_impl *program =
        session != NULL ? session->program : NULL;
    scxml_quickjs_runtime *runtime =
        session != NULL ? session->quickjs_runtime : NULL;
    quickjs_conversion conversion;
    quickjs_cmeta_state_scratch typed = {0};
    quickjs_active_context active;
    JSValue result = JS_UNDEFINED;
    char *wrapped = NULL;
    size_t wrapped_size;
    bool owns_deadline = false;
    char quickjs_diagnostic_text[SCXML_DIAGNOSTIC_CAPACITY] = {0};
    scxml_quickjs_status status;
    scxml_expr_status expression_status = SCXML_EXPR_EVALUATION_ERROR;
    if (source == NULL || source_size == 0u || root_object == NULL ||
        is_active == NULL || system_values == NULL ||
        (output.dynamic_slot != NULL
            ? condition || output.scalar != NULL || output.typed != NULL || output.presence != NULL
            : output.typed != NULL
            ? condition || output.destination == NULL || output.scalar != NULL
            : output.scalar == NULL || output.presence != NULL) ||
        session == NULL || program == NULL || runtime == NULL ||
        !program->quickjs_profile || program->cmeta_root == NULL ||
        system_values->supplemental == NULL ||
        !scxml_scope_view_valid(system_values->supplemental) ||
        source_size > SIZE_MAX - (sizeof(prefix) - 1u) -
                          (sizeof(suffix) - 1u) - 1u)
        return quickjs_expression_report(
            diagnostic, SCXML_EXPR_INVALID_ARGUMENT,
            "invalid QuickJS expression context");
    wrapped_size = sizeof(prefix) - 1u + source_size + sizeof(suffix) - 1u;
    wrapped = (char *)malloc(wrapped_size + 1u);
    if (wrapped == NULL)
        return quickjs_expression_report(
            diagnostic, SCXML_EXPR_ALLOCATION_FAILED,
            "QuickJS expression source allocation failed");
    memcpy(wrapped, prefix, sizeof(prefix) - 1u);
    memcpy(wrapped + sizeof(prefix) - 1u, source, source_size);
    memcpy(wrapped + sizeof(prefix) - 1u + source_size,
           suffix, sizeof(suffix) - 1u);
    wrapped[wrapped_size] = '\0';
    status = quickjs_context_recreate(
        runtime, quickjs_diagnostic_text,
        sizeof(quickjs_diagnostic_text));
    if (status != SCXML_QUICKJS_OK) {
#if defined(TURBOSCXML_QUICKJS_TRACE_FAILURES)
        (void)fprintf(
            stderr,
            "[scxml-quickjs] expression context recreate status=%d deadline=%llu interrupted=%d diagnostic=%s\n",
            (int)status,
            (unsigned long long)runtime->core.deadline_ms,
            runtime->core.interrupted ? 1 : 0,
            quickjs_diagnostic_text);
#endif
        goto cleanup;
    }
    if (!quickjs_conversion_init(&conversion, runtime, program)) {
        quickjs_diagnostic(
            quickjs_diagnostic_text,
            sizeof(quickjs_diagnostic_text),
            "QuickJS CMeta bridge initialization failed");
        goto cleanup;
    }
    active = (quickjs_active_context){session, is_active, active_user};
    owns_deadline = quickjs_deadline_begin(
        runtime, program->quickjs_options.max_eval_milliseconds);
    conversion.bridge.root_fields = system_values->quickjs_fields;
    if (!quickjs_import_environment(
            &conversion, root_object, system_values->supplemental, system_values, &active)) {
        quickjs_diagnostic(
            quickjs_diagnostic_text, sizeof(quickjs_diagnostic_text),
            "QuickJS expression environment import failed");
        goto cleanup;
    }
    result = JS_Eval(
        (JSContext *)runtime->core.context, wrapped, wrapped_size,
        "<scxml-expression>", JS_EVAL_TYPE_GLOBAL);
    if (JS_IsException(result)) {
        status = quickjs_exception(
            runtime, quickjs_diagnostic_text,
            sizeof(quickjs_diagnostic_text));
        result = JS_UNDEFINED;
        expression_status = status == SCXML_QUICKJS_LIMIT_EXCEEDED
            ? SCXML_EXPR_LIMIT_EXCEEDED : SCXML_EXPR_EVALUATION_ERROR;
        goto cleanup;
    }
    const bool clears_field = output.presence != NULL && JS_IsUndefined(result);
    /* Only a condition uses ECMAScript ToBoolean. A typed bool assignment
     * still requires an actual boolean from the expression. */
    if (condition) {
        const int truth = JS_ToBool((JSContext *)runtime->core.context, result);
        if (truth < 0) {
            expression_status = SCXML_EXPR_EVALUATION_ERROR;
            goto cleanup;
        }
        *output.scalar = (scxml_expr_value){
            .kind = SCXML_EXPR_VALUE_BOOL, .data.boolean = truth != 0};
    } else if (output.dynamic_slot != NULL) {
        /* Only the replaced value leaves the scope. Its name, the root and
         * all siblings must still fit alongside the replacement. */
        conversion.properties -= quickjs_snapshot_properties(
            quickjs_snapshot(system_values->supplemental, *output.dynamic_slot));
        expression_status = quickjs_assign_dynamic(
            &conversion, system_values->supplemental, *output.dynamic_slot,
            output.member_path, session->quickjs_dynamic_limit, result, source, source_size);
        if (expression_status != SCXML_EXPR_OK) {
            quickjs_diagnostic(quickjs_diagnostic_text, sizeof(quickjs_diagnostic_text),
                               "QuickJS data assignment failed or exceeded conversion limits");
            goto cleanup;
        }
    } else if (output.typed != NULL && !clears_field) {
        /* Undefined has no native representation. A typed replacement is
         * staged separately so a getter or conversion cannot destroy it. */
        expression_status = quickjs_stage_field(&conversion, output.typed, result, &typed);
        if (expression_status != SCXML_EXPR_OK) {
            quickjs_diagnostic(quickjs_diagnostic_text, sizeof(quickjs_diagnostic_text),
                               "QuickJS field is incompatible or exceeds conversion limits");
            goto cleanup;
        }
    } else if (!clears_field && !quickjs_convert_scalar_result(
            runtime, result, expected_kind, output.scalar)) {
        quickjs_diagnostic(
            quickjs_diagnostic_text, sizeof(quickjs_diagnostic_text),
            "QuickJS expression result is not an exact admitted scalar");
        expression_status = SCXML_EXPR_TYPE_MISMATCH;
        goto cleanup;
    }
    if (quickjs_deadline_expired(runtime)) {
        expression_status = SCXML_EXPR_LIMIT_EXCEEDED;
        quickjs_diagnostic(
            quickjs_diagnostic_text, sizeof(quickjs_diagnostic_text),
            "QuickJS expression transaction deadline exceeded");
        goto cleanup;
    }
    if (typed.live) quickjs_cmeta_state_publish(output.destination, &typed);
    if (output.presence != NULL) output.presence->defined = !clears_field;
    expression_status = SCXML_EXPR_OK;
cleanup:
    quickjs_cmeta_state_scratch_destroy(&typed);
    free(wrapped);
    return quickjs_finish_evaluation(
        session, owns_deadline, result, expression_status,
        quickjs_diagnostic_text[0] != '\0'
            ? quickjs_diagnostic_text : "QuickJS expression evaluation failed", diagnostic);
#endif
}

bool scxml_quickjs_session_runtime_init(
    scxml_session_impl *session, const char **out_error) {
    const scxml_program_impl *program =
        session != NULL ? session->program : NULL;
    scxml_quickjs_runtime *runtime;
    char diagnostic[SCXML_DIAGNOSTIC_CAPACITY] = {0};
    scxml_quickjs_status status;
    if (out_error != NULL) *out_error = NULL;
    if (session == NULL || program == NULL || out_error == NULL ||
        !program->quickjs_profile || session->quickjs_runtime != NULL) {
        if (out_error != NULL)
            *out_error = "invalid QuickJS session runtime context";
        return false;
    }
    runtime = (scxml_quickjs_runtime *)calloc(1u, sizeof(*runtime));
    if (runtime == NULL) {
        *out_error = "QuickJS session runtime allocation failed";
        return false;
    }
    status = scxml_quickjs_runtime_init(
        runtime, &program->quickjs_options,
        diagnostic, sizeof(diagnostic));
    if (status != SCXML_QUICKJS_OK) {
        free(runtime);
        *out_error = status == SCXML_QUICKJS_LIMIT_EXCEEDED
            ? "QuickJS session runtime limit exceeded"
            : "QuickJS session runtime initialization failed";
        return false;
    }
    session->quickjs_runtime = runtime;
    return true;
}

void scxml_quickjs_session_runtime_destroy(scxml_session_impl *session) {
    if (session == NULL || session->quickjs_runtime == NULL) return;
    scxml_quickjs_runtime_destroy(session->quickjs_runtime);
    free(session->quickjs_runtime);
    session->quickjs_runtime = NULL;
}

bool scxml_quickjs_execute_script(
    scxml_session_impl *session,
    const scxml_script_descriptor *script,
    void *state,
    scxml_scope_view *supplemental,
    scxml_expr_is_active_fn is_active, void *active_user,
    const scxml_expr_system_values *system_values,
    const char **out_error) {
    const scxml_program_impl *program =
        session != NULL ? session->program : NULL;
    if (out_error != NULL) *out_error = NULL;
    if (program == NULL || session->quickjs_runtime == NULL ||
        script == NULL || state == NULL || is_active == NULL ||
        system_values == NULL ||
        out_error == NULL || !program->quickjs_profile ||
        program->cmeta_root == NULL ||
        !scxml_scope_view_valid(supplemental) ||
        supplemental->schema != &program->supplemental_scope) {
        if (out_error != NULL) *out_error = "invalid QuickJS execution context";
        return false;
    }
#if !TURBOSCXML_HAS_QUICKJS
    *out_error = "quickjs-sandbox is not available";
    return false;
#else
    {
        scxml_quickjs_runtime *runtime = session->quickjs_runtime;
        quickjs_conversion conversion;
        quickjs_active_context active;
        const cmeta_type_desc *type = program->cmeta_root->storage_type;
        quickjs_cmeta_state_scratch state_scratch = {0};
        void *scope_scratch_allocation = NULL;
        scxml_scope_view scope_scratch = {0};
        const size_t field_bytes =
            program->quickjs_field_count * sizeof(quickjs_cmeta_presence);
        size_t scope_scratch_bytes = 0u;
        size_t snapshot_bytes;
        size_t scope_align;
        uintptr_t scope_address;
        uintptr_t scope_aligned;
        bool owns_deadline = false;
        char diagnostic[SCXML_DIAGNOSTIC_CAPACITY] = {0};
        scxml_quickjs_status status;
        status = quickjs_context_recreate(
            runtime, diagnostic, sizeof(diagnostic));
        if (status != SCXML_QUICKJS_OK) {
#if defined(TURBOSCXML_QUICKJS_TRACE_FAILURES)
            (void)fprintf(
                stderr,
                "[scxml-quickjs] script context recreate status=%d deadline=%llu interrupted=%d diagnostic=%s\n",
                (int)status,
                (unsigned long long)runtime->core.deadline_ms,
                runtime->core.interrupted ? 1 : 0,
                diagnostic);
#endif
            *out_error = "QuickJS working context initialization failed";
            goto cleanup;
        }
        if (!quickjs_conversion_init(&conversion, runtime, program)) {
            *out_error =
                "QuickJS CMeta bridge initialization failed";
            goto cleanup;
        }
        active = (quickjs_active_context){session, is_active, active_user};
        owns_deadline = quickjs_deadline_begin(
            runtime, program->quickjs_options.max_eval_milliseconds);
        scope_align = supplemental->schema->storage_align;
        if (type == NULL || type->size == 0u ||
            scope_align == 0u ||
            (scope_align & (scope_align - 1u)) != 0u ||
            supplemental->schema->storage_size > SIZE_MAX - (scope_align - 1u) ||
            supplemental->schema->storage_size + (scope_align - 1u) >
                SIZE_MAX - supplemental->schema->slot_count ||
            type->size > SIZE_MAX - supplemental->schema->storage_size ||
            type->size + supplemental->schema->storage_size >
                SIZE_MAX - (scope_align - 1u) -
                    supplemental->schema->slot_count) {
            *out_error = "QuickJS snapshot shape is invalid";
            goto cleanup;
        }
        scope_scratch_bytes = supplemental->schema->storage_size +
                              (scope_align - 1u) +
                              supplemental->schema->slot_count;
        snapshot_bytes = type->size + scope_scratch_bytes;
        if (snapshot_bytes > program->quickjs_options.max_snapshot_bytes ||
            field_bytes > program->quickjs_options.max_snapshot_bytes - snapshot_bytes) {
            *out_error = "QuickJS snapshot limit exceeded";
            goto cleanup;
        }
        scope_scratch.schema = supplemental->schema;
        if (scope_scratch_bytes + field_bytes != 0u) {
            scope_scratch_allocation = calloc(1u, scope_scratch_bytes + field_bytes);
            if (scope_scratch_allocation == NULL) {
                *out_error = "QuickJS scope scratch allocation failed";
                goto cleanup;
            }
            if (field_bytes != 0u) {
                conversion.bridge.root_fields = scope_scratch_allocation;
                memcpy(conversion.bridge.root_fields, system_values->quickjs_fields, field_bytes);
            }
            scope_address = (uintptr_t)((unsigned char *)scope_scratch_allocation + field_bytes);
            if (scope_address > UINTPTR_MAX - (scope_align - 1u)) {
                *out_error = "QuickJS scope scratch address overflow";
                goto cleanup;
            }
            scope_aligned = (scope_address + scope_align - 1u) &
                            ~((uintptr_t)scope_align - 1u);
            scope_scratch.storage = (unsigned char *)scope_aligned;
            scope_scratch.bound = scope_scratch.storage +
                                  supplemental->schema->storage_size;
            if (!scxml_scope_view_copy(&scope_scratch, supplemental)) {
                *out_error = "QuickJS scope snapshot failed";
                goto cleanup;
            }
        }
        if (!quickjs_import_environment(
                &conversion, state, supplemental, system_values, &active)) {
            *out_error = "QuickJS CMeta import failed";
            goto cleanup;
        }
        status = scxml_quickjs_runtime_eval(
            runtime, script->source, script->source_size,
            script->root ? "<scxml-root-script>" : "<scxml-script>",
            program->quickjs_options.max_eval_milliseconds,
            diagnostic, sizeof(diagnostic));
        if (status != SCXML_QUICKJS_OK) {
            *out_error = status == SCXML_QUICKJS_LIMIT_EXCEEDED
                ? "QuickJS script limit exceeded" : "QuickJS script exception";
            goto cleanup;
        }
        if (!quickjs_cmeta_state_snapshot(
                &state_scratch,
                program->cmeta_root, NULL,
                state,
                program->quickjs_options.max_snapshot_bytes -
                    scope_scratch_bytes - field_bytes)) {
            *out_error = "QuickJS state snapshot failed";
            goto cleanup;
        }
        conversion.properties = 0u;
        if (!quickjs_export_root(
                &conversion, program->cmeta_root, state_scratch.value) ||
            !quickjs_export_scope(&conversion, &scope_scratch,
                session->quickjs_dynamic_limit, script->source, script->source_size)) {
            *out_error = "QuickJS CMeta export failed";
            goto cleanup;
        }
        if (quickjs_deadline_expired(runtime)) {
            *out_error = "QuickJS script transaction deadline exceeded";
            goto cleanup;
        }
        if (!scxml_scope_view_move_replace(
                supplemental, &scope_scratch)) {
            *out_error = "QuickJS scope publication failed";
            goto cleanup;
        }
        quickjs_cmeta_state_publish(state, &state_scratch);
        if (field_bytes != 0u)
            memcpy(system_values->quickjs_fields, conversion.bridge.root_fields, field_bytes);
cleanup:
        if (runtime->core.interrupted && *out_error != NULL)
            *out_error = "QuickJS script transaction deadline exceeded";
        quickjs_deadline_end(runtime, owns_deadline);
        if (runtime->core.context != NULL) {
            JS_SetContextOpaque((JSContext *)runtime->core.context, NULL);
            quickjs_context_destroy(runtime);
        }
        scxml_scope_view_clear(&scope_scratch);
        free(scope_scratch_allocation);
        quickjs_cmeta_state_scratch_destroy(&state_scratch);
        if (*out_error != NULL) {
#if defined(TURBOSCXML_QUICKJS_TRACE_FAILURES)
            (void)fprintf(
                stderr, "[scxml-quickjs] %s\n", *out_error);
#endif
            scxml_quickjs_runtime_destroy(runtime);
            if (scxml_quickjs_runtime_init(
                    runtime, &program->quickjs_options,
                    NULL, 0u) != SCXML_QUICKJS_OK)
                *out_error = "QuickJS session runtime recovery failed";
        }
        return *out_error == NULL;
    }
#endif
}

scxml_quickjs_compile_options_v1
scxml_quickjs_default_compile_options_impl(const cmeta_data_desc *root) {
    const scxml_cmeta_compile_options_v4 cmeta =
        scxml_cmeta_default_compile_options_v4(root);
    const scxml_quickjs_compile_options_v1 options = {
        .abi_version = SCXML_QUICKJS_COMPILE_OPTIONS_ABI_V1,
        .struct_size = sizeof(scxml_quickjs_compile_options_v1),
        .root = root,
        .max_source_bytes = cmeta.max_source_bytes,
        .max_instructions = cmeta.max_instructions,
        .max_operands = cmeta.max_operands,
        .max_expression_depth = cmeta.max_expression_depth,
        .max_path_depth = cmeta.max_path_depth,
        .max_literal_bytes = cmeta.max_literal_bytes,
        .max_string_bytes = cmeta.max_string_bytes,
        .max_iterations = cmeta.max_iterations,
        .max_script_variables = SCXML_QUICKJS_DEFAULT_MAX_SCRIPT_VARIABLES,
        .max_heap_bytes = SCXML_QUICKJS_DEFAULT_HEAP_BYTES,
        .max_stack_bytes = SCXML_QUICKJS_DEFAULT_STACK_BYTES,
        .max_eval_milliseconds = SCXML_QUICKJS_DEFAULT_EVAL_MILLISECONDS,
        .max_conversion_depth = SCXML_QUICKJS_DEFAULT_MAX_CONVERSION_DEPTH,
        .max_properties = SCXML_QUICKJS_DEFAULT_MAX_PROPERTIES,
        .max_array_items = SCXML_QUICKJS_DEFAULT_MAX_ARRAY_ITEMS,
        .max_snapshot_bytes = SCXML_QUICKJS_DEFAULT_MAX_SNAPSHOT_BYTES
    };
    return options;
}

scxml_status scxml_quickjs_compile(
    scxml_program *out, const char *input, size_t input_size,
    const scxml_limits *limits,
    const scxml_quickjs_compile_options_v1 *options,
    scxml_diagnostic *diagnostic) {
    (void)limits;
    if (out == NULL || out->impl != NULL || input == NULL || input_size == 0u ||
        options == NULL ||
        options->abi_version != SCXML_QUICKJS_COMPILE_OPTIONS_ABI_V1 ||
        !scxml_quickjs_limits_valid(options)) {
        return quickjs_fail(
            diagnostic, SCXML_INVALID_ARGUMENT,
            "QuickJS compile options and CMeta root must be valid");
    }
#if !TURBOSCXML_HAS_QUICKJS
    return quickjs_fail(
        diagnostic, SCXML_UNSUPPORTED_FEATURE,
        "TurboSCXML was built without quickjs-sandbox support");
#else
    return scxml_program_compile_quickjs_model(
        out, input, input_size, limits, options, diagnostic);
#endif
}

bool scxml_quickjs_text_adapter_valid(const scxml_text_resource_adapter_v1 *adapter) {
    return adapter != NULL &&
        adapter->abi_version == SCXML_TEXT_RESOURCE_ADAPTER_ABI_V1 &&
        adapter->struct_size >= sizeof(*adapter) &&
        adapter->open != NULL && adapter->close != NULL;
}
