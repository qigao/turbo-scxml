#include <voicexml/cmeta.h>

#include "voicexml_cmeta_internal.h"
#include "voicexml_allocator.h"

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <core/tstr.h>

#define VXML_NAMESPACE "http://www.w3.org/2001/vxml"

typedef uint8_t vxml_cmeta_transfer_result_storage;

static const cmeta_type_traits transfer_result_traits = {
    .flags = CMETA_TRAIT_TRIVIAL_COPY | CMETA_TRAIT_TRIVIAL_DESTROY
};

static const cmeta_type_identity transfer_result_identity =
    CMETA_TYPE_ID_ATOM_INIT("qigao.turboscxml.voicexml.transfer.result");

static const cmeta_type_desc transfer_result_type = {
    .name = "vxml_cmeta_transfer_result_storage",
    .size = sizeof(vxml_cmeta_transfer_result_storage),
    .align = _Alignof(vxml_cmeta_transfer_result_storage),
    .kind = CMETA_T_OBJECT,
    .traits = &transfer_result_traits,
    .identity = &transfer_result_identity
};

static const cmeta_data_buffer_shape transfer_result_shape = {
    .ownership = CMETA_DATA_BUFFER_OWNED
};

bool vxml_cmeta_transfer_result_name(
    vxml_cmeta_transfer_result result,
    vxml_cmeta_name_view *out) {
    const char *name = NULL;
    size_t size = 0u;
    if (out == NULL) return false;
    *out = (vxml_cmeta_name_view){0};
    switch (result) {
    case VXML_CMETA_TRANSFER_RESULT_NEAR_END_DISCONNECT:
        name = "near_end_disconnect";
        size = sizeof("near_end_disconnect") - 1u;
        break;
    case VXML_CMETA_TRANSFER_RESULT_BUSY:
        name = "busy";
        size = sizeof("busy") - 1u;
        break;
    case VXML_CMETA_TRANSFER_RESULT_NETWORK_BUSY:
        name = "network_busy";
        size = sizeof("network_busy") - 1u;
        break;
    case VXML_CMETA_TRANSFER_RESULT_NOANSWER:
        name = "noanswer";
        size = sizeof("noanswer") - 1u;
        break;
    case VXML_CMETA_TRANSFER_RESULT_MAXTIME_DISCONNECT:
        name = "maxtime_disconnect";
        size = sizeof("maxtime_disconnect") - 1u;
        break;
    case VXML_CMETA_TRANSFER_RESULT_NETWORK_DISCONNECT:
        name = "network_disconnect";
        size = sizeof("network_disconnect") - 1u;
        break;
    case VXML_CMETA_TRANSFER_RESULT_FAR_END_DISCONNECT:
        name = "far_end_disconnect";
        size = sizeof("far_end_disconnect") - 1u;
        break;
    case VXML_CMETA_TRANSFER_RESULT_UNKNOWN:
        name = "unknown";
        size = sizeof("unknown") - 1u;
        break;
    default:
        return false;
    }
    *out = (vxml_cmeta_name_view){name, size};
    return true;
}

static bool transfer_result_is_zero(const void *object) {
    return object != NULL &&
        *(const vxml_cmeta_transfer_result_storage *)object == 0u;
}

static cmeta_status transfer_result_assign(
    void *object, const unsigned char *data,
    size_t size, size_t max_bytes) {
    vxml_cmeta_transfer_result result;
    if (object == NULL || (size != 0u && data == NULL))
        return CMETA_INVALID_ARGUMENT;
    if (size > max_bytes)
        return CMETA_CAPACITY_EXCEEDED;
    for (result = VXML_CMETA_TRANSFER_RESULT_NEAR_END_DISCONNECT;
         result <= VXML_CMETA_TRANSFER_RESULT_UNKNOWN;
         result = (vxml_cmeta_transfer_result)((unsigned)result + 1u)) {
        vxml_cmeta_name_view name = {0};
        if (vxml_cmeta_transfer_result_name(result, &name) &&
            name.size == size &&
            memcmp(name.data, data, size) == 0) {
            *(vxml_cmeta_transfer_result_storage *)object =
                (vxml_cmeta_transfer_result_storage)result;
            return CMETA_OK;
        }
    }
    return CMETA_INVALID_ARGUMENT;
}

static void transfer_result_restore_zero(void *object) {
    if (object != NULL)
        *(vxml_cmeta_transfer_result_storage *)object = 0u;
}

static cmeta_status transfer_result_read(
    const void *object,
    const unsigned char **out_data,
    size_t *out_size) {
    vxml_cmeta_name_view name = {0};
    const vxml_cmeta_transfer_result_storage value =
        object != NULL
            ? *(const vxml_cmeta_transfer_result_storage *)object
            : 0u;
    if (object == NULL || out_data == NULL || out_size == NULL)
        return CMETA_INVALID_ARGUMENT;
    *out_data = NULL;
    *out_size = 0u;
    if (value == 0u)
        return CMETA_OK;
    if (!vxml_cmeta_transfer_result_name(
            (vxml_cmeta_transfer_result)value, &name))
        return CMETA_CALLBACK_ERROR;
    *out_data = (const unsigned char *)name.data;
    *out_size = name.size;
    return CMETA_OK;
}

static cmeta_status transfer_result_init_zero(void *object) {
    if (object == NULL) return CMETA_INVALID_ARGUMENT;
    transfer_result_restore_zero(object);
    return CMETA_OK;
}

static void transfer_result_move(void *destination, void *source) {
    if (destination == NULL || source == NULL) return;
    *(vxml_cmeta_transfer_result_storage *)destination =
        *(vxml_cmeta_transfer_result_storage *)source;
    *(vxml_cmeta_transfer_result_storage *)source = 0u;
}

static const cmeta_data_buffer_ops transfer_result_buffer_ops = {
    .struct_size = sizeof(cmeta_data_buffer_ops),
    .abi_version = CMETA_DATA_BUFFER_OPS_ABI_VERSION,
    .storage_type = &transfer_result_type,
    .ownership = CMETA_DATA_BUFFER_OWNED,
    .is_zero = transfer_result_is_zero,
    .assign = transfer_result_assign,
    .restore_zero = transfer_result_restore_zero,
    .read = transfer_result_read,
    .init_zero = transfer_result_init_zero,
    .move = transfer_result_move
};

const cmeta_data_desc vxml_cmeta_transfer_result_data = {
    .struct_size = sizeof(cmeta_data_desc),
    .abi_version = CMETA_DATA_DESC_ABI_VERSION,
    .stable_id = "qigao.turboscxml.voicexml.transfer.result.data",
    .display_name = "VoiceXML transfer result",
    .kind = CMETA_DATA_STRING,
    .storage_type = &transfer_result_type,
    .shape = &transfer_result_shape,
    .buffer_ops = &transfer_result_buffer_ops
};

static bool cmeta_root_supported(const cmeta_data_desc *root) {
    const cmeta_data_struct_shape *shape;
    const cmeta_type_traits *traits;
    size_t index;

    if (!cmeta_data_desc_valid(root) || root->kind != CMETA_DATA_STRUCT ||
        root->storage_type == NULL || root->shape == NULL)
        return false;
    shape = (const cmeta_data_struct_shape *)root->shape;
    if (shape->layout == NULL || shape->field_count != shape->layout->field_count ||
        (shape->field_count != 0u && shape->fields == NULL) ||
        shape->layout->size != root->storage_type->size ||
        shape->layout->align != root->storage_type->align)
        return false;
    traits = root->storage_type->traits;
    if (traits == NULL ||
        ((traits->flags & (CMETA_TRAIT_TRIVIAL_COPY |
                           CMETA_TRAIT_TRIVIAL_DESTROY)) !=
         (CMETA_TRAIT_TRIVIAL_COPY | CMETA_TRAIT_TRIVIAL_DESTROY) &&
         cmeta_type_require_traits(root->storage_type,
             CMETA_TRAIT_COPY | CMETA_TRAIT_MOVE | CMETA_TRAIT_DESTROY) !=
             CMETA_OK))
        return false;
    for (index = 0u; index < shape->field_count; ++index) {
        const cmeta_data_field_desc *field = &shape->fields[index];
        const cmeta_field_desc *layout_field =
            cmeta_struct_field(shape->layout, index);
        if (field->stable_id == NULL || field->name == NULL ||
            !cmeta_data_desc_valid(field->value) || layout_field == NULL ||
            layout_field->type == NULL || field->value->storage_type == NULL ||
            strcmp(field->name, layout_field->name) != 0 ||
            field->offset != layout_field->offset ||
            layout_field->offset > root->storage_type->size ||
            layout_field->size >
                root->storage_type->size - layout_field->offset ||
            !cmeta_type_equal(layout_field->type, field->value->storage_type) ||
            layout_field->size != field->value->storage_type->size ||
            layout_field->align != field->value->storage_type->align)
            return false;
    }
    return true;
}

static bool compile_options_valid(const vxml_cmeta_compile_options_v1 *options) {
    const size_t v1_prefix_size =
        offsetof(vxml_cmeta_compile_options_v1, max_conditional_depth) +
        sizeof(options->max_conditional_depth);
    size_t index;
    if (options == NULL ||
        options->abi_version != VXML_CMETA_COMPILE_OPTIONS_ABI_V1 ||
        options->struct_size < v1_prefix_size ||
        !cmeta_root_supported(options->root) ||
        options->semantic_data_count >
            SIZE_MAX / sizeof(*options->semantic_data) ||
        ((options->semantic_data == NULL) != (options->semantic_data_count == 0u)) ||
        options->max_expression_bytes == 0u ||
        options->max_expression_instructions == 0u ||
        options->max_expression_operands == 0u ||
        options->max_expression_depth == 0u || options->max_path_depth == 0u ||
        options->max_literal_bytes == 0u || options->max_string_bytes == 0u ||
        options->max_scope_slots == 0u || options->max_scope_storage_bytes == 0u ||
        options->max_conditional_depth == 0u)
        return false;
    for (index = 0u; index < options->semantic_data_count; ++index) {
        size_t prior;
        const cmeta_data_desc *descriptor = options->semantic_data[index];
        if (!cmeta_data_desc_valid(descriptor) || descriptor->storage_type == NULL)
            return false;
        for (prior = 0u; prior < index; ++prior) {
            const cmeta_data_desc *previous = options->semantic_data[prior];
            if (cmeta_type_equal(descriptor->storage_type, previous->storage_type))
                return false;
        }
    }
    return true;
}

static bool cmeta_decode_utf8(
    const char *data, size_t size, size_t *cursor, uint32_t *out_codepoint) {
    const size_t start = *cursor;
    const unsigned char lead = (unsigned char)data[start];
    size_t width;
    size_t index;
    uint32_t value;
    if (lead <= 0x7fu) {
        *out_codepoint = lead;
        *cursor = start + 1u;
        return true;
    }
    if (lead >= 0xc2u && lead <= 0xdfu) {
        width = 2u;
        value = lead & 0x1fu;
    } else if (lead >= 0xe0u && lead <= 0xefu) {
        width = 3u;
        value = lead & 0x0fu;
    } else if (lead >= 0xf0u && lead <= 0xf4u) {
        width = 4u;
        value = lead & 0x07u;
    } else {
        return false;
    }
    if (width > size - start) return false;
    for (index = 1u; index < width; ++index) {
        const unsigned char continuation = (unsigned char)data[start + index];
        if ((continuation & 0xc0u) != 0x80u) return false;
        value = (value << 6u) | (continuation & 0x3fu);
    }
    if ((width == 3u && value < 0x800u) ||
        (width == 4u && value < 0x10000u) ||
        (value >= 0xd800u && value <= 0xdfffu) || value > 0x10ffffu)
        return false;
    *out_codepoint = value;
    *cursor = start + width;
    return true;
}

static bool cmeta_xml_character(uint32_t codepoint) {
    return codepoint == 0x9u || codepoint == 0xau || codepoint == 0xdu ||
           (codepoint >= 0x20u && codepoint <= 0xd7ffu) ||
           (codepoint >= 0xe000u && codepoint <= 0xfffdu) ||
           (codepoint >= 0x10000u && codepoint <= 0x10ffffu);
}

static bool cmeta_ncname_start(uint32_t codepoint) {
    return codepoint == '_' || (codepoint >= 'A' && codepoint <= 'Z') ||
           (codepoint >= 'a' && codepoint <= 'z') ||
           (codepoint >= 0xc0u && codepoint <= 0xd6u) ||
           (codepoint >= 0xd8u && codepoint <= 0xf6u) ||
           (codepoint >= 0xf8u && codepoint <= 0x2ffu) ||
           (codepoint >= 0x370u && codepoint <= 0x37du) ||
           (codepoint >= 0x37fu && codepoint <= 0x1fffu) ||
           (codepoint >= 0x200cu && codepoint <= 0x200du) ||
           (codepoint >= 0x2070u && codepoint <= 0x218fu) ||
           (codepoint >= 0x2c00u && codepoint <= 0x2fefu) ||
           (codepoint >= 0x3001u && codepoint <= 0xd7ffu) ||
           (codepoint >= 0xf900u && codepoint <= 0xfdcfu) ||
           (codepoint >= 0xfdf0u && codepoint <= 0xfffdu) ||
           (codepoint >= 0x10000u && codepoint <= 0xeffffu);
}

static bool cmeta_ncname_continue(uint32_t codepoint) {
    return cmeta_ncname_start(codepoint) || codepoint == '-' ||
           codepoint == '.' || (codepoint >= '0' && codepoint <= '9') ||
           codepoint == 0xb7u ||
           (codepoint >= 0x300u && codepoint <= 0x36fu) ||
           (codepoint >= 0x203fu && codepoint <= 0x2040u);
}

static bool cmeta_is_ncname(salts_xml_string_view name) {
    size_t cursor = 0u;
    uint32_t codepoint;
    if (name.data == NULL || name.size == 0u ||
        !cmeta_decode_utf8(name.data, name.size, &cursor, &codepoint) ||
        !cmeta_ncname_start(codepoint))
        return false;
    while (cursor < name.size) {
        if (!cmeta_decode_utf8(
                name.data, name.size, &cursor, &codepoint) ||
            !cmeta_ncname_continue(codepoint))
            return false;
    }
    return true;
}

static bool cmeta_append_utf8(
    char *output, size_t capacity, size_t *size, uint32_t codepoint) {
    const size_t required = codepoint <= 0x7fu ? 1u
        : codepoint <= 0x7ffu ? 2u : codepoint <= 0xffffu ? 3u : 4u;
    if (!cmeta_xml_character(codepoint) || *size > SIZE_MAX - required)
        return false;
    if (output != NULL && (*size > capacity || required > capacity - *size))
        return false;
    if (output == NULL) {
        *size += required;
    } else if (required == 1u) {
        output[(*size)++] = (char)codepoint;
    } else if (required == 2u) {
        output[(*size)++] = (char)(0xc0u | (codepoint >> 6u));
        output[(*size)++] = (char)(0x80u | (codepoint & 0x3fu));
    } else if (required == 3u) {
        output[(*size)++] = (char)(0xe0u | (codepoint >> 12u));
        output[(*size)++] = (char)(0x80u | ((codepoint >> 6u) & 0x3fu));
        output[(*size)++] = (char)(0x80u | (codepoint & 0x3fu));
    } else {
        output[(*size)++] = (char)(0xf0u | (codepoint >> 18u));
        output[(*size)++] = (char)(0x80u | ((codepoint >> 12u) & 0x3fu));
        output[(*size)++] = (char)(0x80u | ((codepoint >> 6u) & 0x3fu));
        output[(*size)++] = (char)(0x80u | (codepoint & 0x3fu));
    }
    return true;
}

static bool cmeta_decode_reference(
    salts_xml_string_view input, size_t *cursor, uint32_t *out_codepoint) {
    const size_t start = *cursor;
    size_t consumed = 0u;
    uint32_t codepoint = 0u;
    if (input.size - start >= 4u &&
        memcmp(input.data + start, "&lt;", 4u) == 0) {
        codepoint = '<'; consumed = 4u;
    } else if (input.size - start >= 4u &&
               memcmp(input.data + start, "&gt;", 4u) == 0) {
        codepoint = '>'; consumed = 4u;
    } else if (input.size - start >= 5u &&
               memcmp(input.data + start, "&amp;", 5u) == 0) {
        codepoint = '&'; consumed = 5u;
    } else if (input.size - start >= 6u &&
               memcmp(input.data + start, "&quot;", 6u) == 0) {
        codepoint = '"'; consumed = 6u;
    } else if (input.size - start >= 6u &&
               memcmp(input.data + start, "&apos;", 6u) == 0) {
        codepoint = '\''; consumed = 6u;
    }
    if (consumed != 0u) {
        *cursor = start + consumed;
        *out_codepoint = codepoint;
        return true;
    }
    if (input.size - start >= 4u && input.data[start + 1u] == '#') {
        const bool hexadecimal = start + 2u < input.size &&
            (input.data[start + 2u] == 'x' || input.data[start + 2u] == 'X');
        const uint32_t base = hexadecimal ? 16u : 10u;
        size_t end = start + (hexadecimal ? 3u : 2u);
        bool has_digit = false;
        while (end < input.size && input.data[end] != ';') {
            const unsigned char ch = (unsigned char)input.data[end];
            uint32_t digit;
            if (ch >= '0' && ch <= '9') digit = ch - '0';
            else if (hexadecimal && ch >= 'a' && ch <= 'f')
                digit = 10u + ch - 'a';
            else if (hexadecimal && ch >= 'A' && ch <= 'F')
                digit = 10u + ch - 'A';
            else return false;
            if (codepoint > (0x10ffffu - digit) / base) return false;
            codepoint = codepoint * base + digit;
            has_digit = true;
            ++end;
        }
        if (!has_digit || end >= input.size || input.data[end] != ';' ||
            !cmeta_xml_character(codepoint))
            return false;
        *cursor = end + 1u;
        *out_codepoint = codepoint;
        return true;
    }
    return false;
}

static bool cmeta_next_decoded_codepoint(
    salts_xml_string_view input, size_t *cursor, uint32_t *out_codepoint) {
    if (*cursor >= input.size) return false;
    if (input.data[*cursor] == '&')
        return cmeta_decode_reference(input, cursor, out_codepoint);
    return cmeta_decode_utf8(
               input.data, input.size, cursor, out_codepoint) &&
        cmeta_xml_character(*out_codepoint);
}

static bool cmeta_decode_entities(
    salts_xml_string_view input, char *output, size_t capacity,
    size_t *out_size) {
    size_t cursor = 0u;
    size_t decoded_size = 0u;
    while (cursor < input.size) {
        uint32_t codepoint;
        if (!cmeta_next_decoded_codepoint(input, &cursor, &codepoint) ||
            !cmeta_append_utf8(output, capacity, &decoded_size, codepoint))
            return false;
    }
    *out_size = decoded_size;
    return true;
}

static bool cmeta_decoded_equal(
    salts_xml_string_view input, const char *expected) {
    size_t cursor = 0u;
    size_t expected_index = 0u;
    while (cursor < input.size) {
        uint32_t codepoint;
        if (!cmeta_next_decoded_codepoint(input, &cursor, &codepoint) ||
            codepoint > 0x7fu || expected[expected_index] == '\0' ||
            codepoint != (unsigned char)expected[expected_index++])
            return false;
    }
    return expected[expected_index] == '\0';
}

static bool cmeta_decoded_views_equal(
    salts_xml_string_view left, salts_xml_string_view right) {
    size_t left_cursor = 0u;
    size_t right_cursor = 0u;
    while (left_cursor < left.size && right_cursor < right.size) {
        uint32_t left_codepoint;
        uint32_t right_codepoint;
        if (!cmeta_next_decoded_codepoint(
                left, &left_cursor, &left_codepoint) ||
            !cmeta_next_decoded_codepoint(
                right, &right_cursor, &right_codepoint) ||
            left_codepoint != right_codepoint)
            return false;
    }
    return left_cursor == left.size && right_cursor == right.size;
}

static bool raw_view_equal(salts_xml_string_view view, const char *text) {
    const size_t text_size = text != NULL ? strlen(text) : 0u;
    return view.data != NULL && view.size == text_size &&
        memcmp(view.data, text, text_size) == 0;
}

static vxml_status map_cmeta_xml_status(salts_xml_status status) {
    switch (status) {
        case SALTS_XML_OK: return VXML_OK;
        case SALTS_XML_INVALID_ARGUMENT: return VXML_INVALID_ARGUMENT;
        case SALTS_XML_LIMIT_EXCEEDED: return VXML_LIMIT_EXCEEDED;
        case SALTS_XML_ALLOCATION_FAILED: return VXML_ALLOCATION_FAILED;
        case SALTS_XML_UNSUPPORTED: return VXML_UNSUPPORTED_FEATURE;
        case SALTS_XML_EMBEDDED_NUL:
        case SALTS_XML_MALFORMED: return VXML_XML_ERROR;
    }
    return VXML_XML_ERROR;
}

static vxml_status admit_cmeta_datamodel(
    const char *bytes, size_t size, const vxml_limits *limits,
    vxml_diagnostic *diagnostic) {
    const salts_xml_limits *xml_limits = limits != NULL ? &limits->xml : NULL;
    salts_xml_document document = {0};
    salts_xml_diagnostic xml_diagnostic = {0};
    salts_xml_node root;
    size_t index;
    salts_xml_status xml_status = salts_xml_parse(
        &document, bytes, size, xml_limits, &xml_diagnostic);
    if (xml_status != SALTS_XML_OK) {
        const vxml_status status = map_cmeta_xml_status(xml_status);
        if (diagnostic != NULL) {
            diagnostic->status = status;
            diagnostic->location = xml_diagnostic.location;
            (void)snprintf(diagnostic->message, sizeof(diagnostic->message),
                           "%s", xml_diagnostic.message);
        }
        return status;
    }
    root = salts_xml_document_root(&document);
    for (index = 0u; index < salts_xml_node_attribute_count(root); ++index) {
        const salts_xml_attribute attribute =
            salts_xml_node_attribute_at(root, index);
        const salts_xml_string_view value =
            salts_xml_attribute_value(attribute);
        if (salts_xml_attribute_namespace_uri(attribute).size == 0u &&
            raw_view_equal(
                salts_xml_attribute_local_name(attribute), "datamodel") &&
            cmeta_decoded_equal(value, "cmeta")) {
            salts_xml_document_destroy(&document);
            return VXML_OK;
        }
    }
    if (diagnostic != NULL) {
        diagnostic->status = VXML_INVALID_CONTRACT;
        diagnostic->location = salts_xml_node_location(root);
        (void)snprintf(diagnostic->message, sizeof(diagnostic->message),
                       "%s", "CMeta compilation requires datamodel=cmeta");
    }
    salts_xml_document_destroy(&document);
    return VXML_INVALID_CONTRACT;
}

typedef struct cmeta_program_measurement {
    size_t external_data_count;
    size_t form_count;
    size_t menu_count;
    size_t menu_choice_count;
    size_t menu_speech_policy_count;
    size_t menu_grammar_count;
    size_t field_count;
    size_t initial_count;
    size_t subdialog_count;
    size_t subdialog_param_count;
    size_t record_count;
    size_t transfer_count;
    size_t form_item_count;
    size_t prompt_count;
    size_t prompt_segment_count;
    size_t prompt_mark_expr_count;
    size_t prompt_foreach_count;
    size_t prompt_fallback_count;
    bool version_21;
    bool scripts_enabled;
    size_t script_initializer_count;
    size_t filled_count;
    size_t filled_target_count;
    size_t event_handler_count;
    size_t block_count;
    size_t scope_count;
    size_t declaration_count;
    size_t initializer_count;
    size_t action_count;
    size_t submit_count;
    size_t branch_count;
    size_t expression_count;
    size_t location_count;
    size_t exit_count;
    size_t name_bytes;
} cmeta_program_measurement;

static vxml_status cmeta_program_fail(
    vxml_diagnostic *diagnostic, vxml_status status,
    salts_xml_location location, const char *message) {
    if (diagnostic != NULL) {
        diagnostic->status = status;
        diagnostic->location = location;
        (void)snprintf(diagnostic->message, sizeof(diagnostic->message),
                       "%s", message != NULL ? message : "VoiceXML error");
    }
    return status;
}

static salts_xml_attribute cmeta_attribute(
    salts_xml_node node, const char *name) {
    size_t index;
    for (index = 0u; index < salts_xml_node_attribute_count(node); ++index) {
        const salts_xml_attribute attribute =
            salts_xml_node_attribute_at(node, index);
        if (salts_xml_attribute_namespace_uri(attribute).size == 0u &&
            raw_view_equal(salts_xml_attribute_local_name(attribute), name))
            return attribute;
    }
    return (salts_xml_attribute){0};
}

static bool cmeta_node_ignorable(salts_xml_node node);

static vxml_status cmeta_validate_attributes(
    salts_xml_node node, const char *const *allowed, size_t allowed_count,
    vxml_diagnostic *diagnostic) {
    size_t index;
    for (index = 0u; index < salts_xml_node_attribute_count(node); ++index) {
        const salts_xml_attribute attribute =
            salts_xml_node_attribute_at(node, index);
        const salts_xml_string_view local =
            salts_xml_attribute_local_name(attribute);
        size_t allowed_index;
        bool matched = false;
        if (salts_xml_attribute_namespace_uri(attribute).size == 0u) {
            for (allowed_index = 0u; allowed_index < allowed_count;
                 ++allowed_index) {
                if (raw_view_equal(local, allowed[allowed_index])) {
                    matched = true;
                    break;
                }
            }
        }
        if (!matched)
            return cmeta_program_fail(
                diagnostic, VXML_UNSUPPORTED_FEATURE,
                salts_xml_attribute_location(attribute),
                "unsupported VoiceXML attribute");
    }
    return VXML_OK;
}

static vxml_status cmeta_validate_empty_element(
    salts_xml_node node, vxml_diagnostic *diagnostic) {
    size_t index;
    for (index = 0u; index < salts_xml_node_child_count(node); ++index) {
        const salts_xml_node child = salts_xml_node_child_at(node, index);
        if (!cmeta_node_ignorable(child))
            return cmeta_program_fail(
                diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_node_location(child),
                "VoiceXML executable leaf element must be empty");
    }
    return VXML_OK;
}

static vxml_status cmeta_validate_variable_element(
    salts_xml_node node, vxml_diagnostic *diagnostic) {
    static const char *const allowed[] = {"name", "expr"};
    const vxml_status status = cmeta_validate_attributes(
        node, allowed, 2u, diagnostic);
    if (status != VXML_OK) return status;
    return cmeta_validate_empty_element(node, diagnostic);
}

static bool cmeta_node_named(salts_xml_node node, const char *name) {
    const salts_xml_string_view uri = salts_xml_node_namespace_uri(node);
    return salts_xml_node_type(node) == SALTS_XML_ELEMENT &&
        raw_view_equal(salts_xml_node_local_name(node), name) &&
        cmeta_decoded_equal(uri, VXML_NAMESPACE);
}

static bool cmeta_static_ssml_name(salts_xml_node node) {
    static const char *const names[] = {
        "break", "emphasis", "p", "phoneme", "prosody",
        "say-as", "s", "sub", "voice"};
    const salts_xml_string_view uri = salts_xml_node_namespace_uri(node);
    const salts_xml_string_view local = salts_xml_node_local_name(node);
    size_t index;
    if (salts_xml_node_type(node) != SALTS_XML_ELEMENT ||
        (!cmeta_decoded_equal(uri, VXML_NAMESPACE) &&
         !cmeta_decoded_equal(
             uri, "http://www.w3.org/2001/10/synthesis")))
        return false;
    for (index = 0u; index < sizeof(names) / sizeof(names[0]); ++index)
        if (raw_view_equal(local, names[index]))
            return true;
    return false;
}

static bool cmeta_static_ssml_subtree(salts_xml_node node) {
    size_t index;
    if (!cmeta_static_ssml_name(node))
        return false;
    for (index = 0u; index < salts_xml_node_child_count(node); ++index) {
        const salts_xml_node child = salts_xml_node_child_at(node, index);
        const salts_xml_node_kind kind = salts_xml_node_type(child);
        if (kind == SALTS_XML_TEXT || kind == SALTS_XML_COMMENT ||
            kind == SALTS_XML_PROCESSING_INSTRUCTION)
            continue;
        if (kind == SALTS_XML_ELEMENT &&
            cmeta_static_ssml_subtree(child))
            continue;
        return false;
    }
    return true;
}

static bool cmeta_text_whitespace(salts_xml_string_view text) {
    size_t cursor = 0u;
    while (cursor < text.size) {
        uint32_t codepoint;
        if (!cmeta_next_decoded_codepoint(text, &cursor, &codepoint) ||
            (codepoint != ' ' && codepoint != '\t' &&
             codepoint != '\r' && codepoint != '\n'))
            return false;
    }
    return true;
}

static bool cmeta_node_ignorable(salts_xml_node node) {
    const salts_xml_node_kind kind = salts_xml_node_type(node);
    return kind == SALTS_XML_COMMENT ||
        kind == SALTS_XML_PROCESSING_INSTRUCTION ||
        (kind == SALTS_XML_TEXT &&
         cmeta_text_whitespace(salts_xml_node_value(node)));
}

static bool cmeta_known_profile_element(salts_xml_node node) {
    return cmeta_node_named(node, "vxml") || cmeta_node_named(node, "form") ||
        cmeta_node_named(node, "menu") || cmeta_node_named(node, "choice") ||
        cmeta_node_named(node, "block") || cmeta_node_named(node, "field") ||
        cmeta_node_named(node, "initial") ||
        cmeta_node_named(node, "subdialog") ||
        cmeta_node_named(node, "param") ||
        cmeta_node_named(node, "record") ||
        cmeta_node_named(node, "transfer") ||
        cmeta_node_named(node, "property") ||
        cmeta_node_named(node, "filled") || cmeta_node_named(node, "grammar") ||
        cmeta_node_named(node, "catch") || cmeta_node_named(node, "help") ||
        cmeta_node_named(node, "noinput") || cmeta_node_named(node, "nomatch") ||
        cmeta_node_named(node, "throw") || cmeta_node_named(node, "rethrow") ||
        cmeta_node_named(node, "reprompt") ||
        cmeta_node_named(node, "audio") ||
        cmeta_node_named(node, "var") ||
        cmeta_node_named(node, "data") ||
        cmeta_node_named(node, "assign") || cmeta_node_named(node, "clear") ||
        cmeta_node_named(node, "if") || cmeta_node_named(node, "elseif") ||
        cmeta_node_named(node, "else") || cmeta_node_named(node, "exit") ||
        cmeta_node_named(node, "return") ||
        cmeta_node_named(node, "disconnect") ||
        cmeta_node_named(node, "goto") ||
        cmeta_node_named(node, "submit");
}

static bool cmeta_event_options_valid(
    const vxml_cmeta_compile_options_v1 *options) {
    const size_t tail_size =
        offsetof(vxml_cmeta_compile_options_v1, max_event_name_bytes) +
        sizeof(options->max_event_name_bytes);
    return options != NULL && options->struct_size >= tail_size &&
        options->max_event_handlers != 0u &&
        options->max_event_name_bytes != 0u;
}

static bool cmeta_prompt_options_valid(
    const vxml_cmeta_compile_options_v1 *options) {
    const size_t tail_size =
        offsetof(vxml_cmeta_compile_options_v1, max_prompt_bytes) +
        sizeof(options->max_prompt_bytes);
    return options != NULL && options->struct_size >= tail_size &&
        options->max_prompts != 0u &&
        options->max_prompt_bytes != 0u;
}

static bool cmeta_field_options_valid(
    const vxml_cmeta_compile_options_v1 *options) {
    const size_t tail_size =
        offsetof(vxml_cmeta_compile_options_v1, max_grammar_bytes) +
        sizeof(options->max_grammar_bytes);
    return options != NULL && options->struct_size >= tail_size &&
        options->max_fields != 0u &&
        options->max_grammar_bytes != 0u;
}

static bool cmeta_menu_options_valid(
    const vxml_cmeta_compile_options_v1 *options) {
    const size_t tail_size =
        offsetof(vxml_cmeta_compile_options_v1, max_menu_choice_bytes) +
        sizeof(options->max_menu_choice_bytes);
    return options != NULL && options->struct_size >= tail_size &&
        options->max_menus != 0u &&
        options->max_menu_choices != 0u &&
        options->max_menu_choice_bytes != 0u;
}

static bool cmeta_initial_options_valid(
    const vxml_cmeta_compile_options_v1 *options) {
    const size_t tail_size =
        offsetof(vxml_cmeta_compile_options_v1, max_initials) +
        sizeof(options->max_initials);
    return options != NULL && options->struct_size >= tail_size &&
        options->max_initials != 0u &&
        cmeta_field_options_valid(options);
}

static bool cmeta_subdialog_param_options_valid(
    const vxml_cmeta_compile_options_v1 *options) {
    const size_t tail_size =
        offsetof(vxml_cmeta_compile_options_v1, max_subdialog_param_value_bytes) +
        sizeof(options->max_subdialog_param_value_bytes);
    return options != NULL && options->struct_size >= tail_size &&
        options->max_subdialog_params != 0u &&
        options->max_subdialog_param_name_bytes != 0u &&
        options->max_subdialog_param_value_bytes != 0u;
}

static bool cmeta_subdialog_options_valid(
    const vxml_cmeta_compile_options_v1 *options) {
    const size_t tail_size =
        offsetof(vxml_cmeta_compile_options_v1, max_subdialog_uri_bytes) +
        sizeof(options->max_subdialog_uri_bytes);
    return options != NULL && options->struct_size >= tail_size &&
        options->max_subdialogs != 0u &&
        options->max_subdialog_uri_bytes != 0u;
}

static bool cmeta_record_options_valid(
    const vxml_cmeta_compile_options_v1 *options) {
    const size_t tail_size =
        offsetof(
            vxml_cmeta_compile_options_v1,
            max_record_final_silence_us) +
        sizeof(options->max_record_final_silence_us);
    return options != NULL &&
        options->struct_size >= tail_size &&
        options->max_records != 0u &&
        options->max_record_media_type_bytes != 0u &&
        options->max_record_duration_us != UINT64_C(0) &&
        options->max_record_final_silence_us != UINT64_C(0);
}

static bool cmeta_collect_recording_options_valid(
    const vxml_cmeta_compile_options_v1 *options) {
    const size_t tail_size =
        offsetof(
            vxml_cmeta_compile_options_v1,
            max_collect_recording_duration_us) +
        sizeof(options->max_collect_recording_duration_us);
    return options != NULL &&
        options->struct_size >= tail_size &&
        options->max_collect_recording_media_type_bytes != 0u &&
        options->max_collect_recording_duration_us != UINT64_C(0);
}

static bool cmeta_transfer_options_valid(
    const vxml_cmeta_compile_options_v1 *options) {
    const size_t tail_size =
        offsetof(
            vxml_cmeta_compile_options_v1,
            max_transfer_duration_us) +
        sizeof(options->max_transfer_duration_us);
    return options != NULL &&
        options->struct_size >= tail_size &&
        options->max_transfers != 0u &&
        options->max_transfer_uri_bytes != 0u &&
        options->max_transfer_connect_timeout_us != UINT64_C(0) &&
        options->max_transfer_duration_us != UINT64_C(0) &&
        options->max_string_bytes >=
            sizeof("near_end_disconnect") - 1u;
}

static bool cmeta_menu_target_options_valid(
    const vxml_cmeta_compile_options_v1 *options) {
    const size_t tail_size =
        offsetof(vxml_cmeta_compile_options_v1, max_menu_target_bytes) +
        sizeof(options->max_menu_target_bytes);
    return options != NULL && options->struct_size >= tail_size &&
        options->max_menu_target_bytes != 0u;
}

static bool cmeta_menu_grammar_options_valid(
    const vxml_cmeta_compile_options_v1 *options) {
    const size_t tail_size =
        offsetof(vxml_cmeta_compile_options_v1, max_menu_grammar_bytes) +
        sizeof(options->max_menu_grammar_bytes);
    return options != NULL && options->struct_size >= tail_size &&
        options->max_menu_grammar_bytes != 0u;
}

static bool cmeta_external_data_options_valid(
    const vxml_cmeta_compile_options_v1 *options) {
    const size_t tail_size =
        offsetof(vxml_cmeta_compile_options_v1, max_data_bind_items) +
        sizeof(options->max_data_bind_items);
    return options != NULL && options->struct_size >= tail_size &&
        options->max_external_data_resources != 0u &&
        options->max_data_uri_bytes != 0u &&
        options->max_data_bind_depth != 0u &&
        options->max_data_bind_items != 0u;
}

static bool cmeta_dynamic_data_options_valid(
    const vxml_cmeta_compile_options_v1 *options) {
    const size_t tail_size =
        offsetof(
            vxml_cmeta_compile_options_v1,
            max_data_request_value_bytes) +
        sizeof(options->max_data_request_value_bytes);
    return cmeta_external_data_options_valid(options) &&
        options->struct_size >= tail_size &&
        options->max_data_namelist_fields != 0u &&
        options->max_data_request_value_bytes != 0u;
}

static bool cmeta_submit_options_valid(
    const vxml_cmeta_compile_options_v1 *options) {
    const size_t tail_size =
        offsetof(
            vxml_cmeta_compile_options_v1,
            max_submit_uri_bytes) +
        sizeof(options->max_submit_uri_bytes);
    return options != NULL &&
        options->struct_size >= tail_size &&
        options->max_submit_fields != 0u &&
        options->max_submit_value_bytes != 0u &&
        options->max_submit_uri_bytes != 0u &&
        options->max_submit_uri_bytes != SIZE_MAX;
}

static bool cmeta_submit_multipart_options_valid(
    const vxml_cmeta_compile_options_v1 *options) {
    const size_t tail_size =
        offsetof(
            vxml_cmeta_compile_options_v1,
            max_submit_timeout_us) +
        sizeof(options->max_submit_timeout_us);
    return cmeta_submit_options_valid(options) &&
        options->struct_size >= tail_size &&
        options->max_submit_recordings != 0u &&
        options->max_submit_parts != 0u &&
        options->max_submit_recording_name_bytes != 0u &&
        options->max_submit_fetchaudio_uri_bytes != 0u &&
        options->max_submit_fetchaudio_uri_bytes != SIZE_MAX &&
        options->max_submit_timeout_us != UINT64_C(0);
}

static bool range_valid(size_t first, size_t count, size_t total) {
    return first <= total && count <= total - first;
}

static vxml_status cmeta_measure_name(
    salts_xml_attribute attribute, cmeta_program_measurement *measurement,
    const vxml_limits *limits, vxml_diagnostic *diagnostic);

static vxml_status cmeta_parse_prompt_timeout(
    salts_xml_attribute attribute,
    bool *out_has_timeout,
    uint64_t *out_timeout_us,
    vxml_diagnostic *diagnostic);

static vxml_status cmeta_measure_event_name(
    salts_xml_attribute attribute,
    const vxml_cmeta_compile_options_v1 *options,
    cmeta_program_measurement *measurement,
    const vxml_limits *limits,
    vxml_diagnostic *diagnostic) {
    salts_xml_string_view raw;
    char *decoded = NULL;
    size_t decoded_size = 0u;
    vxml_status status;
    if (attribute.impl == NULL)
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            (salts_xml_location){0},
            "VoiceXML Event name is required");
    raw = salts_xml_attribute_value(attribute);
    if (!cmeta_decode_entities(raw, NULL, 0u, &decoded_size) ||
        decoded_size == 0u || decoded_size > options->max_event_name_bytes)
        return cmeta_program_fail(
            diagnostic,
            decoded_size > options->max_event_name_bytes
                ? VXML_LIMIT_EXCEEDED : VXML_INVALID_STRUCTURE,
            salts_xml_attribute_location(attribute),
            "VoiceXML Event name is invalid or exceeds max_event_name_bytes");
    decoded = (char *)vxml_malloc(decoded_size + 1u);
    if (decoded == NULL)
        return cmeta_program_fail(
            diagnostic, VXML_ALLOCATION_FAILED,
            salts_xml_attribute_location(attribute),
            "VoiceXML Event name allocation failed");
    if (!cmeta_decode_entities(raw, decoded, decoded_size, &decoded_size)) {
        vxml_free(decoded);
        return cmeta_program_fail(
            diagnostic, VXML_XML_ERROR,
            salts_xml_attribute_location(attribute),
            "VoiceXML Event name decoding changed between passes");
    }
    decoded[decoded_size] = '\0';
    if (!vxml_cmeta_event_token_valid(
            decoded, decoded_size)) {
        vxml_free(decoded);
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_attribute_location(attribute),
            "VoiceXML Event must be one non-empty token without whitespace");
    }
    vxml_free(decoded);
    status = cmeta_measure_name(
        attribute, measurement, limits, diagnostic);
    return status;
}

static vxml_status cmeta_parse_count_attribute(
    salts_xml_attribute attribute,
    unsigned *out_count,
    vxml_diagnostic *diagnostic) {
    salts_xml_string_view raw;
    size_t cursor = 0u;
    unsigned value = 0u;
    if (out_count == NULL) return VXML_INVALID_ARGUMENT;
    *out_count = 1u;
    if (attribute.impl == NULL) return VXML_OK;
    raw = salts_xml_attribute_value(attribute);
    if (raw.size == 0u)
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_attribute_location(attribute),
            "VoiceXML catch count must be a positive integer");
    while (cursor < raw.size) {
        uint32_t cp;
        unsigned digit;
        if (!cmeta_next_decoded_codepoint(raw, &cursor, &cp) ||
            cp < '0' || cp > '9')
            return cmeta_program_fail(
                diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(attribute),
                "VoiceXML catch count must be a positive integer");
        digit = (unsigned)(cp - '0');
        if (value > (UINT_MAX - digit) / 10u)
            return cmeta_program_fail(
                diagnostic, VXML_LIMIT_EXCEEDED,
                salts_xml_attribute_location(attribute),
                "VoiceXML catch count exceeds unsigned range");
        value = value * 10u + digit;
    }
    if (value == 0u)
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_attribute_location(attribute),
            "VoiceXML catch count must be positive");
    *out_count = value;
    return VXML_OK;
}

static bool cmeta_measure_increment(size_t *value) {
    if (*value == SIZE_MAX) return false;
    ++*value;
    return true;
}

static vxml_status cmeta_measure_name(
    salts_xml_attribute attribute, cmeta_program_measurement *measurement,
    const vxml_limits *limits, vxml_diagnostic *diagnostic) {
    size_t decoded_size = 0u;
    if (attribute.impl == NULL) return VXML_OK;
    if (!cmeta_decode_entities(
            salts_xml_attribute_value(attribute), NULL, 0u, &decoded_size))
        return cmeta_program_fail(
            diagnostic, VXML_XML_ERROR,
            salts_xml_attribute_location(attribute),
            "VoiceXML name contains an invalid XML reference");
    if (decoded_size == SIZE_MAX ||
        measurement->name_bytes > SIZE_MAX - (decoded_size + 1u) ||
        measurement->name_bytes + decoded_size + 1u > limits->max_name_bytes)
        return cmeta_program_fail(
            diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_attribute_location(attribute),
            "VoiceXML decoded names exceed max_name_bytes");
    measurement->name_bytes += decoded_size + 1u;
    return VXML_OK;
}

static bool cmeta_namelist_next(
    salts_xml_string_view list, size_t *cursor,
    salts_xml_string_view *out_name) {
    size_t start;
    while (*cursor < list.size &&
           (list.data[*cursor] == ' ' || list.data[*cursor] == '\t' ||
            list.data[*cursor] == '\r' || list.data[*cursor] == '\n'))
        ++*cursor;
    if (*cursor == list.size) return false;
    start = *cursor;
    while (*cursor < list.size &&
           list.data[*cursor] != ' ' && list.data[*cursor] != '\t' &&
           list.data[*cursor] != '\r' && list.data[*cursor] != '\n')
        ++*cursor;
    out_name->data = list.data + start;
    out_name->size = *cursor - start;
    return true;
}

static vxml_status cmeta_measure_namelist(
    salts_xml_attribute attribute, cmeta_program_measurement *measurement,
    const vxml_limits *limits, vxml_diagnostic *diagnostic) {
    const salts_xml_string_view list = salts_xml_attribute_value(attribute);
    size_t cursor = 0u;
    size_t name_size = 0u;
    bool in_name = false;
    while (cursor < list.size) {
        uint32_t codepoint;
        if (!cmeta_next_decoded_codepoint(list, &cursor, &codepoint))
            return cmeta_program_fail(
                diagnostic, VXML_XML_ERROR,
                salts_xml_attribute_location(attribute),
                "VoiceXML namelist contains an invalid XML reference");
        if (codepoint == ' ' || codepoint == '\t' ||
            codepoint == '\r' || codepoint == '\n') {
            if (in_name) {
                if (measurement->name_bytes > SIZE_MAX - (name_size + 1u) ||
                    measurement->name_bytes + name_size + 1u >
                        limits->max_name_bytes)
                    return cmeta_program_fail(
                        diagnostic, VXML_LIMIT_EXCEEDED,
                        salts_xml_attribute_location(attribute),
                        "VoiceXML decoded names exceed max_name_bytes");
                measurement->name_bytes += name_size + 1u;
                name_size = 0u;
            }
            in_name = false;
        } else if (!in_name) {
            if (!cmeta_measure_increment(&measurement->location_count))
                return cmeta_program_fail(
                    diagnostic, VXML_LIMIT_EXCEEDED,
                    salts_xml_attribute_location(attribute),
                    "VoiceXML namelist count overflow");
            in_name = true;
        }
        if (in_name) {
            const size_t width = codepoint <= 0x7fu ? 1u
                : codepoint <= 0x7ffu ? 2u
                : codepoint <= 0xffffu ? 3u : 4u;
            if (name_size > SIZE_MAX - width)
                return cmeta_program_fail(
                    diagnostic, VXML_LIMIT_EXCEEDED,
                    salts_xml_attribute_location(attribute),
                    "VoiceXML namelist size overflow");
            name_size += width;
        }
    }
    if (in_name) {
        if (measurement->name_bytes > SIZE_MAX - (name_size + 1u) ||
            measurement->name_bytes + name_size + 1u > limits->max_name_bytes)
            return cmeta_program_fail(
                diagnostic, VXML_LIMIT_EXCEEDED,
                salts_xml_attribute_location(attribute),
                "VoiceXML decoded names exceed max_name_bytes");
        measurement->name_bytes += name_size + 1u;
    }
    return VXML_OK;
}

static bool cmeta_prior_var_in_tree(
    salts_xml_node container, salts_xml_node target,
    salts_xml_string_view name, bool *reached_target) {
    size_t index;
    for (index = 0u; index < salts_xml_node_child_count(container); ++index) {
        const salts_xml_node child = salts_xml_node_child_at(container, index);
        const salts_xml_attribute previous_name = cmeta_attribute(child, "name");
        if (child.impl == target.impl) {
            *reached_target = true;
            return false;
        }
        if (cmeta_node_named(child, "var") && previous_name.impl != NULL) {
            const salts_xml_string_view value =
                salts_xml_attribute_value(previous_name);
            if (cmeta_decoded_views_equal(value, name))
                return true;
        }
        if (cmeta_node_named(child, "if")) {
            const bool found = cmeta_prior_var_in_tree(
                child, target, name, reached_target);
            if (found || *reached_target) return found;
        }
    }
    return false;
}

static vxml_status cmeta_measure_repeated_vars(
    salts_xml_node block, salts_xml_node container,
    cmeta_program_measurement *measurement,
    vxml_diagnostic *diagnostic) {
    size_t index;
    for (index = 0u; index < salts_xml_node_child_count(container); ++index) {
        const salts_xml_node child = salts_xml_node_child_at(container, index);
        if (cmeta_node_named(child, "var")) {
            const salts_xml_attribute name_attribute = cmeta_attribute(child, "name");
            bool reached_target = false;
            if (name_attribute.impl != NULL &&
                cmeta_prior_var_in_tree(
                    block, child, salts_xml_attribute_value(name_attribute),
                    &reached_target) &&
                !cmeta_measure_increment(&measurement->location_count))
                return cmeta_program_fail(
                    diagnostic, VXML_LIMIT_EXCEEDED,
                    salts_xml_node_location(child),
                    "VoiceXML location count overflow");
        }
        if (cmeta_node_named(child, "if")) {
            const vxml_status status = cmeta_measure_repeated_vars(
                block, child, measurement, diagnostic);
            if (status != VXML_OK) return status;
        }
    }
    return VXML_OK;
}

static vxml_status cmeta_measure_data(
    salts_xml_node node,
    const vxml_cmeta_compile_options_v1 *options,
    cmeta_program_measurement *measurement,
    const vxml_limits *limits,
    vxml_diagnostic *diagnostic);

static vxml_status cmeta_measure_executable(
    salts_xml_node node, salts_xml_node parent, size_t child_index,
    bool event_handler,
    const vxml_cmeta_compile_options_v1 *options,
    cmeta_program_measurement *measurement, const vxml_limits *limits,
    vxml_diagnostic *diagnostic);

static vxml_status cmeta_measure_conditional(
    salts_xml_node node, bool event_handler,
    const vxml_cmeta_compile_options_v1 *options,
    cmeta_program_measurement *measurement,
    const vxml_limits *limits, vxml_diagnostic *diagnostic) {
    const salts_xml_attribute condition = cmeta_attribute(node, "cond");
    size_t index;
    bool saw_else = false;
    if (condition.impl == NULL)
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_node_location(node), "VoiceXML if requires cond");
    if (!cmeta_measure_increment(&measurement->branch_count) ||
        !cmeta_measure_increment(&measurement->expression_count))
        return cmeta_program_fail(
            diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_node_location(node),
            "VoiceXML conditional row count overflow");
    for (index = 0u; index < salts_xml_node_child_count(node); ++index) {
        const salts_xml_node child = salts_xml_node_child_at(node, index);
        if (cmeta_node_ignorable(child)) continue;
        if (cmeta_node_named(child, "elseif")) {
            static const char *const allowed[] = {"cond"};
            vxml_status status = cmeta_validate_attributes(
                child, allowed, 1u, diagnostic);
            if (status == VXML_OK)
                status = cmeta_validate_empty_element(child, diagnostic);
            if (status != VXML_OK) return status;
            if (saw_else || cmeta_attribute(child, "cond").impl == NULL)
                return cmeta_program_fail(
                    diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(child),
                    "VoiceXML elseif requires cond and must precede else");
            if (!cmeta_measure_increment(&measurement->branch_count) ||
                !cmeta_measure_increment(&measurement->expression_count))
                return cmeta_program_fail(
                    diagnostic, VXML_LIMIT_EXCEEDED,
                    salts_xml_node_location(child),
                    "VoiceXML conditional row count overflow");
            continue;
        }
        if (cmeta_node_named(child, "else")) {
            vxml_status status = cmeta_validate_attributes(
                child, NULL, 0u, diagnostic);
            if (status == VXML_OK)
                status = cmeta_validate_empty_element(child, diagnostic);
            if (status != VXML_OK) return status;
            if (saw_else)
                return cmeta_program_fail(
                    diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(child),
                    "VoiceXML if may contain only one else");
            saw_else = true;
            if (!cmeta_measure_increment(&measurement->branch_count))
                return cmeta_program_fail(
                    diagnostic, VXML_LIMIT_EXCEEDED,
                    salts_xml_node_location(child),
                    "VoiceXML conditional row count overflow");
            continue;
        }
        {
            const vxml_status status = cmeta_measure_executable(
                child, node, index, event_handler,
                options, measurement, limits, diagnostic);
            if (status != VXML_OK) return status;
        }
    }
    return VXML_OK;
}

/* XML parser views preserve CDATA and entity-bearing text separately. Decode
 * ordinary text exactly once and concatenate text nodes without inventing
 * whitespace around comments or processing instructions. */
static vxml_status cmeta_script_text(
    salts_xml_node node, char *output, size_t capacity, size_t *out_size,
    vxml_diagnostic *diagnostic) {
    size_t used = 0u;
    for (size_t i = 0u; i < salts_xml_node_child_count(node); ++i) {
        const salts_xml_node child = salts_xml_node_child_at(node, i);
        const salts_xml_node_kind kind = salts_xml_node_type(child);
        if (kind == SALTS_XML_COMMENT || kind == SALTS_XML_PROCESSING_INSTRUCTION) continue;
        if (kind != SALTS_XML_TEXT)
            return cmeta_program_fail(diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_node_location(child), "VoiceXML script requires text or CDATA");
        const salts_xml_string_view text = salts_xml_node_text_view(child);
        size_t count = text.size;
        if (salts_xml_node_text_has_entity_reference(child)) {
            if (!cmeta_decode_entities(text, output != NULL ? output + used : NULL,
                output != NULL ? capacity - used : 0u, &count))
                return cmeta_program_fail(diagnostic, VXML_XML_ERROR,
                    salts_xml_node_location(child), "invalid VoiceXML script XML text");
        } else if (output != NULL) {
            if (count > capacity - used) return VXML_INVALID_STRUCTURE;
            memcpy(output + used, text.data, count);
        }
        if (count > SIZE_MAX - used) return VXML_LIMIT_EXCEEDED;
        used += count;
    }
    *out_size = used;
    return VXML_OK;
}

static vxml_status cmeta_measure_script(
    salts_xml_node node, const vxml_cmeta_compile_options_v1 *options,
    cmeta_program_measurement *measurement, bool initializer,
    vxml_diagnostic *diagnostic) {
    size_t size = 0u;
    if (!measurement->scripts_enabled)
        return cmeta_program_fail(diagnostic, VXML_UNSUPPORTED_FEATURE,
            salts_xml_node_location(node), "script requires the QuickJS FIA backend");
    static const char *const attributes[] = {"src", "srcexpr", "charset"};
    vxml_status status = cmeta_validate_attributes(node, attributes, 3u, diagnostic);
    if (status != VXML_OK) return status;
    const salts_xml_attribute src = cmeta_attribute(node, "src");
    const salts_xml_attribute expression = cmeta_attribute(node, "srcexpr");
    const salts_xml_attribute charset = cmeta_attribute(node, "charset");
    if (src.impl != NULL && expression.impl != NULL)
        return cmeta_program_fail(diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_node_location(node), "script cannot combine src and srcexpr");
    if (expression.impl != NULL && !measurement->version_21)
        return cmeta_program_fail(diagnostic, VXML_UNSUPPORTED_FEATURE,
            salts_xml_node_location(node), "script srcexpr requires VoiceXML 2.1");
    if (src.impl != NULL || expression.impl != NULL) {
        const salts_xml_attribute reference = src.impl != NULL ? src : expression;
        status = cmeta_validate_empty_element(node, diagnostic);
        if (status != VXML_OK) return status;
        if (!cmeta_decode_entities(salts_xml_attribute_value(reference), NULL, 0u, &size) || size == 0u)
            return cmeta_program_fail(diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_node_location(node), "script reference must be nonempty");
        if (charset.impl != NULL) {
            char decoded[5];
            size_t charset_size = 0u;
            if (!cmeta_decode_entities(salts_xml_attribute_value(charset), decoded, sizeof(decoded), &charset_size) ||
                charset_size != sizeof(decoded) ||
                (decoded[0] != 'u' && decoded[0] != 'U') ||
                (decoded[1] != 't' && decoded[1] != 'T') ||
                (decoded[2] != 'f' && decoded[2] != 'F') || decoded[3] != '-' || decoded[4] != '8')
                return cmeta_program_fail(diagnostic, VXML_UNSUPPORTED_FEATURE,
                    salts_xml_node_location(node), "external script supports UTF-8 only");
        }
    } else {
        if (charset.impl != NULL)
            return cmeta_program_fail(diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_node_location(node), "inline script cannot specify charset");
        status = cmeta_script_text(node, NULL, 0u, &size, diagnostic);
        if (status != VXML_OK) return status;
    }
    if (size > options->max_expression_bytes ||
        !cmeta_measure_increment(&measurement->expression_count) ||
        (initializer && (!cmeta_measure_increment(&measurement->initializer_count) ||
                         !cmeta_measure_increment(&measurement->script_initializer_count))))
        return cmeta_program_fail(diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_node_location(node), "VoiceXML script source or row limit exceeded");
    return VXML_OK;
}

static vxml_status cmeta_measure_executable(
    salts_xml_node node, salts_xml_node parent, size_t child_index,
    bool event_handler,
    const vxml_cmeta_compile_options_v1 *options,
    cmeta_program_measurement *measurement, const vxml_limits *limits,
    vxml_diagnostic *diagnostic) {
    salts_xml_attribute expression;
    vxml_status status;
    (void)parent;
    (void)child_index;
    if (salts_xml_node_type(node) != SALTS_XML_ELEMENT)
        return cmeta_program_fail(
            diagnostic, VXML_UNSUPPORTED_FEATURE,
            salts_xml_node_location(node),
            "implicit VoiceXML prompt text is unsupported");
    if ((!event_handler &&
         (cmeta_node_named(node, "throw") ||
          cmeta_node_named(node, "rethrow") ||
          cmeta_node_named(node, "reprompt"))) ||
        (!cmeta_node_named(node, "var") &&
         !cmeta_node_named(node, "assign") &&
         !cmeta_node_named(node, "clear") &&
         !cmeta_node_named(node, "if") &&
         !cmeta_node_named(node, "exit") &&
         !cmeta_node_named(node, "return") &&
         !cmeta_node_named(node, "disconnect") &&
         !cmeta_node_named(node, "throw") &&
         !cmeta_node_named(node, "rethrow") &&
         !cmeta_node_named(node, "reprompt") &&
         !cmeta_node_named(node, "goto") &&
         !cmeta_node_named(node, "submit") &&
         !cmeta_node_named(node, "data") &&
         !cmeta_node_named(node, "script")))
        return cmeta_program_fail(
            diagnostic,
            cmeta_known_profile_element(node)
                ? VXML_INVALID_STRUCTURE : VXML_UNSUPPORTED_FEATURE,
            salts_xml_node_location(node),
            cmeta_known_profile_element(node)
                ? "VoiceXML element is invalid in executable content"
                : "unsupported VoiceXML executable element");
    if (cmeta_node_named(node, "script")) {
        status = cmeta_measure_script(node, options, measurement, false, diagnostic);
    } else if (cmeta_node_named(node, "data")) {
        status = cmeta_measure_data(
            node, options, measurement, limits, diagnostic);
    } else if (cmeta_node_named(node, "var")) {
        status = cmeta_validate_variable_element(node, diagnostic);
    } else if (cmeta_node_named(node, "assign")) {
        static const char *const allowed[] = {"name", "expr"};
        status = cmeta_validate_attributes(node, allowed, 2u, diagnostic);
    } else if (cmeta_node_named(node, "clear")) {
        static const char *const allowed[] = {"namelist"};
        status = cmeta_validate_attributes(node, allowed, 1u, diagnostic);
    } else if (cmeta_node_named(node, "goto")) {
        static const char *const allowed[] = {
            "next", "nextexpr", "fetchaudio"};
        const salts_xml_attribute next =
            cmeta_attribute(node, "next");
        const salts_xml_attribute nextexpr =
            cmeta_attribute(node, "nextexpr");
        size_t decoded_size = 0u;
        status = cmeta_validate_attributes(node, allowed, 3u, diagnostic);
        if (status == VXML_OK && nextexpr.impl != NULL)
            status = cmeta_program_fail(
                diagnostic, VXML_UNSUPPORTED_FEATURE,
                salts_xml_attribute_location(nextexpr),
                "dynamic VoiceXML goto nextexpr is not enabled in the bounded CMeta profile");
        if (status == VXML_OK && next.impl == NULL)
            status = cmeta_program_fail(
                diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_node_location(node),
                "VoiceXML goto requires literal next");
        if (status == VXML_OK &&
            (!cmeta_decode_entities(
                 salts_xml_attribute_value(next),
                 NULL, 0u, &decoded_size) ||
             decoded_size == 0u))
            status = cmeta_program_fail(
                diagnostic,
                decoded_size == 0u
                    ? VXML_INVALID_STRUCTURE : VXML_XML_ERROR,
                salts_xml_attribute_location(next),
                "VoiceXML goto next is empty or contains an invalid XML reference");
        if (status == VXML_OK) {
            const salts_xml_attribute fetchaudio =
                cmeta_attribute(node, "fetchaudio");
            if (fetchaudio.impl != NULL) {
                decoded_size = 0u;
                if (!cmeta_decode_entities(
                        salts_xml_attribute_value(fetchaudio),
                        NULL, 0u, &decoded_size))
                    status = cmeta_program_fail(
                        diagnostic, VXML_XML_ERROR,
                        salts_xml_attribute_location(fetchaudio),
                        "VoiceXML goto fetchaudio contains an invalid XML reference");
                else if (decoded_size == 0u)
                    status = cmeta_program_fail(
                        diagnostic, VXML_INVALID_STRUCTURE,
                        salts_xml_attribute_location(fetchaudio),
                        "VoiceXML goto fetchaudio must be non-empty");
            }
        }
    } else if (cmeta_node_named(node, "submit")) {
        static const char *const allowed[] = {
            "next", "method", "namelist", "enctype",
            "fetchtimeout", "fetchaudio"};
        const salts_xml_attribute next =
            cmeta_attribute(node, "next");
        const salts_xml_attribute method =
            cmeta_attribute(node, "method");
        const salts_xml_attribute namelist =
            cmeta_attribute(node, "namelist");
        const salts_xml_attribute enctype =
            cmeta_attribute(node, "enctype");
        const salts_xml_attribute fetchtimeout =
            cmeta_attribute(node, "fetchtimeout");
        const salts_xml_attribute fetchaudio =
            cmeta_attribute(node, "fetchaudio");
        const bool multipart =
            enctype.impl != NULL &&
            cmeta_decoded_equal(
                salts_xml_attribute_value(enctype),
                "multipart/form-data");
        const bool policy_requested =
            fetchtimeout.impl != NULL ||
            fetchaudio.impl != NULL;
        size_t decoded_size = 0u;
        size_t first_location;
        bool has_timeout = false;
        uint64_t timeout_us = UINT64_C(0);
        status = cmeta_validate_attributes(
            node, allowed,
            sizeof(allowed) / sizeof(allowed[0]),
            diagnostic);
        if (status != VXML_OK) return status;
        if (!cmeta_submit_options_valid(options))
            return cmeta_program_fail(
                diagnostic, VXML_INVALID_CONTRACT,
                salts_xml_node_location(node),
                "VoiceXML typed submit requires enabled submit bounds");
        if ((multipart || policy_requested) &&
            !cmeta_submit_multipart_options_valid(options))
            return cmeta_program_fail(
                diagnostic, VXML_INVALID_CONTRACT,
                salts_xml_node_location(node),
                "VoiceXML multipart/policy submit requires enabled append-only bounds");
        if (next.impl == NULL)
            return cmeta_program_fail(
                diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_node_location(node),
                "VoiceXML submit requires literal next");
        if (!cmeta_decode_entities(
                salts_xml_attribute_value(next),
                NULL, 0u, &decoded_size))
            return cmeta_program_fail(
                diagnostic, VXML_XML_ERROR,
                salts_xml_attribute_location(next),
                "VoiceXML submit next contains an invalid XML reference");
        if (decoded_size == 0u ||
            decoded_size > options->max_submit_uri_bytes)
            return cmeta_program_fail(
                diagnostic,
                decoded_size > options->max_submit_uri_bytes
                    ? VXML_LIMIT_EXCEEDED
                    : VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(next),
                "VoiceXML submit next must be a bounded non-empty URI");
        if (method.impl != NULL &&
            !cmeta_decoded_equal(
                salts_xml_attribute_value(method), "get") &&
            !cmeta_decoded_equal(
                salts_xml_attribute_value(method), "post"))
            return cmeta_program_fail(
                diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(method),
                "VoiceXML submit method must be get or post");
        if (enctype.impl != NULL &&
            !cmeta_decoded_equal(
                salts_xml_attribute_value(enctype),
                "application/x-www-form-urlencoded") &&
            !multipart)
            return cmeta_program_fail(
                diagnostic, VXML_UNSUPPORTED_FEATURE,
                salts_xml_attribute_location(enctype),
                "VoiceXML submit enctype is unsupported");
        if (enctype.impl != NULL &&
            (method.impl == NULL ||
             cmeta_decoded_equal(
                 salts_xml_attribute_value(method), "get")))
            return cmeta_program_fail(
                diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(enctype),
                "VoiceXML submit enctype applies only to POST");
        if (fetchtimeout.impl != NULL) {
            status = cmeta_parse_prompt_timeout(
                fetchtimeout,
                &has_timeout, &timeout_us,
                diagnostic);
            if (status != VXML_OK) return status;
            if (!has_timeout ||
                timeout_us > options->max_submit_timeout_us)
                return cmeta_program_fail(
                    diagnostic,
                    timeout_us > options->max_submit_timeout_us
                        ? VXML_LIMIT_EXCEEDED
                        : VXML_INVALID_STRUCTURE,
                    salts_xml_attribute_location(fetchtimeout),
                    "VoiceXML submit fetchtimeout exceeds configured bound");
        }
        if (fetchaudio.impl != NULL) {
            decoded_size = 0u;
            if (!cmeta_decode_entities(
                    salts_xml_attribute_value(fetchaudio),
                    NULL, 0u, &decoded_size))
                return cmeta_program_fail(
                    diagnostic, VXML_XML_ERROR,
                    salts_xml_attribute_location(fetchaudio),
                    "VoiceXML submit fetchaudio contains an invalid XML reference");
            if (decoded_size == 0u ||
                decoded_size >
                    options->max_submit_fetchaudio_uri_bytes)
                return cmeta_program_fail(
                    diagnostic,
                    decoded_size >
                            options->max_submit_fetchaudio_uri_bytes
                        ? VXML_LIMIT_EXCEEDED
                        : VXML_INVALID_STRUCTURE,
                    salts_xml_attribute_location(fetchaudio),
                    "VoiceXML submit fetchaudio must be a bounded non-empty URI");
        }
        status = cmeta_measure_name(
            next, measurement, limits, diagnostic);
        if (status != VXML_OK) return status;
        if (fetchaudio.impl != NULL) {
            status = cmeta_measure_name(
                fetchaudio, measurement, limits, diagnostic);
            if (status != VXML_OK) return status;
        }
        first_location = measurement->location_count;
        if (namelist.impl != NULL) {
            status = cmeta_measure_namelist(
                namelist, measurement, limits, diagnostic);
            if (status != VXML_OK) return status;
            if (multipart) {
                if (measurement->location_count - first_location >
                        options->max_submit_parts)
                    return cmeta_program_fail(
                        diagnostic, VXML_LIMIT_EXCEEDED,
                        salts_xml_attribute_location(namelist),
                        "VoiceXML multipart submit namelist exceeds max_submit_parts");
            } else if (measurement->location_count - first_location >
                           options->max_submit_fields) {
                return cmeta_program_fail(
                    diagnostic, VXML_LIMIT_EXCEEDED,
                    salts_xml_attribute_location(namelist),
                    "VoiceXML submit namelist exceeds max_submit_fields");
            }
        } else if (multipart) {
            return cmeta_program_fail(
                diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_node_location(node),
                "VoiceXML multipart submit requires an explicit recording namelist");
        }
        if (!cmeta_measure_increment(
                &measurement->submit_count))
            return cmeta_program_fail(
                diagnostic, VXML_LIMIT_EXCEEDED,
                salts_xml_node_location(node),
                "VoiceXML submit count overflow");
    } else if (cmeta_node_named(node, "if")) {
        static const char *const allowed[] = {"cond"};
        status = cmeta_validate_attributes(node, allowed, 1u, diagnostic);
    } else if (cmeta_node_named(node, "throw")) {
        static const char *const allowed[] = {"event"};
        status = cmeta_validate_attributes(node, allowed, 1u, diagnostic);
        if (status == VXML_OK &&
            cmeta_attribute(node, "event").impl == NULL)
            status = cmeta_program_fail(
                diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_node_location(node),
                "VoiceXML throw requires event");
    } else if (cmeta_node_named(node, "rethrow") ||
               cmeta_node_named(node, "reprompt")) {
        status = cmeta_validate_attributes(node, NULL, 0u, diagnostic);
    } else if (cmeta_node_named(node, "exit")) {
        static const char *const allowed[] = {"expr", "namelist"};
        status = cmeta_validate_attributes(node, allowed, 2u, diagnostic);
    } else if (cmeta_node_named(node, "return")) {
        static const char *const allowed[] = {
            "event", "eventexpr", "message", "messageexpr", "namelist"};
        const salts_xml_attribute event = cmeta_attribute(node, "event");
        const salts_xml_attribute eventexpr =
            cmeta_attribute(node, "eventexpr");
        const salts_xml_attribute message = cmeta_attribute(node, "message");
        const salts_xml_attribute messageexpr =
            cmeta_attribute(node, "messageexpr");
        const salts_xml_attribute namelist =
            cmeta_attribute(node, "namelist");
        status = cmeta_validate_attributes(node, allowed, 5u, diagnostic);
        if (status == VXML_OK &&
            (eventexpr.impl != NULL || message.impl != NULL ||
             messageexpr.impl != NULL))
            status = cmeta_program_fail(
                diagnostic, VXML_UNSUPPORTED_FEATURE,
                salts_xml_node_location(node),
                "dynamic/message VoiceXML return is not enabled in the bounded CMeta profile");
        if (status == VXML_OK &&
            ((event.impl != NULL) == (namelist.impl != NULL)))
            status = cmeta_program_fail(
                diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_node_location(node),
                "VoiceXML return requires exactly one literal event or namelist");
        if (status == VXML_OK && event.impl != NULL)
            status = cmeta_measure_name(
                event, measurement, limits, diagnostic);
    } else {
        status = cmeta_validate_attributes(node, NULL, 0u, diagnostic);
    }
    if (status != VXML_OK) return status;
    if (cmeta_node_named(node, "var") || cmeta_node_named(node, "assign")) {
        status = cmeta_measure_name(
            cmeta_attribute(node, "name"), measurement, limits, diagnostic);
        if (status != VXML_OK) return status;
    }
    if (cmeta_node_named(node, "throw")) {
        status = cmeta_measure_name(
            cmeta_attribute(node, "event"), measurement, limits, diagnostic);
        if (status != VXML_OK) return status;
    }
    if (cmeta_node_named(node, "goto")) {
        const salts_xml_attribute fetchaudio =
            cmeta_attribute(node, "fetchaudio");
        status = cmeta_measure_name(
            cmeta_attribute(node, "next"), measurement, limits, diagnostic);
        if (status != VXML_OK) return status;
        if (fetchaudio.impl != NULL) {
            status = cmeta_measure_name(
                fetchaudio, measurement, limits, diagnostic);
            if (status != VXML_OK) return status;
        }
    }
    if (!cmeta_node_named(node, "if") &&
        !cmeta_node_named(node, "var") && !cmeta_node_named(node, "script")) {
        status = cmeta_validate_empty_element(node, diagnostic);
        if (status != VXML_OK) return status;
    }
    if (!cmeta_measure_increment(&measurement->action_count) ||
        measurement->action_count > limits->max_actions)
        return cmeta_program_fail(
            diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_node_location(node),
            "VoiceXML action count exceeds max_actions");
    expression = cmeta_attribute(node, "expr");
    if (expression.impl != NULL &&
        !cmeta_measure_increment(&measurement->expression_count))
        return cmeta_program_fail(
            diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_attribute_location(expression),
            "VoiceXML expression count overflow");
    if (cmeta_node_named(node, "assign") &&
        !cmeta_measure_increment(&measurement->location_count))
        return cmeta_program_fail(
            diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_node_location(node),
            "VoiceXML location count overflow");
    if (cmeta_node_named(node, "clear")) {
        const salts_xml_attribute namelist = cmeta_attribute(node, "namelist");
        if (namelist.impl != NULL) {
            status = cmeta_measure_namelist(
                namelist, measurement, limits, diagnostic);
            if (status != VXML_OK) return status;
        }
    }
    if (cmeta_node_named(node, "exit") ||
        cmeta_node_named(node, "return") ||
        cmeta_node_named(node, "disconnect")) {
        const salts_xml_attribute namelist = cmeta_attribute(node, "namelist");
        if (!cmeta_measure_increment(&measurement->exit_count))
            return cmeta_program_fail(
                diagnostic, VXML_LIMIT_EXCEEDED,
                salts_xml_node_location(node),
                "VoiceXML terminal row count overflow");
        if (namelist.impl != NULL) {
            status = cmeta_measure_namelist(
                namelist, measurement, limits, diagnostic);
            if (status != VXML_OK) return status;
        }
    }
    if (cmeta_node_named(node, "if"))
        return cmeta_measure_conditional(
            node, event_handler, options,
            measurement, limits, diagnostic);
    return VXML_OK;
}

static bool cmeta_tree_contains_var(salts_xml_node node) {
    size_t index;
    if (cmeta_node_named(node, "var") ||
        cmeta_node_named(node, "data")) return true;
    for (index = 0u; index < salts_xml_node_child_count(node); ++index) {
        const salts_xml_node child =
            salts_xml_node_child_at(node, index);
        if (cmeta_node_ignorable(child)) continue;
        if (cmeta_tree_contains_var(child)) return true;
    }
    return false;
}

static vxml_status cmeta_measure_catch(
    salts_xml_node node,
    const vxml_cmeta_compile_options_v1 *options,
    cmeta_program_measurement *measurement,
    const vxml_limits *limits,
    vxml_diagnostic *diagnostic) {
    static const char *const catch_allowed[] = {"event", "count"};
    static const char *const shorthand_allowed[] = {"count"};
    const bool help = cmeta_node_named(node, "help");
    const bool noinput = cmeta_node_named(node, "noinput");
    const bool nomatch = cmeta_node_named(node, "nomatch");
    const bool shorthand = help || noinput || nomatch;
    const salts_xml_attribute event = cmeta_attribute(node, "event");
    const salts_xml_attribute count = cmeta_attribute(node, "count");
    unsigned parsed_count = 1u;
    size_t index;
    vxml_status status = cmeta_validate_attributes(
        node,
        shorthand ? shorthand_allowed : catch_allowed,
        shorthand ? 1u : 2u, diagnostic);
    if (status != VXML_OK) return status;
    if (!cmeta_event_options_valid(options))
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_CONTRACT,
            salts_xml_node_location(node),
            "VoiceXML catch requires enabled Event limits");

    if (shorthand) {
        const size_t event_size = help
            ? sizeof("help") - 1u
            : noinput
                ? sizeof("noinput") - 1u
                : sizeof("nomatch") - 1u;
        if (event_size > options->max_event_name_bytes ||
            measurement->name_bytes >
                SIZE_MAX - (event_size + 1u) ||
            measurement->name_bytes + event_size + 1u >
                limits->max_name_bytes)
            return cmeta_program_fail(
                diagnostic, VXML_LIMIT_EXCEEDED,
                salts_xml_node_location(node),
                "VoiceXML shorthand Event exceeds configured name limits");
        measurement->name_bytes += event_size + 1u;
    } else {
        status = cmeta_measure_event_name(
            event, options, measurement, limits, diagnostic);
        if (status != VXML_OK) return status;
    }

    status = cmeta_parse_count_attribute(
        count, &parsed_count, diagnostic);
    if (status != VXML_OK) return status;
    (void)parsed_count;
    if (measurement->event_handler_count >=
            options->max_event_handlers ||
        !cmeta_measure_increment(
            &measurement->event_handler_count))
        return cmeta_program_fail(
            diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_node_location(node),
            "VoiceXML catch count exceeds max_event_handlers");
    if (cmeta_tree_contains_var(node))
        return cmeta_program_fail(
            diagnostic, VXML_UNSUPPORTED_FEATURE,
            salts_xml_node_location(node),
            "local var inside VoiceXML catch is deferred");

    for (index = 0u;
         index < salts_xml_node_child_count(node); ++index) {
        const salts_xml_node child =
            salts_xml_node_child_at(node, index);
        if (cmeta_node_ignorable(child)) continue;
        status = cmeta_measure_executable(
            child, node, index, true,
            options, measurement, limits, diagnostic);
        if (status != VXML_OK) return status;
    }
    return VXML_OK;
}

static vxml_status cmeta_measure_filled_targets(
    salts_xml_attribute namelist,
    size_t default_count,
    cmeta_program_measurement *measurement,
    vxml_diagnostic *diagnostic) {
    size_t count = 0u;
    if (namelist.impl == NULL) {
        count = default_count;
    } else {
        const salts_xml_string_view raw =
            salts_xml_attribute_value(namelist);
        size_t cursor = 0u;
        bool in_name = false;
        while (cursor < raw.size) {
            uint32_t codepoint;
            if (!cmeta_next_decoded_codepoint(raw, &cursor, &codepoint))
                return cmeta_program_fail(
                    diagnostic, VXML_XML_ERROR,
                    salts_xml_attribute_location(namelist),
                    "VoiceXML filled namelist contains an invalid XML reference");
            if (codepoint == ' ' || codepoint == '\t' ||
                codepoint == '\r' || codepoint == '\n') {
                in_name = false;
            } else if (!in_name) {
                if (count == SIZE_MAX)
                    return cmeta_program_fail(
                        diagnostic, VXML_LIMIT_EXCEEDED,
                        salts_xml_attribute_location(namelist),
                        "VoiceXML filled namelist count overflow");
                ++count;
                in_name = true;
            }
        }
    }
    if (count == 0u)
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            namelist.impl != NULL
                ? salts_xml_attribute_location(namelist)
                : (salts_xml_location){0},
            "VoiceXML filled target list must not be empty");
    if (measurement->filled_target_count > SIZE_MAX - count)
        return cmeta_program_fail(
            diagnostic, VXML_LIMIT_EXCEEDED,
            namelist.impl != NULL
                ? salts_xml_attribute_location(namelist)
                : (salts_xml_location){0},
            "VoiceXML filled target count overflow");
    measurement->filled_target_count += count;
    return VXML_OK;
}

static vxml_status cmeta_measure_filled_content(
    salts_xml_node filled,
    bool form_level,
    size_t default_target_count,
    const vxml_cmeta_compile_options_v1 *options,
    cmeta_program_measurement *measurement,
    const vxml_limits *limits,
    vxml_diagnostic *diagnostic) {
    static const char *const field_allowed[] = {NULL};
    static const char *const form_allowed[] = {"mode", "namelist"};
    const salts_xml_attribute mode = cmeta_attribute(filled, "mode");
    const salts_xml_attribute namelist = cmeta_attribute(filled, "namelist");
    size_t index;
    vxml_status status = cmeta_validate_attributes(
        filled,
        form_level ? form_allowed : field_allowed,
        form_level ? 2u : 0u,
        diagnostic);
    if (status != VXML_OK) return status;
    if (form_level && mode.impl != NULL &&
        !cmeta_decoded_equal(salts_xml_attribute_value(mode), "all") &&
        !cmeta_decoded_equal(salts_xml_attribute_value(mode), "any"))
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_attribute_location(mode),
            "VoiceXML filled mode must be all or any");
    if (!cmeta_measure_increment(&measurement->filled_count))
        return cmeta_program_fail(
            diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_node_location(filled),
            "VoiceXML filled handler count overflow");
    if (form_level) {
        status = cmeta_measure_filled_targets(
            namelist, default_target_count,
            measurement, diagnostic);
        if (status != VXML_OK) return status;
    }
    if (cmeta_tree_contains_var(filled))
        return cmeta_program_fail(
            diagnostic, VXML_UNSUPPORTED_FEATURE,
            salts_xml_node_location(filled),
            "local var inside VoiceXML filled is deferred");
    for (index = 0u; index < salts_xml_node_child_count(filled); ++index) {
        const salts_xml_node child =
            salts_xml_node_child_at(filled, index);
        if (cmeta_node_ignorable(child)) continue;
        status = cmeta_measure_executable(
            child, filled, index, false,
            options, measurement, limits, diagnostic);
        if (status != VXML_OK) return status;
    }
    return VXML_OK;
}

static vxml_status cmeta_measure_block(
    salts_xml_node block,
    const vxml_cmeta_compile_options_v1 *options,
    cmeta_program_measurement *measurement,
    const vxml_limits *limits, vxml_diagnostic *diagnostic) {
    size_t index;
    const salts_xml_attribute block_cond = cmeta_attribute(block, "cond");
    const salts_xml_attribute block_expr = cmeta_attribute(block, "expr");
    {
        static const char *const allowed[] = {"name", "expr", "cond"};
        const vxml_status status = cmeta_validate_attributes(
            block, allowed, 3u, diagnostic);
        if (status != VXML_OK) return status;
    }
    {
        const vxml_status status = cmeta_measure_name(
            cmeta_attribute(block, "name"), measurement, limits, diagnostic);
        if (status != VXML_OK) return status;
    }
    if (!cmeta_measure_increment(&measurement->block_count) ||
        measurement->block_count > limits->max_blocks ||
        !cmeta_measure_increment(&measurement->scope_count))
        return cmeta_program_fail(
            diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_node_location(block), "VoiceXML block limit exceeded");
    if ((block_cond.impl != NULL &&
         !cmeta_measure_increment(&measurement->expression_count)) ||
        (block_expr.impl != NULL &&
         !cmeta_measure_increment(&measurement->expression_count)))
        return cmeta_program_fail(
            diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_node_location(block),
            "VoiceXML expression count overflow");
    for (index = 0u; index < salts_xml_node_child_count(block); ++index) {
        const salts_xml_node child = salts_xml_node_child_at(block, index);
        if (cmeta_node_ignorable(child)) continue;
        {
            const vxml_status status = cmeta_measure_executable(
                child, block, index, false,
                options, measurement, limits, diagnostic);
            if (status != VXML_OK) return status;
        }
    }
    return cmeta_measure_repeated_vars(
        block, block, measurement, diagnostic);
}

static vxml_status cmeta_parse_prompt_timeout(
    salts_xml_attribute attribute,
    bool *out_has_timeout,
    uint64_t *out_timeout_us,
    vxml_diagnostic *diagnostic) {
    salts_xml_string_view raw;
    char *decoded = NULL;
    size_t decoded_size = 0u;
    size_t number_size;
    size_t cursor = 0u;
    size_t fractional_digits = 0u;
    size_t fractional_limit;
    uint64_t unit_us;
    uint64_t integer_part = 0u;
    uint64_t fractional_part = 0u;
    bool saw_digit = false;
    bool saw_decimal = false;
    vxml_status status = VXML_OK;

    if (out_has_timeout == NULL || out_timeout_us == NULL)
        return VXML_INVALID_ARGUMENT;
    *out_has_timeout = false;
    *out_timeout_us = UINT64_C(0);
    if (attribute.impl == NULL)
        return VXML_OK;

    raw = salts_xml_attribute_value(attribute);
    if (!cmeta_decode_entities(raw, NULL, 0u, &decoded_size) ||
        decoded_size < 2u)
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_attribute_location(attribute),
            "VoiceXML prompt timeout must be a non-negative time designation");
    decoded = (char *)vxml_malloc(decoded_size + 1u);
    if (decoded == NULL)
        return cmeta_program_fail(
            diagnostic, VXML_ALLOCATION_FAILED,
            salts_xml_attribute_location(attribute),
            "VoiceXML prompt timeout decoding allocation failed");
    if (!cmeta_decode_entities(
            raw, decoded, decoded_size, &decoded_size)) {
        status = cmeta_program_fail(
            diagnostic, VXML_XML_ERROR,
            salts_xml_attribute_location(attribute),
            "VoiceXML prompt timeout decoding changed between passes");
        goto done;
    }
    decoded[decoded_size] = '\0';

    if (decoded_size >= 2u &&
        decoded[decoded_size - 2u] == 'm' &&
        decoded[decoded_size - 1u] == 's') {
        unit_us = UINT64_C(1000);
        fractional_limit = 3u;
        number_size = decoded_size - 2u;
    } else if (decoded[decoded_size - 1u] == 's') {
        unit_us = UINT64_C(1000000);
        fractional_limit = 6u;
        number_size = decoded_size - 1u;
    } else {
        status = cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_attribute_location(attribute),
            "VoiceXML prompt timeout requires ms or s units");
        goto done;
    }
    if (number_size == 0u) {
        status = cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_attribute_location(attribute),
            "VoiceXML prompt timeout is missing its numeric value");
        goto done;
    }

    while (cursor < number_size) {
        const unsigned char ch = (unsigned char)decoded[cursor++];
        if (ch == '.') {
            if (saw_decimal || !saw_digit || cursor == number_size) {
                status = cmeta_program_fail(
                    diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_attribute_location(attribute),
                    "VoiceXML prompt timeout has an invalid decimal form");
                goto done;
            }
            saw_decimal = true;
            continue;
        }
        if (ch < '0' || ch > '9') {
            status = cmeta_program_fail(
                diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(attribute),
                "VoiceXML prompt timeout must be a non-negative decimal");
            goto done;
        }
        saw_digit = true;
        if (!saw_decimal) {
            const uint64_t digit = (uint64_t)(ch - '0');
            if (integer_part >
                (UINT64_MAX - digit) / UINT64_C(10)) {
                status = cmeta_program_fail(
                    diagnostic, VXML_LIMIT_EXCEEDED,
                    salts_xml_attribute_location(attribute),
                    "VoiceXML prompt timeout numeric value overflows");
                goto done;
            }
            integer_part = integer_part * UINT64_C(10) + digit;
        } else {
            if (fractional_digits >= fractional_limit) {
                status = cmeta_program_fail(
                    diagnostic, VXML_LIMIT_EXCEEDED,
                    salts_xml_attribute_location(attribute),
                    "VoiceXML prompt timeout exceeds microsecond precision");
                goto done;
            }
            fractional_part =
                fractional_part * UINT64_C(10) +
                (uint64_t)(ch - '0');
            ++fractional_digits;
        }
    }
    if (!saw_digit ||
        integer_part > UINT64_MAX / unit_us) {
        status = cmeta_program_fail(
            diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_attribute_location(attribute),
            "VoiceXML prompt timeout exceeds uint64 microseconds");
        goto done;
    }

    *out_timeout_us = integer_part * unit_us;
    if (fractional_digits != 0u) {
        uint64_t scale = unit_us;
        size_t index;
        for (index = 0u; index < fractional_digits; ++index)
            scale /= UINT64_C(10);
        if (fractional_part >
            (UINT64_MAX - *out_timeout_us) / scale) {
            status = cmeta_program_fail(
                diagnostic, VXML_LIMIT_EXCEEDED,
                salts_xml_attribute_location(attribute),
                "VoiceXML prompt timeout exceeds uint64 microseconds");
            goto done;
        }
        *out_timeout_us += fractional_part * scale;
    }
    *out_has_timeout = true;

done:
    vxml_free(decoded);
    return status;
}

static vxml_status cmeta_parse_nonnegative_seconds(
    salts_xml_attribute attribute,
    bool *out_has_value,
    uint64_t *out_seconds,
    vxml_diagnostic *diagnostic) {
    salts_xml_string_view raw;
    char *decoded = NULL;
    size_t decoded_size = 0u;
    size_t index;
    uint64_t value = UINT64_C(0);
    vxml_status status = VXML_OK;

    if (out_has_value == NULL || out_seconds == NULL)
        return VXML_INVALID_ARGUMENT;
    *out_has_value = false;
    *out_seconds = UINT64_C(0);
    if (attribute.impl == NULL)
        return VXML_OK;
    raw = salts_xml_attribute_value(attribute);
    if (!cmeta_decode_entities(raw, NULL, 0u, &decoded_size) ||
        decoded_size == 0u)
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_attribute_location(attribute),
            "VoiceXML cache age must be a non-negative integer");
    decoded = (char *)vxml_malloc(decoded_size + 1u);
    if (decoded == NULL)
        return cmeta_program_fail(
            diagnostic, VXML_ALLOCATION_FAILED,
            salts_xml_attribute_location(attribute),
            "VoiceXML cache age decoding allocation failed");
    if (!cmeta_decode_entities(
            raw, decoded, decoded_size, &decoded_size)) {
        status = cmeta_program_fail(
            diagnostic, VXML_XML_ERROR,
            salts_xml_attribute_location(attribute),
            "VoiceXML cache age decoding changed between passes");
        goto done;
    }
    decoded[decoded_size] = '\0';
    for (index = 0u; index < decoded_size; ++index) {
        const unsigned char ch = (unsigned char)decoded[index];
        uint64_t digit;
        if (ch < (unsigned char)'0' || ch > (unsigned char)'9') {
            status = cmeta_program_fail(
                diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(attribute),
                "VoiceXML cache age must be a non-negative integer");
            goto done;
        }
        digit = (uint64_t)(ch - (unsigned char)'0');
        if (value > (UINT64_MAX - digit) / UINT64_C(10)) {
            status = cmeta_program_fail(
                diagnostic, VXML_LIMIT_EXCEEDED,
                salts_xml_attribute_location(attribute),
                "VoiceXML cache age exceeds uint64 seconds");
            goto done;
        }
        value = value * UINT64_C(10) + digit;
    }
    *out_has_value = true;
    *out_seconds = value;
done:
    vxml_free(decoded);
    return status;
}

static vxml_status cmeta_parse_prompt_count(
    salts_xml_attribute attribute,
    unsigned *out_count,
    vxml_diagnostic *diagnostic) {
    salts_xml_string_view raw;
    size_t cursor = 0u;
    unsigned value = 0u;
    if (out_count == NULL) return VXML_INVALID_ARGUMENT;
    *out_count = 1u;
    if (attribute.impl == NULL) return VXML_OK;
    raw = salts_xml_attribute_value(attribute);
    if (raw.size == 0u)
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_attribute_location(attribute),
            "VoiceXML prompt count must be a positive integer");
    while (cursor < raw.size) {
        uint32_t cp;
        unsigned digit;
        if (!cmeta_next_decoded_codepoint(raw, &cursor, &cp) ||
            cp < '0' || cp > '9')
            return cmeta_program_fail(
                diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(attribute),
                "VoiceXML prompt count must be a positive integer");
        digit = (unsigned)(cp - '0');
        if (value > (UINT_MAX - digit) / 10u)
            return cmeta_program_fail(
                diagnostic, VXML_LIMIT_EXCEEDED,
                salts_xml_attribute_location(attribute),
                "VoiceXML prompt count exceeds unsigned range");
        value = value * 10u + digit;
    }
    if (value == 0u)
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_attribute_location(attribute),
            "VoiceXML prompt count must be positive");
    *out_count = value;
    return VXML_OK;
}

static vxml_status cmeta_measure_prompt(
    salts_xml_node prompt,
    const vxml_cmeta_compile_options_v1 *options,
    cmeta_program_measurement *measurement,
    vxml_diagnostic *diagnostic,
    size_t foreach_depth,
    size_t *out_segment_count,
    size_t *out_expanded_segment_count,
    size_t *out_content_bytes) {
    static const char *const allowed[] = {
        "count", "cond", "bargein", "bargeintype", "timeout"};
    static const char *const foreach_allowed[] = {"array", "item"};
    static const char *const audio_allowed[] = {"src"};
    static const char *const mark_allowed[] = {"name", "nameexpr"};
    const bool is_foreach = cmeta_node_named(prompt, "foreach");
    const salts_xml_attribute foreach_array =
        cmeta_attribute(prompt, "array");
    const salts_xml_attribute foreach_item =
        cmeta_attribute(prompt, "item");
    const salts_xml_attribute count = cmeta_attribute(prompt, "count");
    const salts_xml_attribute cond = cmeta_attribute(prompt, "cond");
    const salts_xml_attribute bargein =
        cmeta_attribute(prompt, "bargein");
    const salts_xml_attribute bargeintype =
        cmeta_attribute(prompt, "bargeintype");
    const salts_xml_attribute timeout =
        cmeta_attribute(prompt, "timeout");
    size_t child_index;
    size_t text_bytes = 0u;
    size_t text_segment_count = 0u;
    size_t audio_count = 0u;
    size_t audio_src_bytes = 0u;
    size_t mark_count = 0u;
    size_t ssml_count = 0u;
    size_t total_prompt_bytes = 0u;
    size_t nested_segment_count = 0u;
    size_t nested_expanded_segment_count = 0u;
    size_t nested_prompt_bytes = 0u;
    unsigned parsed_count = 1u;
    bool has_timeout = false;
    uint64_t timeout_us = UINT64_C(0);
    vxml_status status = cmeta_validate_attributes(
        prompt,
        is_foreach ? foreach_allowed : allowed,
        is_foreach ? 2u : 5u, diagnostic);
    if (status != VXML_OK) return status;
    if (is_foreach) {
        const size_t tail_size =
            offsetof(
                vxml_cmeta_compile_options_v1,
                max_prompt_expanded_segments) +
            sizeof(options->max_prompt_expanded_segments);
        if (!measurement->version_21)
            return cmeta_program_fail(
                diagnostic, VXML_UNSUPPORTED_FEATURE,
                salts_xml_node_location(prompt),
                "VoiceXML prompt foreach requires version 2.1");
        if (foreach_depth == 0u)
            return cmeta_program_fail(
                diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_node_location(prompt),
                "VoiceXML foreach compiler depth is invalid");
        if (foreach_depth > 1u) {
            const size_t depth_tail =
                offsetof(
                    vxml_cmeta_compile_options_v1,
                    max_prompt_foreach_depth) +
                sizeof(options->max_prompt_foreach_depth);
            if (options->struct_size < depth_tail ||
                options->max_prompt_foreach_depth == 0u)
                return cmeta_program_fail(
                    diagnostic, VXML_INVALID_CONTRACT,
                    salts_xml_node_location(prompt),
                    "nested VoiceXML prompt foreach requires an explicit depth bound");
            if (foreach_depth > options->max_prompt_foreach_depth)
                return cmeta_program_fail(
                    diagnostic, VXML_LIMIT_EXCEEDED,
                    salts_xml_node_location(prompt),
                    "VoiceXML prompt foreach exceeds max_prompt_foreach_depth");
        }
        if (foreach_array.impl == NULL || foreach_item.impl == NULL)
            return cmeta_program_fail(
                diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_node_location(prompt),
                "VoiceXML foreach requires array and item");
        if (options->struct_size < tail_size ||
            options->max_prompt_foreach == 0u ||
            options->max_prompt_foreach_items == 0u ||
            options->max_prompt_foreach_snapshot_bytes == 0u ||
            options->max_prompt_expanded_segments == 0u)
            return cmeta_program_fail(
                diagnostic, VXML_INVALID_CONTRACT,
                salts_xml_node_location(prompt),
                "VoiceXML foreach requires enabled foreach bounds");
        if (measurement->prompt_foreach_count >=
                options->max_prompt_foreach ||
            !cmeta_measure_increment(
                &measurement->prompt_foreach_count) ||
            !cmeta_measure_increment(&measurement->location_count))
            return cmeta_program_fail(
                diagnostic, VXML_LIMIT_EXCEEDED,
                salts_xml_node_location(prompt),
                "VoiceXML prompt foreach count exceeds configured bounds");
    }
    if (!is_foreach && bargein.impl != NULL &&
        !cmeta_decoded_equal(
            salts_xml_attribute_value(bargein), "true") &&
        !cmeta_decoded_equal(
            salts_xml_attribute_value(bargein), "false"))
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_attribute_location(bargein),
            "VoiceXML prompt bargein must be true or false");
    if (!is_foreach && bargeintype.impl != NULL &&
        !cmeta_decoded_equal(
            salts_xml_attribute_value(bargeintype), "speech") &&
        !cmeta_decoded_equal(
            salts_xml_attribute_value(bargeintype), "hotword"))
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_attribute_location(bargeintype),
            "VoiceXML prompt bargeintype must be speech or hotword");
    if (!is_foreach && bargeintype.impl != NULL &&
        bargein.impl != NULL &&
        cmeta_decoded_equal(
            salts_xml_attribute_value(bargein), "false"))
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_attribute_location(bargeintype),
            "VoiceXML prompt bargeintype requires bargein enabled");
    if (!cmeta_prompt_options_valid(options))
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_CONTRACT,
            salts_xml_node_location(prompt),
            "VoiceXML prompts require enabled prompt limits");
    if (!is_foreach) {
        status = cmeta_parse_prompt_count(
            count, &parsed_count, diagnostic);
        if (status != VXML_OK) return status;
        status = cmeta_parse_prompt_timeout(
            timeout, &has_timeout, &timeout_us, diagnostic);
        if (status != VXML_OK) return status;
        (void)parsed_count;
        (void)has_timeout;
        (void)timeout_us;
        if (measurement->prompt_count >= options->max_prompts ||
            !cmeta_measure_increment(&measurement->prompt_count))
            return cmeta_program_fail(
                diagnostic, VXML_LIMIT_EXCEEDED,
                salts_xml_node_location(prompt),
                "VoiceXML prompt count exceeds max_prompts");
        if (cond.impl != NULL &&
            !cmeta_measure_increment(&measurement->expression_count))
            return cmeta_program_fail(
                diagnostic, VXML_LIMIT_EXCEEDED,
                salts_xml_attribute_location(cond),
                "VoiceXML prompt condition count overflow");
    }

    for (child_index = 0u;
         child_index < salts_xml_node_child_count(prompt);
         ++child_index) {
        const salts_xml_node child =
            salts_xml_node_child_at(prompt, child_index);
        const salts_xml_node_kind kind = salts_xml_node_type(child);
        if (kind == SALTS_XML_COMMENT ||
            kind == SALTS_XML_PROCESSING_INSTRUCTION)
            continue;
        if (cmeta_node_named(child, "foreach")) {
            size_t child_segments = 0u;
            size_t child_expanded_segments = 0u;
            size_t child_bytes = 0u;
            const size_t child_depth =
                is_foreach ? foreach_depth + 1u : 1u;
            if (is_foreach && foreach_depth == SIZE_MAX)
                return cmeta_program_fail(
                    diagnostic, VXML_LIMIT_EXCEEDED,
                    salts_xml_node_location(child),
                    "VoiceXML foreach depth overflow");
            status = cmeta_measure_prompt(
                child, options, measurement, diagnostic,
                child_depth,
                &child_segments, &child_expanded_segments,
                &child_bytes);
            if (status != VXML_OK) return status;
            if (child_segments == 0u ||
                child_expanded_segments == 0u ||
                nested_segment_count > SIZE_MAX - child_segments ||
                nested_expanded_segment_count >
                    SIZE_MAX - child_expanded_segments ||
                nested_prompt_bytes > SIZE_MAX - child_bytes)
                return cmeta_program_fail(
                    diagnostic, VXML_LIMIT_EXCEEDED,
                    salts_xml_node_location(child),
                    "VoiceXML foreach expansion bounds overflow");
            nested_segment_count += child_segments;
            nested_expanded_segment_count +=
                child_expanded_segments;
            nested_prompt_bytes += child_bytes;
            continue;
        }
        if (kind == SALTS_XML_TEXT) {
            const salts_xml_string_view text =
                salts_xml_node_text_view(child);
            if (text.size > SIZE_MAX - text_bytes)
                return cmeta_program_fail(
                    diagnostic, VXML_LIMIT_EXCEEDED,
                    salts_xml_node_location(child),
                    "VoiceXML prompt text size overflow");
            text_bytes += text.size;
            if (!cmeta_text_whitespace(text)) {
                if (!cmeta_measure_increment(&text_segment_count))
                    return cmeta_program_fail(
                        diagnostic, VXML_LIMIT_EXCEEDED,
                        salts_xml_node_location(child),
                        "VoiceXML prompt text segment count overflow");
                if (text.size > SIZE_MAX - total_prompt_bytes)
                    return cmeta_program_fail(
                        diagnostic, VXML_LIMIT_EXCEEDED,
                        salts_xml_node_location(child),
                        "VoiceXML prompt total bytes overflow");
                total_prompt_bytes += text.size;
            }
            continue;
        }
        if (cmeta_node_named(child, "audio")) {
            const salts_xml_attribute src =
                cmeta_attribute(child, "src");
            size_t fallback_child_index;
            size_t fallback_segment_count = 0u;
            if (!cmeta_measure_increment(&audio_count))
                return cmeta_program_fail(
                    diagnostic, VXML_LIMIT_EXCEEDED,
                    salts_xml_node_location(child),
                    "VoiceXML prompt audio segment count overflow");
            status = cmeta_validate_attributes(
                child, audio_allowed, 1u, diagnostic);
            if (status != VXML_OK) return status;
            if (src.impl == NULL)
                return cmeta_program_fail(
                    diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(child),
                    "VoiceXML audio requires literal src in this profile");
            if (!cmeta_decode_entities(
                    salts_xml_attribute_value(src),
                    NULL, 0u, &audio_src_bytes))
                return cmeta_program_fail(
                    diagnostic, VXML_XML_ERROR,
                    salts_xml_attribute_location(src),
                    "VoiceXML audio src has an invalid XML reference");
            if (audio_src_bytes == 0u ||
                audio_src_bytes > options->max_prompt_bytes)
                return cmeta_program_fail(
                    diagnostic, VXML_LIMIT_EXCEEDED,
                    salts_xml_attribute_location(src),
                    "VoiceXML audio src exceeds max_prompt_bytes");
            if (audio_src_bytes > SIZE_MAX - total_prompt_bytes)
                return cmeta_program_fail(
                    diagnostic, VXML_LIMIT_EXCEEDED,
                    salts_xml_attribute_location(src),
                    "VoiceXML prompt total bytes overflow");
            total_prompt_bytes += audio_src_bytes;

            for (fallback_child_index = 0u;
                 fallback_child_index < salts_xml_node_child_count(child);
                 ++fallback_child_index) {
                const salts_xml_node fallback =
                    salts_xml_node_child_at(child, fallback_child_index);
                const salts_xml_node_kind fallback_kind =
                    salts_xml_node_type(fallback);
                if (fallback_kind == SALTS_XML_COMMENT ||
                    fallback_kind == SALTS_XML_PROCESSING_INSTRUCTION)
                    continue;
                if (fallback_kind == SALTS_XML_TEXT) {
                    const salts_xml_string_view text =
                        salts_xml_node_text_view(fallback);
                    if (cmeta_text_whitespace(text))
                        continue;
                    if (!cmeta_measure_increment(&text_segment_count) ||
                        !cmeta_measure_increment(&fallback_segment_count))
                        return cmeta_program_fail(
                            diagnostic, VXML_LIMIT_EXCEEDED,
                            salts_xml_node_location(fallback),
                            "VoiceXML audio fallback segment count overflow");
                    if (text.size > SIZE_MAX - total_prompt_bytes)
                        return cmeta_program_fail(
                            diagnostic, VXML_LIMIT_EXCEEDED,
                            salts_xml_node_location(fallback),
                            "VoiceXML audio fallback bytes overflow");
                    total_prompt_bytes += text.size;
                    continue;
                }
                if (cmeta_static_ssml_subtree(fallback)) {
                    char *serialized;
                    size_t serialized_size = 0u;
                    if (!cmeta_measure_increment(&ssml_count) ||
                        !cmeta_measure_increment(&fallback_segment_count))
                        return cmeta_program_fail(
                            diagnostic, VXML_LIMIT_EXCEEDED,
                            salts_xml_node_location(fallback),
                            "VoiceXML audio fallback segment count overflow");
                    serialized = salts_xml_node_serialize(
                        fallback, &serialized_size);
                    if (serialized == NULL)
                        return cmeta_program_fail(
                            diagnostic, VXML_ALLOCATION_FAILED,
                            salts_xml_node_location(fallback),
                            "VoiceXML fallback SSML serialization failed");
                    salts_xml_owned_string_free(serialized);
                    if (serialized_size == 0u ||
                        serialized_size > options->max_prompt_bytes ||
                        serialized_size > SIZE_MAX - total_prompt_bytes)
                        return cmeta_program_fail(
                            diagnostic, VXML_LIMIT_EXCEEDED,
                            salts_xml_node_location(fallback),
                            "VoiceXML fallback SSML exceeds prompt bounds");
                    total_prompt_bytes += serialized_size;
                    continue;
                }
                return cmeta_program_fail(
                    diagnostic, VXML_UNSUPPORTED_FEATURE,
                    salts_xml_node_location(fallback),
                    "VoiceXML audio fallback supports static text/SSML only");
            }
            if (fallback_segment_count != 0u &&
                !cmeta_measure_increment(&measurement->prompt_fallback_count))
                return cmeta_program_fail(
                    diagnostic, VXML_LIMIT_EXCEEDED,
                    salts_xml_node_location(child),
                    "VoiceXML prompt fallback table overflow");
            continue;
        }
        if (cmeta_static_ssml_subtree(child)) {
            char *serialized;
            size_t serialized_size = 0u;
            if (!cmeta_measure_increment(&ssml_count))
                return cmeta_program_fail(
                    diagnostic, VXML_LIMIT_EXCEEDED,
                    salts_xml_node_location(child),
                    "VoiceXML SSML segment count overflow");
            serialized = salts_xml_node_serialize(
                child, &serialized_size);
            if (serialized == NULL)
                return cmeta_program_fail(
                    diagnostic, VXML_ALLOCATION_FAILED,
                    salts_xml_node_location(child),
                    "VoiceXML SSML serialization failed");
            salts_xml_owned_string_free(serialized);
            if (serialized_size == 0u ||
                serialized_size > options->max_prompt_bytes)
                return cmeta_program_fail(
                    diagnostic, VXML_LIMIT_EXCEEDED,
                    salts_xml_node_location(child),
                    "VoiceXML SSML segment exceeds max_prompt_bytes");
            if (serialized_size > SIZE_MAX - total_prompt_bytes)
                return cmeta_program_fail(
                    diagnostic, VXML_LIMIT_EXCEEDED,
                    salts_xml_node_location(child),
                    "VoiceXML prompt total bytes overflow");
            total_prompt_bytes += serialized_size;
            continue;
        }
        if (cmeta_node_named(child, "mark")) {
            const salts_xml_attribute name =
                cmeta_attribute(child, "name");
            const salts_xml_attribute nameexpr =
                cmeta_attribute(child, "nameexpr");
            size_t mark_name_bytes = 0u;
            if (!cmeta_measure_increment(&mark_count))
                return cmeta_program_fail(
                    diagnostic, VXML_LIMIT_EXCEEDED,
                    salts_xml_node_location(child),
                    "VoiceXML prompt mark segment count overflow");
            status = cmeta_validate_attributes(
                child, mark_allowed, 2u, diagnostic);
            if (status == VXML_OK)
                status = cmeta_validate_empty_element(
                    child, diagnostic);
            if (status != VXML_OK) return status;
            if ((name.impl == NULL) == (nameexpr.impl == NULL))
                return cmeta_program_fail(
                    diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(child),
                    "VoiceXML mark requires exactly one of name or nameexpr");

            if (nameexpr.impl != NULL) {
                const size_t tail_size =
                    offsetof(
                        vxml_cmeta_compile_options_v1,
                        max_dynamic_mark_name_bytes) +
                    sizeof(options->max_dynamic_mark_name_bytes);
                if (!measurement->version_21)
                    return cmeta_program_fail(
                        diagnostic, VXML_UNSUPPORTED_FEATURE,
                        salts_xml_attribute_location(nameexpr),
                        "VoiceXML mark nameexpr requires version 2.1");
                if (options->struct_size < tail_size ||
                    options->max_dynamic_mark_name_bytes == 0u)
                    return cmeta_program_fail(
                        diagnostic, VXML_INVALID_CONTRACT,
                        salts_xml_attribute_location(nameexpr),
                        "VoiceXML mark nameexpr requires dynamic mark name bound");
                if (!cmeta_measure_increment(
                        &measurement->expression_count) ||
                    !cmeta_measure_increment(
                        &measurement->prompt_mark_expr_count))
                    return cmeta_program_fail(
                        diagnostic, VXML_LIMIT_EXCEEDED,
                        salts_xml_attribute_location(nameexpr),
                        "VoiceXML dynamic mark expression count overflow");
                mark_name_bytes =
                    options->max_dynamic_mark_name_bytes;
            } else {
                if (!cmeta_decode_entities(
                        salts_xml_attribute_value(name),
                        NULL, 0u, &mark_name_bytes))
                    return cmeta_program_fail(
                        diagnostic, VXML_XML_ERROR,
                        salts_xml_attribute_location(name),
                        "VoiceXML mark name has an invalid XML reference");
                if (mark_name_bytes == 0u)
                    return cmeta_program_fail(
                        diagnostic, VXML_INVALID_STRUCTURE,
                        salts_xml_attribute_location(name),
                        "VoiceXML mark name must not be empty");
                if (mark_name_bytes > options->max_prompt_bytes)
                    return cmeta_program_fail(
                        diagnostic, VXML_LIMIT_EXCEEDED,
                        salts_xml_attribute_location(name),
                        "VoiceXML mark name exceeds max_prompt_bytes");
            }
            if (mark_name_bytes > SIZE_MAX - total_prompt_bytes)
                return cmeta_program_fail(
                    diagnostic, VXML_LIMIT_EXCEEDED,
                    salts_xml_node_location(child),
                    "VoiceXML prompt total bytes overflow");
            total_prompt_bytes += mark_name_bytes;
            continue;
        }
        return cmeta_program_fail(
            diagnostic, VXML_UNSUPPORTED_FEATURE,
            salts_xml_node_location(child),
            "VoiceXML prompt child markup is deferred to the media profile");
    }

    {
        size_t direct_segment_count = text_segment_count;
        size_t segment_count;
        size_t expanded_segment_count;
        const size_t tail_size =
            offsetof(vxml_cmeta_compile_options_v1, max_prompt_segments) +
            sizeof(options->max_prompt_segments);
        if (audio_count > SIZE_MAX - direct_segment_count)
            return cmeta_program_fail(
                diagnostic, VXML_LIMIT_EXCEEDED,
                salts_xml_node_location(prompt),
                "VoiceXML prompt segment count overflow");
        direct_segment_count += audio_count;
        if (ssml_count > SIZE_MAX - direct_segment_count)
            return cmeta_program_fail(
                diagnostic, VXML_LIMIT_EXCEEDED,
                salts_xml_node_location(prompt),
                "VoiceXML prompt segment count overflow");
        direct_segment_count += ssml_count;
        if (mark_count > SIZE_MAX - direct_segment_count)
            return cmeta_program_fail(
                diagnostic, VXML_LIMIT_EXCEEDED,
                salts_xml_node_location(prompt),
                "VoiceXML prompt segment count overflow");
        direct_segment_count += mark_count;
        if (direct_segment_count > SIZE_MAX - nested_segment_count)
            return cmeta_program_fail(
                diagnostic, VXML_LIMIT_EXCEEDED,
                salts_xml_node_location(prompt),
                "VoiceXML prompt segment count overflow");
        segment_count = direct_segment_count + nested_segment_count;
        if (direct_segment_count > SIZE_MAX - nested_expanded_segment_count)
            return cmeta_program_fail(
                diagnostic, VXML_LIMIT_EXCEEDED,
                salts_xml_node_location(prompt),
                "VoiceXML prompt expanded segment count overflow");
        expanded_segment_count =
            direct_segment_count + nested_expanded_segment_count;
        if (segment_count == 0u)
            return cmeta_program_fail(
                diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_node_location(prompt),
                "VoiceXML prompt requires literal text, audio, or mark");
        if (is_foreach) {
            if (expanded_segment_count >
                    SIZE_MAX / options->max_prompt_foreach_items)
                return cmeta_program_fail(
                    diagnostic, VXML_LIMIT_EXCEEDED,
                    salts_xml_node_location(prompt),
                    "VoiceXML foreach expanded segment count overflow");
            expanded_segment_count *=
                options->max_prompt_foreach_items;
        }
        if (total_prompt_bytes > SIZE_MAX - nested_prompt_bytes)
            return cmeta_program_fail(
                diagnostic, VXML_LIMIT_EXCEEDED,
                salts_xml_node_location(prompt),
                "VoiceXML prompt content size overflow");
        total_prompt_bytes += nested_prompt_bytes;
        if (total_prompt_bytes > options->max_prompt_bytes)
            return cmeta_program_fail(
                diagnostic, VXML_LIMIT_EXCEEDED,
                salts_xml_node_location(prompt),
                "VoiceXML prompt content exceeds max_prompt_bytes");
        if (segment_count > 1u &&
            (options->struct_size < tail_size ||
             options->max_prompt_segments == 0u ||
             segment_count > options->max_prompt_segments))
            return cmeta_program_fail(
                diagnostic, VXML_LIMIT_EXCEEDED,
                salts_xml_node_location(prompt),
                "mixed VoiceXML prompt exceeds max_prompt_segments");
        if ((is_foreach || nested_segment_count != 0u) &&
            expanded_segment_count > options->max_prompt_expanded_segments)
            return cmeta_program_fail(
                diagnostic, VXML_LIMIT_EXCEEDED,
                salts_xml_node_location(prompt),
                "VoiceXML foreach expansion exceeds max_prompt_expanded_segments");
        if (measurement->prompt_segment_count >
                SIZE_MAX - direct_segment_count)
            return cmeta_program_fail(
                diagnostic, VXML_LIMIT_EXCEEDED,
                salts_xml_node_location(prompt),
                "VoiceXML prompt segment table overflow");
        measurement->prompt_segment_count += direct_segment_count;
        if (out_segment_count != NULL)
            *out_segment_count = segment_count;
        if (out_expanded_segment_count != NULL)
            *out_expanded_segment_count = expanded_segment_count;
        if (out_content_bytes != NULL)
            *out_content_bytes = total_prompt_bytes;
    }

    if (audio_count == 0u && nested_segment_count == 0u &&
        text_bytes > options->max_prompt_bytes)
        return cmeta_program_fail(
            diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_node_location(prompt),
            "VoiceXML prompt text exceeds max_prompt_bytes");
    return VXML_OK;
}


static bool cmeta_menu_dtmf_char(unsigned char value) {
    return (value >= '0' && value <= '9') ||
        value == '*' || value == '#' ||
        (value >= 'A' && value <= 'D') ||
        (value >= 'a' && value <= 'd');
}

static vxml_status cmeta_decode_menu_dtmf(
    salts_xml_attribute attribute,
    bool auto_dtmf,
    size_t auto_ordinal,
    size_t max_bytes,
    char **out_data,
    size_t *out_size,
    vxml_diagnostic *diagnostic) {
    char *decoded = NULL;
    size_t decoded_size = 0u;
    size_t read_index;
    size_t write_index = 0u;
    if (out_data == NULL || out_size == NULL)
        return VXML_INVALID_ARGUMENT;
    *out_data = NULL;
    *out_size = 0u;

    if (attribute.impl == NULL) {
        if (!auto_dtmf)
            return VXML_OK;
        /*
         * VoiceXML assigns implicit digits only to the first nine choices
         * lacking explicit DTMF. Later choices remain valid but have no DTMF.
         */
        if (auto_ordinal >= 9u)
            return VXML_OK;
        decoded = (char *)vxml_malloc(2u);
        if (decoded == NULL)
            return cmeta_program_fail(
                diagnostic, VXML_ALLOCATION_FAILED,
                (salts_xml_location){0},
                "VoiceXML menu DTMF allocation failed");
        decoded[0] = (char)('1' + auto_ordinal);
        decoded[1] = '\0';
        *out_data = decoded;
        *out_size = 1u;
        return VXML_OK;
    }

    if (!cmeta_decode_entities(
            salts_xml_attribute_value(attribute),
            NULL, 0u, &decoded_size) ||
        decoded_size == 0u)
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_attribute_location(attribute),
            "VoiceXML choice dtmf must be non-empty");
    decoded = (char *)vxml_malloc(decoded_size + 1u);
    if (decoded == NULL)
        return cmeta_program_fail(
            diagnostic, VXML_ALLOCATION_FAILED,
            salts_xml_attribute_location(attribute),
            "VoiceXML choice dtmf allocation failed");
    if (!cmeta_decode_entities(
            salts_xml_attribute_value(attribute),
            decoded, decoded_size, &decoded_size)) {
        vxml_free(decoded);
        return cmeta_program_fail(
            diagnostic, VXML_XML_ERROR,
            salts_xml_attribute_location(attribute),
            "VoiceXML choice dtmf decoding changed between passes");
    }

    /*
     * DTMF attribute whitespace is optional. Normalize to the compact token
     * sequence consumed by this provider boundary.
     */
    for (read_index = 0u; read_index < decoded_size; ++read_index) {
        unsigned char ch = (unsigned char)decoded[read_index];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n')
            continue;
        if (!cmeta_menu_dtmf_char(ch)) {
            vxml_free(decoded);
            return cmeta_program_fail(
                diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(attribute),
                "VoiceXML choice dtmf contains an unsupported DTMF symbol");
        }
        if (ch >= 'a' && ch <= 'd')
            ch = (unsigned char)(ch - 'a' + 'A');
        decoded[write_index++] = (char)ch;
    }
    if (write_index == 0u) {
        vxml_free(decoded);
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_attribute_location(attribute),
            "VoiceXML choice dtmf must contain a DTMF token");
    }
    if (write_index > max_bytes) {
        vxml_free(decoded);
        return cmeta_program_fail(
            diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_attribute_location(attribute),
            "VoiceXML choice dtmf exceeds max_menu_choice_bytes");
    }
    decoded[write_index] = '\0';
    decoded_size = write_index;

    if (auto_dtmf &&
        (decoded_size != 1u ||
         (decoded[0] != '0' && decoded[0] != '*' && decoded[0] != '#'))) {
        vxml_free(decoded);
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_attribute_location(attribute),
            "explicit dtmf under menu dtmf=true must be 0, *, or #");
    }
    *out_data = decoded;
    *out_size = decoded_size;
    return VXML_OK;
}


static vxml_status cmeta_menu_choice_accept_mode(
    salts_xml_node menu,
    salts_xml_node choice,
    vxml_cmeta_menu_accept_mode *out_mode,
    vxml_diagnostic *diagnostic) {
    const salts_xml_attribute choice_accept =
        cmeta_attribute(choice, "accept");
    const salts_xml_attribute menu_accept =
        cmeta_attribute(menu, "accept");
    const salts_xml_attribute effective =
        choice_accept.impl != NULL ? choice_accept : menu_accept;
    if (out_mode == NULL) return VXML_INVALID_ARGUMENT;
    *out_mode = VXML_CMETA_MENU_ACCEPT_EXACT;
    if (effective.impl == NULL ||
        cmeta_decoded_equal(
            salts_xml_attribute_value(effective), "exact"))
        return VXML_OK;
    if (cmeta_decoded_equal(
            salts_xml_attribute_value(effective), "approximate")) {
        *out_mode = VXML_CMETA_MENU_ACCEPT_APPROXIMATE;
        return VXML_OK;
    }
    return cmeta_program_fail(
        diagnostic, VXML_INVALID_STRUCTURE,
        salts_xml_attribute_location(effective),
        "VoiceXML menu accept must be exact or approximate");
}

static bool cmeta_choice_space(unsigned char value) {
    return value == ' ' || value == '\t' ||
        value == '\r' || value == '\n';
}

static vxml_status cmeta_menu_choice_grammar(
    salts_xml_node choice,
    const vxml_cmeta_compile_options_v1 *options,
    salts_xml_node *out_grammar,
    vxml_diagnostic *diagnostic) {
    static const char *const allowed[] = {"type", "src"};
    size_t child_index;
    size_t grammar_count = 0u;
    salts_xml_node grammar = {0};
    if (out_grammar == NULL) return VXML_INVALID_ARGUMENT;
    *out_grammar = (salts_xml_node){0};

    for (child_index = 0u;
         child_index < salts_xml_node_child_count(choice);
         ++child_index) {
        const salts_xml_node child =
            salts_xml_node_child_at(choice, child_index);
        const salts_xml_node_kind kind = salts_xml_node_type(child);
        if (kind == SALTS_XML_COMMENT ||
            kind == SALTS_XML_PROCESSING_INSTRUCTION ||
            kind == SALTS_XML_TEXT)
            continue;
        if (!cmeta_node_named(child, "grammar"))
            return cmeta_program_fail(
                diagnostic,
                cmeta_known_profile_element(child)
                    ? VXML_INVALID_STRUCTURE : VXML_UNSUPPORTED_FEATURE,
                salts_xml_node_location(child),
                cmeta_known_profile_element(child)
                    ? "VoiceXML element has invalid choice placement"
                    : "unsupported VoiceXML choice child element");
        ++grammar_count;
        grammar = child;
    }
    if (grammar_count == 0u) return VXML_OK;
    if (grammar_count != 1u)
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_node_location(choice),
            "VoiceXML choice accepts at most one explicit grammar");
    if (!cmeta_menu_grammar_options_valid(options))
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_CONTRACT,
            salts_xml_node_location(grammar),
            "explicit VoiceXML choice grammar requires max_menu_grammar_bytes");

    {
        const salts_xml_attribute type = cmeta_attribute(grammar, "type");
        const salts_xml_attribute src = cmeta_attribute(grammar, "src");
        size_t type_size = 0u;
        size_t src_size = 0u;
        vxml_status status = cmeta_validate_attributes(
            grammar, allowed, 2u, diagnostic);
        if (status == VXML_OK)
            status = cmeta_validate_empty_element(grammar, diagnostic);
        if (status != VXML_OK) return status;
        if (type.impl == NULL || src.impl == NULL)
            return cmeta_program_fail(
                diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_node_location(grammar),
                "explicit VoiceXML choice grammar requires type and src");
        if (!cmeta_decoded_equal(
                salts_xml_attribute_value(type),
                "application/srgs+xml"))
            return cmeta_program_fail(
                diagnostic, VXML_UNSUPPORTED_FEATURE,
                salts_xml_attribute_location(type),
                "menu explicit grammar supports application/srgs+xml only");
        if (!cmeta_decode_entities(
                salts_xml_attribute_value(type), NULL, 0u, &type_size) ||
            !cmeta_decode_entities(
                salts_xml_attribute_value(src), NULL, 0u, &src_size))
            return cmeta_program_fail(
                diagnostic, VXML_XML_ERROR,
                salts_xml_node_location(grammar),
                "VoiceXML choice grammar attribute has an invalid XML reference");
        if (type_size == 0u || src_size == 0u ||
            type_size > options->max_menu_grammar_bytes ||
            src_size > options->max_menu_grammar_bytes)
            return cmeta_program_fail(
                diagnostic, VXML_LIMIT_EXCEEDED,
                salts_xml_node_location(grammar),
                "VoiceXML choice grammar exceeds max_menu_grammar_bytes");
    }
    *out_grammar = grammar;
    return VXML_OK;
}

static vxml_status cmeta_normalize_menu_choice_phrase(
    salts_xml_node choice,
    size_t max_bytes,
    char **out_data,
    size_t *out_size,
    vxml_diagnostic *diagnostic) {
    size_t total = 0u;
    size_t child_index;
    char *buffer;
    size_t write_index = 0u;
    bool pending_space = false;

    if (out_data == NULL || out_size == NULL)
        return VXML_INVALID_ARGUMENT;
    *out_data = NULL;
    *out_size = 0u;

    for (child_index = 0u;
         child_index < salts_xml_node_child_count(choice);
         ++child_index) {
        const salts_xml_node child =
            salts_xml_node_child_at(choice, child_index);
        const salts_xml_node_kind kind = salts_xml_node_type(child);
        if (kind == SALTS_XML_COMMENT ||
            kind == SALTS_XML_PROCESSING_INSTRUCTION)
            continue;
        if (kind == SALTS_XML_TEXT) {
            const salts_xml_string_view text =
                salts_xml_node_text_view(child);
            if (text.size > SIZE_MAX - total)
                return cmeta_program_fail(
                    diagnostic, VXML_LIMIT_EXCEEDED,
                    salts_xml_node_location(child),
                    "VoiceXML choice phrase size overflow");
            total += text.size;
            continue;
        }
        if (cmeta_node_named(child, "grammar"))
            continue;
        return cmeta_program_fail(
            diagnostic,
            cmeta_known_profile_element(child)
                ? VXML_INVALID_STRUCTURE : VXML_UNSUPPORTED_FEATURE,
            salts_xml_node_location(child),
            cmeta_known_profile_element(child)
                ? "VoiceXML element has invalid choice placement"
                : "unsupported VoiceXML choice child element");
    }

    if (total == 0u) return VXML_OK;
    if (total == SIZE_MAX)
        return cmeta_program_fail(
            diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_node_location(choice),
            "VoiceXML choice phrase size overflow");
    buffer = (char *)vxml_malloc(total + 1u);
    if (buffer == NULL)
        return cmeta_program_fail(
            diagnostic, VXML_ALLOCATION_FAILED,
            salts_xml_node_location(choice),
            "VoiceXML choice phrase allocation failed");

    for (child_index = 0u;
         child_index < salts_xml_node_child_count(choice);
         ++child_index) {
        const salts_xml_node child =
            salts_xml_node_child_at(choice, child_index);
        const salts_xml_string_view text =
            salts_xml_node_type(child) == SALTS_XML_TEXT
                ? salts_xml_node_text_view(child)
                : (salts_xml_string_view){0};
        size_t read_index;
        for (read_index = 0u; read_index < text.size; ++read_index) {
            const unsigned char ch =
                (unsigned char)text.data[read_index];
            if (cmeta_choice_space(ch)) {
                if (write_index != 0u) pending_space = true;
                continue;
            }
            if (pending_space) {
                buffer[write_index++] = ' ';
                pending_space = false;
            }
            buffer[write_index++] = (char)ch;
        }
    }
    buffer[write_index] = '\0';
    if (write_index == 0u) {
        vxml_free(buffer);
        return VXML_OK;
    }
    if (write_index > max_bytes) {
        vxml_free(buffer);
        return cmeta_program_fail(
            diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_node_location(choice),
            "VoiceXML choice phrase exceeds max_menu_choice_bytes");
    }
    *out_data = buffer;
    *out_size = write_index;
    return VXML_OK;
}

static vxml_status cmeta_measure_menu_next(
    salts_xml_attribute attribute,
    const vxml_cmeta_compile_options_v1 *options,
    cmeta_program_measurement *measurement,
    const vxml_limits *limits,
    vxml_diagnostic *diagnostic) {
    salts_xml_string_view raw;
    char *decoded = NULL;
    size_t decoded_size = 0u;
    vxml_status status;
    if (attribute.impl == NULL)
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            (salts_xml_location){0},
            "VoiceXML choice next is required");
    if (!cmeta_menu_target_options_valid(options))
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_CONTRACT,
            salts_xml_attribute_location(attribute),
            "VoiceXML choice next requires max_menu_target_bytes");
    raw = salts_xml_attribute_value(attribute);
    if (!cmeta_decode_entities(raw, NULL, 0u, &decoded_size))
        return cmeta_program_fail(
            diagnostic, VXML_XML_ERROR,
            salts_xml_attribute_location(attribute),
            "VoiceXML choice next contains an invalid XML reference");
    if (decoded_size == 0u)
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_attribute_location(attribute),
            "VoiceXML choice next must be nonempty");
    if (decoded_size > options->max_menu_target_bytes)
        return cmeta_program_fail(
            diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_attribute_location(attribute),
            "VoiceXML choice next exceeds max_menu_target_bytes");
    decoded = (char *)vxml_malloc(decoded_size + 1u);
    if (decoded == NULL)
        return cmeta_program_fail(
            diagnostic, VXML_ALLOCATION_FAILED,
            salts_xml_attribute_location(attribute),
            "VoiceXML choice next allocation failed");
    if (!cmeta_decode_entities(raw, decoded, decoded_size, &decoded_size)) {
        vxml_free(decoded);
        return cmeta_program_fail(
            diagnostic, VXML_XML_ERROR,
            salts_xml_attribute_location(attribute),
            "VoiceXML choice next decoding changed between passes");
    }
    decoded[decoded_size] = '\0';
    if (decoded[0] == '#') {
        const salts_xml_string_view fragment = {
            decoded + 1u, decoded_size - 1u};
        if (decoded_size == 1u || !cmeta_is_ncname(fragment)) {
            vxml_free(decoded);
            return cmeta_program_fail(
                diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(attribute),
                "VoiceXML choice next local fragment must name one dialog");
        }
    }
    vxml_free(decoded);
    status = cmeta_measure_name(
        attribute, measurement, limits, diagnostic);
    return status;
}

static vxml_status cmeta_measure_menu(
    salts_xml_node menu,
    const vxml_cmeta_compile_options_v1 *options,
    cmeta_program_measurement *measurement,
    const vxml_limits *limits,
    vxml_diagnostic *diagnostic) {
    static const char *const menu_allowed[] = {"id", "dtmf", "accept"};
    static const char *const choice_allowed[] = {
        "dtmf", "event", "eventexpr", "next", "expr",
        "message", "messageexpr", "accept"};
    const salts_xml_attribute dtmf_attribute =
        cmeta_attribute(menu, "dtmf");
    bool auto_dtmf = false;
    char **seen_dtmf = NULL;
    size_t *seen_sizes = NULL;
    size_t choice_count = 0u;
    size_t implicit_count = 0u;
    size_t child_index;
    vxml_status status;

    if (!cmeta_menu_options_valid(options))
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_CONTRACT,
            salts_xml_node_location(menu),
            "VoiceXML menu requires enabled menu limits");
    status = cmeta_validate_attributes(
        menu, menu_allowed, 3u, diagnostic);
    if (status != VXML_OK) return status;
    status = cmeta_measure_name(
        cmeta_attribute(menu, "id"), measurement, limits, diagnostic);
    if (status != VXML_OK) return status;

    if (dtmf_attribute.impl != NULL) {
        if (cmeta_decoded_equal(
                salts_xml_attribute_value(dtmf_attribute), "true"))
            auto_dtmf = true;
        else if (!cmeta_decoded_equal(
                     salts_xml_attribute_value(dtmf_attribute), "false"))
            return cmeta_program_fail(
                diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(dtmf_attribute),
                "VoiceXML menu dtmf must be true or false");
    }

    for (child_index = 0u;
         child_index < salts_xml_node_child_count(menu);
         ++child_index) {
        const salts_xml_node child =
            salts_xml_node_child_at(menu, child_index);
        if (cmeta_node_ignorable(child)) continue;
        if (!cmeta_node_named(child, "choice"))
            return cmeta_program_fail(
                diagnostic,
                cmeta_known_profile_element(child)
                    ? VXML_INVALID_STRUCTURE : VXML_UNSUPPORTED_FEATURE,
                salts_xml_node_location(child),
                cmeta_known_profile_element(child)
                    ? "VoiceXML element has invalid menu placement"
                    : "unsupported VoiceXML menu child element");
        ++choice_count;
    }
    if (choice_count == 0u)
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_node_location(menu),
            "VoiceXML menu requires at least one choice");
    if (choice_count > options->max_menu_choices ||
        measurement->menu_choice_count >
            SIZE_MAX - choice_count)
        return cmeta_program_fail(
            diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_node_location(menu),
            "VoiceXML menu choice count exceeds limit");

    seen_dtmf = (char **)vxml_calloc(
        choice_count, sizeof(*seen_dtmf));
    seen_sizes = (size_t *)vxml_calloc(
        choice_count, sizeof(*seen_sizes));
    if (seen_dtmf == NULL || seen_sizes == NULL) {
        vxml_free(seen_sizes);
        vxml_free(seen_dtmf);
        return cmeta_program_fail(
            diagnostic, VXML_ALLOCATION_FAILED,
            salts_xml_node_location(menu),
            "VoiceXML menu measurement allocation failed");
    }

    choice_count = 0u;
    for (child_index = 0u;
         child_index < salts_xml_node_child_count(menu);
         ++child_index) {
        const salts_xml_node child =
            salts_xml_node_child_at(menu, child_index);
        const salts_xml_attribute event = cmeta_attribute(child, "event");
        const salts_xml_attribute next = cmeta_attribute(child, "next");
        const salts_xml_attribute explicit_dtmf =
            cmeta_attribute(child, "dtmf");
        char *normalized = NULL;
        size_t normalized_size = 0u;
        char *speech = NULL;
        size_t speech_size = 0u;
        vxml_cmeta_menu_accept_mode accept_mode =
            VXML_CMETA_MENU_ACCEPT_EXACT;
        salts_xml_node grammar = {0};
        size_t prior;
        if (cmeta_node_ignorable(child)) continue;

        status = cmeta_validate_attributes(
            child, choice_allowed,
            sizeof(choice_allowed) / sizeof(choice_allowed[0]),
            diagnostic);
        if (status != VXML_OK) goto done;
        if (cmeta_attribute(child, "expr").impl != NULL ||
            cmeta_attribute(child, "eventexpr").impl != NULL ||
            cmeta_attribute(child, "message").impl != NULL ||
            cmeta_attribute(child, "messageexpr").impl != NULL) {
            status = cmeta_program_fail(
                diagnostic, VXML_UNSUPPORTED_FEATURE,
                salts_xml_node_location(child),
                "dynamic/speech VoiceXML choice is deferred");
            goto done;
        }
        if ((event.impl != NULL) == (next.impl != NULL)) {
            status = cmeta_program_fail(
                diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_node_location(child),
                "VoiceXML choice requires exactly one literal event or next");
            goto done;
        }
        status = cmeta_menu_choice_accept_mode(
            menu, child, &accept_mode, diagnostic);
        if (status != VXML_OK) goto done;
        status = cmeta_menu_choice_grammar(
            child, options, &grammar, diagnostic);
        if (status != VXML_OK) goto done;
        if (event.impl != NULL) {
            if (!cmeta_event_options_valid(options)) {
                status = cmeta_program_fail(
                    diagnostic, VXML_INVALID_CONTRACT,
                    salts_xml_node_location(child),
                    "VoiceXML menu Event requires enabled Event limits");
                goto done;
            }
            status = cmeta_measure_event_name(
                event, options, measurement, limits, diagnostic);
        } else {
            status = cmeta_measure_menu_next(
                next, options, measurement, limits, diagnostic);
        }
        if (status != VXML_OK) goto done;

        if (grammar.impl != NULL) {
            const salts_xml_attribute type =
                cmeta_attribute(grammar, "type");
            const salts_xml_attribute src =
                cmeta_attribute(grammar, "src");
            status = cmeta_measure_name(
                type, measurement, limits, diagnostic);
            if (status != VXML_OK) goto done;
            status = cmeta_measure_name(
                src, measurement, limits, diagnostic);
            if (status != VXML_OK) goto done;
            if (!cmeta_measure_increment(
                    &measurement->menu_grammar_count)) {
                status = cmeta_program_fail(
                    diagnostic, VXML_LIMIT_EXCEEDED,
                    salts_xml_node_location(grammar),
                    "VoiceXML menu grammar row count overflow");
                goto done;
            }
        } else {
            status = cmeta_normalize_menu_choice_phrase(
                child, options->max_menu_choice_bytes,
                &speech, &speech_size, diagnostic);
            if (status != VXML_OK) goto done;
            if (speech_size != 0u &&
                accept_mode ==
                    VXML_CMETA_MENU_ACCEPT_APPROXIMATE &&
                !cmeta_measure_increment(
                    &measurement->menu_speech_policy_count)) {
                vxml_free(speech);
                status = cmeta_program_fail(
                    diagnostic, VXML_LIMIT_EXCEEDED,
                    salts_xml_node_location(child),
                    "VoiceXML menu speech policy count overflow");
                goto done;
            }
        }
        status = cmeta_decode_menu_dtmf(
            explicit_dtmf, auto_dtmf, implicit_count,
            options->max_menu_choice_bytes,
            &normalized, &normalized_size, diagnostic);
        if (status != VXML_OK) {
            vxml_free(speech);
            goto done;
        }
        if (normalized_size == 0u && speech_size == 0u &&
            grammar.impl == NULL) {
            vxml_free(normalized);
            vxml_free(speech);
            status = cmeta_program_fail(
                diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_node_location(child),
                "VoiceXML choice requires DTMF or an exact speech phrase");
            goto done;
        }
        if (explicit_dtmf.impl == NULL)
            ++implicit_count;
        if (normalized_size != 0u) {
            for (prior = 0u; prior < choice_count; ++prior) {
                if (seen_sizes[prior] != 0u &&
                    seen_sizes[prior] == normalized_size &&
                    memcmp(
                        seen_dtmf[prior], normalized,
                        normalized_size) == 0) {
                    vxml_free(normalized);
                    vxml_free(speech);
                    status = cmeta_program_fail(
                        diagnostic, VXML_INVALID_STRUCTURE,
                        salts_xml_node_location(child),
                        "duplicate VoiceXML menu DTMF sequence");
                    goto done;
                }
            }
            if (measurement->name_bytes >
                    SIZE_MAX - (normalized_size + 1u) ||
                measurement->name_bytes + normalized_size + 1u >
                    limits->max_name_bytes) {
                vxml_free(normalized);
                vxml_free(speech);
                status = cmeta_program_fail(
                    diagnostic, VXML_LIMIT_EXCEEDED,
                    salts_xml_node_location(child),
                    "VoiceXML menu bytes exceed max_name_bytes");
                goto done;
            }
            measurement->name_bytes += normalized_size + 1u;
        }
        if (speech_size != 0u) {
            if (measurement->name_bytes >
                    SIZE_MAX - (speech_size + 1u) ||
                measurement->name_bytes + speech_size + 1u >
                    limits->max_name_bytes) {
                vxml_free(normalized);
                vxml_free(speech);
                status = cmeta_program_fail(
                    diagnostic, VXML_LIMIT_EXCEEDED,
                    salts_xml_node_location(child),
                    "VoiceXML menu speech bytes exceed max_name_bytes");
                goto done;
            }
            measurement->name_bytes += speech_size + 1u;
        }
        vxml_free(speech);
        seen_dtmf[choice_count] = normalized;
        seen_sizes[choice_count] = normalized_size;
        ++choice_count;
    }

    if (measurement->menu_count >= options->max_menus ||
        !cmeta_measure_increment(&measurement->menu_count) ||
        !cmeta_measure_increment(&measurement->form_count) ||
        measurement->form_count > limits->max_forms ||
        !cmeta_measure_increment(&measurement->scope_count)) {
        status = cmeta_program_fail(
            diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_node_location(menu),
            "VoiceXML menu/form limit exceeded");
        goto done;
    }
    measurement->menu_choice_count += choice_count;
    status = VXML_OK;

done:
    if (seen_dtmf != NULL) {
        size_t index;
        for (index = 0u; index < choice_count; ++index)
            vxml_free(seen_dtmf[index]);
    }
    vxml_free(seen_sizes);
    vxml_free(seen_dtmf);
    return status;
}

static vxml_status cmeta_measure_field(
    salts_xml_node field,
    bool version_21,
    const vxml_cmeta_compile_options_v1 *options,
    cmeta_program_measurement *measurement,
    const vxml_limits *limits,
    vxml_diagnostic *diagnostic) {
    static const char *const allowed[] = {"name", "cond"};
    static const char *const grammar_allowed[] = {
        "type", "src", "srcexpr"};
    const salts_xml_attribute name = cmeta_attribute(field, "name");
    const salts_xml_attribute cond = cmeta_attribute(field, "cond");
    size_t index;
    size_t grammar_count = 0u;
    size_t filled_count = 0u;
    vxml_status status = cmeta_validate_attributes(
        field, allowed, 2u, diagnostic);
    if (status != VXML_OK) return status;
    if (name.impl == NULL)
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_node_location(field),
            "VoiceXML field requires name");
    if (!cmeta_field_options_valid(options))
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_CONTRACT,
            salts_xml_node_location(field),
            "VoiceXML directed fields require enabled field limits");
    if (measurement->field_count >= options->max_fields ||
        !cmeta_measure_increment(&measurement->field_count))
        return cmeta_program_fail(
            diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_node_location(field),
            "VoiceXML field count exceeds max_fields");
    status = cmeta_measure_name(name, measurement, limits, diagnostic);
    if (status != VXML_OK) return status;
    if (cond.impl != NULL &&
        !cmeta_measure_increment(&measurement->expression_count))
        return cmeta_program_fail(
            diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_attribute_location(cond),
            "VoiceXML field condition count overflow");

    for (index = 0u; index < salts_xml_node_child_count(field); ++index) {
        const salts_xml_node child =
            salts_xml_node_child_at(field, index);
        salts_xml_attribute type;
        salts_xml_attribute src;
        salts_xml_attribute srcexpr;
        size_t type_size = 0u;
        size_t src_size = 0u;
        if (cmeta_node_ignorable(child)) continue;
        if (cmeta_node_named(child, "prompt")) {
            status = cmeta_measure_prompt(
                child, options, measurement, diagnostic,
                0u, NULL, NULL, NULL);
            if (status != VXML_OK) return status;
            continue;
        }
        if (cmeta_node_named(child, "catch") ||
            cmeta_node_named(child, "help") ||
            cmeta_node_named(child, "noinput") ||
            cmeta_node_named(child, "nomatch")) {
            status = cmeta_measure_catch(
                child, options, measurement, limits, diagnostic);
            if (status != VXML_OK) return status;
            continue;
        }
        if (cmeta_node_named(child, "filled")) {
            if (filled_count != 0u)
                return cmeta_program_fail(
                    diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(child),
                    "VoiceXML field accepts at most one filled handler");
            ++filled_count;
            status = cmeta_measure_filled_content(
                child, false, 0u, options,
                measurement, limits, diagnostic);
            if (status != VXML_OK) return status;
            continue;
        }
        if (!cmeta_node_named(child, "grammar"))
            return cmeta_program_fail(
                diagnostic,
                cmeta_known_profile_element(child)
                    ? VXML_INVALID_STRUCTURE : VXML_UNSUPPORTED_FEATURE,
                salts_xml_node_location(child),
                cmeta_known_profile_element(child)
                    ? "VoiceXML element has invalid field placement"
                    : "unsupported VoiceXML field child element");
        if (grammar_count != 0u)
            return cmeta_program_fail(
                diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_node_location(child),
                "VoiceXML field accepts exactly one grammar in this profile");
        ++grammar_count;
        status = cmeta_validate_attributes(
            child, grammar_allowed, 3u, diagnostic);
        if (status == VXML_OK)
            status = cmeta_validate_empty_element(child, diagnostic);
        if (status != VXML_OK) return status;
        type = cmeta_attribute(child, "type");
        src = cmeta_attribute(child, "src");
        srcexpr = cmeta_attribute(child, "srcexpr");
        if (type.impl == NULL ||
            (src.impl == NULL) == (srcexpr.impl == NULL))
            return cmeta_program_fail(
                diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_node_location(child),
                "VoiceXML grammar requires type and exactly one of src or srcexpr");
        if (srcexpr.impl != NULL && !version_21)
            return cmeta_program_fail(
                diagnostic, VXML_UNSUPPORTED_FEATURE,
                salts_xml_attribute_location(srcexpr),
                "VoiceXML grammar srcexpr requires version 2.1");
        if (!cmeta_decoded_equal(
                salts_xml_attribute_value(type),
                "application/srgs+xml"))
            return cmeta_program_fail(
                diagnostic, VXML_UNSUPPORTED_FEATURE,
                salts_xml_attribute_location(type),
                "directed field profile supports application/srgs+xml only");
        if (!cmeta_decode_entities(
                salts_xml_attribute_value(type), NULL, 0u, &type_size))
            return cmeta_program_fail(
                diagnostic, VXML_XML_ERROR,
                salts_xml_attribute_location(type),
                "VoiceXML grammar type has invalid XML reference");
        if (src.impl != NULL &&
            !cmeta_decode_entities(
                salts_xml_attribute_value(src), NULL, 0u, &src_size))
            return cmeta_program_fail(
                diagnostic, VXML_XML_ERROR,
                salts_xml_attribute_location(src),
                "VoiceXML grammar src has invalid XML reference");
        if (type_size == 0u ||
            type_size > options->max_grammar_bytes ||
            (src.impl != NULL &&
             (src_size == 0u ||
              src_size > options->max_grammar_bytes)))
            return cmeta_program_fail(
                diagnostic, VXML_LIMIT_EXCEEDED,
                salts_xml_node_location(child),
                "VoiceXML grammar bytes exceed max_grammar_bytes");
        status = cmeta_measure_name(
            type, measurement, limits, diagnostic);
        if (status != VXML_OK) return status;
        if (src.impl != NULL) {
            status = cmeta_measure_name(
                src, measurement, limits, diagnostic);
            if (status != VXML_OK) return status;
        } else if (!cmeta_measure_increment(
                       &measurement->expression_count)) {
            return cmeta_program_fail(
                diagnostic, VXML_LIMIT_EXCEEDED,
                salts_xml_attribute_location(srcexpr),
                "VoiceXML grammar srcexpr count overflow");
        }
    }
    if (grammar_count != 1u)
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_node_location(field),
            "VoiceXML field requires one grammar");
    return VXML_OK;
}


static vxml_status cmeta_measure_form_grammar(
    salts_xml_node grammar,
    bool version_21,
    const vxml_cmeta_compile_options_v1 *options,
    cmeta_program_measurement *measurement,
    const vxml_limits *limits,
    vxml_diagnostic *diagnostic) {
    static const char *const allowed[] = {
        "type", "src", "srcexpr"};
    const salts_xml_attribute type = cmeta_attribute(grammar, "type");
    const salts_xml_attribute src = cmeta_attribute(grammar, "src");
    const salts_xml_attribute srcexpr =
        cmeta_attribute(grammar, "srcexpr");
    size_t type_size = 0u;
    size_t src_size = 0u;
    vxml_status status = cmeta_validate_attributes(
        grammar, allowed, 3u, diagnostic);
    if (status == VXML_OK)
        status = cmeta_validate_empty_element(grammar, diagnostic);
    if (status != VXML_OK) return status;
    if (!cmeta_field_options_valid(options))
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_CONTRACT,
            salts_xml_node_location(grammar),
            "form-level grammar requires enabled grammar bounds");
    if (type.impl == NULL ||
        (src.impl == NULL) == (srcexpr.impl == NULL))
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_node_location(grammar),
            "form-level grammar requires type and exactly one of src or srcexpr");
    if (srcexpr.impl != NULL && !version_21)
        return cmeta_program_fail(
            diagnostic, VXML_UNSUPPORTED_FEATURE,
            salts_xml_attribute_location(srcexpr),
            "form-level grammar srcexpr requires version 2.1");
    if (!cmeta_decoded_equal(
            salts_xml_attribute_value(type), "application/srgs+xml"))
        return cmeta_program_fail(
            diagnostic, VXML_UNSUPPORTED_FEATURE,
            salts_xml_attribute_location(type),
            "form-level grammar supports application/srgs+xml only");
    if (!cmeta_decode_entities(
            salts_xml_attribute_value(type), NULL, 0u, &type_size))
        return cmeta_program_fail(
            diagnostic, VXML_XML_ERROR,
            salts_xml_attribute_location(type),
            "form-level grammar type has an invalid XML reference");
    if (src.impl != NULL &&
        !cmeta_decode_entities(
            salts_xml_attribute_value(src), NULL, 0u, &src_size))
        return cmeta_program_fail(
            diagnostic, VXML_XML_ERROR,
            salts_xml_attribute_location(src),
            "form-level grammar src has an invalid XML reference");
    if (type_size == 0u ||
        type_size > options->max_grammar_bytes ||
        (src.impl != NULL &&
         (src_size == 0u ||
          src_size > options->max_grammar_bytes)))
        return cmeta_program_fail(
            diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_node_location(grammar),
            "form-level grammar exceeds max_grammar_bytes");
    status = cmeta_measure_name(type, measurement, limits, diagnostic);
    if (status != VXML_OK) return status;
    if (src.impl != NULL)
        return cmeta_measure_name(
            src, measurement, limits, diagnostic);
    if (!cmeta_measure_increment(&measurement->expression_count))
        return cmeta_program_fail(
            diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_attribute_location(srcexpr),
            "form-level grammar srcexpr count overflow");
    return VXML_OK;
}

static vxml_status cmeta_measure_initial(
    salts_xml_node initial,
    const vxml_cmeta_compile_options_v1 *options,
    cmeta_program_measurement *measurement,
    const vxml_limits *limits,
    vxml_diagnostic *diagnostic) {
    static const char *const allowed[] = {"name", "expr", "cond"};
    const salts_xml_attribute name = cmeta_attribute(initial, "name");
    const salts_xml_attribute expr = cmeta_attribute(initial, "expr");
    const salts_xml_attribute cond = cmeta_attribute(initial, "cond");
    vxml_status status;
    if (!cmeta_initial_options_valid(options))
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_CONTRACT,
            salts_xml_node_location(initial),
            "VoiceXML initial requires enabled initial/grammar bounds");
    status = cmeta_validate_attributes(
        initial, allowed, 3u, diagnostic);
    if (status != VXML_OK) return status;
    {
        size_t child_index;
        for (child_index = 0u;
             child_index < salts_xml_node_child_count(initial);
             ++child_index) {
            const salts_xml_node child =
                salts_xml_node_child_at(initial, child_index);
            if (cmeta_node_ignorable(child)) continue;
            if (cmeta_node_named(child, "catch") ||
                cmeta_node_named(child, "help") ||
                cmeta_node_named(child, "noinput") ||
                cmeta_node_named(child, "nomatch")) {
                status = cmeta_measure_catch(
                    child, options, measurement, limits, diagnostic);
                if (status != VXML_OK) return status;
                continue;
            }
            if (cmeta_node_named(child, "prompt")) {
                status = cmeta_measure_prompt(
                    child, options, measurement, diagnostic,
                    0u, NULL, NULL, NULL);
                if (status != VXML_OK) return status;
                continue;
            }
            return cmeta_program_fail(
                diagnostic,
                cmeta_known_profile_element(child)
                    ? VXML_INVALID_STRUCTURE : VXML_UNSUPPORTED_FEATURE,
                salts_xml_node_location(child),
                cmeta_known_profile_element(child)
                    ? "VoiceXML element has invalid initial placement"
                    : "unsupported VoiceXML initial child element");
        }
    }
    if (measurement->initial_count >= options->max_initials ||
        !cmeta_measure_increment(&measurement->initial_count) ||
        !cmeta_measure_increment(&measurement->form_item_count))
        return cmeta_program_fail(
            diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_node_location(initial),
            "VoiceXML initial/form-item count exceeds configured bounds");
    status = cmeta_measure_name(name, measurement, limits, diagnostic);
    if (status != VXML_OK) return status;
    if (expr.impl != NULL &&
        !cmeta_measure_increment(&measurement->expression_count))
        return cmeta_program_fail(
            diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_attribute_location(expr),
            "VoiceXML initial expr count overflow");
    if (cond.impl != NULL &&
        !cmeta_measure_increment(&measurement->expression_count))
        return cmeta_program_fail(
            diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_attribute_location(cond),
            "VoiceXML initial cond count overflow");
    return VXML_OK;
}



static vxml_status cmeta_measure_subdialog_param(
    salts_xml_node param,
    const vxml_cmeta_compile_options_v1 *options,
    cmeta_program_measurement *measurement,
    const vxml_limits *limits,
    vxml_diagnostic *diagnostic) {
    static const char *const allowed[] = {"name", "expr", "value"};
    const salts_xml_attribute name = cmeta_attribute(param, "name");
    const salts_xml_attribute expr = cmeta_attribute(param, "expr");
    const salts_xml_attribute value = cmeta_attribute(param, "value");
    size_t name_size = 0u;
    size_t value_size = 0u;
    vxml_status status;

    if (!cmeta_subdialog_param_options_valid(options))
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_CONTRACT,
            salts_xml_node_location(param),
            "VoiceXML subdialog param requires enabled parameter bounds");
    status = cmeta_validate_attributes(
        param, allowed, sizeof(allowed) / sizeof(allowed[0]), diagnostic);
    if (status == VXML_OK)
        status = cmeta_validate_empty_element(param, diagnostic);
    if (status != VXML_OK) return status;
    if (name.impl == NULL)
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_node_location(param),
            "VoiceXML param requires name");
    if ((expr.impl != NULL) == (value.impl != NULL))
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_node_location(param),
            "VoiceXML param requires exactly one expr or value");

    if (!cmeta_decode_entities(
            salts_xml_attribute_value(name), NULL, 0u, &name_size) ||
        name_size == 0u)
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_attribute_location(name),
            "VoiceXML param name must be non-empty");
    if (name_size > options->max_subdialog_param_name_bytes)
        return cmeta_program_fail(
            diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_attribute_location(name),
            "VoiceXML param name exceeds max_subdialog_param_name_bytes");
    status = cmeta_measure_name(name, measurement, limits, diagnostic);
    if (status != VXML_OK) return status;

    if (value.impl != NULL) {
        if (!cmeta_decode_entities(
                salts_xml_attribute_value(value), NULL, 0u, &value_size))
            return cmeta_program_fail(
                diagnostic, VXML_XML_ERROR,
                salts_xml_attribute_location(value),
                "VoiceXML param value contains an invalid XML reference");
        if (value_size > options->max_subdialog_param_value_bytes)
            return cmeta_program_fail(
                diagnostic, VXML_LIMIT_EXCEEDED,
                salts_xml_attribute_location(value),
                "VoiceXML param value exceeds max_subdialog_param_value_bytes");
        status = cmeta_measure_name(
            value, measurement, limits, diagnostic);
        if (status != VXML_OK) return status;
    } else if (!cmeta_measure_increment(&measurement->expression_count)) {
        return cmeta_program_fail(
            diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_attribute_location(expr),
            "VoiceXML param expression count overflow");
    }

    if (!cmeta_measure_increment(&measurement->subdialog_param_count))
        return cmeta_program_fail(
            diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_node_location(param),
            "VoiceXML subdialog parameter count overflow");
    return VXML_OK;
}

static vxml_status cmeta_measure_subdialog(
    salts_xml_node subdialog,
    const vxml_cmeta_compile_options_v1 *options,
    cmeta_program_measurement *measurement,
    const vxml_limits *limits,
    vxml_diagnostic *diagnostic) {
    static const char *const allowed[] = {
        "name", "src", "srcexpr", "expr", "cond"};
    const salts_xml_attribute name = cmeta_attribute(subdialog, "name");
    const salts_xml_attribute src = cmeta_attribute(subdialog, "src");
    const salts_xml_attribute srcexpr =
        cmeta_attribute(subdialog, "srcexpr");
    const salts_xml_attribute expr = cmeta_attribute(subdialog, "expr");
    const salts_xml_attribute cond = cmeta_attribute(subdialog, "cond");
    size_t uri_size = 0u;
    vxml_status status;

    if (!cmeta_subdialog_options_valid(options))
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_CONTRACT,
            salts_xml_node_location(subdialog),
            "VoiceXML subdialog requires enabled subdialog bounds");

    status = cmeta_validate_attributes(
        subdialog, allowed,
        sizeof(allowed) / sizeof(allowed[0]), diagnostic);
    if (status != VXML_OK) return status;

    if (name.impl == NULL)
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_node_location(subdialog),
            "VoiceXML subdialog requires name");
    if (src.impl != NULL && srcexpr.impl != NULL)
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_node_location(subdialog),
            "VoiceXML subdialog src and srcexpr are mutually exclusive");
    if (srcexpr.impl != NULL)
        return cmeta_program_fail(
            diagnostic, VXML_UNSUPPORTED_FEATURE,
            salts_xml_attribute_location(srcexpr),
            "dynamic VoiceXML subdialog srcexpr is deferred");
    if (src.impl == NULL)
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_node_location(subdialog),
            "VoiceXML subdialog requires literal src");
    if (expr.impl != NULL)
        return cmeta_program_fail(
            diagnostic, VXML_UNSUPPORTED_FEATURE,
            salts_xml_attribute_location(expr),
            "STRUCT-valued VoiceXML subdialog expr is not supported by the current CMeta expression ABI");

    {
        size_t child_index;
        size_t param_count = 0u;
        size_t filled_count = 0u;
        for (child_index = 0u;
             child_index < salts_xml_node_child_count(subdialog);
             ++child_index) {
            const salts_xml_node child =
                salts_xml_node_child_at(subdialog, child_index);
            if (cmeta_node_ignorable(child)) continue;
            if (cmeta_node_named(child, "catch") ||
                cmeta_node_named(child, "help") ||
                cmeta_node_named(child, "noinput") ||
                cmeta_node_named(child, "nomatch")) {
                status = cmeta_measure_catch(
                    child, options, measurement, limits, diagnostic);
                if (status != VXML_OK) return status;
                continue;
            }
            if (cmeta_node_named(child, "filled")) {
                if (filled_count != 0u)
                    return cmeta_program_fail(
                        diagnostic, VXML_INVALID_STRUCTURE,
                        salts_xml_node_location(child),
                        "VoiceXML subdialog accepts at most one filled handler");
                ++filled_count;
                status = cmeta_measure_filled_content(
                    child, false, 0u,
                    options, measurement, limits, diagnostic);
                if (status != VXML_OK) return status;
                continue;
            }
            if (!cmeta_node_named(child, "param"))
                return cmeta_program_fail(
                    diagnostic,
                    cmeta_known_profile_element(child)
                        ? VXML_INVALID_STRUCTURE : VXML_UNSUPPORTED_FEATURE,
                    salts_xml_node_location(child),
                    cmeta_known_profile_element(child)
                        ? "VoiceXML element has invalid subdialog placement"
                        : "unsupported VoiceXML subdialog child element");
            if (!cmeta_subdialog_param_options_valid(options))
                return cmeta_program_fail(
                    diagnostic, VXML_INVALID_CONTRACT,
                    salts_xml_node_location(child),
                    "VoiceXML subdialog param requires enabled parameter bounds");
            if (param_count >= options->max_subdialog_params)
                return cmeta_program_fail(
                    diagnostic, VXML_LIMIT_EXCEEDED,
                    salts_xml_node_location(child),
                    "VoiceXML subdialog parameter count exceeds max_subdialog_params");
            status = cmeta_measure_subdialog_param(
                child, options, measurement, limits, diagnostic);
            if (status != VXML_OK) return status;
            ++param_count;
        }
    }

    if (measurement->subdialog_count >= options->max_subdialogs ||
        !cmeta_measure_increment(&measurement->subdialog_count) ||
        !cmeta_measure_increment(&measurement->form_item_count))
        return cmeta_program_fail(
            diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_node_location(subdialog),
            "VoiceXML subdialog/form-item count exceeds configured bounds");

    status = cmeta_measure_name(
        name, measurement, limits, diagnostic);
    if (status != VXML_OK) return status;
    status = cmeta_measure_name(
        src, measurement, limits, diagnostic);
    if (status != VXML_OK) return status;

    if (!cmeta_decode_entities(
            salts_xml_attribute_value(src), NULL, 0u, &uri_size))
        return cmeta_program_fail(
            diagnostic, VXML_XML_ERROR,
            salts_xml_attribute_location(src),
            "VoiceXML subdialog src contains an invalid XML reference");
    if (uri_size == 0u ||
        uri_size > options->max_subdialog_uri_bytes)
        return cmeta_program_fail(
            diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_attribute_location(src),
            "VoiceXML subdialog src exceeds max_subdialog_uri_bytes");

    if (cond.impl != NULL &&
        !cmeta_measure_increment(&measurement->expression_count))
        return cmeta_program_fail(
            diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_attribute_location(cond),
            "VoiceXML subdialog cond count overflow");
    return VXML_OK;
}

static vxml_status cmeta_record_bool(
    salts_xml_attribute attribute, bool default_value,
    const char *label, bool *out,
    vxml_diagnostic *diagnostic) {
    if (out == NULL) return VXML_INVALID_ARGUMENT;
    *out = default_value;
    if (attribute.impl == NULL) return VXML_OK;
    if (cmeta_decoded_equal(
            salts_xml_attribute_value(attribute), "true")) {
        *out = true;
        return VXML_OK;
    }
    if (cmeta_decoded_equal(
            salts_xml_attribute_value(attribute), "false")) {
        *out = false;
        return VXML_OK;
    }
    return cmeta_program_fail(
        diagnostic, VXML_INVALID_STRUCTURE,
        salts_xml_attribute_location(attribute),
        label);
}

static vxml_status cmeta_measure_record(
    salts_xml_node record,
    const vxml_cmeta_compile_options_v1 *options,
    cmeta_program_measurement *measurement,
    const vxml_limits *limits,
    vxml_diagnostic *diagnostic) {
    static const char *const allowed[] = {
        "name", "expr", "cond", "modal", "beep",
        "maxtime", "finalsilence", "dtmfterm", "type"};
    const salts_xml_attribute name = cmeta_attribute(record, "name");
    const salts_xml_attribute expr = cmeta_attribute(record, "expr");
    const salts_xml_attribute cond = cmeta_attribute(record, "cond");
    const salts_xml_attribute modal = cmeta_attribute(record, "modal");
    const salts_xml_attribute beep = cmeta_attribute(record, "beep");
    const salts_xml_attribute maxtime = cmeta_attribute(record, "maxtime");
    const salts_xml_attribute finalsilence =
        cmeta_attribute(record, "finalsilence");
    const salts_xml_attribute dtmfterm =
        cmeta_attribute(record, "dtmfterm");
    const salts_xml_attribute type = cmeta_attribute(record, "type");
    bool modal_value = true;
    bool ignored_bool = false;
    bool has_maxtime = false;
    bool has_finalsilence = false;
    uint64_t maxtime_us = UINT64_C(0);
    uint64_t finalsilence_us = UINT64_C(0);
    size_t type_size = 0u;
    size_t child_index;
    size_t filled_count = 0u;
    vxml_status status;

    if (!cmeta_record_options_valid(options))
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_CONTRACT,
            salts_xml_node_location(record),
            "VoiceXML record requires enabled record bounds");

    status = cmeta_validate_attributes(
        record, allowed, sizeof(allowed) / sizeof(allowed[0]),
        diagnostic);
    if (status != VXML_OK) return status;
    if (name.impl == NULL)
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_node_location(record),
            "VoiceXML record requires name");
    if (expr.impl != NULL)
        return cmeta_program_fail(
            diagnostic, VXML_UNSUPPORTED_FEATURE,
            salts_xml_attribute_location(expr),
            "VoiceXML record expr is deferred in the bounded CMeta profile");

    status = cmeta_record_bool(
        modal, true,
        "VoiceXML record modal must be true or false",
        &modal_value, diagnostic);
    if (status != VXML_OK) return status;
    if (!modal_value)
        return cmeta_program_fail(
            diagnostic, VXML_UNSUPPORTED_FEATURE,
            salts_xml_attribute_location(modal),
            "VoiceXML record modal=false is deferred until non-local grammar activation exists");
    status = cmeta_record_bool(
        beep, false,
        "VoiceXML record beep must be true or false",
        &ignored_bool, diagnostic);
    if (status != VXML_OK) return status;
    status = cmeta_record_bool(
        dtmfterm, true,
        "VoiceXML record dtmfterm must be true or false",
        &ignored_bool, diagnostic);
    if (status != VXML_OK) return status;

    status = cmeta_parse_prompt_timeout(
        maxtime, &has_maxtime, &maxtime_us, diagnostic);
    if (status != VXML_OK) return status;
    if (has_maxtime &&
        maxtime_us > options->max_record_duration_us)
        return cmeta_program_fail(
            diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_attribute_location(maxtime),
            "VoiceXML record maxtime exceeds max_record_duration_us");

    status = cmeta_parse_prompt_timeout(
        finalsilence, &has_finalsilence,
        &finalsilence_us, diagnostic);
    if (status != VXML_OK) return status;
    if (has_finalsilence &&
        finalsilence_us > options->max_record_final_silence_us)
        return cmeta_program_fail(
            diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_attribute_location(finalsilence),
            "VoiceXML record finalsilence exceeds max_record_final_silence_us");

    status = cmeta_measure_name(
        name, measurement, limits, diagnostic);
    if (status != VXML_OK) return status;
    if (type.impl != NULL) {
        if (!cmeta_decode_entities(
                salts_xml_attribute_value(type), NULL, 0u,
                &type_size))
            return cmeta_program_fail(
                diagnostic, VXML_XML_ERROR,
                salts_xml_attribute_location(type),
                "VoiceXML record type contains an invalid XML reference");
        if (type_size == 0u ||
            type_size > options->max_record_media_type_bytes)
            return cmeta_program_fail(
                diagnostic, VXML_LIMIT_EXCEEDED,
                salts_xml_attribute_location(type),
                "VoiceXML record type exceeds max_record_media_type_bytes");
        status = cmeta_measure_name(
            type, measurement, limits, diagnostic);
        if (status != VXML_OK) return status;
    }

    if (cond.impl != NULL &&
        !cmeta_measure_increment(&measurement->expression_count))
        return cmeta_program_fail(
            diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_attribute_location(cond),
            "VoiceXML record cond count overflow");

    for (child_index = 0u;
         child_index < salts_xml_node_child_count(record);
         ++child_index) {
        const salts_xml_node child =
            salts_xml_node_child_at(record, child_index);
        if (cmeta_node_ignorable(child)) continue;
        if (cmeta_node_named(child, "catch") ||
            cmeta_node_named(child, "help") ||
            cmeta_node_named(child, "noinput") ||
            cmeta_node_named(child, "nomatch")) {
            status = cmeta_measure_catch(
                child, options, measurement, limits, diagnostic);
            if (status != VXML_OK) return status;
            continue;
        }
        if (cmeta_node_named(child, "filled")) {
            if (filled_count != 0u)
                return cmeta_program_fail(
                    diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(child),
                    "VoiceXML record accepts at most one filled handler");
            ++filled_count;
            status = cmeta_measure_filled_content(
                child, false, 0u, options,
                measurement, limits, diagnostic);
            if (status != VXML_OK) return status;
            continue;
        }
        return cmeta_program_fail(
            diagnostic,
            cmeta_known_profile_element(child)
                ? VXML_INVALID_STRUCTURE : VXML_UNSUPPORTED_FEATURE,
            salts_xml_node_location(child),
            cmeta_known_profile_element(child)
                ? "VoiceXML element has invalid record placement"
                : "unsupported VoiceXML record child element");
    }

    if (measurement->record_count >= options->max_records ||
        !cmeta_measure_increment(&measurement->record_count) ||
        !cmeta_measure_increment(&measurement->form_item_count))
        return cmeta_program_fail(
            diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_node_location(record),
            "VoiceXML record/form-item count exceeds configured bounds");
    return VXML_OK;
}

static vxml_status cmeta_transfer_mode_attributes(
    salts_xml_attribute bridge,
    salts_xml_attribute type,
    bool version_21,
    vxml_cmeta_transfer_mode *out_mode,
    vxml_diagnostic *diagnostic) {
    bool bridge_value = false;
    vxml_status status;
    if (out_mode == NULL)
        return VXML_INVALID_ARGUMENT;
    *out_mode = VXML_CMETA_TRANSFER_BLIND;

    if (type.impl != NULL) {
        if (!version_21)
            return cmeta_program_fail(
                diagnostic, VXML_UNSUPPORTED_FEATURE,
                salts_xml_attribute_location(type),
                "VoiceXML transfer type requires version 2.1");
        if (bridge.impl != NULL)
            return cmeta_program_fail(
                diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(type),
                "VoiceXML transfer bridge and type are mutually exclusive");
        if (cmeta_decoded_equal(
                salts_xml_attribute_value(type), "blind"))
            *out_mode = VXML_CMETA_TRANSFER_BLIND;
        else if (cmeta_decoded_equal(
                     salts_xml_attribute_value(type), "bridge"))
            *out_mode = VXML_CMETA_TRANSFER_BRIDGE;
        else if (cmeta_decoded_equal(
                     salts_xml_attribute_value(type),
                     "consultation"))
            *out_mode = VXML_CMETA_TRANSFER_CONSULTATION;
        else
            return cmeta_program_fail(
                diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(type),
                "VoiceXML transfer type must be blind, bridge, or consultation");
        return VXML_OK;
    }

    status = cmeta_record_bool(
        bridge, false,
        "VoiceXML transfer bridge must be true or false",
        &bridge_value, diagnostic);
    if (status != VXML_OK) return status;
    *out_mode = bridge_value
        ? VXML_CMETA_TRANSFER_BRIDGE
        : VXML_CMETA_TRANSFER_BLIND;
    return VXML_OK;
}

static vxml_status cmeta_measure_transfer(
    salts_xml_node transfer,
    const vxml_cmeta_compile_options_v1 *options,
    cmeta_program_measurement *measurement,
    const vxml_limits *limits,
    vxml_diagnostic *diagnostic) {
    static const char *const allowed[] = {
        "name", "expr", "cond", "dest", "destexpr", "bridge",
        "connecttimeout", "maxtime", "transferaudio",
        "aai", "aaiexpr", "type"};
    const salts_xml_attribute name = cmeta_attribute(transfer, "name");
    const salts_xml_attribute expr = cmeta_attribute(transfer, "expr");
    const salts_xml_attribute cond = cmeta_attribute(transfer, "cond");
    const salts_xml_attribute dest = cmeta_attribute(transfer, "dest");
    const salts_xml_attribute destexpr = cmeta_attribute(transfer, "destexpr");
    const salts_xml_attribute bridge = cmeta_attribute(transfer, "bridge");
    const salts_xml_attribute type = cmeta_attribute(transfer, "type");
    const salts_xml_attribute connecttimeout =
        cmeta_attribute(transfer, "connecttimeout");
    const salts_xml_attribute maxtime =
        cmeta_attribute(transfer, "maxtime");
    const salts_xml_attribute transferaudio =
        cmeta_attribute(transfer, "transferaudio");
    const salts_xml_attribute aai = cmeta_attribute(transfer, "aai");
    const salts_xml_attribute aaiexpr =
        cmeta_attribute(transfer, "aaiexpr");
    vxml_cmeta_transfer_mode mode = VXML_CMETA_TRANSFER_BLIND;
    bool has_connect_timeout = false;
    bool has_maxtime = false;
    uint64_t connect_timeout_us = UINT64_C(0);
    uint64_t maxtime_us = UINT64_C(0);
    size_t dest_size = 0u;
    size_t audio_size = 0u;
    size_t child_index;
    size_t filled_count = 0u;
    vxml_status status;

    if (!cmeta_transfer_options_valid(options))
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_CONTRACT,
            salts_xml_node_location(transfer),
            "VoiceXML transfer requires enabled transfer bounds");
    status = cmeta_validate_attributes(
        transfer, allowed, sizeof(allowed) / sizeof(allowed[0]),
        diagnostic);
    if (status != VXML_OK) return status;
    if (name.impl == NULL || dest.impl == NULL)
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_node_location(transfer),
            "VoiceXML transfer requires literal name and dest");
    if (expr.impl != NULL || destexpr.impl != NULL)
        return cmeta_program_fail(
            diagnostic, VXML_UNSUPPORTED_FEATURE,
            expr.impl != NULL
                ? salts_xml_attribute_location(expr)
                : salts_xml_attribute_location(destexpr),
            "dynamic VoiceXML transfer expr/destexpr is deferred");
    if (aai.impl != NULL || aaiexpr.impl != NULL)
        return cmeta_program_fail(
            diagnostic, VXML_UNSUPPORTED_FEATURE,
            aai.impl != NULL
                ? salts_xml_attribute_location(aai)
                : salts_xml_attribute_location(aaiexpr),
            "VoiceXML transfer AAI is deferred in the bounded CMeta profile");
    status = cmeta_transfer_mode_attributes(
        bridge, type, measurement->version_21,
        &mode, diagnostic);
    if (status != VXML_OK) return status;

    if (!cmeta_decode_entities(
            salts_xml_attribute_value(dest), NULL, 0u, &dest_size))
        return cmeta_program_fail(
            diagnostic, VXML_XML_ERROR,
            salts_xml_attribute_location(dest),
            "VoiceXML transfer dest contains an invalid XML reference");
    if (dest_size == 0u || dest_size > options->max_transfer_uri_bytes)
        return cmeta_program_fail(
            diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_attribute_location(dest),
            "VoiceXML transfer dest exceeds max_transfer_uri_bytes");

    status = cmeta_parse_prompt_timeout(
        connecttimeout, &has_connect_timeout,
        &connect_timeout_us, diagnostic);
    if (status != VXML_OK) return status;
    if (has_connect_timeout &&
        connect_timeout_us > options->max_transfer_connect_timeout_us)
        return cmeta_program_fail(
            diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_attribute_location(connecttimeout),
            "VoiceXML transfer connecttimeout exceeds configured bound");

    status = cmeta_parse_prompt_timeout(
        maxtime, &has_maxtime, &maxtime_us, diagnostic);
    if (status != VXML_OK) return status;
    if (has_maxtime &&
        mode != VXML_CMETA_TRANSFER_CONSULTATION &&
        maxtime_us > options->max_transfer_duration_us)
        return cmeta_program_fail(
            diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_attribute_location(maxtime),
            "VoiceXML transfer maxtime exceeds configured bound");

    if (transferaudio.impl != NULL) {
        if (!cmeta_decode_entities(
                salts_xml_attribute_value(transferaudio),
                NULL, 0u, &audio_size))
            return cmeta_program_fail(
                diagnostic, VXML_XML_ERROR,
                salts_xml_attribute_location(transferaudio),
                "VoiceXML transferaudio contains an invalid XML reference");
        if (audio_size == 0u ||
            audio_size > options->max_transfer_uri_bytes)
            return cmeta_program_fail(
                diagnostic, VXML_LIMIT_EXCEEDED,
                salts_xml_attribute_location(transferaudio),
                "VoiceXML transferaudio exceeds max_transfer_uri_bytes");
    }

    status = cmeta_measure_name(name, measurement, limits, diagnostic);
    if (status != VXML_OK) return status;
    status = cmeta_measure_name(dest, measurement, limits, diagnostic);
    if (status != VXML_OK) return status;
    if (transferaudio.impl != NULL) {
        status = cmeta_measure_name(
            transferaudio, measurement, limits, diagnostic);
        if (status != VXML_OK) return status;
    }
    if (cond.impl != NULL &&
        !cmeta_measure_increment(&measurement->expression_count))
        return cmeta_program_fail(
            diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_attribute_location(cond),
            "VoiceXML transfer cond count overflow");

    for (child_index = 0u;
         child_index < salts_xml_node_child_count(transfer);
         ++child_index) {
        const salts_xml_node child =
            salts_xml_node_child_at(transfer, child_index);
        if (cmeta_node_ignorable(child)) continue;
        if (cmeta_node_named(child, "catch") ||
            cmeta_node_named(child, "help") ||
            cmeta_node_named(child, "noinput") ||
            cmeta_node_named(child, "nomatch")) {
            status = cmeta_measure_catch(
                child, options, measurement, limits, diagnostic);
            if (status != VXML_OK) return status;
            continue;
        }
        if (cmeta_node_named(child, "filled")) {
            if (filled_count != 0u)
                return cmeta_program_fail(
                    diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(child),
                    "VoiceXML transfer accepts at most one filled handler");
            ++filled_count;
            status = cmeta_measure_filled_content(
                child, false, 0u, options,
                measurement, limits, diagnostic);
            if (status != VXML_OK) return status;
            continue;
        }
        return cmeta_program_fail(
            diagnostic,
            cmeta_known_profile_element(child)
                ? VXML_INVALID_STRUCTURE : VXML_UNSUPPORTED_FEATURE,
            salts_xml_node_location(child),
            cmeta_known_profile_element(child)
                ? "VoiceXML element has invalid transfer placement"
                : "unsupported VoiceXML transfer child element");
    }

    if (measurement->transfer_count >= options->max_transfers ||
        !cmeta_measure_increment(&measurement->transfer_count) ||
        !cmeta_measure_increment(&measurement->form_item_count))
        return cmeta_program_fail(
            diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_node_location(transfer),
            "VoiceXML transfer/form-item count exceeds configured bounds");
    return VXML_OK;
}

static vxml_status cmeta_measure_fetchaudio_property(
    salts_xml_node property,
    const vxml_limits *limits,
    cmeta_program_measurement *measurement,
    bool *out_recognized,
    vxml_diagnostic *diagnostic) {
    static const char *const allowed[] = {"name", "value"};
    const salts_xml_attribute name = cmeta_attribute(property, "name");
    const salts_xml_attribute value = cmeta_attribute(property, "value");
    bool has_time = false;
    uint64_t time_us = UINT64_C(0);
    size_t decoded_size = 0u;
    vxml_status status;

    if (out_recognized == NULL) return VXML_INVALID_ARGUMENT;
    *out_recognized = false;
    status = cmeta_validate_attributes(property, allowed, 2u, diagnostic);
    if (status == VXML_OK)
        status = cmeta_validate_empty_element(property, diagnostic);
    if (status != VXML_OK) return status;
    if (name.impl == NULL || value.impl == NULL)
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_node_location(property),
            "VoiceXML property requires name and value");

    if (cmeta_decoded_equal(
            salts_xml_attribute_value(name), "fetchaudio")) {
        *out_recognized = true;
        if (!cmeta_decode_entities(
                salts_xml_attribute_value(value),
                NULL, 0u, &decoded_size))
            return cmeta_program_fail(
                diagnostic, VXML_XML_ERROR,
                salts_xml_attribute_location(value),
                "VoiceXML fetchaudio contains an invalid XML reference");
        if (decoded_size == 0u)
            return cmeta_program_fail(
                diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(value),
                "VoiceXML fetchaudio must be non-empty");
        return cmeta_measure_name(
            value, measurement, limits, diagnostic);
    }

    if (cmeta_decoded_equal(
            salts_xml_attribute_value(name), "fetchaudiodelay") ||
        cmeta_decoded_equal(
            salts_xml_attribute_value(name), "fetchaudiominimum")) {
        *out_recognized = true;
        status = cmeta_parse_prompt_timeout(
            value, &has_time, &time_us, diagnostic);
        if (status != VXML_OK) return status;
        if (!has_time)
            return cmeta_program_fail(
                diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(value),
                "VoiceXML fetch-audio timing property requires a time designation");
        return VXML_OK;
    }
    return VXML_OK;
}

static vxml_status cmeta_measure_data_fetch_property(
    salts_xml_node property,
    bool version_21,
    bool *out_recognized,
    vxml_diagnostic *diagnostic) {
    static const char *const allowed[] = {"name", "value"};
    const salts_xml_attribute name = cmeta_attribute(property, "name");
    const salts_xml_attribute value = cmeta_attribute(property, "value");
    bool has_value = false;
    uint64_t parsed = UINT64_C(0);
    vxml_status status;

    if (out_recognized == NULL)
        return VXML_INVALID_ARGUMENT;
    *out_recognized = false;
    status = cmeta_validate_attributes(property, allowed, 2u, diagnostic);
    if (status == VXML_OK)
        status = cmeta_validate_empty_element(property, diagnostic);
    if (status != VXML_OK) return status;
    if (name.impl == NULL || value.impl == NULL)
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_node_location(property),
            "VoiceXML property requires name and value");

    if (cmeta_decoded_equal(
            salts_xml_attribute_value(name), "fetchtimeout")) {
        *out_recognized = true;
        status = cmeta_parse_prompt_timeout(
            value, &has_value, &parsed, diagnostic);
        if (status != VXML_OK) return status;
        return has_value
            ? VXML_OK
            : cmeta_program_fail(
                diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(value),
                "VoiceXML fetchtimeout requires a time designation");
    }

    if (cmeta_decoded_equal(
            salts_xml_attribute_value(name), "datafetchhint")) {
        *out_recognized = true;
        if (!version_21)
            return cmeta_program_fail(
                diagnostic, VXML_UNSUPPORTED_FEATURE,
                salts_xml_attribute_location(name),
                "VoiceXML datafetchhint requires version 2.1");
        if (!cmeta_decoded_equal(
                salts_xml_attribute_value(value), "prefetch") &&
            !cmeta_decoded_equal(
                salts_xml_attribute_value(value), "safe"))
            return cmeta_program_fail(
                diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(value),
                "VoiceXML datafetchhint must be prefetch or safe");
        return VXML_OK;
    }

    if (cmeta_decoded_equal(
            salts_xml_attribute_value(name), "datamaxage") ||
        cmeta_decoded_equal(
            salts_xml_attribute_value(name), "datamaxstale")) {
        *out_recognized = true;
        if (!version_21)
            return cmeta_program_fail(
                diagnostic, VXML_UNSUPPORTED_FEATURE,
                salts_xml_attribute_location(name),
                "VoiceXML data cache properties require version 2.1");
        return cmeta_parse_nonnegative_seconds(
            value, &has_value, &parsed, diagnostic);
    }
    return VXML_OK;
}

static vxml_status cmeta_measure_record_utterance_property(
    salts_xml_node property,
    bool version_21,
    const vxml_cmeta_compile_options_v1 *options,
    cmeta_program_measurement *measurement,
    const vxml_limits *limits,
    bool *saw_record_utterance,
    bool *record_utterance_enabled,
    bool *saw_record_utterance_type,
    vxml_diagnostic *diagnostic) {
    static const char *const allowed[] = {"name", "value"};
    const salts_xml_attribute name = cmeta_attribute(property, "name");
    const salts_xml_attribute value = cmeta_attribute(property, "value");
    vxml_status status;

    if (!version_21)
        return cmeta_program_fail(
            diagnostic, VXML_UNSUPPORTED_FEATURE,
            salts_xml_node_location(property),
            "VoiceXML recordutterance properties require version 2.1");
    status = cmeta_validate_attributes(property, allowed, 2u, diagnostic);
    if (status == VXML_OK)
        status = cmeta_validate_empty_element(property, diagnostic);
    if (status != VXML_OK) return status;
    if (name.impl == NULL || value.impl == NULL)
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_node_location(property),
            "VoiceXML property requires name and value");

    if (cmeta_decoded_equal(
            salts_xml_attribute_value(name), "recordutterance")) {
        if (*saw_record_utterance)
            return cmeta_program_fail(
                diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(name),
                "duplicate VoiceXML recordutterance property");
        *saw_record_utterance = true;
        if (!cmeta_decoded_equal(
                salts_xml_attribute_value(value), "true") &&
            !cmeta_decoded_equal(
                salts_xml_attribute_value(value), "false"))
            return cmeta_program_fail(
                diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(value),
                "VoiceXML recordutterance must be true or false");
        *record_utterance_enabled = cmeta_decoded_equal(
            salts_xml_attribute_value(value), "true");
        if (*record_utterance_enabled &&
            !cmeta_collect_recording_options_valid(options))
            return cmeta_program_fail(
                diagnostic, VXML_INVALID_CONTRACT,
                salts_xml_attribute_location(value),
                "VoiceXML recorded utterance requires enabled compile bounds");
        return VXML_OK;
    }

    {
        bool fetch_recognized = false;
        status = cmeta_measure_fetchaudio_property(
            property, limits, measurement,
            &fetch_recognized, diagnostic);
        if (status != VXML_OK) return status;
        if (fetch_recognized) return VXML_OK;
    }
    {
        bool data_recognized = false;
        status = cmeta_measure_data_fetch_property(
            property, version_21,
            &data_recognized, diagnostic);
        if (status != VXML_OK) return status;
        if (data_recognized) return VXML_OK;
    }

    if (cmeta_decoded_equal(
            salts_xml_attribute_value(name), "recordutterancetype")) {
        size_t decoded_size = 0u;
        if (*saw_record_utterance_type)
            return cmeta_program_fail(
                diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(name),
                "duplicate VoiceXML recordutterancetype property");
        *saw_record_utterance_type = true;
        if (!cmeta_collect_recording_options_valid(options))
            return cmeta_program_fail(
                diagnostic, VXML_INVALID_CONTRACT,
                salts_xml_attribute_location(value),
                "VoiceXML recordutterancetype requires enabled compile bounds");
        if (!cmeta_decode_entities(
                salts_xml_attribute_value(value),
                NULL, 0u, &decoded_size))
            return cmeta_program_fail(
                diagnostic, VXML_XML_ERROR,
                salts_xml_attribute_location(value),
                "VoiceXML recordutterancetype contains an invalid XML reference");
        if (decoded_size == 0u)
            return cmeta_program_fail(
                diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(value),
                "VoiceXML recordutterancetype must be non-empty");
        if (decoded_size >
                options->max_collect_recording_media_type_bytes)
            return cmeta_program_fail(
                diagnostic, VXML_LIMIT_EXCEEDED,
                salts_xml_attribute_location(value),
                "VoiceXML recordutterancetype exceeds configured media-type bytes");
        return cmeta_measure_name(
            value, measurement, limits, diagnostic);
    }

    return cmeta_program_fail(
        diagnostic, VXML_UNSUPPORTED_FEATURE,
        salts_xml_attribute_location(name),
        "unsupported VoiceXML property in bounded CMeta profile");
}

static vxml_status cmeta_measure_form(
    salts_xml_node form,
    bool version_21,
    const vxml_cmeta_compile_options_v1 *options,
    cmeta_program_measurement *measurement,
    const vxml_limits *limits, vxml_diagnostic *diagnostic) {
    size_t index;
    size_t pre_index;
    size_t form_field_count = 0u;
    size_t form_initial_count = 0u;
    size_t form_subdialog_count = 0u;
    size_t form_record_count = 0u;
    size_t form_transfer_count = 0u;
    size_t grammar_count = 0u;
    bool saw_block = false;
    bool saw_directed = false;
    bool saw_filled = false;
    bool saw_record_utterance = false;
    bool record_utterance_enabled = false;
    bool saw_record_utterance_type = false;
    const size_t first_block = measurement->block_count;
    const size_t first_field = measurement->field_count;
    const size_t first_initial = measurement->initial_count;
    const size_t first_subdialog = measurement->subdialog_count;
    const size_t first_record = measurement->record_count;
    const size_t first_transfer = measurement->transfer_count;

    for (pre_index = 0u;
         pre_index < salts_xml_node_child_count(form);
         ++pre_index) {
        const salts_xml_node child =
            salts_xml_node_child_at(form, pre_index);
        if (cmeta_node_named(child, "field"))
            ++form_field_count;
        else if (cmeta_node_named(child, "initial"))
            ++form_initial_count;
        else if (cmeta_node_named(child, "subdialog"))
            ++form_subdialog_count;
        else if (cmeta_node_named(child, "record"))
            ++form_record_count;
        else if (cmeta_node_named(child, "transfer"))
            ++form_transfer_count;
        else if (cmeta_node_named(child, "grammar"))
            ++grammar_count;
    }

    {
        static const char *const allowed[] = {"id"};
        const vxml_status status = cmeta_validate_attributes(
            form, allowed, 1u, diagnostic);
        if (status != VXML_OK) return status;
    }
    {
        const vxml_status status = cmeta_measure_name(
            cmeta_attribute(form, "id"), measurement, limits, diagnostic);
        if (status != VXML_OK) return status;
    }
    if (!cmeta_measure_increment(&measurement->form_count) ||
        measurement->form_count > limits->max_forms ||
        !cmeta_measure_increment(&measurement->scope_count))
        return cmeta_program_fail(
            diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_node_location(form), "VoiceXML form limit exceeded");

    if (form_initial_count != 0u) {
        if (!cmeta_initial_options_valid(options))
            return cmeta_program_fail(
                diagnostic, VXML_INVALID_CONTRACT,
                salts_xml_node_location(form),
                "VoiceXML initial requires enabled initial limits");
        if (form_field_count == 0u)
            return cmeta_program_fail(
                diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_node_location(form),
                "VoiceXML mixed-initiative form requires at least one field");
        if (grammar_count != 1u)
            return cmeta_program_fail(
                diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_node_location(form),
                "VoiceXML form with initial requires exactly one form grammar");
    } else if (grammar_count != 0u) {
        return cmeta_program_fail(
            diagnostic, VXML_UNSUPPORTED_FEATURE,
            salts_xml_node_location(form),
            "form-level grammar is enabled only for mixed-initiative initial");
    }

    for (index = 0u; index < salts_xml_node_child_count(form); ++index) {
        const salts_xml_node child = salts_xml_node_child_at(form, index);
        if (cmeta_node_ignorable(child)) continue;

        if (cmeta_node_named(child, "property")) {
            vxml_status property_status;
            if (saw_block || saw_directed || saw_filled)
                return cmeta_program_fail(
                    diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(child),
                    "form property must precede form items");
            property_status = cmeta_measure_record_utterance_property(
                child, version_21, options, measurement, limits,
                &saw_record_utterance,
                &record_utterance_enabled,
                &saw_record_utterance_type,
                diagnostic);
            if (property_status != VXML_OK) return property_status;
            continue;
        }

        if (cmeta_node_named(child, "data")) {
            vxml_status data_status;
            if (saw_block || saw_directed || saw_filled)
                return cmeta_program_fail(
                    diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(child),
                    "form data must precede form items");
            data_status = cmeta_measure_data(
                child, options, measurement, limits, diagnostic);
            if (data_status != VXML_OK) return data_status;
            if (!cmeta_measure_increment(
                    &measurement->initializer_count))
                return cmeta_program_fail(
                    diagnostic, VXML_LIMIT_EXCEEDED,
                    salts_xml_node_location(child),
                    "VoiceXML initializer count overflow");
            continue;
        }

        if (cmeta_node_named(child, "script")) {
            if (saw_block || saw_directed || saw_filled)
                return cmeta_program_fail(diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(child), "form scripts must precede form items");
            const vxml_status script_status = cmeta_measure_script(
                child, options, measurement, true, diagnostic);
            if (script_status != VXML_OK) return script_status;
            continue;
        }

        if (cmeta_node_named(child, "var")) {
            const salts_xml_attribute expression =
                cmeta_attribute(child, "expr");
            vxml_status declaration_status =
                cmeta_validate_variable_element(child, diagnostic);
            if (declaration_status != VXML_OK) return declaration_status;
            declaration_status = cmeta_measure_name(
                cmeta_attribute(child, "name"), measurement,
                limits, diagnostic);
            if (declaration_status != VXML_OK) return declaration_status;
            if (saw_block || saw_directed || saw_filled)
                return cmeta_program_fail(
                    diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(child),
                    "form variables must precede form items");
            if (!cmeta_measure_increment(
                    &measurement->declaration_count) ||
                !cmeta_measure_increment(
                    &measurement->initializer_count) ||
                (expression.impl != NULL &&
                 !cmeta_measure_increment(
                     &measurement->expression_count)))
                return cmeta_program_fail(
                    diagnostic, VXML_LIMIT_EXCEEDED,
                    salts_xml_node_location(child),
                    "VoiceXML declaration/initializer count overflow");
            continue;
        }

        if (cmeta_node_named(child, "grammar")) {
            if (saw_block || saw_directed || saw_filled ||
                form_initial_count == 0u)
                return cmeta_program_fail(
                    diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(child),
                    "form grammar must precede mixed-initiative form items");
            {
                const vxml_status grammar_status =
                    cmeta_measure_form_grammar(
                        child, version_21, options,
                        measurement, limits, diagnostic);
                if (grammar_status != VXML_OK) return grammar_status;
            }
            continue;
        }

        if (cmeta_node_named(child, "catch") ||
            cmeta_node_named(child, "help") ||
            cmeta_node_named(child, "noinput") ||
            cmeta_node_named(child, "nomatch")) {
            const vxml_status catch_status = cmeta_measure_catch(
                child, options, measurement, limits, diagnostic);
            if (catch_status != VXML_OK) return catch_status;
            continue;
        }

        if (cmeta_node_named(child, "initial")) {
            if (saw_block || saw_filled)
                return cmeta_program_fail(
                    diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(child),
                    "initial and block form items cannot mix in this profile");
            saw_directed = true;
            {
                const vxml_status initial_status = cmeta_measure_initial(
                    child, options, measurement, limits, diagnostic);
                if (initial_status != VXML_OK) return initial_status;
            }
            continue;
        }

        if (cmeta_node_named(child, "subdialog")) {
            if (saw_block || saw_filled)
                return cmeta_program_fail(
                    diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(child),
                    "subdialog and block form items cannot mix in this profile");
            saw_directed = true;
            {
                const vxml_status subdialog_status =
                    cmeta_measure_subdialog(
                        child, options, measurement, limits, diagnostic);
                if (subdialog_status != VXML_OK)
                    return subdialog_status;
            }
            continue;
        }

        if (cmeta_node_named(child, "record")) {
            if (saw_block || saw_filled)
                return cmeta_program_fail(
                    diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(child),
                    "record and block form items cannot mix in this profile");
            saw_directed = true;
            {
                const vxml_status record_status =
                    cmeta_measure_record(
                        child, options, measurement, limits, diagnostic);
                if (record_status != VXML_OK)
                    return record_status;
            }
            continue;
        }

        if (cmeta_node_named(child, "transfer")) {
            if (saw_block || saw_filled)
                return cmeta_program_fail(
                    diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(child),
                    "transfer and block form items cannot mix in this profile");
            saw_directed = true;
            {
                const vxml_status transfer_status =
                    cmeta_measure_transfer(
                        child, options, measurement, limits, diagnostic);
                if (transfer_status != VXML_OK)
                    return transfer_status;
            }
            continue;
        }

        if (cmeta_node_named(child, "field")) {
            if (saw_block || saw_filled)
                return cmeta_program_fail(
                    diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(child),
                    "directed and block form items cannot mix in this profile");
            saw_directed = true;
            {
                const vxml_status field_status = cmeta_measure_field(
                    child, version_21, options,
                    measurement, limits, diagnostic);
                if (field_status != VXML_OK) return field_status;
            }
            if (!cmeta_measure_increment(&measurement->form_item_count))
                return cmeta_program_fail(
                    diagnostic, VXML_LIMIT_EXCEEDED,
                    salts_xml_node_location(child),
                    "VoiceXML form-item count overflow");
            continue;
        }

        if (cmeta_node_named(child, "filled")) {
            size_t result_target_count;
            if (saw_block || !saw_directed ||
                measurement->field_count - first_field != form_field_count ||
                measurement->initial_count - first_initial !=
                    form_initial_count ||
                measurement->subdialog_count - first_subdialog !=
                    form_subdialog_count ||
                measurement->record_count - first_record !=
                    form_record_count ||
                measurement->transfer_count - first_transfer !=
                    form_transfer_count)
                return cmeta_program_fail(
                    diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(child),
                    "form filled must follow all directed form items");
            if (form_record_count != 0u)
                return cmeta_program_fail(
                    diagnostic, VXML_UNSUPPORTED_FEATURE,
                    salts_xml_node_location(child),
                    "form-level filled targeting record is deferred until record result variables join the form scope");
            if (form_field_count > SIZE_MAX - form_subdialog_count ||
                form_field_count + form_subdialog_count >
                    SIZE_MAX - form_transfer_count)
                return cmeta_program_fail(
                    diagnostic, VXML_LIMIT_EXCEEDED,
                    salts_xml_node_location(child),
                    "VoiceXML filled default target count overflow");
            result_target_count =
                form_field_count + form_subdialog_count +
                form_transfer_count;
            saw_filled = true;
            {
                const vxml_status filled_status =
                    cmeta_measure_filled_content(
                        child, true, result_target_count, options,
                        measurement, limits, diagnostic);
                if (filled_status != VXML_OK)
                    return filled_status;
            }
            continue;
        }

        if (!cmeta_node_named(child, "block"))
            return cmeta_program_fail(
                diagnostic,
                cmeta_known_profile_element(child)
                    ? VXML_INVALID_STRUCTURE : VXML_UNSUPPORTED_FEATURE,
                salts_xml_node_location(child),
                cmeta_known_profile_element(child)
                    ? "VoiceXML element has invalid form placement"
                    : "unsupported VoiceXML form child element");
        if (saw_directed)
            return cmeta_program_fail(
                diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_node_location(child),
                "directed and block form items cannot mix in this profile");
        saw_block = true;
        {
            const vxml_status status = cmeta_measure_block(
                child, options, measurement, limits, diagnostic);
            if (status != VXML_OK) return status;
        }
    }

    if (record_utterance_enabled && form_initial_count != 0u)
        return cmeta_program_fail(
            diagnostic, VXML_UNSUPPORTED_FEATURE,
            salts_xml_node_location(form),
            "recordutterance with mixed-initiative initial is deferred; use directed fields");

    if (measurement->block_count == first_block &&
        measurement->field_count == first_field &&
        measurement->initial_count == first_initial &&
        measurement->subdialog_count == first_subdialog &&
        measurement->record_count == first_record &&
        measurement->transfer_count == first_transfer)
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_node_location(form),
            "VoiceXML form requires at least one form item");
    return VXML_OK;
}

static vxml_status cmeta_measure_data(
    salts_xml_node node,
    const vxml_cmeta_compile_options_v1 *options,
    cmeta_program_measurement *measurement,
    const vxml_limits *limits,
    vxml_diagnostic *diagnostic) {
    static const char *const allowed[] = {
        "name", "src", "srcexpr", "method", "namelist", "enctype",
        "fetchaudio", "fetchhint", "fetchtimeout", "maxage", "maxstale"};
    const salts_xml_attribute name = cmeta_attribute(node, "name");
    const salts_xml_attribute src = cmeta_attribute(node, "src");
    const salts_xml_attribute srcexpr = cmeta_attribute(node, "srcexpr");
    const salts_xml_attribute method = cmeta_attribute(node, "method");
    const salts_xml_attribute namelist = cmeta_attribute(node, "namelist");
    const salts_xml_attribute enctype = cmeta_attribute(node, "enctype");
    const salts_xml_attribute fetchaudio =
        cmeta_attribute(node, "fetchaudio");
    const salts_xml_attribute fetchhint =
        cmeta_attribute(node, "fetchhint");
    const salts_xml_attribute fetchtimeout =
        cmeta_attribute(node, "fetchtimeout");
    const salts_xml_attribute maxage =
        cmeta_attribute(node, "maxage");
    const salts_xml_attribute maxstale =
        cmeta_attribute(node, "maxstale");
    const bool dynamic_request =
        srcexpr.impl != NULL || method.impl != NULL ||
        namelist.impl != NULL || enctype.impl != NULL;
    size_t first_location;
    bool has_policy_value = false;
    uint64_t policy_value = UINT64_C(0);
    vxml_status status = cmeta_validate_attributes(
        node, allowed, sizeof(allowed) / sizeof(allowed[0]), diagnostic);
    if (status == VXML_OK)
        status = cmeta_validate_empty_element(node, diagnostic);
    if (status != VXML_OK) return status;
    if (name.impl == NULL ||
        ((src.impl == NULL) == (srcexpr.impl == NULL)))
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_node_location(node),
            "VoiceXML data requires name and exactly one of src or srcexpr");
    if (!cmeta_external_data_options_valid(options))
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_CONTRACT,
            salts_xml_node_location(node),
            "VoiceXML external data requires enabled DataBind limits");
    if (dynamic_request) {
        if (!measurement->version_21)
            return cmeta_program_fail(
                diagnostic, VXML_UNSUPPORTED_FEATURE,
                salts_xml_node_location(node),
                "dynamic VoiceXML data requests require version 2.1");
        if (!cmeta_dynamic_data_options_valid(options))
            return cmeta_program_fail(
                diagnostic, VXML_INVALID_CONTRACT,
                salts_xml_node_location(node),
                "dynamic VoiceXML data requires enabled request bounds");
    }
    if (measurement->external_data_count >=
            options->max_external_data_resources ||
        !cmeta_measure_increment(&measurement->external_data_count))
        return cmeta_program_fail(
            diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_node_location(node),
            "VoiceXML external data resource count exceeds limit");
    status = cmeta_measure_name(name, measurement, limits, diagnostic);
    if (status != VXML_OK) return status;
    if (src.impl != NULL) {
        size_t decoded_size = 0u;
        status = cmeta_measure_name(src, measurement, limits, diagnostic);
        if (status != VXML_OK) return status;
        if (!cmeta_decode_entities(
                salts_xml_attribute_value(src), NULL, 0u, &decoded_size))
            return cmeta_program_fail(
                diagnostic, VXML_XML_ERROR,
                salts_xml_attribute_location(src),
                "VoiceXML data src contains an invalid XML reference");
        if (decoded_size == 0u ||
            decoded_size > options->max_data_uri_bytes)
            return cmeta_program_fail(
                diagnostic,
                decoded_size > options->max_data_uri_bytes
                    ? VXML_LIMIT_EXCEEDED
                    : VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(src),
                "VoiceXML data src must be a bounded non-empty URI");
    } else {
        if (!cmeta_measure_increment(&measurement->expression_count))
            return cmeta_program_fail(
                diagnostic, VXML_LIMIT_EXCEEDED,
                salts_xml_attribute_location(srcexpr),
                "VoiceXML data srcexpr count overflow");
    }
    if (method.impl != NULL &&
        !cmeta_decoded_equal(
            salts_xml_attribute_value(method), "get") &&
        !cmeta_decoded_equal(
            salts_xml_attribute_value(method), "post"))
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_attribute_location(method),
            "VoiceXML data method must be get or post");
    if (enctype.impl != NULL &&
        !cmeta_decoded_equal(
            salts_xml_attribute_value(enctype),
            "application/x-www-form-urlencoded") &&
        !cmeta_decoded_equal(
            salts_xml_attribute_value(enctype),
            "multipart/form-data"))
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_attribute_location(enctype),
            "VoiceXML data enctype is unsupported");
    if (enctype.impl != NULL &&
        (method.impl == NULL ||
         cmeta_decoded_equal(
             salts_xml_attribute_value(method), "get")))
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_attribute_location(enctype),
            "VoiceXML data enctype applies only to POST");
    first_location = measurement->location_count;
    if (namelist.impl != NULL) {
        status = cmeta_measure_namelist(
            namelist, measurement, limits, diagnostic);
        if (status != VXML_OK) return status;
        if (measurement->location_count - first_location >
                options->max_data_namelist_fields)
            return cmeta_program_fail(
                diagnostic, VXML_LIMIT_EXCEEDED,
                salts_xml_attribute_location(namelist),
                "VoiceXML data namelist exceeds configured field count");
    }
    if (fetchaudio.impl != NULL) {
        size_t decoded_size = 0u;
        status = cmeta_measure_name(
            fetchaudio, measurement, limits, diagnostic);
        if (status != VXML_OK) return status;
        if (!cmeta_decode_entities(
                salts_xml_attribute_value(fetchaudio),
                NULL, 0u, &decoded_size) ||
            decoded_size == 0u ||
            decoded_size > options->max_data_uri_bytes)
            return cmeta_program_fail(
                diagnostic,
                decoded_size > options->max_data_uri_bytes
                    ? VXML_LIMIT_EXCEEDED
                    : VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(fetchaudio),
                "VoiceXML data fetchaudio must be a bounded non-empty URI");
    }
    if (fetchhint.impl != NULL &&
        !cmeta_decoded_equal(
            salts_xml_attribute_value(fetchhint), "prefetch") &&
        !cmeta_decoded_equal(
            salts_xml_attribute_value(fetchhint), "safe"))
        return cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_attribute_location(fetchhint),
            "VoiceXML data fetchhint must be prefetch or safe");
    status = cmeta_parse_prompt_timeout(
        fetchtimeout, &has_policy_value,
        &policy_value, diagnostic);
    if (status != VXML_OK) return status;
    status = cmeta_parse_nonnegative_seconds(
        maxage, &has_policy_value,
        &policy_value, diagnostic);
    if (status != VXML_OK) return status;
    return cmeta_parse_nonnegative_seconds(
        maxstale, &has_policy_value,
        &policy_value, diagnostic);
}

static vxml_status cmeta_measure_program(
    const char *bytes, size_t size, const vxml_limits *limits,
    const vxml_cmeta_compile_options_v1 *options,
    cmeta_program_measurement *measurement, bool scripts_enabled,
    vxml_diagnostic *diagnostic) {
    salts_xml_document document = {0};
    salts_xml_diagnostic xml_diagnostic = {0};
    salts_xml_status xml_status;
    salts_xml_node root;
    size_t index;
    bool saw_form = false;
    bool version_21 = false;
    vxml_status status = VXML_OK;
    memset(measurement, 0, sizeof(*measurement));
    measurement->scope_count = 1u;
    measurement->scripts_enabled = scripts_enabled;
    xml_status = salts_xml_parse(
        &document, bytes, size, &limits->xml, &xml_diagnostic);
    if (xml_status != SALTS_XML_OK)
        return cmeta_program_fail(
            diagnostic, map_cmeta_xml_status(xml_status),
            xml_diagnostic.location, xml_diagnostic.message);
    root = salts_xml_document_root(&document);
    if (!cmeta_node_named(root, "vxml")) {
        status = cmeta_program_fail(
            diagnostic, VXML_INVALID_NAMESPACE,
            salts_xml_node_location(root),
            "VoiceXML root must be vxml in the VoiceXML namespace");
    } else {
        static const char *const allowed[] = {"version", "datamodel"};
        const salts_xml_attribute version = cmeta_attribute(root, "version");
        status = cmeta_validate_attributes(root, allowed, 2u, diagnostic);
        if (status == VXML_OK &&
            (version.impl == NULL ||
             (!cmeta_decoded_equal(
                  salts_xml_attribute_value(version), "2.0") &&
              !cmeta_decoded_equal(
                  salts_xml_attribute_value(version), "2.1"))))
            status = cmeta_program_fail(
                diagnostic, VXML_INVALID_VERSION,
                version.impl != NULL
                    ? salts_xml_attribute_location(version)
                    : salts_xml_node_location(root),
                "VoiceXML version must be 2.0 or 2.1");
        if (status == VXML_OK) {
            version_21 = cmeta_decoded_equal(
                salts_xml_attribute_value(version), "2.1");
            measurement->version_21 = version_21;
        }
    }
    if (status != VXML_OK) {
        salts_xml_document_destroy(&document);
        return status;
    }
    for (index = 0u; index < salts_xml_node_child_count(root); ++index) {
        const salts_xml_node child = salts_xml_node_child_at(root, index);
        if (cmeta_node_ignorable(child)) continue;
        if (cmeta_node_named(child, "property")) {
            bool recognized = false;
            if (saw_form) {
                status = cmeta_program_fail(
                    diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(child),
                    "document property must precede forms");
                break;
            }
            status = cmeta_measure_fetchaudio_property(
                child, limits, measurement,
                &recognized, diagnostic);
            if (status != VXML_OK) break;
            if (!recognized) {
                status = cmeta_measure_data_fetch_property(
                    child, version_21,
                    &recognized, diagnostic);
                if (status != VXML_OK) break;
            }
            if (!recognized) {
                status = cmeta_program_fail(
                    diagnostic, VXML_UNSUPPORTED_FEATURE,
                    salts_xml_node_location(child),
                    "unsupported VoiceXML document property in bounded CMeta profile");
                break;
            }
            continue;
        }
        if (cmeta_node_named(child, "data")) {
            if (!version_21) {
                status = cmeta_program_fail(
                    diagnostic, VXML_UNSUPPORTED_FEATURE,
                    salts_xml_node_location(child),
                    "VoiceXML data requires version 2.1");
                break;
            }
            if (saw_form) {
                status = cmeta_program_fail(
                    diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(child),
                    "document data must precede forms");
                break;
            }
            status = cmeta_measure_data(
                child, options, measurement, limits, diagnostic);
            if (status != VXML_OK) break;
            if (!cmeta_measure_increment(
                    &measurement->initializer_count)) {
                status = cmeta_program_fail(
                    diagnostic, VXML_LIMIT_EXCEEDED,
                    salts_xml_node_location(child),
                    "VoiceXML initializer count overflow");
                break;
            }
            continue;
        }
        if (cmeta_node_named(child, "catch") ||
            cmeta_node_named(child, "help") ||
            cmeta_node_named(child, "noinput") ||
            cmeta_node_named(child, "nomatch")) {
            if (saw_form) {
                status = cmeta_program_fail(
                    diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(child),
                    "document catch must precede forms");
                break;
            }
            status = cmeta_measure_catch(
                child, options, measurement, limits, diagnostic);
            if (status != VXML_OK) break;
            continue;
        }
        if (cmeta_node_named(child, "script")) {
            if (saw_form) {
                status = cmeta_program_fail(diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(child), "document scripts must precede forms");
                break;
            }
            status = cmeta_measure_script(child, options, measurement, true, diagnostic);
            if (status != VXML_OK) break;
            continue;
        }
        if (cmeta_node_named(child, "var")) {
            const salts_xml_attribute expression =
                cmeta_attribute(child, "expr");
            status = cmeta_validate_variable_element(child, diagnostic);
            if (status != VXML_OK) break;
            status = cmeta_measure_name(
                cmeta_attribute(child, "name"), measurement,
                limits, diagnostic);
            if (status != VXML_OK) break;
            if (saw_form) {
                status = cmeta_program_fail(
                    diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(child),
                    "document variables must precede forms");
                break;
            }
            if (!cmeta_measure_increment(
                    &measurement->declaration_count) ||
                !cmeta_measure_increment(
                    &measurement->initializer_count) ||
                (expression.impl != NULL &&
                 !cmeta_measure_increment(
                     &measurement->expression_count))) {
                status = cmeta_program_fail(
                    diagnostic, VXML_LIMIT_EXCEEDED,
                    salts_xml_node_location(child),
                    "VoiceXML declaration/initializer count overflow");
                break;
            }
            continue;
        }
        if (!cmeta_node_named(child, "form") &&
            !cmeta_node_named(child, "menu")) {
            status = cmeta_program_fail(
                diagnostic,
                cmeta_known_profile_element(child)
                    ? VXML_INVALID_STRUCTURE : VXML_UNSUPPORTED_FEATURE,
                salts_xml_node_location(child),
                cmeta_known_profile_element(child)
                    ? "VoiceXML element has invalid document placement"
                    : "unsupported VoiceXML document child element");
            break;
        }
        saw_form = true;
        status = cmeta_node_named(child, "menu")
            ? cmeta_measure_menu(
                child, options, measurement, limits, diagnostic)
            : cmeta_measure_form(
                child, version_21, options, measurement, limits, diagnostic);
        if (status != VXML_OK) break;
    }
    if (status == VXML_OK && measurement->form_count == 0u)
        status = cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_node_location(root),
            "VoiceXML document requires at least one form");
    if (status == VXML_OK &&
        (measurement->declaration_count > limits->max_actions ||
         measurement->action_count >
             limits->max_actions - measurement->declaration_count ||
         measurement->script_initializer_count > limits->max_actions -
             measurement->declaration_count - measurement->action_count))
        status = cmeta_program_fail(
            diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_node_location(root),
            "VoiceXML total action count exceeds max_actions");
    salts_xml_document_destroy(&document);
    return status;
}

typedef struct cmeta_program_builder {
    vxml_program_impl *impl;
    vxml_cmeta_program_data *profile;
    const vxml_cmeta_compile_options_v1 *options;
    const void *backend_user;
    vxml_diagnostic *diagnostic;
    size_t external_data_index;
    size_t data_lower_index;
    size_t initializer_index;
    size_t form_index;
    size_t menu_index;
    size_t menu_choice_index;
    size_t menu_speech_policy_index;
    size_t menu_grammar_index;
    size_t field_index;
    size_t initial_index;
    size_t subdialog_index;
    size_t subdialog_param_index;
    size_t record_index;
    size_t transfer_index;
    size_t form_item_index;
    size_t prompt_index;
    size_t prompt_segment_index;
    size_t prompt_mark_expr_index;
    size_t prompt_foreach_index;
    size_t prompt_fallback_index;
    size_t filled_index;
    size_t filled_target_index;
    size_t filled_transfer_target_index;
    size_t event_handler_index;
    size_t block_index;
    size_t declaration_index;
    size_t action_index;
    size_t branch_index;
    size_t expression_index;
    size_t location_index;
    size_t candidate_index;
    size_t generic_action_index;
    size_t string_index;
} cmeta_program_builder;

static vxml_status cmeta_append_script(
    cmeta_program_builder *builder, salts_xml_node node, size_t *out_expression);

static vxml_status cmeta_append_script_initializer(
    cmeta_program_builder *builder, salts_xml_node node, bool document) {
    if (builder->initializer_index >= builder->profile->initializer_count)
        return VXML_INVALID_STRUCTURE;
    vxml_cmeta_initializer_row *row = &builder->profile->initializers[builder->initializer_index++];
    row->kind = VXML_CMETA_INITIALIZER_SCRIPT;
    if (document) ++builder->profile->document_initializer_count;
    return cmeta_append_script(builder, node, &row->index);
}

static void *cmeta_scope_allocate(void *user, size_t size) {
    (void)user;
    return vxml_malloc(size);
}

static void *cmeta_scope_allocate_zero(
    void *user, size_t count, size_t size) {
    (void)user;
    return vxml_calloc(count, size);
}

static void cmeta_scope_deallocate(void *user, void *pointer) {
    (void)user;
    vxml_free(pointer);
}

static const cmeta_scope_allocator cmeta_program_scope_allocator = {
    NULL,
    cmeta_scope_allocate,
    cmeta_scope_allocate_zero,
    cmeta_scope_deallocate};

static void cmeta_program_data_destroy(vxml_cmeta_program_data *profile) {
    size_t index;
    if (profile == NULL) return;
    if (profile->external_data != NULL)
        for (index = 0u; index < profile->external_data_count; ++index)
            data_bind_native_plan_free(profile->external_data[index].plan);
    if (profile->expressions != NULL)
        for (index = 0u; index < profile->expression_count; ++index) {
            if (profile->expressions[index].backend_program != NULL)
                profile->expression_backend.destroy(
                    profile->expressions[index].backend_program);
            vxml_cmeta_expr_program_destroy(
                &profile->expressions[index].program);
        }
    if (profile->scopes != NULL)
        for (index = 0u; index < profile->scope_count; ++index)
            cmeta_scope_schema_destroy(&profile->scopes[index].schema);
    vxml_free(profile->external_data);
    vxml_free(profile->menu_grammars);
    vxml_free(profile->menu_speech_policies);
    vxml_free(profile->menu_choice_targets);
    vxml_free(profile->menu_choices);
    vxml_free(profile->menus);
    vxml_free(profile->location_candidates);
    vxml_free(profile->locations);
    vxml_free(profile->expressions);
    vxml_free(profile->branches);
    vxml_free(profile->actions);
    vxml_free(profile->initializers);
    vxml_free(profile->declarations);
    vxml_free(profile->event_handlers);
    vxml_free(profile->filled_transfer_targets);
    vxml_free(profile->filled_root_fields);
    vxml_free(profile->filled);
    vxml_free(profile->prompt_fallbacks);
    vxml_free(profile->prompt_foreach);
    vxml_free(profile->prompt_mark_exprs);
    vxml_free(profile->prompt_segments);
    vxml_free(profile->prompts);
    vxml_free(profile->form_items);
    vxml_free(profile->transfers);
    vxml_free(profile->records);
    vxml_free(profile->subdialog_params);
    vxml_free(profile->subdialogs);
    vxml_free(profile->initials);
    vxml_free(profile->fields);
    vxml_free(profile->blocks);
    vxml_free(profile->forms);
    vxml_free(profile->scopes);
    vxml_free(profile->strings);
    vxml_free(profile->semantic_data);
    vxml_free(profile);
}

static bool cmeta_allocate_rows(
    const cmeta_program_measurement *measurement, size_t input_size,
    const vxml_cmeta_compile_options_v1 *options,
    bool qualified_locations,
    vxml_program_impl **out_impl, vxml_cmeta_program_data **out_profile) {
    vxml_program_impl *impl = NULL;
    vxml_cmeta_program_data *profile = NULL;
    size_t candidate_count;
    size_t candidates_per_location = 4u;
    size_t string_capacity;
    if (qualified_locations) {
        /* Three lexical levels plus root, with at most one additional native
         * candidate per repeated self qualifier. Source bytes bound the path. */
        const size_t depth = options->max_path_depth < input_size ? options->max_path_depth : input_size;
        if (depth > SIZE_MAX - candidates_per_location) return false;
        candidates_per_location += depth;
    }
    if (measurement->location_count > SIZE_MAX / candidates_per_location ||
        input_size == SIZE_MAX)
        return false;
    candidate_count = measurement->location_count * candidates_per_location;
    string_capacity = input_size + 1u;
    /*
     * Historical retained views are bounded by the source size. Static menu
     * auto-DTMF contributes one generated byte plus NUL per choice that is not
     * present in the source, so reserve a conservative two bytes per choice.
     */
    if (measurement->menu_choice_count >
            (SIZE_MAX - string_capacity) / 2u)
        return false;
    string_capacity += measurement->menu_choice_count * 2u;
    if (measurement->name_bytes > string_capacity)
        string_capacity = measurement->name_bytes;
    impl = (vxml_program_impl *)vxml_calloc(1u, sizeof(*impl));
    profile = (vxml_cmeta_program_data *)vxml_calloc(1u, sizeof(*profile));
    if (impl == NULL || profile == NULL) goto failure;
    profile->root = options->root;
    profile->external_data_count = measurement->external_data_count;
    profile->semantic_data_count = options->semantic_data_count;
    profile->scope_count = measurement->scope_count;
    profile->document_scope = 0u;
    profile->form_count = measurement->form_count;
    profile->menu_count = measurement->menu_count;
    profile->menu_choice_count = measurement->menu_choice_count;
    profile->menu_speech_policy_count =
        measurement->menu_speech_policy_count;
    profile->menu_grammar_count = measurement->menu_grammar_count;
    profile->field_count = measurement->field_count;
    profile->initial_count = measurement->initial_count;
    profile->subdialog_count = measurement->subdialog_count;
    profile->subdialog_param_count = measurement->subdialog_param_count;
    profile->record_count = measurement->record_count;
    profile->transfer_count = measurement->transfer_count;
    profile->form_item_count = measurement->form_item_count;
    profile->prompt_count = measurement->prompt_count;
    profile->prompt_segment_count = measurement->prompt_segment_count;
    profile->prompt_mark_expr_count = measurement->prompt_mark_expr_count;
    profile->max_dynamic_mark_name_bytes =
        measurement->prompt_mark_expr_count != 0u
            ? options->max_dynamic_mark_name_bytes : 0u;
    profile->prompt_foreach_count = measurement->prompt_foreach_count;
    if (measurement->prompt_foreach_count != 0u) {
        profile->max_prompt_foreach_items = options->max_prompt_foreach_items;
        profile->max_prompt_foreach_snapshot_bytes =
            options->max_prompt_foreach_snapshot_bytes;
        profile->max_prompt_expanded_segments =
            options->max_prompt_expanded_segments;
        profile->max_prompt_foreach_depth =
            options->struct_size >=
                offsetof(
                    vxml_cmeta_compile_options_v1,
                    max_prompt_foreach_depth) +
                sizeof(options->max_prompt_foreach_depth)
                ? options->max_prompt_foreach_depth : 0u;
    }
    profile->prompt_fallback_count = measurement->prompt_fallback_count;
    profile->filled_count = measurement->filled_count;
    profile->filled_root_field_count = measurement->filled_target_count;
    profile->filled_transfer_target_count =
        measurement->filled_target_count;
    profile->event_handler_count = measurement->event_handler_count;
    profile->block_count = measurement->block_count;
    profile->declaration_count = measurement->declaration_count;
    profile->initializer_count = measurement->initializer_count;
    profile->action_count = measurement->action_count;
    profile->branch_count = measurement->branch_count;
    profile->expression_count = measurement->expression_count;
    profile->location_count = measurement->location_count;
    profile->location_candidate_count = candidate_count;
    profile->max_string_bytes = options->max_string_bytes;
    profile->max_grammar_bytes = options->max_grammar_bytes;
    profile->max_conditional_depth = options->max_conditional_depth;
    if (measurement->subdialog_param_count != 0u)
        profile->max_subdialog_param_value_bytes =
            options->max_subdialog_param_value_bytes;
    if (measurement->external_data_count != 0u) {
        profile->max_data_bind_depth = options->max_data_bind_depth;
        profile->max_data_bind_items = options->max_data_bind_items;
        profile->max_data_uri_bytes = options->max_data_uri_bytes;
        if (cmeta_dynamic_data_options_valid(options)) {
            profile->max_data_namelist_fields =
                options->max_data_namelist_fields;
            profile->max_data_request_value_bytes =
                options->max_data_request_value_bytes;
        }
    }
    if (measurement->submit_count != 0u &&
        cmeta_submit_options_valid(options)) {
        profile->max_submit_fields =
            options->max_submit_fields;
        profile->max_submit_value_bytes =
            options->max_submit_value_bytes;
        profile->max_submit_uri_bytes =
            options->max_submit_uri_bytes;
        if (cmeta_submit_multipart_options_valid(
                options)) {
            profile->max_submit_recordings =
                options->max_submit_recordings;
            profile->max_submit_parts =
                options->max_submit_parts;
            profile->max_submit_recording_name_bytes =
                options->max_submit_recording_name_bytes;
            profile->max_submit_fetchaudio_uri_bytes =
                options->max_submit_fetchaudio_uri_bytes;
            profile->max_submit_timeout_us =
                options->max_submit_timeout_us;
        }
    }
    if (options->semantic_data_count != 0u) {
        profile->semantic_data = (const cmeta_data_desc **)vxml_malloc(
            options->semantic_data_count * sizeof(*profile->semantic_data));
        if (profile->semantic_data == NULL) goto failure;
        memcpy(profile->semantic_data, options->semantic_data,
               options->semantic_data_count * sizeof(*profile->semantic_data));
    }
#define CMETA_ALLOC_ROWS(member, count) \
    do { \
        if ((count) != 0u) { \
            profile->member = vxml_calloc((count), sizeof(*profile->member)); \
            if (profile->member == NULL) goto failure; \
        } \
    } while (0)
    CMETA_ALLOC_ROWS(external_data, measurement->external_data_count);
    CMETA_ALLOC_ROWS(scopes, measurement->scope_count);
    CMETA_ALLOC_ROWS(forms, measurement->form_count);
    CMETA_ALLOC_ROWS(menus, measurement->menu_count);
    CMETA_ALLOC_ROWS(menu_choices, measurement->menu_choice_count);
    CMETA_ALLOC_ROWS(menu_choice_targets, measurement->menu_choice_count);
    CMETA_ALLOC_ROWS(
        menu_speech_policies, measurement->menu_speech_policy_count);
    CMETA_ALLOC_ROWS(menu_grammars, measurement->menu_grammar_count);
    CMETA_ALLOC_ROWS(fields, measurement->field_count);
    CMETA_ALLOC_ROWS(initials, measurement->initial_count);
    CMETA_ALLOC_ROWS(subdialogs, measurement->subdialog_count);
    CMETA_ALLOC_ROWS(subdialog_params, measurement->subdialog_param_count);
    CMETA_ALLOC_ROWS(records, measurement->record_count);
    CMETA_ALLOC_ROWS(transfers, measurement->transfer_count);
    CMETA_ALLOC_ROWS(form_items, measurement->form_item_count);
    CMETA_ALLOC_ROWS(prompts, measurement->prompt_count);
    CMETA_ALLOC_ROWS(prompt_segments, measurement->prompt_segment_count);
    CMETA_ALLOC_ROWS(prompt_mark_exprs, measurement->prompt_mark_expr_count);
    CMETA_ALLOC_ROWS(prompt_foreach, measurement->prompt_foreach_count);
    CMETA_ALLOC_ROWS(prompt_fallbacks, measurement->prompt_fallback_count);
    CMETA_ALLOC_ROWS(filled, measurement->filled_count);
    CMETA_ALLOC_ROWS(filled_root_fields, measurement->filled_target_count);
    CMETA_ALLOC_ROWS(
        filled_transfer_targets, measurement->filled_target_count);
    CMETA_ALLOC_ROWS(event_handlers, measurement->event_handler_count);
    CMETA_ALLOC_ROWS(blocks, measurement->block_count);
    CMETA_ALLOC_ROWS(declarations, measurement->declaration_count);
    CMETA_ALLOC_ROWS(initializers, measurement->initializer_count);
    CMETA_ALLOC_ROWS(actions, measurement->action_count);
    CMETA_ALLOC_ROWS(branches, measurement->branch_count);
    CMETA_ALLOC_ROWS(expressions, measurement->expression_count);
    CMETA_ALLOC_ROWS(locations, measurement->location_count);
    CMETA_ALLOC_ROWS(location_candidates, candidate_count);
#undef CMETA_ALLOC_ROWS
    profile->strings = (char *)vxml_malloc(string_capacity);
    if (profile->strings == NULL) goto failure;
    profile->string_size = string_capacity;
    if (measurement->form_count != 0u) {
        impl->forms = (vxml_form_row *)vxml_calloc(
            measurement->form_count, sizeof(*impl->forms));
        if (impl->forms == NULL) goto failure;
    }
    if (measurement->block_count != 0u) {
        impl->blocks = (vxml_block_row *)vxml_calloc(
            measurement->block_count, sizeof(*impl->blocks));
        if (impl->blocks == NULL) goto failure;
    }
    if (measurement->exit_count != 0u) {
        impl->actions = (vxml_action_row *)vxml_calloc(
            measurement->exit_count, sizeof(*impl->actions));
        if (impl->actions == NULL) goto failure;
    }
    impl->form_count = measurement->form_count;
    impl->block_count = measurement->block_count;
    impl->action_count = measurement->exit_count;
    impl->allocation_size = sizeof(*impl);
    *out_impl = impl;
    *out_profile = profile;
    return true;

failure:
    if (impl != NULL) {
        vxml_free(impl->actions);
        vxml_free(impl->blocks);
        vxml_free(impl->forms);
        vxml_free(impl);
    }
    cmeta_program_data_destroy(profile);
    return false;
}

static const char *cmeta_retain_view(
    cmeta_program_builder *builder, salts_xml_string_view view) {
    char *destination;
    if (builder->string_index > builder->profile->string_size ||
        view.size >= builder->profile->string_size - builder->string_index)
        return NULL;
    destination = builder->profile->strings + builder->string_index;
    memcpy(destination, view.data, view.size);
    destination[view.size] = '\0';
    builder->string_index += view.size + 1u;
    return destination;
}

static vxml_status cmeta_retain_decoded_view(
    cmeta_program_builder *builder, salts_xml_string_view raw,
    salts_xml_location location, const char **out_data, size_t *out_size);

typedef struct cmeta_fetch_property_seen {
    bool uri;
    bool delay;
    bool minimum;
} cmeta_fetch_property_seen;

static vxml_status cmeta_apply_fetchaudio_property(
    cmeta_program_builder *builder,
    salts_xml_node property,
    vxml_cmeta_fetchaudio_policy *policy,
    cmeta_fetch_property_seen *seen) {
    const salts_xml_attribute name =
        cmeta_attribute(property, "name");
    const salts_xml_attribute value =
        cmeta_attribute(property, "value");
    vxml_status status;
    if (builder == NULL || policy == NULL ||
        seen == NULL || name.impl == NULL || value.impl == NULL)
        return VXML_INVALID_ARGUMENT;

    if (cmeta_decoded_equal(
            salts_xml_attribute_value(name), "fetchaudio")) {
        if (seen->uri)
            return cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(name),
                "duplicate VoiceXML fetchaudio property");
        seen->uri = true;
        status = cmeta_retain_decoded_view(
            builder, salts_xml_attribute_value(value),
            salts_xml_attribute_location(value),
            &policy->uri, &policy->uri_size);
        if (status != VXML_OK) return status;
        return policy->uri_size != 0u
            ? VXML_OK
            : cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(value),
                "VoiceXML fetchaudio must be non-empty");
    }

    if (cmeta_decoded_equal(
            salts_xml_attribute_value(name), "fetchaudiodelay")) {
        if (seen->delay)
            return cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(name),
                "duplicate VoiceXML fetchaudiodelay property");
        seen->delay = true;
        return cmeta_parse_prompt_timeout(
            value, &policy->has_delay,
            &policy->delay_us, builder->diagnostic);
    }

    if (cmeta_decoded_equal(
            salts_xml_attribute_value(name), "fetchaudiominimum")) {
        if (seen->minimum)
            return cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(name),
                "duplicate VoiceXML fetchaudiominimum property");
        seen->minimum = true;
        return cmeta_parse_prompt_timeout(
            value, &policy->has_minimum,
            &policy->minimum_us, builder->diagnostic);
    }

    return VXML_UNSUPPORTED_FEATURE;
}

typedef struct cmeta_data_fetch_property_seen {
    bool timeout;
    bool hint;
    bool max_age;
    bool max_stale;
} cmeta_data_fetch_property_seen;

static vxml_status cmeta_apply_data_fetch_property(
    cmeta_program_builder *builder,
    salts_xml_node property,
    vxml_cmeta_data_fetch_policy *policy,
    cmeta_data_fetch_property_seen *seen) {
    const salts_xml_attribute name =
        cmeta_attribute(property, "name");
    const salts_xml_attribute value =
        cmeta_attribute(property, "value");
    if (builder == NULL || policy == NULL || seen == NULL ||
        name.impl == NULL || value.impl == NULL)
        return VXML_INVALID_ARGUMENT;

    if (cmeta_decoded_equal(
            salts_xml_attribute_value(name), "fetchtimeout")) {
        if (seen->timeout)
            return cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(name),
                "duplicate VoiceXML fetchtimeout property");
        seen->timeout = true;
        return cmeta_parse_prompt_timeout(
            value, &policy->has_timeout,
            &policy->timeout_us, builder->diagnostic);
    }

    if (cmeta_decoded_equal(
            salts_xml_attribute_value(name), "datafetchhint")) {
        if (seen->hint)
            return cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(name),
                "duplicate VoiceXML datafetchhint property");
        seen->hint = true;
        if (cmeta_decoded_equal(
                salts_xml_attribute_value(value), "prefetch"))
            policy->fetch_hint =
                VXML_CMETA_DATA_FETCH_HINT_PREFETCH;
        else if (cmeta_decoded_equal(
                     salts_xml_attribute_value(value), "safe"))
            policy->fetch_hint =
                VXML_CMETA_DATA_FETCH_HINT_SAFE;
        else
            return cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(value),
                "VoiceXML datafetchhint must be prefetch or safe");
        return VXML_OK;
    }

    if (cmeta_decoded_equal(
            salts_xml_attribute_value(name), "datamaxage")) {
        if (seen->max_age)
            return cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(name),
                "duplicate VoiceXML datamaxage property");
        seen->max_age = true;
        return cmeta_parse_nonnegative_seconds(
            value, &policy->has_max_age,
            &policy->max_age_seconds, builder->diagnostic);
    }

    if (cmeta_decoded_equal(
            salts_xml_attribute_value(name), "datamaxstale")) {
        if (seen->max_stale)
            return cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(name),
                "duplicate VoiceXML datamaxstale property");
        seen->max_stale = true;
        return cmeta_parse_nonnegative_seconds(
            value, &policy->has_max_stale,
            &policy->max_stale_seconds, builder->diagnostic);
    }
    return VXML_UNSUPPORTED_FEATURE;
}

static vxml_status cmeta_apply_data_fetch_attributes(
    cmeta_program_builder *builder,
    salts_xml_node node,
    vxml_cmeta_data_fetch_policy *policy) {
    const salts_xml_attribute fetchaudio =
        cmeta_attribute(node, "fetchaudio");
    const salts_xml_attribute fetchhint =
        cmeta_attribute(node, "fetchhint");
    const salts_xml_attribute fetchtimeout =
        cmeta_attribute(node, "fetchtimeout");
    const salts_xml_attribute maxage =
        cmeta_attribute(node, "maxage");
    const salts_xml_attribute maxstale =
        cmeta_attribute(node, "maxstale");
    vxml_status status;

    if (builder == NULL || policy == NULL)
        return VXML_INVALID_ARGUMENT;
    if (fetchaudio.impl != NULL) {
        status = cmeta_retain_decoded_view(
            builder, salts_xml_attribute_value(fetchaudio),
            salts_xml_attribute_location(fetchaudio),
            &policy->fetchaudio.uri,
            &policy->fetchaudio.uri_size);
        if (status != VXML_OK) return status;
        if (policy->fetchaudio.uri_size == 0u)
            return cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(fetchaudio),
                "VoiceXML data fetchaudio must be non-empty");
    }
    if (fetchhint.impl != NULL) {
        if (cmeta_decoded_equal(
                salts_xml_attribute_value(fetchhint), "prefetch"))
            policy->fetch_hint =
                VXML_CMETA_DATA_FETCH_HINT_PREFETCH;
        else if (cmeta_decoded_equal(
                     salts_xml_attribute_value(fetchhint), "safe"))
            policy->fetch_hint =
                VXML_CMETA_DATA_FETCH_HINT_SAFE;
        else
            return cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(fetchhint),
                "VoiceXML data fetchhint must be prefetch or safe");
    }
    if (fetchtimeout.impl != NULL) {
        status = cmeta_parse_prompt_timeout(
            fetchtimeout, &policy->has_timeout,
            &policy->timeout_us, builder->diagnostic);
        if (status != VXML_OK) return status;
    }
    if (maxage.impl != NULL) {
        status = cmeta_parse_nonnegative_seconds(
            maxage, &policy->has_max_age,
            &policy->max_age_seconds, builder->diagnostic);
        if (status != VXML_OK) return status;
    }
    if (maxstale.impl != NULL)
        return cmeta_parse_nonnegative_seconds(
            maxstale, &policy->has_max_stale,
            &policy->max_stale_seconds, builder->diagnostic);
    return VXML_OK;
}

typedef struct cmeta_decoded_value {
    salts_xml_string_view view;
    char *owned;
} cmeta_decoded_value;

static vxml_status cmeta_decode_temporary(
    cmeta_program_builder *builder, salts_xml_string_view raw,
    salts_xml_location location, cmeta_decoded_value *out) {
    size_t decoded_size = 0u;
    char *decoded;
    memset(out, 0, sizeof(*out));
    if (!cmeta_decode_entities(raw, NULL, 0u, &decoded_size) ||
        decoded_size == SIZE_MAX)
        return cmeta_program_fail(
            builder->diagnostic, VXML_XML_ERROR, location,
            "VoiceXML attribute contains an invalid XML reference");
    decoded = (char *)vxml_malloc(decoded_size + 1u);
    if (decoded == NULL)
        return cmeta_program_fail(
            builder->diagnostic, VXML_ALLOCATION_FAILED, location,
            "VoiceXML decoded attribute allocation failed");
    if (!cmeta_decode_entities(raw, decoded, decoded_size, &decoded_size)) {
        vxml_free(decoded);
        return cmeta_program_fail(
            builder->diagnostic, VXML_XML_ERROR, location,
            "VoiceXML attribute contains an invalid XML reference");
    }
    decoded[decoded_size] = '\0';
    out->view.data = decoded;
    out->view.size = decoded_size;
    out->owned = decoded;
    return VXML_OK;
}

static void cmeta_decoded_value_destroy(cmeta_decoded_value *value) {
    if (value == NULL) return;
    vxml_free(value->owned);
    memset(value, 0, sizeof(*value));
}

static vxml_status cmeta_retain_decoded_view(
    cmeta_program_builder *builder, salts_xml_string_view raw,
    salts_xml_location location, const char **out_data, size_t *out_size) {
    size_t decoded_size = 0u;
    char *destination;
    if (!cmeta_decode_entities(raw, NULL, 0u, &decoded_size))
        return cmeta_program_fail(
            builder->diagnostic, VXML_XML_ERROR, location,
            "VoiceXML attribute contains an invalid XML reference");
    if (builder->string_index > builder->profile->string_size ||
        decoded_size >=
            builder->profile->string_size - builder->string_index)
        return cmeta_program_fail(
            builder->diagnostic, VXML_LIMIT_EXCEEDED, location,
            "VoiceXML retained string storage overflow");
    destination = builder->profile->strings + builder->string_index;
    if (!cmeta_decode_entities(
            raw, destination, decoded_size, &decoded_size))
        return cmeta_program_fail(
            builder->diagnostic, VXML_XML_ERROR, location,
            "VoiceXML attribute contains an invalid XML reference");
    destination[decoded_size] = '\0';
    builder->string_index += decoded_size + 1u;
    *out_data = destination;
    *out_size = decoded_size;
    return VXML_OK;
}

static const cmeta_data_field_desc *cmeta_root_field(
    const cmeta_data_desc *root, salts_xml_string_view name,
    size_t *out_index) {
    const cmeta_data_struct_shape *shape =
        (const cmeta_data_struct_shape *)root->shape;
    size_t index;
    for (index = 0u; index < shape->field_count; ++index) {
        const char *field_name = shape->fields[index].name;
        if (field_name != NULL &&
            raw_view_equal(name, field_name)) {
            if (out_index != NULL) *out_index = index;
            return &shape->fields[index];
        }
    }
    return NULL;
}

static bool cmeta_ascii_ncname(salts_xml_string_view name);

static bool cmeta_scope_storage_limit_exceeded(
    const cmeta_scope_schema *schema, const cmeta_data_desc *value);

static vxml_status cmeta_append_collection_location(
    cmeta_program_builder *builder, salts_xml_attribute attribute,
    const vxml_cmeta_expr_compile_scope *scopes, size_t scope_count,
    size_t *out_location, const cmeta_data_desc **out_element);

static vxml_status cmeta_prompt_form_scope(
    cmeta_program_builder *builder,
    vxml_cmeta_prompt_owner_kind owner_kind,
    size_t owner_index,
    size_t *out_scope) {
    size_t form_index;
    if (builder == NULL || out_scope == NULL)
        return VXML_INVALID_ARGUMENT;
    *out_scope = VXML_CMETA_NO_INDEX;
    if (owner_kind == VXML_CMETA_PROMPT_OWNER_FIELD) {
        if (owner_index >= builder->profile->field_count ||
            builder->profile->fields == NULL)
            return VXML_INVALID_STRUCTURE;
        form_index = builder->profile->fields[owner_index].form;
    } else if (owner_kind == VXML_CMETA_PROMPT_OWNER_INITIAL) {
        if (owner_index >= builder->profile->initial_count ||
            builder->profile->initials == NULL)
            return VXML_INVALID_STRUCTURE;
        form_index = builder->profile->initials[owner_index].form;
    } else {
        return VXML_INVALID_STRUCTURE;
    }
    if (form_index >= builder->profile->form_count ||
        builder->profile->forms == NULL)
        return VXML_INVALID_STRUCTURE;
    *out_scope = builder->profile->forms[form_index].scope;
    if (*out_scope >= builder->profile->scope_count ||
        builder->profile->scopes == NULL)
        return VXML_INVALID_STRUCTURE;
    return VXML_OK;
}

static vxml_status cmeta_register_prompt_foreach(
    cmeta_program_builder *builder,
    salts_xml_node node,
    vxml_cmeta_prompt_owner_kind owner_kind,
    size_t owner_index,
    size_t prompt_index,
    size_t parent_foreach,
    size_t foreach_depth,
    vxml_cmeta_prompt_foreach_row *row) {
    const salts_xml_attribute array = cmeta_attribute(node, "array");
    const salts_xml_attribute item = cmeta_attribute(node, "item");
    vxml_cmeta_expr_compile_scope scopes[2];
    cmeta_decoded_value decoded_item = {0};
    const cmeta_data_desc *element = NULL;
    const cmeta_scope_slot *existing;
    cmeta_scope_schema *schema;
    size_t form_scope = VXML_CMETA_NO_INDEX;
    size_t slot = VXML_CMETA_NO_INDEX;
    bool conflict = false;
    vxml_status status;

    if (row == NULL || array.impl == NULL || item.impl == NULL)
        return VXML_INVALID_STRUCTURE;
    memset(row, 0, sizeof(*row));
    row->prompt = prompt_index;
    row->parent_foreach = parent_foreach;
    row->depth = foreach_depth;
    row->collection_location = VXML_CMETA_NO_INDEX;
    row->scope = VXML_CMETA_NO_INDEX;
    row->item_slot = VXML_CMETA_NO_INDEX;
    row->first_segment = builder->prompt_segment_index;
    row->first_fallback = builder->prompt_fallback_index;

    status = cmeta_prompt_form_scope(
        builder, owner_kind, owner_index, &form_scope);
    if (status != VXML_OK) return status;
    scopes[0] = (vxml_cmeta_expr_compile_scope){
        form_scope, &builder->profile->scopes[form_scope].schema};
    scopes[1] = (vxml_cmeta_expr_compile_scope){
        builder->profile->document_scope,
        &builder->profile->scopes[
            builder->profile->document_scope].schema};

    status = cmeta_append_collection_location(
        builder, array, scopes, 2u,
        &row->collection_location, &element);
    if (status != VXML_OK) return status;
    if (element == NULL || element->storage_type == NULL ||
        element->storage_type->size == 0u ||
        element->storage_type->size >
            builder->options->max_prompt_foreach_snapshot_bytes)
        return cmeta_program_fail(
            builder->diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_attribute_location(array),
            "VoiceXML foreach element exceeds snapshot byte bound");

    status = cmeta_decode_temporary(
        builder, salts_xml_attribute_value(item),
        salts_xml_attribute_location(item), &decoded_item);
    if (status != VXML_OK) return status;
    if (!cmeta_ascii_ncname(decoded_item.view)) {
        status = cmeta_program_fail(
            builder->diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_attribute_location(item),
            "VoiceXML foreach item must be an XML NCName");
        goto done;
    }

    schema = &builder->profile->scopes[form_scope].schema;
    existing = cmeta_scope_find(
        schema, decoded_item.view.data, decoded_item.view.size, &slot);
    if (existing != NULL) {
        if (!cmeta_data_desc_equal(existing->value, element)) {
            status = cmeta_program_fail(
                builder->diagnostic, VXML_SEMANTIC_ERROR,
                salts_xml_attribute_location(item),
                "VoiceXML foreach item has incompatible declared type");
            goto done;
        }
    } else {
        if (schema->slot_count >= builder->options->max_scope_slots ||
            cmeta_scope_storage_limit_exceeded(schema, element)) {
            status = cmeta_program_fail(
                builder->diagnostic, VXML_LIMIT_EXCEEDED,
                salts_xml_attribute_location(item),
                "VoiceXML foreach item exceeds lexical scope bounds");
            goto done;
        }
        if (!cmeta_scope_register(
                schema, decoded_item.view.data, decoded_item.view.size,
                element, &slot, &conflict)) {
            status = cmeta_program_fail(
                builder->diagnostic,
                conflict ? VXML_SEMANTIC_ERROR : VXML_ALLOCATION_FAILED,
                salts_xml_attribute_location(item),
                conflict
                    ? "VoiceXML foreach item has conflicting type"
                    : "VoiceXML foreach item schema allocation failed");
            goto done;
        }
    }

    row->scope = form_scope;
    row->item_slot = slot;
    row->element = element;
    if (element->storage_type->align >
        builder->profile->max_prompt_foreach_element_alignment)
        builder->profile->max_prompt_foreach_element_alignment =
            element->storage_type->align;
    status = VXML_OK;

done:
    cmeta_decoded_value_destroy(&decoded_item);
    return status;
}

static vxml_status cmeta_compile_prompt_schema(
    cmeta_program_builder *builder,
    salts_xml_node prompt,
    vxml_cmeta_prompt_owner_kind owner_kind,
    size_t owner_index,
    size_t prompt_index,
    size_t parent_foreach,
    size_t foreach_depth,
    vxml_cmeta_prompt_row *out) {
    const salts_xml_attribute count_attribute =
        cmeta_attribute(prompt, "count");
    const salts_xml_attribute bargein_attribute =
        cmeta_attribute(prompt, "bargein");
    const salts_xml_attribute bargeintype_attribute =
        cmeta_attribute(prompt, "bargeintype");
    const salts_xml_attribute timeout_attribute =
        cmeta_attribute(prompt, "timeout");
    const bool is_foreach = cmeta_node_named(prompt, "foreach");
    vxml_cmeta_prompt_foreach_row *foreach_row = NULL;
    size_t current_foreach = VXML_CMETA_NO_INDEX;
    size_t child_index;
    size_t dynamic_mark_count = 0u;
    unsigned count = 1u;
    bool has_timeout = false;
    uint64_t timeout_us = UINT64_C(0);
    vxml_status status = VXML_OK;

    if (!is_foreach) {
        status = cmeta_parse_prompt_count(
            count_attribute, &count, builder->diagnostic);
        if (status != VXML_OK) return status;
        status = cmeta_parse_prompt_timeout(
            timeout_attribute, &has_timeout, &timeout_us,
            builder->diagnostic);
        if (status != VXML_OK) return status;
    }
    memset(out, 0, sizeof(*out));
    out->owner_kind = owner_kind;
    out->owner = owner_index;
    out->count = count;
    out->condition = VXML_CMETA_NO_INDEX;
    out->first_segment = builder->prompt_segment_index;
    out->first_fallback = builder->prompt_fallback_index;
    out->first_foreach = builder->prompt_foreach_index;
    if (!is_foreach) {
        out->bargein = bargein_attribute.impl == NULL ||
            cmeta_decoded_equal(
                salts_xml_attribute_value(bargein_attribute), "true");
        out->bargein_type = VXML_CMETA_PROMPT_BARGEIN_UNSPECIFIED;
        if (bargeintype_attribute.impl != NULL)
            out->bargein_type = cmeta_decoded_equal(
                salts_xml_attribute_value(bargeintype_attribute), "speech")
                ? VXML_CMETA_PROMPT_BARGEIN_SPEECH
                : VXML_CMETA_PROMPT_BARGEIN_HOTWORD;
        out->has_timeout = has_timeout;
        out->timeout_us = timeout_us;
    } else {
        if (builder->prompt_foreach_index >=
                builder->profile->prompt_foreach_count ||
            builder->profile->prompt_foreach == NULL)
            return cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_node_location(prompt),
                "VoiceXML foreach rows changed between compiler passes");
        current_foreach = builder->prompt_foreach_index;
        foreach_row = &builder->profile->prompt_foreach[
            builder->prompt_foreach_index++];
        status = cmeta_register_prompt_foreach(
            builder, prompt, owner_kind, owner_index,
            prompt_index, parent_foreach, foreach_depth,
            foreach_row);
        if (status != VXML_OK) return status;
    }

    for (child_index = 0u;
         child_index < salts_xml_node_child_count(prompt);
         ++child_index) {
        const salts_xml_node child =
            salts_xml_node_child_at(prompt, child_index);
        const salts_xml_node_kind kind =
            salts_xml_node_type(child);
        vxml_cmeta_prompt_media_segment_v1 *segment;

        if (kind == SALTS_XML_COMMENT ||
            kind == SALTS_XML_PROCESSING_INSTRUCTION)
            continue;

        if (cmeta_node_named(child, "foreach")) {
            vxml_cmeta_prompt_row nested = {0};
            const size_t child_parent =
                is_foreach ? current_foreach : VXML_CMETA_NO_INDEX;
            const size_t child_depth =
                is_foreach ? foreach_depth + 1u : 1u;
            if (is_foreach && foreach_depth == SIZE_MAX)
                return cmeta_program_fail(
                    builder->diagnostic, VXML_LIMIT_EXCEEDED,
                    salts_xml_node_location(child),
                    "VoiceXML foreach compiler depth overflow");
            status = cmeta_compile_prompt_schema(
                builder, child, owner_kind, owner_index,
                prompt_index, child_parent, child_depth, &nested);
            if (status != VXML_OK) return status;
            if (nested.dynamic_mark_count >
                    SIZE_MAX - dynamic_mark_count)
                return cmeta_program_fail(
                    builder->diagnostic, VXML_LIMIT_EXCEEDED,
                    salts_xml_node_location(child),
                    "VoiceXML foreach dynamic mark count overflow");
            dynamic_mark_count += nested.dynamic_mark_count;
            out->required_capabilities |=
                nested.required_capabilities;
            continue;
        }

        if (kind == SALTS_XML_TEXT) {
            const salts_xml_string_view text =
                salts_xml_node_text_view(child);
            const char *retained;
            if (cmeta_text_whitespace(text))
                continue;
            if (builder->prompt_segment_index >=
                builder->profile->prompt_segment_count)
                return cmeta_program_fail(
                    builder->diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(child),
                    "VoiceXML prompt segment rows changed between passes");
            retained = cmeta_retain_view(builder, text);
            if (retained == NULL)
                return cmeta_program_fail(
                    builder->diagnostic, VXML_LIMIT_EXCEEDED,
                    salts_xml_node_location(child),
                    "VoiceXML retained prompt segment storage overflow");
            segment = &builder->profile->prompt_segments[
                builder->prompt_segment_index++];
            *segment = (vxml_cmeta_prompt_media_segment_v1){
                .kind = VXML_CMETA_PROMPT_MEDIA_TEXT,
                .payload = {retained, text.size},
                .media_type = {0}};
            out->required_capabilities |=
                VXML_CMETA_PROMPT_MEDIA_CAP_TEXT;
            continue;
        }

        if (cmeta_node_named(child, "audio")) {
            const salts_xml_attribute src =
                cmeta_attribute(child, "src");
            const char *payload = NULL;
            size_t payload_size = 0u;
            const size_t audio_segment_index =
                builder->prompt_segment_index - out->first_segment;
            size_t fallback_child_index;
            size_t fallback_first;
            size_t fallback_count = 0u;
            if (builder->prompt_segment_index >=
                builder->profile->prompt_segment_count)
                return cmeta_program_fail(
                    builder->diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(child),
                    "VoiceXML prompt segment rows changed between passes");
            status = cmeta_retain_decoded_view(
                builder, salts_xml_attribute_value(src),
                salts_xml_attribute_location(src),
                &payload, &payload_size);
            if (status != VXML_OK) return status;
            if (payload_size == 0u)
                return cmeta_program_fail(
                    builder->diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_attribute_location(src),
                    "VoiceXML audio src disappeared between passes");
            segment = &builder->profile->prompt_segments[
                builder->prompt_segment_index++];
            *segment = (vxml_cmeta_prompt_media_segment_v1){
                .kind = VXML_CMETA_PROMPT_MEDIA_AUDIO,
                .payload = {payload, payload_size},
                .media_type = {0}};
            out->required_capabilities |=
                VXML_CMETA_PROMPT_MEDIA_CAP_AUDIO;

            fallback_first =
                builder->prompt_segment_index - out->first_segment;
            for (fallback_child_index = 0u;
                 fallback_child_index < salts_xml_node_child_count(child);
                 ++fallback_child_index) {
                const salts_xml_node fallback =
                    salts_xml_node_child_at(child, fallback_child_index);
                const salts_xml_node_kind fallback_kind =
                    salts_xml_node_type(fallback);
                if (fallback_kind == SALTS_XML_COMMENT ||
                    fallback_kind == SALTS_XML_PROCESSING_INSTRUCTION)
                    continue;
                if (fallback_kind == SALTS_XML_TEXT) {
                    const salts_xml_string_view text =
                        salts_xml_node_text_view(fallback);
                    const char *retained;
                    if (cmeta_text_whitespace(text))
                        continue;
                    if (builder->prompt_segment_index >=
                        builder->profile->prompt_segment_count)
                        return cmeta_program_fail(
                            builder->diagnostic, VXML_INVALID_STRUCTURE,
                            salts_xml_node_location(fallback),
                            "VoiceXML fallback segment rows changed");
                    retained = cmeta_retain_view(builder, text);
                    if (retained == NULL)
                        return cmeta_program_fail(
                            builder->diagnostic, VXML_LIMIT_EXCEEDED,
                            salts_xml_node_location(fallback),
                            "VoiceXML retained fallback storage overflow");
                    segment = &builder->profile->prompt_segments[
                        builder->prompt_segment_index++];
                    *segment = (vxml_cmeta_prompt_media_segment_v1){
                        .kind = VXML_CMETA_PROMPT_MEDIA_TEXT,
                        .payload = {retained, text.size},
                        .media_type = {0}};
                    out->required_capabilities |=
                        VXML_CMETA_PROMPT_MEDIA_CAP_TEXT;
                    ++fallback_count;
                    continue;
                }
                if (cmeta_static_ssml_subtree(fallback)) {
                    char *serialized;
                    const char *retained;
                    size_t serialized_size = 0u;
                    if (builder->prompt_segment_index >=
                        builder->profile->prompt_segment_count)
                        return cmeta_program_fail(
                            builder->diagnostic, VXML_INVALID_STRUCTURE,
                            salts_xml_node_location(fallback),
                            "VoiceXML fallback segment rows changed");
                    serialized = salts_xml_node_serialize(
                        fallback, &serialized_size);
                    if (serialized == NULL)
                        return cmeta_program_fail(
                            builder->diagnostic, VXML_ALLOCATION_FAILED,
                            salts_xml_node_location(fallback),
                            "VoiceXML fallback SSML serialization failed");
                    retained = cmeta_retain_view(
                        builder,
                        (salts_xml_string_view){
                            serialized, serialized_size});
                    salts_xml_owned_string_free(serialized);
                    if (retained == NULL)
                        return cmeta_program_fail(
                            builder->diagnostic, VXML_LIMIT_EXCEEDED,
                            salts_xml_node_location(fallback),
                            "VoiceXML retained fallback SSML overflow");
                    segment = &builder->profile->prompt_segments[
                        builder->prompt_segment_index++];
                    *segment = (vxml_cmeta_prompt_media_segment_v1){
                        .kind = VXML_CMETA_PROMPT_MEDIA_SSML,
                        .payload = {retained, serialized_size},
                        .media_type = {
                            "application/ssml+xml",
                            sizeof("application/ssml+xml") - 1u}};
                    out->required_capabilities |=
                        VXML_CMETA_PROMPT_MEDIA_CAP_SSML;
                    ++fallback_count;
                    continue;
                }
                return cmeta_program_fail(
                    builder->diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(fallback),
                    "VoiceXML audio fallback changed between passes");
            }
            if (fallback_count != 0u) {
                vxml_cmeta_prompt_media_fallback_v1 *fallback_row;
                if (builder->prompt_fallback_index >=
                    builder->profile->prompt_fallback_count)
                    return cmeta_program_fail(
                        builder->diagnostic, VXML_INVALID_STRUCTURE,
                        salts_xml_node_location(child),
                        "VoiceXML fallback rows changed between passes");
                fallback_row = &builder->profile->prompt_fallbacks[
                    builder->prompt_fallback_index++];
                *fallback_row =
                    (vxml_cmeta_prompt_media_fallback_v1){
                        .audio_segment_index = audio_segment_index,
                        .first_fallback_segment = fallback_first,
                        .fallback_segment_count = fallback_count};
                out->required_capabilities |=
                    VXML_CMETA_PROMPT_MEDIA_CAP_AUDIO_FALLBACK |
                    VXML_CMETA_PROMPT_MEDIA_CAP_BATCH;
            }
            continue;
        }

        if (cmeta_static_ssml_subtree(child)) {
            char *serialized;
            const char *payload;
            size_t payload_size = 0u;
            if (builder->prompt_segment_index >=
                builder->profile->prompt_segment_count)
                return cmeta_program_fail(
                    builder->diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(child),
                    "VoiceXML prompt segment rows changed between passes");
            serialized = salts_xml_node_serialize(child, &payload_size);
            if (serialized == NULL)
                return cmeta_program_fail(
                    builder->diagnostic, VXML_ALLOCATION_FAILED,
                    salts_xml_node_location(child),
                    "VoiceXML SSML serialization failed");
            payload = cmeta_retain_view(
                builder,
                (salts_xml_string_view){serialized, payload_size});
            salts_xml_owned_string_free(serialized);
            if (payload == NULL)
                return cmeta_program_fail(
                    builder->diagnostic, VXML_LIMIT_EXCEEDED,
                    salts_xml_node_location(child),
                    "VoiceXML retained SSML storage overflow");
            segment = &builder->profile->prompt_segments[
                builder->prompt_segment_index++];
            *segment = (vxml_cmeta_prompt_media_segment_v1){
                .kind = VXML_CMETA_PROMPT_MEDIA_SSML,
                .payload = {payload, payload_size},
                .media_type = {
                    "application/ssml+xml",
                    sizeof("application/ssml+xml") - 1u}};
            out->required_capabilities |=
                VXML_CMETA_PROMPT_MEDIA_CAP_SSML;
            continue;
        }

        if (cmeta_node_named(child, "mark")) {
            const salts_xml_attribute name =
                cmeta_attribute(child, "name");
            const salts_xml_attribute nameexpr =
                cmeta_attribute(child, "nameexpr");
            const size_t absolute_segment =
                builder->prompt_segment_index;
            const char *payload = NULL;
            size_t payload_size = 0u;
            if (builder->prompt_segment_index >=
                builder->profile->prompt_segment_count)
                return cmeta_program_fail(
                    builder->diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(child),
                    "VoiceXML prompt segment rows changed between passes");
            if ((name.impl == NULL) == (nameexpr.impl == NULL))
                return cmeta_program_fail(
                    builder->diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(child),
                    "VoiceXML mark name/nameexpr changed between passes");

            if (nameexpr.impl != NULL) {
                vxml_cmeta_prompt_mark_expr_row *dynamic;
                if (builder->prompt_mark_expr_index >=
                        builder->profile->prompt_mark_expr_count ||
                    builder->profile->prompt_mark_exprs == NULL)
                    return cmeta_program_fail(
                        builder->diagnostic, VXML_INVALID_STRUCTURE,
                        salts_xml_node_location(child),
                        "VoiceXML dynamic mark rows changed between passes");
                dynamic = &builder->profile->prompt_mark_exprs[
                    builder->prompt_mark_expr_index++];
                *dynamic = (vxml_cmeta_prompt_mark_expr_row){
                    .segment_index = absolute_segment,
                    .expression = VXML_CMETA_NO_INDEX};
                ++dynamic_mark_count;
            } else {
                status = cmeta_retain_decoded_view(
                    builder, salts_xml_attribute_value(name),
                    salts_xml_attribute_location(name),
                    &payload, &payload_size);
                if (status != VXML_OK) return status;
                if (payload_size == 0u)
                    return cmeta_program_fail(
                        builder->diagnostic, VXML_INVALID_STRUCTURE,
                        salts_xml_attribute_location(name),
                        "VoiceXML mark name disappeared between passes");
            }

            segment = &builder->profile->prompt_segments[
                builder->prompt_segment_index++];
            *segment = (vxml_cmeta_prompt_media_segment_v1){
                .kind = VXML_CMETA_PROMPT_MEDIA_MARK,
                .payload = {payload, payload_size},
                .media_type = {0}};
            out->required_capabilities |=
                VXML_CMETA_PROMPT_MEDIA_CAP_MARK;
            continue;
        }

        return cmeta_program_fail(
            builder->diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_node_location(child),
            "VoiceXML prompt child changed between compiler passes");
    }

    out->segment_count =
        builder->prompt_segment_index - out->first_segment;
    out->fallback_count =
        builder->prompt_fallback_index - out->first_fallback;
    out->dynamic_mark_count = dynamic_mark_count;
    out->foreach_count =
        builder->prompt_foreach_index - out->first_foreach;
    if (foreach_row != NULL) {
        foreach_row->segment_count = out->segment_count;
        foreach_row->fallback_count = out->fallback_count;
        foreach_row->dynamic_mark_count = out->dynamic_mark_count;
    }
    if (out->segment_count == 0u)
        return cmeta_program_fail(
            builder->diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_node_location(prompt),
            "VoiceXML prompt segments disappeared between passes");

    if (out->segment_count == 1u) {
        const vxml_cmeta_prompt_media_segment_v1 *segment =
            &builder->profile->prompt_segments[out->first_segment];
        out->media_kind = segment->kind;
        out->media_payload = segment->payload.data;
        out->media_payload_size = segment->payload.size;
        if (segment->kind == VXML_CMETA_PROMPT_MEDIA_TEXT) {
            out->text = segment->payload.data;
            out->text_size = segment->payload.size;
        }
    } else {
        out->required_capabilities |=
            VXML_CMETA_PROMPT_MEDIA_CAP_BATCH;
    }
    return VXML_OK;
}

static vxml_status cmeta_compile_field_schema(
    cmeta_program_builder *builder,
    salts_xml_node node,
    size_t form_index,
    size_t form_scope,
    size_t first_field,
    vxml_cmeta_field_row *out) {
    const salts_xml_attribute name_attribute =
        cmeta_attribute(node, "name");
    cmeta_decoded_value decoded_name = {0};
    const cmeta_data_field_desc *root_field;
    size_t root_field_index = 0u;
    salts_xml_node grammar = {0};
    size_t child_index;
    size_t prior;
    vxml_status status;

    memset(out, 0, sizeof(*out));
    out->condition = VXML_CMETA_NO_INDEX;
    out->grammar_expression = VXML_CMETA_NO_INDEX;
    out->filled = VXML_CMETA_NO_INDEX;
    status = cmeta_decode_temporary(
        builder, salts_xml_attribute_value(name_attribute),
        salts_xml_attribute_location(name_attribute), &decoded_name);
    if (status != VXML_OK) return status;
    if (!cmeta_is_ncname(decoded_name.view)) {
        status = cmeta_program_fail(
            builder->diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_attribute_location(name_attribute),
            "VoiceXML field name must be a decoded XML NCName");
        goto done;
    }
    if (cmeta_scope_find(
            &builder->profile->scopes[form_scope].schema,
            decoded_name.view.data, decoded_name.view.size, NULL) != NULL) {
        status = cmeta_program_fail(
            builder->diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_attribute_location(name_attribute),
            "VoiceXML field name collides with a form lexical variable");
        goto done;
    }
    for (prior = first_field; prior < builder->field_index; ++prior) {
        const vxml_cmeta_field_row *previous =
            &builder->profile->fields[prior];
        if (previous->name != NULL &&
            previous->name_size == decoded_name.view.size &&
            memcmp(previous->name, decoded_name.view.data,
                   decoded_name.view.size) == 0) {
            status = cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(name_attribute),
                "duplicate VoiceXML field name");
            goto done;
        }
    }
    for (prior = 0u; prior < builder->record_index; ++prior) {
        const vxml_cmeta_record_row *record =
            &builder->profile->records[prior];
        if (record->form == form_index &&
            record->name != NULL &&
            record->name_size == decoded_name.view.size &&
            memcmp(
                record->name, decoded_name.view.data,
                decoded_name.view.size) == 0) {
            status = cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(name_attribute),
                "VoiceXML field name collides with a record");
            goto done;
        }
    }
    for (prior = 0u; prior < builder->transfer_index; ++prior) {
        const vxml_cmeta_transfer_row *transfer =
            &builder->profile->transfers[prior];
        if (transfer->form == form_index &&
            transfer->name != NULL &&
            transfer->name_size == decoded_name.view.size &&
            memcmp(
                transfer->name, decoded_name.view.data,
                decoded_name.view.size) == 0) {
            status = cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(name_attribute),
                "VoiceXML field name collides with a transfer");
            goto done;
        }
    }
    root_field = cmeta_root_field(
        builder->profile->root, decoded_name.view, &root_field_index);
    if (root_field == NULL) {
        status = cmeta_program_fail(
            builder->diagnostic, VXML_SEMANTIC_ERROR,
            salts_xml_attribute_location(name_attribute),
            "VoiceXML field name has no matching application-root field");
        goto done;
    }
    for (prior = 0u; prior < builder->subdialog_index; ++prior) {
        const vxml_cmeta_subdialog_row *subdialog =
            &builder->profile->subdialogs[prior];
        if (subdialog->form == form_index &&
            subdialog->root_field == root_field_index) {
            status = cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(name_attribute),
                "VoiceXML field form item duplicates a subdialog result target");
            goto done;
        }
    }

    for (child_index = 0u;
         child_index < salts_xml_node_child_count(node);
         ++child_index) {
        const salts_xml_node child =
            salts_xml_node_child_at(node, child_index);
        if (cmeta_node_ignorable(child)) continue;
        if (cmeta_node_named(child, "grammar")) {
            grammar = child;
            break;
        }
    }
    if (grammar.impl == NULL) {
        status = cmeta_program_fail(
            builder->diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_node_location(node),
            "VoiceXML field grammar disappeared between compiler passes");
        goto done;
    }

    status = cmeta_retain_decoded_view(
        builder, salts_xml_attribute_value(name_attribute),
        salts_xml_attribute_location(name_attribute),
        &out->name, &out->name_size);
    if (status != VXML_OK) goto done;
    status = cmeta_retain_decoded_view(
        builder,
        salts_xml_attribute_value(cmeta_attribute(grammar, "type")),
        salts_xml_attribute_location(cmeta_attribute(grammar, "type")),
        &out->grammar_type, &out->grammar_type_size);
    if (status != VXML_OK) goto done;
    {
        const salts_xml_attribute src =
            cmeta_attribute(grammar, "src");
        if (src.impl != NULL) {
            status = cmeta_retain_decoded_view(
                builder,
                salts_xml_attribute_value(src),
                salts_xml_attribute_location(src),
                &out->grammar_src, &out->grammar_src_size);
            if (status != VXML_OK) goto done;
        }
    }

    out->form = form_index;
    out->root_field = root_field_index;
    out->field_offset = root_field->offset;
    out->field_data = root_field->value;
    out->required_capabilities = VXML_CMETA_COLLECT_CAP_SRGS_XML;
    status = VXML_OK;

done:
    cmeta_decoded_value_destroy(&decoded_name);
    if (status != VXML_OK)
        memset(out, 0, sizeof(*out));
    return status;
}

static vxml_status cmeta_map_databind_compile_status(
    DataBindStatus status) {
    switch (status) {
    case DATA_BIND_OK:
        return VXML_OK;
    case DATA_BIND_ERR_OOM:
        return VXML_ALLOCATION_FAILED;
    case DATA_BIND_ERR_LIMIT:
    case DATA_BIND_ERR_BUFFER_TOO_SMALL:
        return VXML_LIMIT_EXCEEDED;
    case DATA_BIND_ERR_SCHEMA:
    case DATA_BIND_ERR_TYPE_MISMATCH:
    case DATA_BIND_ERR_TYPE_NOT_FOUND:
    case DATA_BIND_ERR_INVALID_ARG:
        return VXML_INVALID_CONTRACT;
    default:
        return VXML_SEMANTIC_ERROR;
    }
}

static bool cmeta_document_name_conflict(
    salts_xml_node root, salts_xml_node current,
    salts_xml_string_view decoded_name) {
    size_t index;
    for (index = 0u; index < salts_xml_node_child_count(root); ++index) {
        const salts_xml_node child = salts_xml_node_child_at(root, index);
        salts_xml_attribute name;
        if (child.impl == current.impl ||
            (!cmeta_node_named(child, "var") &&
             !cmeta_node_named(child, "data")))
            continue;
        name = cmeta_attribute(child, "name");
        if (name.impl != NULL &&
            cmeta_decoded_views_equal(
                salts_xml_attribute_value(name), decoded_name))
            return true;
    }
    return false;
}

static vxml_status cmeta_compile_external_data(
    cmeta_program_builder *builder,
    salts_xml_node root,
    salts_xml_node node,
    const vxml_cmeta_data_fetch_policy *inherited_policy,
    vxml_cmeta_data_destination_kind destination_kind,
    size_t destination_scope,
    size_t destination_slot,
    bool legacy_preload,
    vxml_cmeta_external_data_row *out) {
    const salts_xml_attribute name_attribute =
        cmeta_attribute(node, "name");
    const salts_xml_attribute src_attribute =
        cmeta_attribute(node, "src");
    const salts_xml_attribute method_attribute =
        cmeta_attribute(node, "method");
    const salts_xml_attribute enctype_attribute =
        cmeta_attribute(node, "enctype");
    cmeta_decoded_value decoded_name = {0};
    size_t field_index = VXML_CMETA_NO_INDEX;
    size_t field_offset = 0u;
    const cmeta_data_desc *field_data = NULL;
    DataBindNativeOptions bind_options = DATA_BIND_NATIVE_OPTIONS_INIT;
    DataBindNativeDiagnostic bind_diagnostic =
        DATA_BIND_NATIVE_DIAGNOSTIC_INIT;
    DataBindStatus bind_status;
    size_t probe_bytes = 0u;
    void *probe_workspace = NULL;
    const DataBindNativeRequirements *requirements;
    vxml_status status;

    if (builder == NULL || out == NULL || inherited_policy == NULL)
        return VXML_INVALID_ARGUMENT;
    memset(out, 0, sizeof(*out));
    out->uri_expression = VXML_CMETA_NO_INDEX;
    out->first_location = VXML_CMETA_NO_INDEX;
    out->scope = VXML_CMETA_NO_INDEX;
    out->slot = VXML_CMETA_NO_INDEX;
    out->field_index = VXML_CMETA_NO_INDEX;
    out->method = VXML_SUBMIT_METHOD_GET;
    out->enctype = VXML_SUBMIT_ENCTYPE_URLENCODED;
    out->request_v3 =
        cmeta_attribute(node, "srcexpr").impl != NULL ||
        cmeta_attribute(node, "method").impl != NULL ||
        cmeta_attribute(node, "namelist").impl != NULL ||
        cmeta_attribute(node, "enctype").impl != NULL;
    out->fetch_policy = *inherited_policy;
    out->destination_kind = destination_kind;
    out->legacy_preload = legacy_preload;

    status = cmeta_decode_temporary(
        builder, salts_xml_attribute_value(name_attribute),
        salts_xml_attribute_location(name_attribute), &decoded_name);
    if (status != VXML_OK) return status;
    if (!cmeta_is_ncname(decoded_name.view)) {
        status = cmeta_program_fail(
            builder->diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_attribute_location(name_attribute),
            "VoiceXML data name must be a decoded XML NCName");
        goto done;
    }

    if (destination_kind == VXML_CMETA_DATA_DESTINATION_ROOT) {
        const cmeta_data_field_desc *field;
        if (cmeta_document_name_conflict(root, node, decoded_name.view)) {
            status = cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(name_attribute),
                "VoiceXML document data/var names must be unique");
            goto done;
        }
        field = cmeta_root_field(
            builder->profile->root, decoded_name.view, &field_index);
        if (field == NULL) {
            status = cmeta_program_fail(
                builder->diagnostic, VXML_SEMANTIC_ERROR,
                salts_xml_attribute_location(name_attribute),
                "VoiceXML data name has no matching application-root field");
            goto done;
        }
        field_offset = field->offset;
        field_data = field->value;
    } else if (destination_kind == VXML_CMETA_DATA_DESTINATION_SCOPE) {
        const cmeta_scope_schema *schema;
        const cmeta_scope_slot *slot;
        size_t resolved_slot = VXML_CMETA_NO_INDEX;
        if (destination_scope >= builder->profile->scope_count ||
            destination_slot == VXML_CMETA_NO_INDEX) {
            status = VXML_INVALID_STRUCTURE;
            goto done;
        }
        schema = &builder->profile->scopes[destination_scope].schema;
        slot = cmeta_scope_find(
            schema, decoded_name.view.data,
            decoded_name.view.size, &resolved_slot);
        if (slot == NULL || resolved_slot != destination_slot) {
            status = cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(name_attribute),
                "VoiceXML data lexical destination changed between passes");
            goto done;
        }
        out->scope = destination_scope;
        out->slot = destination_slot;
        field_data = slot->value;
    } else {
        status = VXML_INVALID_STRUCTURE;
        goto done;
    }

    if (!cmeta_data_value_move_supported(field_data)) {
        status = cmeta_program_fail(
            builder->diagnostic, VXML_INVALID_CONTRACT,
            salts_xml_attribute_location(name_attribute),
            "VoiceXML data destination does not support atomic semantic move");
        goto done;
    }

    status = cmeta_retain_decoded_view(
        builder, salts_xml_attribute_value(name_attribute),
        salts_xml_attribute_location(name_attribute),
        &out->name, &out->name_size);
    if (status != VXML_OK) goto done;
    if (src_attribute.impl != NULL) {
        status = cmeta_retain_decoded_view(
            builder, salts_xml_attribute_value(src_attribute),
            salts_xml_attribute_location(src_attribute),
            &out->uri, &out->uri_size);
        if (status != VXML_OK) goto done;
    }
    if (method_attribute.impl != NULL &&
        cmeta_decoded_equal(
            salts_xml_attribute_value(method_attribute), "post"))
        out->method = VXML_SUBMIT_METHOD_POST;
    if (enctype_attribute.impl != NULL &&
        cmeta_decoded_equal(
            salts_xml_attribute_value(enctype_attribute),
            "multipart/form-data"))
        out->enctype = VXML_SUBMIT_ENCTYPE_MULTIPART_FORM_DATA;
    status = cmeta_apply_data_fetch_attributes(
        builder, node, &out->fetch_policy);
    if (status != VXML_OK) goto done;

    bind_status = data_bind_native_probe_workspace_size(
        builder->options->max_data_bind_depth, &probe_bytes);
    if (bind_status != DATA_BIND_OK) {
        status = cmeta_program_fail(
            builder->diagnostic,
            cmeta_map_databind_compile_status(bind_status),
            salts_xml_node_location(node),
            "VoiceXML data DataBind probe workspace admission failed");
        goto done;
    }
    probe_workspace = vxml_malloc(probe_bytes);
    if (probe_workspace == NULL) {
        status = cmeta_program_fail(
            builder->diagnostic, VXML_ALLOCATION_FAILED,
            salts_xml_node_location(node),
            "VoiceXML data DataBind probe workspace allocation failed");
        goto done;
    }
    bind_options.workspace = probe_workspace;
    bind_options.workspace_bytes = probe_bytes;
    bind_options.max_depth = builder->options->max_data_bind_depth;
    bind_options.max_items = builder->options->max_data_bind_items;
    bind_options.max_owned_bytes = 0u;
    bind_status = data_bind_native_plan_compile(
        &bind_options, field_data, &out->plan, &bind_diagnostic);
    if (bind_status != DATA_BIND_OK || out->plan == NULL) {
        status = cmeta_program_fail(
            builder->diagnostic,
            cmeta_map_databind_compile_status(bind_status),
            salts_xml_node_location(node),
            "VoiceXML data destination is not admitted by DataBind");
        goto done;
    }
    requirements = data_bind_native_plan_requirements(out->plan);
    if (requirements == NULL ||
        requirements->workspace_alignment == 0u) {
        status = cmeta_program_fail(
            builder->diagnostic, VXML_INVALID_CONTRACT,
            salts_xml_node_location(node),
            "VoiceXML data DataBind plan has invalid requirements");
        goto done;
    }
    out->field_index = field_index;
    out->field_offset = field_offset;
    out->field_data = field_data;
    out->decode_workspace_bytes = requirements->decode_bytes;
    out->workspace_alignment = requirements->workspace_alignment;
    status = VXML_OK;

done:
    vxml_free(probe_workspace);
    cmeta_decoded_value_destroy(&decoded_name);
    if (status != VXML_OK) {
        data_bind_native_plan_free(out->plan);
        memset(out, 0, sizeof(*out));
    }
    return status;
}

static bool cmeta_ascii_ncname(salts_xml_string_view name) {
    return cmeta_is_ncname(name);
}

static bool cmeta_scope_storage_limit_exceeded(
    const cmeta_scope_schema *schema, const cmeta_data_desc *value) {
    const cmeta_type_desc *type = value != NULL ? value->storage_type : NULL;
    size_t aligned;
    if (schema == NULL || type == NULL || type->align == 0u)
        return false;
    if (schema->storage_size > SIZE_MAX - (type->align - 1u)) return true;
    aligned = (schema->storage_size + type->align - 1u) &
        ~(type->align - 1u);
    return aligned > SIZE_MAX - type->size ||
        aligned + type->size > schema->max_storage_bytes;
}

static vxml_status cmeta_register_variable(
    cmeta_program_builder *builder, size_t scope_index,
    salts_xml_node node, bool allow_repeat,
    size_t *out_slot, bool *out_repeated) {
    const salts_xml_attribute name_attribute = cmeta_attribute(node, "name");
    cmeta_decoded_value decoded = {0};
    salts_xml_string_view name = {0};
    const cmeta_data_field_desc *field;
    const cmeta_scope_slot *existing;
    cmeta_scope_schema *schema =
        &builder->profile->scopes[scope_index].schema;
    bool conflict = false;
    size_t slot = VXML_CMETA_NO_INDEX;
    vxml_status status = VXML_OK;
    if (out_slot != NULL) *out_slot = VXML_CMETA_NO_INDEX;
    if (out_repeated != NULL) *out_repeated = false;
    status = cmeta_validate_variable_element(node, builder->diagnostic);
    if (status != VXML_OK) return status;
    if (name_attribute.impl == NULL)
        return cmeta_program_fail(
            builder->diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_node_location(node),
            "VoiceXML var name must be a decoded XML NCName");
    status = cmeta_decode_temporary(
        builder, salts_xml_attribute_value(name_attribute),
        salts_xml_attribute_location(name_attribute), &decoded);
    if (status != VXML_OK) return status;
    name = decoded.view;
    if (!cmeta_ascii_ncname(name)) {
        status = cmeta_program_fail(
            builder->diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_attribute_location(name_attribute),
            "VoiceXML var name must be a decoded XML NCName");
        goto done;
    }
    field = cmeta_root_field(builder->profile->root, name, NULL);
    if (field == NULL) {
        status = cmeta_program_fail(
            builder->diagnostic, VXML_SEMANTIC_ERROR,
            salts_xml_attribute_location(name_attribute),
            "VoiceXML var name has no matching application-root field");
        goto done;
    }
    existing = cmeta_scope_find(schema, name.data, name.size, &slot);
    if (existing != NULL) {
        if (!allow_repeat) {
            status = cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(name_attribute),
                "duplicate VoiceXML lexical declaration");
            goto done;
        }
        if (out_slot != NULL) *out_slot = slot;
        if (out_repeated != NULL) *out_repeated = true;
        goto done;
    }
    if (schema->slot_count >= builder->options->max_scope_slots) {
        status = cmeta_program_fail(
            builder->diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_attribute_location(name_attribute),
            "VoiceXML lexical scope exceeds max_scope_slots");
        goto done;
    }
    if (cmeta_scope_storage_limit_exceeded(schema, field->value)) {
        status = cmeta_program_fail(
            builder->diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_attribute_location(name_attribute),
            "VoiceXML lexical scope exceeds max_scope_storage_bytes");
        goto done;
    }
    if (!cmeta_scope_register(
            schema, name.data, name.size, field->value,
            &slot, &conflict)) {
        status = cmeta_program_fail(
            builder->diagnostic,
            conflict ? VXML_INVALID_STRUCTURE : VXML_ALLOCATION_FAILED,
            salts_xml_attribute_location(name_attribute),
            conflict ? "VoiceXML lexical name has conflicting types"
                     : "VoiceXML lexical schema allocation failed");
        goto done;
    }
    if (out_slot != NULL) *out_slot = slot;
done:
    cmeta_decoded_value_destroy(&decoded);
    return status;
}

static vxml_status cmeta_register_data_variable(
    cmeta_program_builder *builder, size_t scope_index,
    salts_xml_node node, bool allow_repeat,
    size_t *out_slot, bool *out_repeated) {
    const salts_xml_attribute name_attribute =
        cmeta_attribute(node, "name");
    cmeta_decoded_value decoded = {0};
    const cmeta_data_field_desc *field;
    const cmeta_scope_slot *existing;
    cmeta_scope_schema *schema;
    bool conflict = false;
    size_t slot = VXML_CMETA_NO_INDEX;
    vxml_status status;
    if (out_slot != NULL) *out_slot = VXML_CMETA_NO_INDEX;
    if (out_repeated != NULL) *out_repeated = false;
    if (builder == NULL || scope_index >= builder->profile->scope_count ||
        name_attribute.impl == NULL)
        return VXML_INVALID_ARGUMENT;
    status = cmeta_decode_temporary(
        builder, salts_xml_attribute_value(name_attribute),
        salts_xml_attribute_location(name_attribute), &decoded);
    if (status != VXML_OK) return status;
    if (!cmeta_ascii_ncname(decoded.view)) {
        status = cmeta_program_fail(
            builder->diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_attribute_location(name_attribute),
            "VoiceXML data name must be a decoded XML NCName");
        goto done;
    }
    field = cmeta_root_field(
        builder->profile->root, decoded.view, NULL);
    if (field == NULL) {
        status = cmeta_program_fail(
            builder->diagnostic, VXML_SEMANTIC_ERROR,
            salts_xml_attribute_location(name_attribute),
            "VoiceXML data name has no matching typed root descriptor");
        goto done;
    }
    schema = &builder->profile->scopes[scope_index].schema;
    existing = cmeta_scope_find(
        schema, decoded.view.data, decoded.view.size, &slot);
    if (existing != NULL) {
        if (!cmeta_data_desc_equal(existing->value, field->value)) {
            status = cmeta_program_fail(
                builder->diagnostic, VXML_SEMANTIC_ERROR,
                salts_xml_attribute_location(name_attribute),
                "VoiceXML data lexical name has incompatible type");
            goto done;
        }
        if (!allow_repeat) {
            status = cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(name_attribute),
                "duplicate VoiceXML data lexical declaration");
            goto done;
        }
        if (out_slot != NULL) *out_slot = slot;
        if (out_repeated != NULL) *out_repeated = true;
        status = VXML_OK;
        goto done;
    }
    if (schema->slot_count >= builder->options->max_scope_slots ||
        cmeta_scope_storage_limit_exceeded(schema, field->value)) {
        status = cmeta_program_fail(
            builder->diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_attribute_location(name_attribute),
            "VoiceXML data lexical scope exceeds configured bounds");
        goto done;
    }
    if (!cmeta_scope_register(
            schema, decoded.view.data, decoded.view.size,
            field->value, &slot, &conflict)) {
        status = cmeta_program_fail(
            builder->diagnostic,
            conflict ? VXML_INVALID_STRUCTURE : VXML_ALLOCATION_FAILED,
            salts_xml_attribute_location(name_attribute),
            conflict
                ? "VoiceXML data lexical name has conflicting type"
                : "VoiceXML data lexical schema allocation failed");
        goto done;
    }
    if (out_slot != NULL) *out_slot = slot;
    status = VXML_OK;
done:
    cmeta_decoded_value_destroy(&decoded);
    return status;
}

static vxml_status cmeta_register_form_item(
    cmeta_program_builder *builder, size_t form_scope,
    salts_xml_node block, size_t block_index, size_t *out_slot,
    const char **out_name, size_t *out_name_size) {
    const salts_xml_attribute name_attribute = cmeta_attribute(block, "name");
    salts_xml_string_view name;
    char anonymous_name[48];
    bool conflict = false;
    size_t slot = VXML_CMETA_NO_INDEX;
    if (name_attribute.impl != NULL) {
        vxml_status status = cmeta_retain_decoded_view(
            builder, salts_xml_attribute_value(name_attribute),
            salts_xml_attribute_location(name_attribute),
            out_name, out_name_size);
        if (status != VXML_OK) return status;
        name.data = *out_name;
        name.size = *out_name_size;
        if (!cmeta_ascii_ncname(name))
            return cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(name_attribute),
                "VoiceXML block name must be a decoded XML NCName");
    } else {
        const int written = snprintf(
            anonymous_name, sizeof(anonymous_name), "\x1f" "block:%zu",
            block_index);
        if (written <= 0 || (size_t)written >= sizeof(anonymous_name))
            return cmeta_program_fail(
                builder->diagnostic, VXML_LIMIT_EXCEEDED,
                salts_xml_node_location(block),
                "VoiceXML anonymous block identity overflow");
        name.data = anonymous_name;
        name.size = (size_t)written;
        *out_name = NULL;
        *out_name_size = 0u;
    }
    if (cmeta_scope_find(
            &builder->profile->scopes[form_scope].schema,
            name.data, name.size, NULL) != NULL)
        return cmeta_program_fail(
            builder->diagnostic, VXML_INVALID_STRUCTURE,
            name_attribute.impl != NULL
                ? salts_xml_attribute_location(name_attribute)
                : salts_xml_node_location(block),
            "VoiceXML form item collides with the dialog namespace");
    if (builder->profile->scopes[form_scope].schema.slot_count >=
            builder->options->max_scope_slots)
        return cmeta_program_fail(
            builder->diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_node_location(block),
            "VoiceXML dialog scope exceeds max_scope_slots");
    if (cmeta_scope_storage_limit_exceeded(
            &builder->profile->scopes[form_scope].schema,
            &cmeta_data_bool))
        return cmeta_program_fail(
            builder->diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_node_location(block),
            "VoiceXML dialog scope exceeds max_scope_storage_bytes");
    if (!cmeta_scope_register(
            &builder->profile->scopes[form_scope].schema,
            name.data, name.size, &cmeta_data_bool,
            &slot, &conflict))
        return cmeta_program_fail(
            builder->diagnostic,
            conflict ? VXML_INVALID_STRUCTURE : VXML_ALLOCATION_FAILED,
            salts_xml_node_location(block),
            conflict ? "VoiceXML block form-item type conflict"
                     : "VoiceXML form-item schema allocation failed");
    *out_slot = slot;
    return VXML_OK;
}


static vxml_status cmeta_register_initial_item(
    cmeta_program_builder *builder,
    size_t form_scope,
    salts_xml_node initial,
    size_t initial_index,
    vxml_cmeta_initial_row *out) {
    const salts_xml_attribute name_attribute =
        cmeta_attribute(initial, "name");
    salts_xml_string_view name;
    char anonymous_name[48];
    bool conflict = false;
    size_t slot = VXML_CMETA_NO_INDEX;
    vxml_status status = VXML_OK;

    memset(out, 0, sizeof(*out));
    out->form_item_slot = VXML_CMETA_NO_INDEX;
    out->initial_expression = VXML_CMETA_NO_INDEX;
    out->condition = VXML_CMETA_NO_INDEX;

    if (name_attribute.impl != NULL) {
        status = cmeta_retain_decoded_view(
            builder, salts_xml_attribute_value(name_attribute),
            salts_xml_attribute_location(name_attribute),
            &out->name, &out->name_size);
        if (status != VXML_OK) return status;
        name = (salts_xml_string_view){out->name, out->name_size};
        if (!cmeta_ascii_ncname(name))
            return cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(name_attribute),
                "VoiceXML initial name must be a decoded XML NCName");
    } else {
        const int written = snprintf(
            anonymous_name, sizeof(anonymous_name),
            "\x1f" "initial:%zu", initial_index);
        if (written <= 0 || (size_t)written >= sizeof(anonymous_name))
            return cmeta_program_fail(
                builder->diagnostic, VXML_LIMIT_EXCEEDED,
                salts_xml_node_location(initial),
                "VoiceXML anonymous initial identity overflow");
        name = (salts_xml_string_view){
            anonymous_name, (size_t)written};
    }

    if (cmeta_scope_find(
            &builder->profile->scopes[form_scope].schema,
            name.data, name.size, NULL) != NULL)
        return cmeta_program_fail(
            builder->diagnostic, VXML_INVALID_STRUCTURE,
            name_attribute.impl != NULL
                ? salts_xml_attribute_location(name_attribute)
                : salts_xml_node_location(initial),
            "VoiceXML initial collides with the dialog namespace");

    if (name_attribute.impl != NULL) {
        const size_t form_index =
            builder->profile->scopes[form_scope].owner;
        size_t prior;
        for (prior = 0u; prior < builder->field_index; ++prior) {
            const vxml_cmeta_field_row *field =
                &builder->profile->fields[prior];
            if (field->form == form_index &&
                field->name != NULL &&
                field->name_size == name.size &&
                memcmp(field->name, name.data, name.size) == 0)
                return cmeta_program_fail(
                    builder->diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_attribute_location(name_attribute),
                    "VoiceXML initial name collides with a field");
        }
    }

    if (name_attribute.impl != NULL) {
        size_t record_index;
        const size_t form_index =
            builder->profile->scopes[form_scope].owner;
        for (record_index = 0u;
             record_index < builder->record_index;
             ++record_index) {
            const vxml_cmeta_record_row *record =
                &builder->profile->records[record_index];
            if (record->form == form_index &&
                record->name != NULL &&
                record->name_size == name.size &&
                memcmp(record->name, name.data, name.size) == 0)
                return cmeta_program_fail(
                    builder->diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_attribute_location(name_attribute),
                    "VoiceXML initial name collides with a record");
        }
    }

    if (name_attribute.impl != NULL) {
        size_t transfer_index;
        const size_t form_index =
            builder->profile->scopes[form_scope].owner;
        for (transfer_index = 0u;
             transfer_index < builder->transfer_index;
             ++transfer_index) {
            const vxml_cmeta_transfer_row *transfer =
                &builder->profile->transfers[transfer_index];
            if (transfer->form == form_index &&
                transfer->name != NULL &&
                transfer->name_size == name.size &&
                memcmp(transfer->name, name.data, name.size) == 0)
                return cmeta_program_fail(
                    builder->diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_attribute_location(name_attribute),
                    "VoiceXML initial name collides with a transfer");
        }
    }

    if (builder->profile->scopes[form_scope].schema.slot_count >=
            builder->options->max_scope_slots ||
        cmeta_scope_storage_limit_exceeded(
            &builder->profile->scopes[form_scope].schema,
            &cmeta_data_bool))
        return cmeta_program_fail(
            builder->diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_node_location(initial),
            "VoiceXML dialog scope exceeds configured bounds");

    if (!cmeta_scope_register(
            &builder->profile->scopes[form_scope].schema,
            name.data, name.size, &cmeta_data_bool,
            &slot, &conflict))
        return cmeta_program_fail(
            builder->diagnostic,
            conflict ? VXML_INVALID_STRUCTURE : VXML_ALLOCATION_FAILED,
            salts_xml_node_location(initial),
            conflict ? "VoiceXML initial form-item type conflict"
                     : "VoiceXML initial schema allocation failed");
    out->form_item_slot = slot;
    return VXML_OK;
}

static vxml_status cmeta_compile_form_grammar(
    cmeta_program_builder *builder,
    salts_xml_node grammar,
    vxml_cmeta_form_row *form) {
    const salts_xml_attribute type = cmeta_attribute(grammar, "type");
    const salts_xml_attribute src = cmeta_attribute(grammar, "src");
    const salts_xml_attribute srcexpr =
        cmeta_attribute(grammar, "srcexpr");
    vxml_status status;
    form->grammar_expression = VXML_CMETA_NO_INDEX;
    status = cmeta_retain_decoded_view(
        builder, salts_xml_attribute_value(type),
        salts_xml_attribute_location(type),
        &form->grammar_type, &form->grammar_type_size);
    if (status != VXML_OK) return status;
    if (src.impl != NULL) {
        status = cmeta_retain_decoded_view(
            builder, salts_xml_attribute_value(src),
            salts_xml_attribute_location(src),
            &form->grammar_src, &form->grammar_src_size);
        if (status != VXML_OK) return status;
    } else if (srcexpr.impl == NULL) {
        return cmeta_program_fail(
            builder->diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_node_location(grammar),
            "form-level grammar source changed between compiler passes");
    }
    if (form->grammar_type_size == 0u ||
        (src.impl != NULL && form->grammar_src_size == 0u) ||
        !cmeta_decoded_equal(
            (salts_xml_string_view){
                form->grammar_type, form->grammar_type_size},
            "application/srgs+xml"))
        return cmeta_program_fail(
            builder->diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_node_location(grammar),
            "form-level grammar changed between compiler passes");
    form->grammar_required_capabilities =
        VXML_CMETA_COLLECT_CAP_SRGS_XML |
        VXML_CMETA_COLLECT_CAP_INITIAL_MULTI;
    return VXML_OK;
}

static vxml_status cmeta_register_executable_variables(
    cmeta_program_builder *builder, size_t scope_index,
    salts_xml_node container) {
    size_t index;
    for (index = 0u; index < salts_xml_node_child_count(container); ++index) {
        const salts_xml_node child = salts_xml_node_child_at(container, index);
        if (cmeta_node_named(child, "var")) {
            const vxml_status status = cmeta_register_variable(
                builder, scope_index, child, true, NULL, NULL);
            if (status != VXML_OK) return status;
        } else if (cmeta_node_named(child, "data")) {
            const vxml_status status = cmeta_register_data_variable(
                builder, scope_index, child, true, NULL, NULL);
            if (status != VXML_OK) return status;
        }
        if (cmeta_node_named(child, "if")) {
            const vxml_status status = cmeta_register_executable_variables(
                builder, scope_index, child);
            if (status != VXML_OK) return status;
        }
    }
    return VXML_OK;
}


static vxml_status cmeta_retain_dialog_id(
    cmeta_program_builder *builder,
    salts_xml_node dialog,
    size_t form_index,
    vxml_form_row *base_form) {
    const salts_xml_attribute id = cmeta_attribute(dialog, "id");
    if (id.impl != NULL) {
        size_t prior_form;
        salts_xml_string_view decoded_id;
        vxml_status status = cmeta_retain_decoded_view(
            builder, salts_xml_attribute_value(id),
            salts_xml_attribute_location(id),
            &base_form->id, &base_form->id_size);
        if (status != VXML_OK) return status;
        decoded_id.data = base_form->id;
        decoded_id.size = base_form->id_size;
        if (!cmeta_is_ncname(decoded_id))
            return cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(id),
                "VoiceXML dialog id must be a decoded XML NCName");
        for (prior_form = 0u; prior_form < form_index; ++prior_form) {
            const vxml_form_row *previous =
                &builder->impl->forms[prior_form];
            if (previous->id != NULL &&
                previous->id_size == base_form->id_size &&
                memcmp(previous->id, base_form->id,
                       base_form->id_size) == 0)
                return cmeta_program_fail(
                    builder->diagnostic, VXML_DUPLICATE_ID,
                    salts_xml_attribute_location(id),
                    "duplicate VoiceXML dialog id");
        }
    }
    return VXML_OK;
}

static vxml_status cmeta_compile_menu_schema(
    cmeta_program_builder *builder,
    salts_xml_node menu_node,
    size_t form_index,
    size_t menu_index,
    vxml_cmeta_menu_row *menu) {
    const salts_xml_attribute dtmf_attribute =
        cmeta_attribute(menu_node, "dtmf");
    bool auto_dtmf = dtmf_attribute.impl != NULL &&
        cmeta_decoded_equal(
            salts_xml_attribute_value(dtmf_attribute), "true");
    size_t implicit_count = 0u;
    size_t child_index;
    vxml_status status;

    memset(menu, 0, sizeof(*menu));
    menu->form = form_index;
    menu->first_choice = builder->menu_choice_index;
    menu->first_speech_policy = builder->menu_speech_policy_index;
    menu->first_grammar = builder->menu_grammar_index;

    for (child_index = 0u;
         child_index < salts_xml_node_child_count(menu_node);
         ++child_index) {
        const salts_xml_node child =
            salts_xml_node_child_at(menu_node, child_index);
        const salts_xml_attribute explicit_dtmf =
            cmeta_attribute(child, "dtmf");
        const salts_xml_attribute event =
            cmeta_attribute(child, "event");
        const salts_xml_attribute next =
            cmeta_attribute(child, "next");
        vxml_cmeta_menu_accept_mode accept_mode =
            VXML_CMETA_MENU_ACCEPT_EXACT;
        salts_xml_node grammar = {0};
        vxml_cmeta_menu_choice_v1 *view;
        vxml_cmeta_menu_choice_target_row *target;
        char *normalized = NULL;
        size_t normalized_size = 0u;
        char *speech = NULL;
        size_t speech_size = 0u;
        const char *retained;
        const char *retained_speech = NULL;
        size_t prior;
        if (cmeta_node_ignorable(child)) continue;
        if (!cmeta_node_named(child, "choice"))
            return cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_node_location(child),
                "VoiceXML menu choice changed between compiler passes");
        if (builder->menu_choice_index >=
            builder->profile->menu_choice_count)
            return cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_node_location(child),
                "VoiceXML menu choice rows changed between compiler passes");

        status = cmeta_menu_choice_accept_mode(
            menu_node, child, &accept_mode, builder->diagnostic);
        if (status != VXML_OK) return status;
        status = cmeta_menu_choice_grammar(
            child, builder->options, &grammar, builder->diagnostic);
        if (status != VXML_OK) return status;
        if (grammar.impl == NULL) {
            status = cmeta_normalize_menu_choice_phrase(
                child, builder->options->max_menu_choice_bytes,
                &speech, &speech_size, builder->diagnostic);
            if (status != VXML_OK) return status;
        }
        status = cmeta_decode_menu_dtmf(
            explicit_dtmf, auto_dtmf, implicit_count,
            builder->options->max_menu_choice_bytes,
            &normalized, &normalized_size, builder->diagnostic);
        if (status != VXML_OK) {
            vxml_free(speech);
            return status;
        }
        if (normalized_size == 0u && speech_size == 0u &&
            grammar.impl == NULL) {
            vxml_free(normalized);
            vxml_free(speech);
            return cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_node_location(child),
                "VoiceXML choice input modes changed between compiler passes");
        }
        if (explicit_dtmf.impl == NULL)
            ++implicit_count;

        retained = NULL;
        if (normalized_size != 0u) {
            retained = cmeta_retain_view(
                builder,
                (salts_xml_string_view){normalized, normalized_size});
            if (retained == NULL) {
                vxml_free(normalized);
                vxml_free(speech);
                return cmeta_program_fail(
                    builder->diagnostic, VXML_LIMIT_EXCEEDED,
                    salts_xml_node_location(child),
                    "VoiceXML menu DTMF retention overflow");
            }
            for (prior = menu->first_choice;
                 prior < builder->menu_choice_index;
                 ++prior) {
                const vxml_cmeta_name_view prior_dtmf =
                    builder->profile->menu_choices[prior].dtmf;
                if (prior_dtmf.size != 0u &&
                    prior_dtmf.size == normalized_size &&
                    memcmp(
                        prior_dtmf.data, retained,
                        normalized_size) == 0) {
                    vxml_free(normalized);
                    vxml_free(speech);
                    return cmeta_program_fail(
                        builder->diagnostic, VXML_INVALID_STRUCTURE,
                        salts_xml_node_location(child),
                        "duplicate VoiceXML menu DTMF sequence");
                }
            }
        }
        vxml_free(normalized);
        if (speech_size != 0u) {
            retained_speech = cmeta_retain_view(
                builder,
                (salts_xml_string_view){speech, speech_size});
            if (retained_speech == NULL) {
                vxml_free(speech);
                return cmeta_program_fail(
                    builder->diagnostic, VXML_LIMIT_EXCEEDED,
                    salts_xml_node_location(child),
                    "VoiceXML menu speech retention overflow");
            }
        }
        vxml_free(speech);

        view = &builder->profile->menu_choices[
            builder->menu_choice_index];
        target = &builder->profile->menu_choice_targets[
            builder->menu_choice_index];
        view->dtmf = (vxml_cmeta_name_view){
            retained, normalized_size};
        view->speech = (vxml_cmeta_name_view){
            retained_speech, speech_size};

        if (grammar.impl != NULL) {
            vxml_cmeta_menu_grammar_ref_v1 *row;
            if (builder->menu_grammar_index >=
                builder->profile->menu_grammar_count)
                return cmeta_program_fail(
                    builder->diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(grammar),
                    "VoiceXML menu grammar rows changed between compiler passes");
            row = &builder->profile->menu_grammars[
                builder->menu_grammar_index++];
            row->choice_index =
                builder->menu_choice_index - menu->first_choice;
            status = cmeta_retain_decoded_view(
                builder,
                salts_xml_attribute_value(cmeta_attribute(grammar, "type")),
                salts_xml_attribute_location(cmeta_attribute(grammar, "type")),
                &row->media_type.data, &row->media_type.size);
            if (status != VXML_OK) return status;
            status = cmeta_retain_decoded_view(
                builder,
                salts_xml_attribute_value(cmeta_attribute(grammar, "src")),
                salts_xml_attribute_location(cmeta_attribute(grammar, "src")),
                &row->src.data, &row->src.size);
            if (status != VXML_OK) return status;
            if (row->media_type.size == 0u || row->src.size == 0u ||
                row->media_type.size >
                    builder->options->max_menu_grammar_bytes ||
                row->src.size >
                    builder->options->max_menu_grammar_bytes)
                return cmeta_program_fail(
                    builder->diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(grammar),
                    "VoiceXML menu grammar changed between compiler passes");
        } else if (speech_size != 0u &&
                   accept_mode == VXML_CMETA_MENU_ACCEPT_APPROXIMATE) {
            vxml_cmeta_menu_speech_policy_v1 *row;
            if (builder->menu_speech_policy_index >=
                builder->profile->menu_speech_policy_count)
                return cmeta_program_fail(
                    builder->diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(child),
                    "VoiceXML menu speech-policy rows changed between compiler passes");
            row = &builder->profile->menu_speech_policies[
                builder->menu_speech_policy_index++];
            row->choice_index =
                builder->menu_choice_index - menu->first_choice;
            row->mode = VXML_CMETA_MENU_ACCEPT_APPROXIMATE;
        }

        if (event.impl != NULL) {
            status = cmeta_retain_decoded_view(
                builder, salts_xml_attribute_value(event),
                salts_xml_attribute_location(event),
                &target->target, &target->target_size);
            if (status != VXML_OK) return status;
            if (target->target_size == 0u ||
                target->target_size > builder->options->max_event_name_bytes ||
                !cmeta_location_path_valid(
                    target->target, target->target_size, SIZE_MAX))
                return cmeta_program_fail(
                    builder->diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_attribute_location(event),
                    "VoiceXML menu Event target changed between compiler passes");
            target->kind = VXML_CMETA_MENU_CHOICE_EVENT;
        } else if (next.impl != NULL &&
                   cmeta_menu_target_options_valid(builder->options)) {
            salts_xml_string_view fragment;
            status = cmeta_retain_decoded_view(
                builder, salts_xml_attribute_value(next),
                salts_xml_attribute_location(next),
                &target->target, &target->target_size);
            if (status != VXML_OK) return status;
            if (target->target_size == 0u ||
                target->target_size >
                    builder->options->max_menu_target_bytes)
                return cmeta_program_fail(
                    builder->diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_attribute_location(next),
                    "VoiceXML menu next target changed between compiler passes");
            if (target->target[0] == '#') {
                fragment = (salts_xml_string_view){
                    target->target + 1u,
                    target->target_size - 1u};
                if (target->target_size == 1u ||
                    !cmeta_is_ncname(fragment))
                    return cmeta_program_fail(
                        builder->diagnostic, VXML_INVALID_STRUCTURE,
                        salts_xml_attribute_location(next),
                        "VoiceXML menu local fragment changed between compiler passes");
            }
            target->kind = VXML_CMETA_MENU_CHOICE_NEXT;
        } else {
            return cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_node_location(child),
                "VoiceXML menu target changed between compiler passes");
        }
        ++builder->menu_choice_index;
    }
    menu->choice_count =
        builder->menu_choice_index - menu->first_choice;
    menu->speech_policy_count =
        builder->menu_speech_policy_index - menu->first_speech_policy;
    menu->grammar_count =
        builder->menu_grammar_index - menu->first_grammar;
    if (menu->choice_count == 0u)
        return cmeta_program_fail(
            builder->diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_node_location(menu_node),
            "VoiceXML menu choices disappeared between compiler passes");
    return VXML_OK;
}



static vxml_status cmeta_compile_subdialog_param_schema(
    cmeta_program_builder *builder,
    salts_xml_node param,
    size_t subdialog_index,
    size_t first_param,
    vxml_cmeta_subdialog_param_row *out) {
    const salts_xml_attribute name = cmeta_attribute(param, "name");
    const salts_xml_attribute expr = cmeta_attribute(param, "expr");
    const salts_xml_attribute value = cmeta_attribute(param, "value");
    cmeta_decoded_value decoded_name = {0};
    size_t prior;
    vxml_status status;

    memset(out, 0, sizeof(*out));
    out->expression = VXML_CMETA_NO_INDEX;
    status = cmeta_decode_temporary(
        builder, salts_xml_attribute_value(name),
        salts_xml_attribute_location(name), &decoded_name);
    if (status != VXML_OK) return status;
    if (!cmeta_is_ncname(decoded_name.view)) {
        status = cmeta_program_fail(
            builder->diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_attribute_location(name),
            "VoiceXML param name must be a decoded XML NCName");
        goto done;
    }
    if (decoded_name.view.size >
            builder->options->max_subdialog_param_name_bytes) {
        status = cmeta_program_fail(
            builder->diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_attribute_location(name),
            "VoiceXML param name changed beyond configured bound");
        goto done;
    }
    for (prior = first_param;
         prior < builder->subdialog_param_index;
         ++prior) {
        const vxml_cmeta_subdialog_param_row *previous =
            &builder->profile->subdialog_params[prior];
        if (previous->name != NULL &&
            previous->name_size == decoded_name.view.size &&
            memcmp(previous->name, decoded_name.view.data,
                   decoded_name.view.size) == 0) {
            status = cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(name),
                "duplicate VoiceXML subdialog param name");
            goto done;
        }
    }
    status = cmeta_retain_decoded_view(
        builder, salts_xml_attribute_value(name),
        salts_xml_attribute_location(name),
        &out->name, &out->name_size);
    if (status != VXML_OK) goto done;
    out->subdialog = subdialog_index;
    if (expr.impl != NULL) {
        out->source = VXML_CMETA_SUBDIALOG_PARAM_TYPED;
    } else if (value.impl != NULL) {
        out->source = VXML_CMETA_SUBDIALOG_PARAM_LITERAL;
        status = cmeta_retain_decoded_view(
            builder, salts_xml_attribute_value(value),
            salts_xml_attribute_location(value),
            &out->literal, &out->literal_size);
        if (status != VXML_OK) goto done;
        if (out->literal_size >
            builder->options->max_subdialog_param_value_bytes) {
            status = cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(value),
                "VoiceXML param literal changed beyond configured bound");
            goto done;
        }
    } else {
        status = cmeta_program_fail(
            builder->diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_node_location(param),
            "VoiceXML param source changed between compiler passes");
        goto done;
    }
    status = VXML_OK;

done:
    cmeta_decoded_value_destroy(&decoded_name);
    if (status != VXML_OK)
        memset(out, 0, sizeof(*out));
    return status;
}

static vxml_status cmeta_register_record_item(
    cmeta_program_builder *builder,
    salts_xml_node record,
    size_t form_index,
    size_t form_scope,
    size_t record_index,
    vxml_cmeta_record_row *out) {
    const salts_xml_attribute name_attribute =
        cmeta_attribute(record, "name");
    cmeta_decoded_value decoded = {0};
    char control_name[48];
    bool conflict = false;
    size_t prior;
    int written;
    vxml_status status;

    if (builder == NULL || out == NULL ||
        name_attribute.impl == NULL)
        return VXML_INVALID_ARGUMENT;
    memset(out, 0, sizeof(*out));
    out->form_item_slot = VXML_CMETA_NO_INDEX;
    out->condition = VXML_CMETA_NO_INDEX;
    out->filled = VXML_CMETA_NO_INDEX;

    status = cmeta_decode_temporary(
        builder, salts_xml_attribute_value(name_attribute),
        salts_xml_attribute_location(name_attribute), &decoded);
    if (status != VXML_OK) return status;
    if (!cmeta_ascii_ncname(decoded.view)) {
        status = cmeta_program_fail(
            builder->diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_attribute_location(name_attribute),
            "VoiceXML record name must be a decoded XML NCName");
        goto done;
    }
    if (cmeta_scope_find(
            &builder->profile->scopes[form_scope].schema,
            decoded.view.data, decoded.view.size, NULL) != NULL) {
        status = cmeta_program_fail(
            builder->diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_attribute_location(name_attribute),
            "VoiceXML record name collides with a form lexical variable");
        goto done;
    }
    for (prior = 0u; prior < builder->field_index; ++prior) {
        const vxml_cmeta_field_row *field =
            &builder->profile->fields[prior];
        if (field->form == form_index &&
            field->name != NULL &&
            field->name_size == decoded.view.size &&
            memcmp(
                field->name, decoded.view.data,
                decoded.view.size) == 0) {
            status = cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(name_attribute),
                "VoiceXML record name collides with a field");
            goto done;
        }
    }
    for (prior = 0u; prior < builder->subdialog_index; ++prior) {
        const vxml_cmeta_subdialog_row *subdialog =
            &builder->profile->subdialogs[prior];
        if (subdialog->form == form_index &&
            subdialog->name != NULL &&
            subdialog->name_size == decoded.view.size &&
            memcmp(
                subdialog->name, decoded.view.data,
                decoded.view.size) == 0) {
            status = cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(name_attribute),
                "VoiceXML record name collides with a subdialog");
            goto done;
        }
    }
    for (prior = 0u; prior < builder->transfer_index; ++prior) {
        const vxml_cmeta_transfer_row *transfer =
            &builder->profile->transfers[prior];
        if (transfer->form == form_index &&
            transfer->name != NULL &&
            transfer->name_size == decoded.view.size &&
            memcmp(
                transfer->name, decoded.view.data,
                decoded.view.size) == 0) {
            status = cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(name_attribute),
                "VoiceXML record name collides with a transfer");
            goto done;
        }
    }
    for (prior = 0u; prior < record_index; ++prior) {
        const vxml_cmeta_record_row *previous =
            &builder->profile->records[prior];
        if (previous->form == form_index &&
            previous->name != NULL &&
            previous->name_size == decoded.view.size &&
            memcmp(
                previous->name, decoded.view.data,
                decoded.view.size) == 0) {
            status = cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(name_attribute),
                "duplicate VoiceXML record name");
            goto done;
        }
    }

    status = cmeta_retain_decoded_view(
        builder, salts_xml_attribute_value(name_attribute),
        salts_xml_attribute_location(name_attribute),
        &out->name, &out->name_size);
    if (status != VXML_OK) goto done;

    written = snprintf(
        control_name, sizeof(control_name),
        "\x1f" "record:%zu", record_index);
    if (written <= 0 || (size_t)written >= sizeof(control_name)) {
        status = cmeta_program_fail(
            builder->diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_node_location(record),
            "VoiceXML record control identity overflow");
        goto done;
    }
    if (builder->profile->scopes[form_scope].schema.slot_count >=
            builder->options->max_scope_slots ||
        cmeta_scope_storage_limit_exceeded(
            &builder->profile->scopes[form_scope].schema,
            &cmeta_data_bool)) {
        status = cmeta_program_fail(
            builder->diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_node_location(record),
            "VoiceXML record control slot exceeds form scope bounds");
        goto done;
    }
    if (!cmeta_scope_register(
            &builder->profile->scopes[form_scope].schema,
            control_name, (size_t)written, &cmeta_data_bool,
            &out->form_item_slot, &conflict)) {
        status = cmeta_program_fail(
            builder->diagnostic,
            conflict ? VXML_INVALID_STRUCTURE : VXML_ALLOCATION_FAILED,
            salts_xml_node_location(record),
            conflict ? "VoiceXML record control slot type conflict"
                     : "VoiceXML record control slot allocation failed");
        goto done;
    }
    out->form = form_index;
    status = VXML_OK;

done:
    cmeta_decoded_value_destroy(&decoded);
    if (status != VXML_OK)
        memset(out, 0, sizeof(*out));
    return status;
}

static vxml_status cmeta_compile_record_schema(
    cmeta_program_builder *builder,
    salts_xml_node record,
    size_t form_index,
    size_t form_scope,
    size_t record_index,
    vxml_cmeta_record_row *out) {
    const salts_xml_attribute modal = cmeta_attribute(record, "modal");
    const salts_xml_attribute beep = cmeta_attribute(record, "beep");
    const salts_xml_attribute dtmfterm =
        cmeta_attribute(record, "dtmfterm");
    const salts_xml_attribute maxtime =
        cmeta_attribute(record, "maxtime");
    const salts_xml_attribute finalsilence =
        cmeta_attribute(record, "finalsilence");
    const salts_xml_attribute type = cmeta_attribute(record, "type");
    bool modal_value = true;
    vxml_status status = cmeta_register_record_item(
        builder, record, form_index, form_scope,
        record_index, out);

    if (status != VXML_OK) return status;
    status = cmeta_record_bool(
        modal, true,
        "VoiceXML record modal must be true or false",
        &modal_value, builder->diagnostic);
    if (status != VXML_OK || !modal_value)
        return status != VXML_OK ? status :
            cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(modal),
                "VoiceXML record modal changed between compiler passes");
    status = cmeta_record_bool(
        beep, false,
        "VoiceXML record beep must be true or false",
        &out->beep, builder->diagnostic);
    if (status != VXML_OK) return status;
    status = cmeta_record_bool(
        dtmfterm, true,
        "VoiceXML record dtmfterm must be true or false",
        &out->dtmf_term, builder->diagnostic);
    if (status != VXML_OK) return status;
    out->modal = true;
    out->max_duration_us =
        builder->options->max_record_duration_us;
    out->max_final_silence_us =
        builder->options->max_record_final_silence_us;
    out->max_media_type_bytes =
        builder->options->max_record_media_type_bytes;

    status = cmeta_parse_prompt_timeout(
        maxtime, &out->has_maxtime,
        &out->maxtime_us, builder->diagnostic);
    if (status != VXML_OK) return status;
    status = cmeta_parse_prompt_timeout(
        finalsilence, &out->has_final_silence,
        &out->final_silence_us, builder->diagnostic);
    if (status != VXML_OK) return status;
    if ((out->has_maxtime &&
         out->maxtime_us > out->max_duration_us) ||
        (out->has_final_silence &&
         out->final_silence_us > out->max_final_silence_us))
        return cmeta_program_fail(
            builder->diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_node_location(record),
            "VoiceXML record timing changed between compiler passes");

    if (type.impl != NULL) {
        status = cmeta_retain_decoded_view(
            builder, salts_xml_attribute_value(type),
            salts_xml_attribute_location(type),
            &out->media_type, &out->media_type_size);
        if (status != VXML_OK) return status;
        if (out->media_type_size == 0u ||
            out->media_type_size >
                builder->options->max_record_media_type_bytes)
            return cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(type),
                "VoiceXML record type changed between compiler passes");
    }

    if (out->beep)
        out->required_capabilities |= VXML_CMETA_RECORD_CAP_BEEP;
    if (out->dtmf_term)
        out->required_capabilities |= VXML_CMETA_RECORD_CAP_DTMF_TERM;
    if (out->has_final_silence)
        out->required_capabilities |=
            VXML_CMETA_RECORD_CAP_FINAL_SILENCE;
    if (out->media_type_size != 0u)
        out->required_capabilities |=
            VXML_CMETA_RECORD_CAP_EXPLICIT_TYPE;
    return VXML_OK;
}

static vxml_status cmeta_register_transfer_item(
    cmeta_program_builder *builder,
    salts_xml_node transfer,
    size_t form_index,
    size_t form_scope,
    size_t transfer_index,
    vxml_cmeta_transfer_row *out) {
    const salts_xml_attribute name_attribute =
        cmeta_attribute(transfer, "name");
    cmeta_decoded_value decoded = {0};
    char control_name[48];
    bool conflict = false;
    size_t prior;
    int written;
    vxml_status status;

    if (builder == NULL || out == NULL ||
        name_attribute.impl == NULL)
        return VXML_INVALID_ARGUMENT;
    memset(out, 0, sizeof(*out));
    out->form_item_slot = VXML_CMETA_NO_INDEX;
    out->result_slot = VXML_CMETA_NO_INDEX;
    out->condition = VXML_CMETA_NO_INDEX;
    out->filled = VXML_CMETA_NO_INDEX;

    status = cmeta_decode_temporary(
        builder, salts_xml_attribute_value(name_attribute),
        salts_xml_attribute_location(name_attribute), &decoded);
    if (status != VXML_OK) return status;
    if (!cmeta_ascii_ncname(decoded.view)) {
        status = cmeta_program_fail(
            builder->diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_attribute_location(name_attribute),
            "VoiceXML transfer name must be a decoded XML NCName");
        goto done;
    }
    if (cmeta_scope_find(
            &builder->profile->scopes[form_scope].schema,
            decoded.view.data, decoded.view.size, NULL) != NULL) {
        status = cmeta_program_fail(
            builder->diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_attribute_location(name_attribute),
            "VoiceXML transfer name collides with a form lexical variable");
        goto done;
    }
    for (prior = 0u; prior < builder->field_index; ++prior) {
        const vxml_cmeta_field_row *field =
            &builder->profile->fields[prior];
        if (field->form == form_index &&
            field->name != NULL &&
            field->name_size == decoded.view.size &&
            memcmp(
                field->name, decoded.view.data,
                decoded.view.size) == 0) {
            status = cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(name_attribute),
                "VoiceXML transfer name collides with a field");
            goto done;
        }
    }
    for (prior = 0u; prior < builder->subdialog_index; ++prior) {
        const vxml_cmeta_subdialog_row *subdialog =
            &builder->profile->subdialogs[prior];
        if (subdialog->form == form_index &&
            subdialog->name != NULL &&
            subdialog->name_size == decoded.view.size &&
            memcmp(
                subdialog->name, decoded.view.data,
                decoded.view.size) == 0) {
            status = cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(name_attribute),
                "VoiceXML transfer name collides with a subdialog");
            goto done;
        }
    }
    for (prior = 0u; prior < builder->record_index; ++prior) {
        const vxml_cmeta_record_row *record =
            &builder->profile->records[prior];
        if (record->form == form_index &&
            record->name != NULL &&
            record->name_size == decoded.view.size &&
            memcmp(
                record->name, decoded.view.data,
                decoded.view.size) == 0) {
            status = cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(name_attribute),
                "VoiceXML transfer name collides with a record");
            goto done;
        }
    }
    for (prior = 0u; prior < transfer_index; ++prior) {
        const vxml_cmeta_transfer_row *previous =
            &builder->profile->transfers[prior];
        if (previous->form == form_index &&
            previous->name != NULL &&
            previous->name_size == decoded.view.size &&
            memcmp(
                previous->name, decoded.view.data,
                decoded.view.size) == 0) {
            status = cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(name_attribute),
                "duplicate VoiceXML transfer name");
            goto done;
        }
    }

    status = cmeta_retain_decoded_view(
        builder, salts_xml_attribute_value(name_attribute),
        salts_xml_attribute_location(name_attribute),
        &out->name, &out->name_size);
    if (status != VXML_OK) goto done;

    if (builder->profile->scopes[form_scope].schema.slot_count >=
            builder->options->max_scope_slots ||
        cmeta_scope_storage_limit_exceeded(
            &builder->profile->scopes[form_scope].schema,
            &vxml_cmeta_transfer_result_data)) {
        status = cmeta_program_fail(
            builder->diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_node_location(transfer),
            "VoiceXML transfer result slot exceeds form scope bounds");
        goto done;
    }
    conflict = false;
    if (!cmeta_scope_register(
            &builder->profile->scopes[form_scope].schema,
            out->name, out->name_size,
            &vxml_cmeta_transfer_result_data,
            &out->result_slot, &conflict)) {
        status = cmeta_program_fail(
            builder->diagnostic,
            conflict ? VXML_INVALID_STRUCTURE : VXML_ALLOCATION_FAILED,
            salts_xml_attribute_location(name_attribute),
            conflict ? "VoiceXML transfer result slot type conflict"
                     : "VoiceXML transfer result slot allocation failed");
        goto done;
    }

    written = snprintf(
        control_name, sizeof(control_name),
        "\x1f" "transfer:%zu", transfer_index);
    if (written <= 0 || (size_t)written >= sizeof(control_name)) {
        status = cmeta_program_fail(
            builder->diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_node_location(transfer),
            "VoiceXML transfer control identity overflow");
        goto done;
    }
    if (builder->profile->scopes[form_scope].schema.slot_count >=
            builder->options->max_scope_slots ||
        cmeta_scope_storage_limit_exceeded(
            &builder->profile->scopes[form_scope].schema,
            &cmeta_data_bool)) {
        status = cmeta_program_fail(
            builder->diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_node_location(transfer),
            "VoiceXML transfer control slot exceeds form scope bounds");
        goto done;
    }
    if (!cmeta_scope_register(
            &builder->profile->scopes[form_scope].schema,
            control_name, (size_t)written, &cmeta_data_bool,
            &out->form_item_slot, &conflict)) {
        status = cmeta_program_fail(
            builder->diagnostic,
            conflict ? VXML_INVALID_STRUCTURE : VXML_ALLOCATION_FAILED,
            salts_xml_node_location(transfer),
            conflict ? "VoiceXML transfer control slot type conflict"
                     : "VoiceXML transfer control slot allocation failed");
        goto done;
    }
    out->form = form_index;
    status = VXML_OK;

done:
    cmeta_decoded_value_destroy(&decoded);
    if (status != VXML_OK)
        memset(out, 0, sizeof(*out));
    return status;
}

static vxml_status cmeta_compile_transfer_schema(
    cmeta_program_builder *builder,
    salts_xml_node transfer,
    size_t form_index,
    size_t form_scope,
    size_t transfer_index,
    vxml_cmeta_transfer_row *out) {
    const salts_xml_attribute dest = cmeta_attribute(transfer, "dest");
    const salts_xml_attribute bridge = cmeta_attribute(transfer, "bridge");
    const salts_xml_attribute type = cmeta_attribute(transfer, "type");
    const salts_xml_attribute connecttimeout =
        cmeta_attribute(transfer, "connecttimeout");
    const salts_xml_attribute maxtime =
        cmeta_attribute(transfer, "maxtime");
    const salts_xml_attribute transferaudio =
        cmeta_attribute(transfer, "transferaudio");
    vxml_status status = cmeta_register_transfer_item(
        builder, transfer, form_index, form_scope,
        transfer_index, out);

    if (status != VXML_OK) return status;
    status = cmeta_transfer_mode_attributes(
        bridge, type, true, &out->mode,
        builder->diagnostic);
    if (status != VXML_OK) return status;
    out->max_connect_timeout_us =
        builder->options->max_transfer_connect_timeout_us;
    out->max_duration_us =
        builder->options->max_transfer_duration_us;

    status = cmeta_retain_decoded_view(
        builder, salts_xml_attribute_value(dest),
        salts_xml_attribute_location(dest),
        &out->destination, &out->destination_size);
    if (status != VXML_OK) return status;
    if (out->destination_size == 0u ||
        out->destination_size > builder->options->max_transfer_uri_bytes)
        return cmeta_program_fail(
            builder->diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_attribute_location(dest),
            "VoiceXML transfer dest changed between compiler passes");

    status = cmeta_parse_prompt_timeout(
        connecttimeout, &out->has_connect_timeout,
        &out->connect_timeout_us, builder->diagnostic);
    if (status != VXML_OK) return status;
    status = cmeta_parse_prompt_timeout(
        maxtime, &out->has_maxtime,
        &out->maxtime_us, builder->diagnostic);
    if (status != VXML_OK) return status;
    if (out->mode == VXML_CMETA_TRANSFER_CONSULTATION) {
        out->has_maxtime = false;
        out->maxtime_us = UINT64_C(0);
    }
    if ((out->has_connect_timeout &&
         out->connect_timeout_us > out->max_connect_timeout_us) ||
        (out->has_maxtime &&
         out->maxtime_us > out->max_duration_us))
        return cmeta_program_fail(
            builder->diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_node_location(transfer),
            "VoiceXML transfer timing changed between compiler passes");

    if (transferaudio.impl != NULL) {
        status = cmeta_retain_decoded_view(
            builder, salts_xml_attribute_value(transferaudio),
            salts_xml_attribute_location(transferaudio),
            &out->transfer_audio, &out->transfer_audio_size);
        if (status != VXML_OK) return status;
        if (out->transfer_audio_size == 0u ||
            out->transfer_audio_size > builder->options->max_transfer_uri_bytes)
            return cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(transferaudio),
                "VoiceXML transferaudio changed between compiler passes");
    }

    switch (out->mode) {
    case VXML_CMETA_TRANSFER_BLIND:
        out->required_capabilities =
            VXML_CMETA_TRANSFER_CAP_BLIND;
        break;
    case VXML_CMETA_TRANSFER_BRIDGE:
        out->required_capabilities =
            VXML_CMETA_TRANSFER_CAP_BRIDGE;
        break;
    case VXML_CMETA_TRANSFER_CONSULTATION:
        out->required_capabilities =
            VXML_CMETA_TRANSFER_CAP_CONSULTATION;
        break;
    default:
        return cmeta_program_fail(
            builder->diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_node_location(transfer),
            "VoiceXML transfer mode changed between compiler passes");
    }
    if (out->has_connect_timeout)
        out->required_capabilities |=
            VXML_CMETA_TRANSFER_CAP_CONNECT_TIMEOUT;
    if (out->has_maxtime)
        out->required_capabilities |=
            VXML_CMETA_TRANSFER_CAP_MAXTIME;
    if (out->transfer_audio_size != 0u)
        out->required_capabilities |=
            VXML_CMETA_TRANSFER_CAP_TRANSFER_AUDIO;
    return VXML_OK;
}

static vxml_status cmeta_compile_subdialog_schema(
    cmeta_program_builder *builder,
    salts_xml_node node,
    size_t form_index,
    size_t form_scope,
    size_t first_subdialog,
    vxml_cmeta_subdialog_row *out) {
    const salts_xml_attribute name_attribute =
        cmeta_attribute(node, "name");
    const salts_xml_attribute src_attribute =
        cmeta_attribute(node, "src");
    cmeta_decoded_value decoded_name = {0};
    const cmeta_data_field_desc *root_field;
    size_t root_field_index = 0u;
    size_t prior;
    vxml_status status;

    memset(out, 0, sizeof(*out));
    out->condition = VXML_CMETA_NO_INDEX;
    out->filled = VXML_CMETA_NO_INDEX;

    status = cmeta_decode_temporary(
        builder, salts_xml_attribute_value(name_attribute),
        salts_xml_attribute_location(name_attribute), &decoded_name);
    if (status != VXML_OK) return status;
    if (!cmeta_is_ncname(decoded_name.view)) {
        status = cmeta_program_fail(
            builder->diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_attribute_location(name_attribute),
            "VoiceXML subdialog name must be a decoded XML NCName");
        goto done;
    }
    if (cmeta_scope_find(
            &builder->profile->scopes[form_scope].schema,
            decoded_name.view.data, decoded_name.view.size, NULL) != NULL) {
        status = cmeta_program_fail(
            builder->diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_attribute_location(name_attribute),
            "VoiceXML subdialog name collides with a form lexical variable");
        goto done;
    }

    for (prior = 0u; prior < builder->record_index; ++prior) {
        const vxml_cmeta_record_row *record =
            &builder->profile->records[prior];
        if (record->form == form_index &&
            record->name != NULL &&
            record->name_size == decoded_name.view.size &&
            memcmp(
                record->name, decoded_name.view.data,
                decoded_name.view.size) == 0) {
            status = cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(name_attribute),
                "VoiceXML subdialog name collides with a record");
            goto done;
        }
    }
    for (prior = 0u; prior < builder->transfer_index; ++prior) {
        const vxml_cmeta_transfer_row *transfer =
            &builder->profile->transfers[prior];
        if (transfer->form == form_index &&
            transfer->name != NULL &&
            transfer->name_size == decoded_name.view.size &&
            memcmp(
                transfer->name, decoded_name.view.data,
                decoded_name.view.size) == 0) {
            status = cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(name_attribute),
                "VoiceXML subdialog name collides with a transfer");
            goto done;
        }
    }
    root_field = cmeta_root_field(
        builder->profile->root, decoded_name.view, &root_field_index);
    if (root_field == NULL) {
        status = cmeta_program_fail(
            builder->diagnostic, VXML_SEMANTIC_ERROR,
            salts_xml_attribute_location(name_attribute),
            "VoiceXML subdialog name has no matching application-root field");
        goto done;
    }
    if (root_field->value == NULL ||
        root_field->value->kind != CMETA_DATA_STRUCT ||
        root_field->value->storage_type == NULL ||
        root_field->value->shape == NULL) {
        status = cmeta_program_fail(
            builder->diagnostic, VXML_SEMANTIC_ERROR,
            salts_xml_attribute_location(name_attribute),
            "VoiceXML subdialog result target must be a CMeta STRUCT");
        goto done;
    }

    for (prior = 0u; prior < builder->field_index; ++prior) {
        const vxml_cmeta_field_row *field =
            &builder->profile->fields[prior];
        if (field->form == form_index &&
            field->root_field == root_field_index) {
            status = cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(name_attribute),
                "VoiceXML subdialog result target duplicates a field form item");
            goto done;
        }
    }
    for (prior = first_subdialog;
         prior < builder->subdialog_index;
         ++prior) {
        const vxml_cmeta_subdialog_row *previous =
            &builder->profile->subdialogs[prior];
        if (previous->form == form_index &&
            previous->root_field == root_field_index) {
            status = cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(name_attribute),
                "duplicate VoiceXML subdialog result target");
            goto done;
        }
    }

    status = cmeta_retain_decoded_view(
        builder, salts_xml_attribute_value(name_attribute),
        salts_xml_attribute_location(name_attribute),
        &out->name, &out->name_size);
    if (status != VXML_OK) goto done;
    status = cmeta_retain_decoded_view(
        builder, salts_xml_attribute_value(src_attribute),
        salts_xml_attribute_location(src_attribute),
        &out->src, &out->src_size);
    if (status != VXML_OK) goto done;
    if (out->src_size == 0u ||
        out->src_size > builder->options->max_subdialog_uri_bytes) {
        status = cmeta_program_fail(
            builder->diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_attribute_location(src_attribute),
            "VoiceXML subdialog src changed between compiler passes");
        goto done;
    }

    out->form = form_index;
    out->root_field = root_field_index;
    out->field_offset = root_field->offset;
    out->result_data = root_field->value;
    out->first_param = builder->subdialog_param_index;
    {
        size_t child_index;
        for (child_index = 0u;
             child_index < salts_xml_node_child_count(node);
             ++child_index) {
            const salts_xml_node child =
                salts_xml_node_child_at(node, child_index);
            vxml_cmeta_subdialog_param_row *param;
            if (cmeta_node_ignorable(child)) continue;
            if (cmeta_node_named(child, "catch") ||
                cmeta_node_named(child, "help") ||
                cmeta_node_named(child, "noinput") ||
                cmeta_node_named(child, "nomatch") ||
                cmeta_node_named(child, "filled"))
                continue;
            if (!cmeta_node_named(child, "param")) {
                status = cmeta_program_fail(
                    builder->diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(child),
                    "VoiceXML subdialog child changed between compiler passes");
                goto done;
            }
            if (builder->subdialog_param_index >=
                    builder->profile->subdialog_param_count ||
                builder->profile->subdialog_params == NULL) {
                status = cmeta_program_fail(
                    builder->diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(child),
                    "VoiceXML subdialog parameter rows changed between compiler passes");
                goto done;
            }
            param = &builder->profile->subdialog_params[
                builder->subdialog_param_index];
            status = cmeta_compile_subdialog_param_schema(
                builder, child, builder->subdialog_index,
                out->first_param, param);
            if (status != VXML_OK) goto done;
            ++builder->subdialog_param_index;
        }
    }
    out->param_count =
        builder->subdialog_param_index - out->first_param;
    if (out->param_count > builder->options->max_subdialog_params) {
        status = cmeta_program_fail(
            builder->diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_node_location(node),
            "VoiceXML subdialog parameter count changed beyond configured bound");
        goto done;
    }
    status = VXML_OK;

done:
    cmeta_decoded_value_destroy(&decoded_name);
    if (status != VXML_OK)
        memset(out, 0, sizeof(*out));
    return status;
}

static vxml_status cmeta_build_schemas(
    cmeta_program_builder *builder, salts_xml_node root,
    const cmeta_program_measurement *measurement) {
    size_t capacity = measurement->declaration_count;
    size_t root_child;
    size_t scope_index;
    cmeta_fetch_property_seen document_fetch_seen = {0};
    cmeta_data_fetch_property_seen document_data_seen = {0};
    vxml_status status;
    if (capacity > SIZE_MAX - measurement->action_count)
        return cmeta_program_fail(
            builder->diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_node_location(root),
            "VoiceXML lexical schema capacity overflow");
    capacity += measurement->action_count;
    if (capacity > SIZE_MAX - measurement->block_count)
        return cmeta_program_fail(
            builder->diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_node_location(root),
            "VoiceXML lexical schema capacity overflow");
    capacity += measurement->block_count;
    if (capacity > SIZE_MAX - measurement->initial_count)
        return cmeta_program_fail(
            builder->diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_node_location(root),
            "VoiceXML lexical schema capacity overflow");
    capacity += measurement->initial_count;
    if (capacity > SIZE_MAX - measurement->record_count)
        return cmeta_program_fail(
            builder->diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_node_location(root),
            "VoiceXML lexical schema capacity overflow");
    capacity += measurement->record_count;
    if (measurement->transfer_count >
            (SIZE_MAX - capacity) / 2u)
        return cmeta_program_fail(
            builder->diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_node_location(root),
            "VoiceXML lexical schema capacity overflow");
    capacity += measurement->transfer_count * 2u;
    if (capacity > SIZE_MAX - measurement->prompt_foreach_count)
        return cmeta_program_fail(
            builder->diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_node_location(root),
            "VoiceXML lexical schema capacity overflow");
    capacity += measurement->prompt_foreach_count;
    if (capacity > SIZE_MAX - measurement->external_data_count)
        return cmeta_program_fail(
            builder->diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_node_location(root),
            "VoiceXML lexical schema capacity overflow");
    capacity += measurement->external_data_count;
    if (capacity > builder->options->max_scope_slots)
        capacity = builder->options->max_scope_slots;
    for (scope_index = 0u; scope_index < measurement->scope_count;
         ++scope_index) {
        vxml_cmeta_scope_row *scope = &builder->profile->scopes[scope_index];
        scope->kind = scope_index == 0u
            ? VXML_CMETA_SCOPE_DOCUMENT
            : scope_index <= measurement->form_count
                ? VXML_CMETA_SCOPE_FORM : VXML_CMETA_SCOPE_BLOCK;
        scope->owner = VXML_CMETA_NO_INDEX;
        if (!cmeta_scope_schema_init(
                &scope->schema, capacity,
                builder->options->max_scope_storage_bytes,
                &cmeta_program_scope_allocator))
            return cmeta_program_fail(
                builder->diagnostic, VXML_ALLOCATION_FAILED,
                salts_xml_node_location(root),
                "VoiceXML lexical schema allocation failed");
    }
    builder->profile->first_document_declaration = 0u;
    builder->profile->first_document_initializer =
        builder->initializer_index;
    builder->profile->document_initializer_count = 0u;
    builder->profile->first_document_data =
        builder->external_data_index;
    builder->profile->document_data_count = 0u;
    for (root_child = 0u;
         root_child < salts_xml_node_child_count(root); ++root_child) {
        const salts_xml_node child =
            salts_xml_node_child_at(root, root_child);
        if (cmeta_node_ignorable(child)) continue;
        if (cmeta_node_named(child, "property")) {
            status = cmeta_apply_fetchaudio_property(
                builder, child,
                &builder->profile->document_fetchaudio,
                &document_fetch_seen);
            if (status == VXML_OK) {
                builder->profile->document_data_fetch.fetchaudio =
                    builder->profile->document_fetchaudio;
                continue;
            }
            if (status != VXML_UNSUPPORTED_FEATURE)
                return status;
            status = cmeta_apply_data_fetch_property(
                builder, child,
                &builder->profile->document_data_fetch,
                &document_data_seen);
            if (status != VXML_OK) return status;
            continue;
        }
        if (cmeta_node_named(child, "data")) {
            if (builder->external_data_index >=
                builder->profile->external_data_count)
                return cmeta_program_fail(
                    builder->diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(child),
                    "VoiceXML external data row count changed between passes");
            {
                const bool legacy_preload =
                    cmeta_attribute(child, "srcexpr").impl == NULL &&
                    cmeta_attribute(child, "method").impl == NULL &&
                    cmeta_attribute(child, "namelist").impl == NULL &&
                    cmeta_attribute(child, "enctype").impl == NULL;
                const size_t data_index =
                    builder->external_data_index++;
                vxml_cmeta_initializer_row *initializer;
                if (builder->initializer_index >=
                        builder->profile->initializer_count ||
                    builder->profile->initializers == NULL)
                    return cmeta_program_fail(
                        builder->diagnostic,
                        VXML_INVALID_STRUCTURE,
                        salts_xml_node_location(child),
                        "VoiceXML document initializer rows changed between passes");
                status = cmeta_compile_external_data(
                    builder, root, child,
                    &builder->profile->document_data_fetch,
                    VXML_CMETA_DATA_DESTINATION_ROOT,
                    VXML_CMETA_NO_INDEX, VXML_CMETA_NO_INDEX,
                    legacy_preload,
                    &builder->profile->external_data[data_index]);
                if (status != VXML_OK) return status;
                initializer =
                    &builder->profile->initializers[
                        builder->initializer_index++];
                initializer->kind =
                    VXML_CMETA_INITIALIZER_DATA;
                initializer->index = data_index;
                ++builder->profile->document_data_count;
                ++builder->profile->document_initializer_count;
            }
            continue;
        }
        if (cmeta_node_named(child, "script")) {
            status = cmeta_append_script_initializer(builder, child, true);
            if (status != VXML_OK) return status;
            continue;
        }
        if (cmeta_node_named(child, "var")) {
            const salts_xml_attribute name_attribute =
                cmeta_attribute(child, "name");
            const size_t declaration_index =
                builder->declaration_index++;
            vxml_cmeta_declaration_row *declaration =
                &builder->profile->declarations[declaration_index];
            vxml_cmeta_initializer_row *initializer;
            status = cmeta_register_variable(
                builder, 0u, child, false, &declaration->slot, NULL);
            if (status != VXML_OK) return status;
            declaration->scope = 0u;
            status = cmeta_retain_decoded_view(
                builder, salts_xml_attribute_value(name_attribute),
                salts_xml_attribute_location(name_attribute),
                &declaration->name, &declaration->name_size);
            if (status != VXML_OK) return status;
            declaration->expression = VXML_CMETA_NO_INDEX;
            declaration->location = salts_xml_node_location(child);
            if (builder->initializer_index >=
                    builder->profile->initializer_count ||
                builder->profile->initializers == NULL)
                return cmeta_program_fail(
                    builder->diagnostic,
                    VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(child),
                    "VoiceXML document initializer rows changed between passes");
            initializer =
                &builder->profile->initializers[
                    builder->initializer_index++];
            initializer->kind =
                VXML_CMETA_INITIALIZER_DECLARATION;
            initializer->index = declaration_index;
            ++builder->profile->document_declaration_count;
            ++builder->profile->document_initializer_count;
            continue;
        }
        if (cmeta_node_named(child, "menu")) {
            const size_t form_index = builder->form_index++;
            const size_t form_scope = 1u + form_index;
            const size_t menu_index = builder->menu_index++;
            vxml_cmeta_form_row *form;
            vxml_cmeta_menu_row *menu;
            vxml_form_row *base_form;
            if (form_index >= builder->profile->form_count ||
                menu_index >= builder->profile->menu_count)
                return cmeta_program_fail(
                    builder->diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(child),
                    "VoiceXML menu rows changed between compiler passes");
            form = &builder->profile->forms[form_index];
            menu = &builder->profile->menus[menu_index];
            base_form = &builder->impl->forms[form_index];
            form->scope = form_scope;
            form->first_declaration = builder->declaration_index;
            form->declaration_count = 0u;
            form->first_data = builder->external_data_index;
            form->data_count = 0u;
            form->first_initializer = builder->initializer_index;
            form->initializer_count = 0u;
            form->first_field = builder->field_index;
            form->field_count = 0u;
            form->first_initial = builder->initial_index;
            form->initial_count = 0u;
            form->first_subdialog = builder->subdialog_index;
            form->subdialog_count = 0u;
            form->first_record = builder->record_index;
            form->record_count = 0u;
            form->first_transfer = builder->transfer_index;
            form->transfer_count = 0u;
            form->first_item = builder->form_item_index;
            form->item_count = 0u;
            form->first_filled = VXML_CMETA_NO_INDEX;
            form->filled_count = 0u;
            form->first_block = builder->block_index;
            form->block_count = 0u;
            form->menu = menu_index;
            form->grammar_expression = VXML_CMETA_NO_INDEX;
            form->fetchaudio =
                builder->profile->document_fetchaudio;
            form->data_fetch =
                builder->profile->document_data_fetch;
            builder->profile->scopes[form_scope].owner = form_index;
            base_form->first_block = builder->block_index;
            base_form->block_count = 0u;
            status = cmeta_retain_dialog_id(
                builder, child, form_index, base_form);
            if (status != VXML_OK) return status;
            status = cmeta_compile_menu_schema(
                builder, child, form_index, menu_index, menu);
            if (status != VXML_OK) return status;
            continue;
        }
        if (cmeta_node_named(child, "form")) {
            const size_t form_index = builder->form_index++;
            const size_t form_scope = 1u + form_index;
            vxml_cmeta_form_row *form = &builder->profile->forms[form_index];
            vxml_form_row *base_form = &builder->impl->forms[form_index];
            cmeta_fetch_property_seen form_fetch_seen = {0};
            cmeta_data_fetch_property_seen form_data_seen = {0};
            size_t form_child;
            form->scope = form_scope;
            form->first_declaration = builder->declaration_index;
            form->first_data = builder->external_data_index;
            form->first_initializer = builder->initializer_index;
            form->first_field = builder->field_index;
            form->first_initial = builder->initial_index;
            form->first_subdialog = builder->subdialog_index;
            form->first_record = builder->record_index;
            form->first_transfer = builder->transfer_index;
            form->first_item = builder->form_item_index;
            form->first_filled = VXML_CMETA_NO_INDEX;
            form->first_block = builder->block_index;
            form->menu = VXML_CMETA_NO_INDEX;
            form->grammar_expression = VXML_CMETA_NO_INDEX;
            form->fetchaudio =
                builder->profile->document_fetchaudio;
            form->data_fetch =
                builder->profile->document_data_fetch;
            builder->profile->scopes[form_scope].owner = form_index;
            base_form->first_block = builder->block_index;
            status = cmeta_retain_dialog_id(
                builder, child, form_index, base_form);
            if (status != VXML_OK) return status;
            for (form_child = 0u;
                 form_child < salts_xml_node_child_count(child);
                 ++form_child) {
                const salts_xml_node item =
                    salts_xml_node_child_at(child, form_child);
                if (cmeta_node_ignorable(item)) continue;
                if (cmeta_node_named(item, "property")) {
                    const salts_xml_attribute name_attribute =
                        cmeta_attribute(item, "name");
                    const salts_xml_attribute value_attribute =
                        cmeta_attribute(item, "value");
                    bool fetch_recognized = false;
                    if (cmeta_decoded_equal(
                            salts_xml_attribute_value(name_attribute),
                            "fetchaudio") ||
                        cmeta_decoded_equal(
                            salts_xml_attribute_value(name_attribute),
                            "fetchaudiodelay") ||
                        cmeta_decoded_equal(
                            salts_xml_attribute_value(name_attribute),
                            "fetchaudiominimum")) {
                        status = cmeta_apply_fetchaudio_property(
                            builder, item,
                            &form->fetchaudio,
                            &form_fetch_seen);
                        if (status != VXML_OK) return status;
                        form->data_fetch.fetchaudio =
                            form->fetchaudio;
                        fetch_recognized = true;
                    } else if (cmeta_decoded_equal(
                                   salts_xml_attribute_value(name_attribute),
                                   "fetchtimeout") ||
                               cmeta_decoded_equal(
                                   salts_xml_attribute_value(name_attribute),
                                   "datafetchhint") ||
                               cmeta_decoded_equal(
                                   salts_xml_attribute_value(name_attribute),
                                   "datamaxage") ||
                               cmeta_decoded_equal(
                                   salts_xml_attribute_value(name_attribute),
                                   "datamaxstale")) {
                        status = cmeta_apply_data_fetch_property(
                            builder, item,
                            &form->data_fetch,
                            &form_data_seen);
                        if (status != VXML_OK) return status;
                        fetch_recognized = true;
                    }
                    if (fetch_recognized) {
                        continue;
                    }
                    if (cmeta_decoded_equal(
                            salts_xml_attribute_value(name_attribute),
                            "recordutterance")) {
                        form->record_utterance =
                            cmeta_decoded_equal(
                                salts_xml_attribute_value(value_attribute),
                                "true");
                        if (form->record_utterance) {
                            form->max_recording_media_type_bytes =
                                builder->options->
                                    max_collect_recording_media_type_bytes;
                            form->max_recording_duration_us =
                                builder->options->
                                    max_collect_recording_duration_us;
                        }
                    } else if (cmeta_decoded_equal(
                                   salts_xml_attribute_value(name_attribute),
                                   "recordutterancetype")) {
                        status = cmeta_retain_decoded_view(
                            builder,
                            salts_xml_attribute_value(value_attribute),
                            salts_xml_attribute_location(value_attribute),
                            &form->recording_media_type,
                            &form->recording_media_type_size);
                        if (status != VXML_OK) return status;
                        form->max_recording_media_type_bytes =
                            builder->options->
                                max_collect_recording_media_type_bytes;
                    } else {
                        return cmeta_program_fail(
                            builder->diagnostic,
                            VXML_INVALID_STRUCTURE,
                            salts_xml_attribute_location(name_attribute),
                            "VoiceXML property changed between compiler passes");
                    }
                    continue;
                }

                if (cmeta_node_named(item, "data")) {
                    size_t data_slot = VXML_CMETA_NO_INDEX;
                    const size_t data_index =
                        builder->external_data_index++;
                    vxml_cmeta_initializer_row *initializer;
                    if (data_index >=
                            builder->profile->external_data_count ||
                        builder->initializer_index >=
                            builder->profile->initializer_count ||
                        builder->profile->initializers == NULL)
                        return cmeta_program_fail(
                            builder->diagnostic, VXML_INVALID_STRUCTURE,
                            salts_xml_node_location(item),
                            "VoiceXML form data/initializer rows changed between compiler passes");
                    status = cmeta_register_data_variable(
                        builder, form_scope, item, false,
                        &data_slot, NULL);
                    if (status != VXML_OK) return status;
                    status = cmeta_compile_external_data(
                        builder, root, item, &form->data_fetch,
                        VXML_CMETA_DATA_DESTINATION_SCOPE,
                        form_scope, data_slot, false,
                        &builder->profile->external_data[data_index]);
                    if (status != VXML_OK) return status;
                    initializer =
                        &builder->profile->initializers[
                            builder->initializer_index++];
                    initializer->kind =
                        VXML_CMETA_INITIALIZER_DATA;
                    initializer->index = data_index;
                    continue;
                }

                if (cmeta_node_named(item, "script")) {
                    status = cmeta_append_script_initializer(builder, item, false);
                    if (status != VXML_OK) return status;
                    continue;
                }
                if (cmeta_node_named(item, "var")) {
                    const salts_xml_attribute name_attribute =
                        cmeta_attribute(item, "name");
                    const size_t declaration_index =
                        builder->declaration_index++;
                    vxml_cmeta_declaration_row *declaration =
                        &builder->profile->declarations[
                            declaration_index];
                    vxml_cmeta_initializer_row *initializer;
                    status = cmeta_register_variable(
                        builder, form_scope, item, false,
                        &declaration->slot, NULL);
                    if (status != VXML_OK) return status;
                    declaration->scope = form_scope;
                    status = cmeta_retain_decoded_view(
                        builder, salts_xml_attribute_value(name_attribute),
                        salts_xml_attribute_location(name_attribute),
                        &declaration->name, &declaration->name_size);
                    if (status != VXML_OK) return status;
                    declaration->expression = VXML_CMETA_NO_INDEX;
                    declaration->location = salts_xml_node_location(item);
                    if (builder->initializer_index >=
                            builder->profile->initializer_count ||
                        builder->profile->initializers == NULL)
                        return cmeta_program_fail(
                            builder->diagnostic,
                            VXML_INVALID_STRUCTURE,
                            salts_xml_node_location(item),
                            "VoiceXML form initializer rows changed between passes");
                    initializer =
                        &builder->profile->initializers[
                            builder->initializer_index++];
                    initializer->kind =
                        VXML_CMETA_INITIALIZER_DECLARATION;
                    initializer->index = declaration_index;
                    continue;
                }
                if (cmeta_node_named(item, "grammar")) {
                    status = cmeta_compile_form_grammar(
                        builder, item, form);
                    if (status != VXML_OK) return status;
                    continue;
                }
                if (cmeta_node_named(item, "initial")) {
                    vxml_cmeta_initial_row *initial;
                    vxml_cmeta_form_item_row *order;
                    if (builder->initial_index >=
                            builder->profile->initial_count ||
                        builder->form_item_index >=
                            builder->profile->form_item_count)
                        return cmeta_program_fail(
                            builder->diagnostic, VXML_INVALID_STRUCTURE,
                            salts_xml_node_location(item),
                            "VoiceXML initial/form-item rows changed between compiler passes");
                    initial = &builder->profile->initials[
                        builder->initial_index];
                    initial->form = form_index;
                    status = cmeta_register_initial_item(
                        builder, form_scope, item,
                        builder->initial_index, initial);
                    if (status != VXML_OK) return status;
                    initial->first_prompt = builder->prompt_index;
                    {
                        size_t initial_child;
                        for (initial_child = 0u;
                             initial_child <
                                 salts_xml_node_child_count(item);
                             ++initial_child) {
                            const salts_xml_node nested =
                                salts_xml_node_child_at(
                                    item, initial_child);
                            if (!cmeta_node_named(nested, "prompt"))
                                continue;
                            if (builder->prompt_index >=
                                builder->profile->prompt_count)
                                return cmeta_program_fail(
                                    builder->diagnostic,
                                    VXML_INVALID_STRUCTURE,
                                    salts_xml_node_location(nested),
                                    "VoiceXML initial prompt rows changed between compiler passes");
                            {
                                const size_t prompt_index =
                                    builder->prompt_index++;
                                status = cmeta_compile_prompt_schema(
                                    builder, nested,
                                    VXML_CMETA_PROMPT_OWNER_INITIAL,
                                    builder->initial_index,
                                    prompt_index,
                                    VXML_CMETA_NO_INDEX, 0u,
                                    &builder->profile->prompts[
                                        prompt_index]);
                            }
                            if (status != VXML_OK) return status;
                        }
                    }
                    initial->prompt_count =
                        builder->prompt_index - initial->first_prompt;
                    order = &builder->profile->form_items[
                        builder->form_item_index++];
                    order->kind = VXML_CMETA_FORM_ITEM_INITIAL;
                    order->index = builder->initial_index++;
                    continue;
                }
                if (cmeta_node_named(item, "subdialog")) {
                    vxml_cmeta_subdialog_row *subdialog;
                    vxml_cmeta_form_item_row *order;
                    if (builder->subdialog_index >=
                            builder->profile->subdialog_count ||
                        builder->form_item_index >=
                            builder->profile->form_item_count ||
                        builder->profile->subdialogs == NULL)
                        return cmeta_program_fail(
                            builder->diagnostic, VXML_INVALID_STRUCTURE,
                            salts_xml_node_location(item),
                            "VoiceXML subdialog/form-item rows changed between compiler passes");
                    subdialog = &builder->profile->subdialogs[
                        builder->subdialog_index];
                    status = cmeta_compile_subdialog_schema(
                        builder, item, form_index, form_scope,
                        form->first_subdialog, subdialog);
                    if (status != VXML_OK) return status;
                    {
                        size_t nested_index;
                        for (nested_index = 0u;
                             nested_index < salts_xml_node_child_count(item);
                             ++nested_index) {
                            const salts_xml_node nested =
                                salts_xml_node_child_at(item, nested_index);
                            if (!cmeta_node_named(nested, "filled"))
                                continue;
                            if (builder->filled_index >=
                                builder->profile->filled_count)
                                return cmeta_program_fail(
                                    builder->diagnostic,
                                    VXML_INVALID_STRUCTURE,
                                    salts_xml_node_location(nested),
                                    "VoiceXML subdialog filled rows changed between compiler passes");
                            subdialog->filled = builder->filled_index;
                            builder->profile->filled[
                                builder->filled_index++] =
                                (vxml_cmeta_filled_row){
                                    .form = form_index,
                                    .field = VXML_CMETA_NO_INDEX,
                                    .mode = VXML_CMETA_FILLED_FIELD};
                            break;
                        }
                    }
                    order = &builder->profile->form_items[
                        builder->form_item_index++];
                    order->kind = VXML_CMETA_FORM_ITEM_SUBDIALOG;
                    order->index = builder->subdialog_index++;
                    continue;
                }
                if (cmeta_node_named(item, "record")) {
                    vxml_cmeta_record_row *record;
                    vxml_cmeta_form_item_row *order;
                    if (builder->record_index >=
                            builder->profile->record_count ||
                        builder->form_item_index >=
                            builder->profile->form_item_count ||
                        builder->profile->records == NULL)
                        return cmeta_program_fail(
                            builder->diagnostic,
                            VXML_INVALID_STRUCTURE,
                            salts_xml_node_location(item),
                            "VoiceXML record/form-item rows changed between compiler passes");
                    record = &builder->profile->records[
                        builder->record_index];
                    status = cmeta_compile_record_schema(
                        builder, item, form_index, form_scope,
                        builder->record_index, record);
                    if (status != VXML_OK) return status;
                    {
                        size_t nested_index;
                        for (nested_index = 0u;
                             nested_index <
                                 salts_xml_node_child_count(item);
                             ++nested_index) {
                            const salts_xml_node nested =
                                salts_xml_node_child_at(
                                    item, nested_index);
                            if (!cmeta_node_named(nested, "filled"))
                                continue;
                            if (builder->filled_index >=
                                    builder->profile->filled_count ||
                                builder->profile->filled == NULL)
                                return cmeta_program_fail(
                                    builder->diagnostic,
                                    VXML_INVALID_STRUCTURE,
                                    salts_xml_node_location(nested),
                                    "VoiceXML record filled rows changed between compiler passes");
                            record->filled = builder->filled_index;
                            builder->profile->filled[
                                builder->filled_index++] =
                                (vxml_cmeta_filled_row){
                                    .form = form_index,
                                    .field = VXML_CMETA_NO_INDEX,
                                    .mode = VXML_CMETA_FILLED_FIELD};
                            break;
                        }
                    }
                    order = &builder->profile->form_items[
                        builder->form_item_index++];
                    order->kind = VXML_CMETA_FORM_ITEM_RECORD;
                    order->index = builder->record_index++;
                    continue;
                }
                if (cmeta_node_named(item, "transfer")) {
                    vxml_cmeta_transfer_row *transfer;
                    vxml_cmeta_form_item_row *order;
                    if (builder->transfer_index >=
                            builder->profile->transfer_count ||
                        builder->form_item_index >=
                            builder->profile->form_item_count ||
                        builder->profile->transfers == NULL)
                        return cmeta_program_fail(
                            builder->diagnostic,
                            VXML_INVALID_STRUCTURE,
                            salts_xml_node_location(item),
                            "VoiceXML transfer/form-item rows changed between compiler passes");
                    transfer = &builder->profile->transfers[
                        builder->transfer_index];
                    status = cmeta_compile_transfer_schema(
                        builder, item, form_index, form_scope,
                        builder->transfer_index, transfer);
                    if (status != VXML_OK) return status;
                    {
                        size_t nested_index;
                        for (nested_index = 0u;
                             nested_index <
                                 salts_xml_node_child_count(item);
                             ++nested_index) {
                            const salts_xml_node nested =
                                salts_xml_node_child_at(
                                    item, nested_index);
                            if (!cmeta_node_named(nested, "filled"))
                                continue;
                            if (builder->filled_index >=
                                    builder->profile->filled_count ||
                                builder->profile->filled == NULL)
                                return cmeta_program_fail(
                                    builder->diagnostic,
                                    VXML_INVALID_STRUCTURE,
                                    salts_xml_node_location(nested),
                                    "VoiceXML transfer filled rows changed between compiler passes");
                            transfer->filled = builder->filled_index;
                            builder->profile->filled[
                                builder->filled_index++] =
                                (vxml_cmeta_filled_row){
                                    .form = form_index,
                                    .field = VXML_CMETA_NO_INDEX,
                                    .mode = VXML_CMETA_FILLED_FIELD};
                            break;
                        }
                    }
                    order = &builder->profile->form_items[
                        builder->form_item_index++];
                    order->kind = VXML_CMETA_FORM_ITEM_TRANSFER;
                    order->index = builder->transfer_index++;
                    continue;
                }
                if (cmeta_node_named(item, "field")) {
                    vxml_cmeta_field_row *field;
                    if (builder->field_index >=
                        builder->profile->field_count)
                        return cmeta_program_fail(
                            builder->diagnostic, VXML_INVALID_STRUCTURE,
                            salts_xml_node_location(item),
                            "VoiceXML field rows changed between compiler passes");
                    {
                        vxml_cmeta_form_item_row *order;
                        if (builder->form_item_index >=
                            builder->profile->form_item_count)
                            return cmeta_program_fail(
                                builder->diagnostic, VXML_INVALID_STRUCTURE,
                                salts_xml_node_location(item),
                                "VoiceXML form-item rows changed between compiler passes");
                        order = &builder->profile->form_items[
                            builder->form_item_index++];
                        order->kind = VXML_CMETA_FORM_ITEM_FIELD;
                        order->index = builder->field_index;
                    }
                    field = &builder->profile->fields[
                        builder->field_index];
                    status = cmeta_compile_field_schema(
                        builder, item, form_index, form_scope,
                        form->first_field, field);
                    if (status != VXML_OK) return status;
                    field->first_prompt = builder->prompt_index;
                    {
                        size_t field_child;
                        for (field_child = 0u;
                             field_child <
                                 salts_xml_node_child_count(item);
                             ++field_child) {
                            const salts_xml_node nested =
                                salts_xml_node_child_at(
                                    item, field_child);
                            if (cmeta_node_named(nested, "prompt")) {
                                if (builder->prompt_index >=
                                    builder->profile->prompt_count)
                                    return cmeta_program_fail(
                                        builder->diagnostic,
                                        VXML_INVALID_STRUCTURE,
                                        salts_xml_node_location(nested),
                                        "VoiceXML prompt rows changed between compiler passes");
                                {
                                    const size_t prompt_index =
                                        builder->prompt_index++;
                                    status = cmeta_compile_prompt_schema(
                                        builder, nested,
                                        VXML_CMETA_PROMPT_OWNER_FIELD,
                                        builder->field_index,
                                        prompt_index,
                                        VXML_CMETA_NO_INDEX, 0u,
                                        &builder->profile->prompts[
                                            prompt_index]);
                                }
                                if (status != VXML_OK) return status;
                                continue;
                            }
                            if (!cmeta_node_named(nested, "filled"))
                                continue;
                            if (builder->filled_index >=
                                builder->profile->filled_count)
                                return cmeta_program_fail(
                                    builder->diagnostic,
                                    VXML_INVALID_STRUCTURE,
                                    salts_xml_node_location(nested),
                                    "VoiceXML filled rows changed between compiler passes");
                            field->filled = builder->filled_index;
                            builder->profile->filled[
                                builder->filled_index++] =
                                (vxml_cmeta_filled_row){
                                    .form = form_index,
                                    .field = builder->field_index,
                                    .mode = VXML_CMETA_FILLED_FIELD};
                            break;
                        }
                    }
                    field->prompt_count =
                        builder->prompt_index - field->first_prompt;
                    ++builder->field_index;
                    continue;
                }
                if (cmeta_node_named(item, "filled")) {
                    vxml_cmeta_filled_row *filled;
                    const salts_xml_attribute mode =
                        cmeta_attribute(item, "mode");
                    if (builder->filled_index >=
                        builder->profile->filled_count)
                        return cmeta_program_fail(
                            builder->diagnostic,
                            VXML_INVALID_STRUCTURE,
                            salts_xml_node_location(item),
                            "VoiceXML form filled rows changed between compiler passes");
                    if (form->filled_count == 0u)
                        form->first_filled =
                            builder->filled_index;
                    filled = &builder->profile->filled[
                        builder->filled_index++];
                    filled->form = form_index;
                    filled->field = VXML_CMETA_NO_INDEX;
                    filled->mode =
                        mode.impl != NULL &&
                        cmeta_decoded_equal(
                            salts_xml_attribute_value(mode),
                            "any")
                            ? VXML_CMETA_FILLED_ANY
                            : VXML_CMETA_FILLED_ALL;
                    ++form->filled_count;
                    continue;
                }
                if (cmeta_node_named(item, "block")) {
                    const size_t block_index = builder->block_index++;
                    const size_t block_scope =
                        1u + measurement->form_count + block_index;
                    vxml_cmeta_block_row *block =
                        &builder->profile->blocks[block_index];
                    block->form = form_index;
                    block->scope = block_scope;
                    block->initial_expression = VXML_CMETA_NO_INDEX;
                    block->condition = VXML_CMETA_NO_INDEX;
                    builder->profile->scopes[block_scope].owner = block_index;
                    status = cmeta_register_form_item(
                        builder, form_scope, item, block_index,
                        &block->form_item_slot, &block->name,
                        &block->name_size);
                    if (status != VXML_OK) return status;
                    status = cmeta_register_executable_variables(
                        builder, block_scope, item);
                    if (status != VXML_OK) return status;
                }
            }
            form->declaration_count =
                builder->declaration_index - form->first_declaration;
            form->data_count =
                builder->external_data_index - form->first_data;
            form->initializer_count =
                builder->initializer_index - form->first_initializer;
            form->field_count =
                builder->field_index - form->first_field;
            form->initial_count =
                builder->initial_index - form->first_initial;
            form->subdialog_count =
                builder->subdialog_index - form->first_subdialog;
            form->record_count =
                builder->record_index - form->first_record;
            form->transfer_count =
                builder->transfer_index - form->first_transfer;
            form->item_count =
                builder->form_item_index - form->first_item;
            form->block_count = builder->block_index - form->first_block;
            base_form->block_count = form->block_count;
        }
    }
    return VXML_OK;
}

static vxml_cmeta_expr_limits cmeta_expression_limits(
    const vxml_cmeta_compile_options_v1 *options) {
    return (vxml_cmeta_expr_limits){
        options->max_expression_bytes,
        options->max_expression_instructions,
        options->max_expression_operands,
        options->max_expression_depth,
        options->max_path_depth,
        options->max_literal_bytes,
        options->max_string_bytes};
}

static vxml_cmeta_value_kind cmeta_data_value_kind(
    const cmeta_data_desc *data) {
    if (data == NULL) return VXML_CMETA_VALUE_UNDEFINED;
    switch (data->kind) {
        case CMETA_DATA_BOOL: return VXML_CMETA_VALUE_BOOL;
        case CMETA_DATA_SINT: return VXML_CMETA_VALUE_SINT;
        case CMETA_DATA_UINT: return VXML_CMETA_VALUE_UINT;
        case CMETA_DATA_FLOAT: return VXML_CMETA_VALUE_FLOAT;
        case CMETA_DATA_STRING: return VXML_CMETA_VALUE_STRING;
        default: return VXML_CMETA_VALUE_UNDEFINED;
    }
}

static bool cmeta_expression_require_kind(
    vxml_cmeta_expression_row *row, vxml_cmeta_value_kind expected) {
    if (row->backend_program != NULL) {
        row->value_kind = expected;
        return true; /* Dynamic result is checked before runtime publication. */
    }
    return row->value_kind == expected;
}

static bool cmeta_value_compatible(
    const cmeta_data_desc *target, vxml_cmeta_expression_row *row) {
    return cmeta_expression_require_kind(row, cmeta_data_value_kind(target));
}

static salts_xml_string_view cmeta_trim_expression_view(
    salts_xml_string_view source) {
    while (source.size != 0u &&
           (source.data[0] == ' ' || source.data[0] == '\t' ||
            source.data[0] == '\r' || source.data[0] == '\n')) {
        ++source.data;
        --source.size;
    }
    while (source.size != 0u) {
        const char tail = source.data[source.size - 1u];
        if (tail != ' ' && tail != '\t' && tail != '\r' && tail != '\n')
            break;
        --source.size;
    }
    return source;
}

static bool cmeta_shadow_property(
    salts_xml_string_view source,
    const char *property,
    salts_xml_string_view *out_owner) {
    const size_t property_size = strlen(property);
    const size_t suffix_size = 2u + property_size;
    size_t owner_size;
    if (out_owner != NULL) *out_owner = (salts_xml_string_view){0};
    if (source.data == NULL || source.size <= suffix_size)
        return false;
    owner_size = source.size - suffix_size;
    if ((unsigned char)source.data[owner_size] != 0x24u ||
        source.data[owner_size + 1u] != '.' ||
        memcmp(
            source.data + owner_size + 2u,
            property, property_size) != 0)
        return false;
    if (out_owner != NULL)
        *out_owner =
            (salts_xml_string_view){source.data, owner_size};
    return true;
}

static size_t cmeta_expression_form_from_scopes(
    const vxml_cmeta_program_data *profile,
    const vxml_cmeta_expr_compile_scope *scopes,
    size_t scope_count) {
    size_t index;
    if (profile == NULL || (scope_count != 0u && scopes == NULL))
        return VXML_CMETA_NO_INDEX;
    for (index = 0u; index < scope_count; ++index) {
        const size_t scope = scopes[index].scope_id;
        if (scope < profile->scope_count &&
            profile->scopes[scope].kind == VXML_CMETA_SCOPE_FORM)
            return profile->scopes[scope].owner;
    }
    return VXML_CMETA_NO_INDEX;
}

static vxml_status cmeta_lower_mark_shadow_expression(
    cmeta_program_builder *builder,
    salts_xml_string_view source,
    const vxml_cmeta_expr_compile_scope *scopes,
    size_t scope_count,
    vxml_cmeta_expression_row *row,
    bool *out_lowered) {
    static const char app_owner[] = "application.lastresult";
    salts_xml_string_view owner = {0};
    vxml_cmeta_expression_source_kind app_kind;
    vxml_cmeta_expression_source_kind field_kind;
    vxml_cmeta_value_kind value_kind;
    size_t form_index;
    size_t offset;

    if (builder == NULL || row == NULL || out_lowered == NULL)
        return VXML_INVALID_ARGUMENT;
    *out_lowered = false;
    source = cmeta_trim_expression_view(source);

    if (cmeta_shadow_property(source, "markname", &owner)) {
        app_kind = VXML_CMETA_EXPRESSION_LASTRESULT_MARK_NAME;
        field_kind = VXML_CMETA_EXPRESSION_FIELD_MARK_NAME;
        value_kind = VXML_CMETA_VALUE_STRING;
    } else if (cmeta_shadow_property(source, "marktime", &owner)) {
        app_kind = VXML_CMETA_EXPRESSION_LASTRESULT_MARK_TIME;
        field_kind = VXML_CMETA_EXPRESSION_FIELD_MARK_TIME;
        value_kind = VXML_CMETA_VALUE_UINT;
    } else {
        return VXML_OK;
    }

    if (owner.size == sizeof(app_owner) - 1u &&
        memcmp(owner.data, app_owner, sizeof(app_owner) - 1u) == 0) {
        row->source_kind = app_kind;
        row->value_kind = value_kind;
        row->source_field = VXML_CMETA_NO_INDEX;
        *out_lowered = true;
        return VXML_OK;
    }

    if (!cmeta_ascii_ncname(owner))
        return cmeta_program_fail(
            builder->diagnostic, VXML_SEMANTIC_ERROR,
            row->location,
            "VoiceXML mark shadow owner must be application.lastresult or a field NCName");

    form_index = cmeta_expression_form_from_scopes(
        builder->profile, scopes, scope_count);
    if (form_index == VXML_CMETA_NO_INDEX ||
        form_index >= builder->profile->form_count ||
        builder->profile->forms == NULL)
        return cmeta_program_fail(
            builder->diagnostic, VXML_SEMANTIC_ERROR,
            row->location,
            "VoiceXML input-item mark shadow requires form scope");

    {
        const vxml_cmeta_form_row *form =
            &builder->profile->forms[form_index];
        if (!range_valid(
                form->first_field, form->field_count,
                builder->profile->field_count) ||
            (form->field_count != 0u &&
             builder->profile->fields == NULL))
            return cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                row->location,
                "VoiceXML field rows are invalid for mark shadow lowering");
        for (offset = 0u; offset < form->field_count; ++offset) {
            const size_t field_index = form->first_field + offset;
            const vxml_cmeta_field_row *field =
                &builder->profile->fields[field_index];
            if (field->name != NULL &&
                field->name_size == owner.size &&
                memcmp(field->name, owner.data, owner.size) == 0) {
                row->source_kind = field_kind;
                row->value_kind = value_kind;
                row->source_field = field_index;
                *out_lowered = true;
                return VXML_OK;
            }
        }
    }

    return cmeta_program_fail(
        builder->diagnostic, VXML_SEMANTIC_ERROR,
        row->location,
        "VoiceXML mark shadow field name does not exist in the active form");
}

static vxml_status cmeta_lower_recording_scalar_expression(
    cmeta_program_builder *builder,
    salts_xml_string_view source,
    const vxml_cmeta_expr_compile_scope *scopes,
    size_t scope_count,
    vxml_cmeta_expression_row *row,
    bool *out_lowered) {
    static const char app_owner[] = "application.lastresult";
    salts_xml_string_view owner = {0};
    vxml_cmeta_expression_source_kind app_kind;
    vxml_cmeta_expression_source_kind field_kind;
    size_t form_index;
    size_t offset;

    if (builder == NULL || row == NULL || out_lowered == NULL)
        return VXML_INVALID_ARGUMENT;
    *out_lowered = false;
    source = cmeta_trim_expression_view(source);

    if (cmeta_shadow_property(
            source, "recordingsize", &owner)) {
        app_kind =
            VXML_CMETA_EXPRESSION_LASTRESULT_RECORDING_SIZE;
        field_kind =
            VXML_CMETA_EXPRESSION_FIELD_RECORDING_SIZE;
    } else if (cmeta_shadow_property(
                   source, "recordingduration", &owner)) {
        app_kind =
            VXML_CMETA_EXPRESSION_LASTRESULT_RECORDING_DURATION;
        field_kind =
            VXML_CMETA_EXPRESSION_FIELD_RECORDING_DURATION;
    } else {
        return VXML_OK;
    }

    if (owner.size == sizeof(app_owner) - 1u &&
        memcmp(owner.data, app_owner, sizeof(app_owner) - 1u) == 0) {
        row->source_kind = app_kind;
        row->value_kind = VXML_CMETA_VALUE_UINT;
        row->source_field = VXML_CMETA_NO_INDEX;
        *out_lowered = true;
        return VXML_OK;
    }

    if (!cmeta_ascii_ncname(owner))
        return cmeta_program_fail(
            builder->diagnostic, VXML_SEMANTIC_ERROR,
            row->location,
            "VoiceXML recording shadow owner must be application.lastresult or a field NCName");

    form_index = cmeta_expression_form_from_scopes(
        builder->profile, scopes, scope_count);
    if (form_index == VXML_CMETA_NO_INDEX ||
        form_index >= builder->profile->form_count ||
        builder->profile->forms == NULL)
        return cmeta_program_fail(
            builder->diagnostic, VXML_SEMANTIC_ERROR,
            row->location,
            "VoiceXML input-item recording shadow requires form scope");

    {
        const vxml_cmeta_form_row *form =
            &builder->profile->forms[form_index];
        if (!range_valid(
                form->first_field, form->field_count,
                builder->profile->field_count) ||
            (form->field_count != 0u &&
             builder->profile->fields == NULL))
            return cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                row->location,
                "VoiceXML field rows are invalid for recording shadow lowering");
        for (offset = 0u; offset < form->field_count; ++offset) {
            const size_t field_index =
                form->first_field + offset;
            const vxml_cmeta_field_row *field =
                &builder->profile->fields[field_index];
            if (field->name != NULL &&
                field->name_size == owner.size &&
                memcmp(field->name, owner.data, owner.size) == 0) {
                row->source_kind = field_kind;
                row->value_kind = VXML_CMETA_VALUE_UINT;
                row->source_field = field_index;
                *out_lowered = true;
                return VXML_OK;
            }
        }
    }

    return cmeta_program_fail(
        builder->diagnostic, VXML_SEMANTIC_ERROR,
        row->location,
        "VoiceXML recording shadow field name does not exist in the active form");
}

static vxml_status cmeta_append_expression(
    cmeta_program_builder *builder, salts_xml_attribute attribute,
    const vxml_cmeta_expr_compile_scope *scopes, size_t scope_count,
    bool condition, size_t *out_expression) {
    cmeta_decoded_value source = {0};
    const vxml_cmeta_expr_limits limits =
        cmeta_expression_limits(builder->options);
    vxml_cmeta_expression_row *row;
    vxml_cmeta_expr_diagnostic expression_diagnostic = {0};
    vxml_status status;
    size_t scratch_bytes;
    if (builder->expression_index >= builder->profile->expression_count)
        return cmeta_program_fail(
            builder->diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_attribute_location(attribute),
            "VoiceXML expression row count changed between passes");
    status = cmeta_decode_temporary(
        builder, salts_xml_attribute_value(attribute),
        salts_xml_attribute_location(attribute), &source);
    if (status != VXML_OK) return status;
    row = &builder->profile->expressions[
        builder->expression_index];
    memset(row, 0, sizeof(*row));
    row->location = salts_xml_attribute_location(attribute);
    row->source_field = VXML_CMETA_NO_INDEX;
    if (!condition) {
        bool lowered = false;
        status = cmeta_lower_mark_shadow_expression(
            builder, source.view, scopes, scope_count,
            row, &lowered);
        if (status != VXML_OK) {
            cmeta_decoded_value_destroy(&source);
            return status;
        }
        if (lowered) {
            cmeta_decoded_value_destroy(&source);
            *out_expression = builder->expression_index++;
            return VXML_OK;
        }
        status = cmeta_lower_recording_scalar_expression(
            builder, source.view, scopes, scope_count,
            row, &lowered);
        if (status != VXML_OK) {
            cmeta_decoded_value_destroy(&source);
            return status;
        }
        if (lowered) {
            cmeta_decoded_value_destroy(&source);
            *out_expression = builder->expression_index++;
            return VXML_OK;
        }
    }
    row->source_kind = VXML_CMETA_EXPRESSION_GENERIC;
    if (builder->profile->expression_backend.compile != NULL) {
        if (source.view.size > limits.max_source_bytes) {
            cmeta_decoded_value_destroy(&source);
            return cmeta_program_fail(builder->diagnostic, VXML_LIMIT_EXCEEDED,
                row->location, "VoiceXML expression exceeds max_expression_bytes");
        }
        status = builder->profile->expression_backend.compile(
            builder->backend_user, source.view.data, source.view.size,
            condition ? VXML_CMETA_CODE_CONDITION : VXML_CMETA_CODE_VALUE,
            builder->profile->root, &row->backend_program, &expression_diagnostic);
        cmeta_decoded_value_destroy(&source);
        if (status != VXML_OK)
            return cmeta_program_fail(builder->diagnostic, status,
                row->location, expression_diagnostic.message);
        row->value_kind = condition ? VXML_CMETA_VALUE_BOOL : VXML_CMETA_VALUE_UNDEFINED;
        scratch_bytes = builder->profile->expression_backend.scratch_bytes(row->backend_program);
        if (scratch_bytes > builder->profile->expression_scratch_bytes)
            builder->profile->expression_scratch_bytes = scratch_bytes;
        *out_expression = builder->expression_index++;
        return VXML_OK;
    }
    status = condition
        ? vxml_cmeta_expr_compile_condition(
            &row->program, source.view.data, source.view.size,
            builder->profile->root, scopes, scope_count,
            &limits, &expression_diagnostic)
        : vxml_cmeta_expr_compile_value(
            &row->program, source.view.data, source.view.size,
            builder->profile->root, scopes, scope_count,
            &limits, &expression_diagnostic);
    cmeta_decoded_value_destroy(&source);
    if (status != VXML_OK) {
        if (builder->diagnostic != NULL) {
            builder->diagnostic->status = status;
            builder->diagnostic->location =
                salts_xml_attribute_location(attribute);
            (void)snprintf(
                builder->diagnostic->message,
                sizeof(builder->diagnostic->message),
                "%s at expression byte offset %zu",
                expression_diagnostic.message[0] != '\0'
                    ? expression_diagnostic.message
                    : "VoiceXML CMeta expression error",
                expression_diagnostic.byte_offset);
        }
        return status;
    }
    row->value_kind =
        vxml_cmeta_expr_program_value_kind(&row->program);
    scratch_bytes =
        vxml_cmeta_expr_program_scratch_bytes(&row->program);
    if (scratch_bytes > builder->profile->expression_scratch_bytes)
        builder->profile->expression_scratch_bytes = scratch_bytes;
    *out_expression = builder->expression_index++;
    return VXML_OK;
}

static vxml_status cmeta_append_script(
    cmeta_program_builder *builder, salts_xml_node node, size_t *out_expression) {
    size_t size = 0u, written = 0u;
    vxml_cmeta_expr_diagnostic detail = {0};
    vxml_status status;
    const salts_xml_attribute src = cmeta_attribute(node, "src");
    const salts_xml_attribute expression = cmeta_attribute(node, "srcexpr");
    if (builder->profile->expression_backend.compile == NULL ||
        builder->expression_index >= builder->profile->expression_count)
        return VXML_INVALID_STRUCTURE;
    vxml_cmeta_expression_row *row = &builder->profile->expressions[builder->expression_index];
    row->location = salts_xml_node_location(node);
    row->source_kind = VXML_CMETA_EXPRESSION_GENERIC;
    row->source_field = VXML_CMETA_NO_INDEX;
    if (src.impl != NULL || expression.impl != NULL) {
        cmeta_decoded_value reference = {0};
        if (builder->profile->expression_backend.compile_external_script == NULL)
            return VXML_UNSUPPORTED_FEATURE;
        const salts_xml_attribute attribute = src.impl != NULL ? src : expression;
        status = cmeta_decode_temporary(builder, salts_xml_attribute_value(attribute),
            salts_xml_attribute_location(attribute), &reference);
        if (status == VXML_OK)
            status = builder->profile->expression_backend.compile_external_script(
                builder->backend_user, reference.view.data, reference.view.size,
                expression.impl != NULL, "UTF-8", 5u, builder->profile->root,
                &row->backend_program, &detail);
        cmeta_decoded_value_destroy(&reference);
    } else {
        status = cmeta_script_text(node, NULL, 0u, &size, builder->diagnostic);
        if (status != VXML_OK) return status;
        if (size > builder->options->max_expression_bytes) return VXML_LIMIT_EXCEEDED;
        tstr source = size != 0u ? tstr_new_len(NULL, size) : tstr_dup(";");
        if (source == NULL) return VXML_ALLOCATION_FAILED;
        status = cmeta_script_text(node, source, size, &written, builder->diagnostic);
        if (status == VXML_OK && written != size) status = VXML_INVALID_STRUCTURE;
        if (status == VXML_OK)
            status = builder->profile->expression_backend.compile(builder->backend_user,
                source, tstr_len(source), VXML_CMETA_CODE_SCRIPT, builder->profile->root,
                &row->backend_program, &detail);
        tstr_free(source);
    }
    if (status != VXML_OK)
        return cmeta_program_fail(builder->diagnostic, status, row->location,
            detail.message[0] != '\0' ? detail.message : "VoiceXML script compilation failed");
    const size_t scratch = builder->profile->expression_backend.scratch_bytes(row->backend_program);
    if (scratch > builder->profile->expression_scratch_bytes)
        builder->profile->expression_scratch_bytes = scratch;
    *out_expression = builder->expression_index++;
    return VXML_OK;
}

static bool cmeta_same_location_type(
    const cmeta_data_desc *left, const cmeta_data_desc *right) {
    return left != NULL && right != NULL &&
        cmeta_data_value_kind(left) != VXML_CMETA_VALUE_UNDEFINED &&
        cmeta_data_value_kind(left) == cmeta_data_value_kind(right) &&
        left->storage_type != NULL && right->storage_type != NULL &&
        cmeta_type_equal(left->storage_type, right->storage_type);
}

static vxml_status cmeta_add_location_candidate(
    cmeta_program_builder *builder, vxml_cmeta_location_row *row,
    size_t scope, size_t root_field,
    const cmeta_scope_schema *schema, cmeta_location location) {
    vxml_cmeta_location_candidate_row *candidate;
    if (builder->candidate_index >=
        builder->profile->location_candidate_count)
        return cmeta_program_fail(
            builder->diagnostic, VXML_LIMIT_EXCEEDED,
            row->location,
            "VoiceXML location candidate count changed between passes");
    if (!row->collection &&
        cmeta_data_value_kind(location.value) ==
            VXML_CMETA_VALUE_UNDEFINED)
        return cmeta_program_fail(
            builder->diagnostic, VXML_SEMANTIC_ERROR,
            row->location,
            "VoiceXML location terminal is not a supported scalar at byte offset 0");
    if (row->candidate_count != 0u &&
        (row->collection
            ? !cmeta_data_desc_equal(row->value, location.value)
            : !cmeta_same_location_type(row->value, location.value)))
        return cmeta_program_fail(
            builder->diagnostic, VXML_SEMANTIC_ERROR,
            row->location,
            "VoiceXML location candidates have incompatible types at byte offset 0");
    candidate = &builder->profile->location_candidates[
        builder->candidate_index++];
    candidate->scope = scope;
    candidate->root_field = root_field;
    candidate->schema = schema;
    candidate->location = location;
    if (row->candidate_count == 0u) row->value = location.value;
    ++row->candidate_count;
    return VXML_OK;
}

static vxml_status cmeta_location_compile_error(
    cmeta_program_builder *builder, cmeta_location_status location_status,
    const cmeta_location_diagnostic *detail,
    salts_xml_location source_location) {
    const vxml_status status = location_status == CMETA_LOCATION_LIMIT_EXCEEDED
        ? VXML_LIMIT_EXCEEDED : VXML_SEMANTIC_ERROR;
    if (builder->diagnostic != NULL) {
        builder->diagnostic->status = status;
        builder->diagnostic->location = source_location;
        (void)snprintf(
            builder->diagnostic->message,
            sizeof(builder->diagnostic->message),
            "VoiceXML location path is invalid at byte offset %zu",
            detail != NULL ? detail->byte_offset : 0u);
    }
    return status;
}

bool vxml_cmeta_form_uses_root_field(
    const vxml_cmeta_program_data *program, size_t form, size_t root_field) {
    if (program == NULL || form >= program->form_count || program->forms == NULL) return false;
    const vxml_cmeta_form_row *row = &program->forms[form];
    if (!range_valid(row->first_field, row->field_count, program->field_count) ||
        !range_valid(row->first_subdialog, row->subdialog_count, program->subdialog_count) ||
        (row->field_count != 0u && program->fields == NULL) ||
        (row->subdialog_count != 0u && program->subdialogs == NULL)) return false;
    for (size_t i = 0u; i < row->field_count; ++i)
        if (program->fields[row->first_field + i].root_field == root_field) return true;
    for (size_t i = 0u; i < row->subdialog_count; ++i)
        if (program->subdialogs[row->first_subdialog + i].root_field == root_field) return true;
    return false;
}

static size_t cmeta_location_first_size(salts_xml_string_view name) {
    size_t size = 0u;
    while (size < name.size && name.data[size] != '.') ++size;
    return size;
}

static vxml_status cmeta_append_scope_candidate(
    cmeta_program_builder *builder, vxml_cmeta_location_row *row,
    salts_xml_string_view name, const vxml_cmeta_expr_compile_scope *scope,
    size_t source_offset) {
    const size_t first_size = cmeta_location_first_size(name);
    size_t slot_index = VXML_CMETA_NO_INDEX;
    const cmeta_scope_slot *slot = cmeta_scope_find(scope->schema, name.data, first_size, &slot_index);
    if (slot == NULL) return VXML_OK;
    cmeta_location location = {0};
    location.root = builder->profile->root;
    location.value = slot->value;
    location.storage_size = slot->value->storage_type->size;
    location.slot = slot_index;
    location.kind = CMETA_LOCATION_SCOPE;
    if (first_size < name.size) {
        cmeta_location nested = {0};
        cmeta_location_diagnostic detail = {0};
        const cmeta_location_status status = cmeta_location_compile_detailed(
            &nested, name.data + first_size + 1u, name.size - first_size - 1u,
            slot->value, builder->options->max_path_depth - 1u, &detail);
        if (status != CMETA_LOCATION_OK) {
            detail.byte_offset += source_offset + first_size + 1u;
            return cmeta_location_compile_error(builder, status, &detail, row->location);
        }
        location.value = nested.value;
        location.offset = nested.offset;
        location.storage_size = nested.storage_size;
    }
    return cmeta_add_location_candidate(builder, row, scope->scope_id,
        VXML_CMETA_NO_INDEX, scope->schema, location);
}

static vxml_status cmeta_append_root_candidate(
    cmeta_program_builder *builder, vxml_cmeta_location_row *row,
    salts_xml_string_view name, size_t root_field, size_t source_offset) {
    cmeta_location location = {0};
    cmeta_location_diagnostic detail = {0};
    const cmeta_location_status status = cmeta_location_compile_detailed(
        &location, name.data, name.size, builder->profile->root,
        builder->options->max_path_depth, &detail);
    if (status != CMETA_LOCATION_OK) {
        detail.byte_offset += source_offset;
        return cmeta_location_compile_error(builder, status, &detail, row->location);
    }
    return cmeta_add_location_candidate(builder, row, VXML_CMETA_NO_INDEX,
        root_field, NULL, location);
}

/* A namespace is not a second lookup chain: after resolving its name, only
 * that owner's slots (or its predefined self reference) can supply a target.
 * Native shadow candidates precede the self reference; resolve_location keeps
 * using declared bits, so an unbound declaration never falls through. */
static vxml_status cmeta_append_namespace_candidates(
    cmeta_program_builder *builder, vxml_cmeta_location_row *row,
    salts_xml_string_view name, const char *namespace_name,
    const vxml_cmeta_expr_compile_scope *scope, size_t source_offset) {
    while (name.size != 0u) {
        const size_t first_size = cmeta_location_first_size(name);
        const salts_xml_string_view first = {name.data, first_size};
        size_t root_index = VXML_CMETA_NO_INDEX;
        const cmeta_data_field_desc *root = cmeta_root_field(builder->profile->root, first, &root_index);
        if (scope != NULL) {
            const vxml_status status = cmeta_append_scope_candidate(builder, row, name, scope, source_offset);
            if (status != VXML_OK) return status;
            const vxml_cmeta_scope_row *owner = &builder->profile->scopes[scope->scope_id];
            if (owner->kind == VXML_CMETA_SCOPE_FORM && root != NULL &&
                vxml_cmeta_form_uses_root_field(builder->profile, owner->owner, root_index))
                return cmeta_append_root_candidate(builder, row, name, root_index, source_offset);
        } else if (root != NULL) {
            /* Application fields are always declared; they hide the self name. */
            return cmeta_append_root_candidate(builder, row, name, root_index, source_offset);
        }
        if (!raw_view_equal(first, namespace_name) || first_size == name.size) return VXML_OK;
        source_offset += first_size + 1u;
        name.data += first_size + 1u;
        name.size -= first_size + 1u;
    }
    return VXML_OK;
}

static vxml_status cmeta_append_path_candidates(
    cmeta_program_builder *builder, vxml_cmeta_location_row *row,
    salts_xml_string_view name, const vxml_cmeta_expr_compile_scope *scopes, size_t scope_count) {
    const size_t first_size = cmeta_location_first_size(name);
    const salts_xml_string_view first = {name.data, first_size};
    const size_t prefix = first_size < name.size ? first_size + 1u : first_size;
    const salts_xml_string_view suffix = {name.data + prefix, name.size - prefix};
    const bool qualified = builder->profile->expression_backend.qualified_locations;
    for (size_t i = 0u; i < scope_count; ++i) {
        const vxml_status status = cmeta_append_scope_candidate(builder, row, name, &scopes[i], 0u);
        if (status != VXML_OK) return status;
        if (qualified) {
            const vxml_cmeta_scope_kind kind = builder->profile->scopes[scopes[i].scope_id].kind;
            const char *namespace_name = kind == VXML_CMETA_SCOPE_DOCUMENT ? "document"
                : kind == VXML_CMETA_SCOPE_FORM ? "dialog" : NULL;
            if (namespace_name != NULL && raw_view_equal(first, namespace_name))
                return cmeta_append_namespace_candidates(builder, row, suffix, namespace_name, &scopes[i], prefix);
        }
    }
    size_t root_index = VXML_CMETA_NO_INDEX;
    if (cmeta_root_field(builder->profile->root, first, &root_index) != NULL)
        return cmeta_append_root_candidate(builder, row, name, root_index, 0u);
    if (qualified && raw_view_equal(first, "application"))
        return cmeta_append_namespace_candidates(builder, row, suffix, "application", NULL, prefix);
    return VXML_OK;
}

static vxml_status cmeta_append_location_view(
    cmeta_program_builder *builder, salts_xml_string_view name,
    salts_xml_location source_location,
    const vxml_cmeta_expr_compile_scope *scopes, size_t scope_count,
    bool collection, size_t *out_location) {
    vxml_cmeta_location_row *row;
    size_t index;
    size_t path_depth = 1u;
    if (builder->location_index >= builder->profile->location_count)
        return cmeta_program_fail(
            builder->diagnostic, VXML_LIMIT_EXCEEDED,
            source_location,
            "VoiceXML location row count changed between passes");
    if (!cmeta_location_path_valid(name.data, name.size, SIZE_MAX)) {
        cmeta_location invalid = {0};
        cmeta_location_diagnostic detail = {0};
        const cmeta_location_status location_status =
            cmeta_location_compile_detailed(
                &invalid, name.data, name.size, builder->profile->root,
                SIZE_MAX, &detail);
        return cmeta_location_compile_error(
            builder, location_status, &detail, source_location);
    }
    for (index = 0u; index < name.size; ++index) {
        if (name.data[index] == '.') {
            if (path_depth == SIZE_MAX ||
                ++path_depth > builder->options->max_path_depth)
                return cmeta_location_compile_error(
                    builder, CMETA_LOCATION_LIMIT_EXCEEDED, NULL,
                    source_location);
        }
    }
    row = &builder->profile->locations[builder->location_index];
    row->location = source_location;
    row->collection = collection;
    row->first_candidate = builder->candidate_index;
    row->name = cmeta_retain_view(builder, name);
    row->name_size = name.size;
    if (row->name == NULL)
        return cmeta_program_fail(
            builder->diagnostic, VXML_LIMIT_EXCEEDED,
            row->location, "VoiceXML retained location storage overflow");
    const vxml_status status = cmeta_append_path_candidates(builder, row, name, scopes, scope_count);
    if (status != VXML_OK) return status;
    if (row->candidate_count == 0u)
        return cmeta_location_compile_error(
            builder, CMETA_LOCATION_UNKNOWN, NULL, row->location);
    *out_location = builder->location_index++;
    return VXML_OK;
}

static vxml_status cmeta_append_location(
    cmeta_program_builder *builder, salts_xml_attribute attribute,
    const vxml_cmeta_expr_compile_scope *scopes, size_t scope_count,
    size_t *out_location) {
    cmeta_decoded_value decoded = {0};
    vxml_status status = cmeta_decode_temporary(
        builder, salts_xml_attribute_value(attribute),
        salts_xml_attribute_location(attribute), &decoded);
    if (status == VXML_OK)
        status = cmeta_append_location_view(
            builder, decoded.view, salts_xml_attribute_location(attribute),
            scopes, scope_count, false, out_location);
    cmeta_decoded_value_destroy(&decoded);
    return status;
}

static vxml_status cmeta_append_collection_location(
    cmeta_program_builder *builder, salts_xml_attribute attribute,
    const vxml_cmeta_expr_compile_scope *scopes, size_t scope_count,
    size_t *out_location, const cmeta_data_desc **out_element) {
    cmeta_decoded_value decoded = {0};
    const cmeta_data_collection_ops *ops;
    const cmeta_data_desc *element;
    vxml_cmeta_location_row *row;
    vxml_status status;
    if (out_element != NULL) *out_element = NULL;
    status = cmeta_decode_temporary(
        builder, salts_xml_attribute_value(attribute),
        salts_xml_attribute_location(attribute), &decoded);
    if (status == VXML_OK)
        status = cmeta_append_location_view(
            builder, decoded.view, salts_xml_attribute_location(attribute),
            scopes, scope_count, true, out_location);
    cmeta_decoded_value_destroy(&decoded);
    if (status != VXML_OK) return status;
    if (*out_location >= builder->profile->location_count)
        return VXML_INVALID_STRUCTURE;
    row = &builder->profile->locations[*out_location];
    ops = cmeta_data_collection_ops_of(row->value);
    element = cmeta_data_collection_element_data(row->value);
    if (ops == NULL || element == NULL ||
        (ops->flags & CMETA_DATA_COLLECTION_ORDERED) == 0u ||
        element->storage_type == NULL ||
        (element->kind != CMETA_DATA_BOOL &&
         element->kind != CMETA_DATA_SINT &&
         element->kind != CMETA_DATA_UINT &&
         element->kind != CMETA_DATA_FLOAT &&
         element->kind != CMETA_DATA_STRING) ||
        !cmeta_data_value_copy_supported(element))
        return cmeta_program_fail(
            builder->diagnostic, VXML_SEMANTIC_ERROR,
            salts_xml_attribute_location(attribute),
            "VoiceXML foreach array must be an ordered reflected collection with a copyable scalar/string element type");
    if (out_element != NULL) *out_element = element;
    return VXML_OK;
}

static void cmeta_compile_scope_chain(
    const vxml_cmeta_program_data *profile, size_t block_index,
    vxml_cmeta_expr_compile_scope scopes[3]) {
    const vxml_cmeta_block_row *block = &profile->blocks[block_index];
    const vxml_cmeta_form_row *form = &profile->forms[block->form];
    scopes[0] = (vxml_cmeta_expr_compile_scope){
        block->scope, &profile->scopes[block->scope].schema};
    scopes[1] = (vxml_cmeta_expr_compile_scope){
        form->scope, &profile->scopes[form->scope].schema};
    scopes[2] = (vxml_cmeta_expr_compile_scope){
        profile->document_scope,
        &profile->scopes[profile->document_scope].schema};
}

static vxml_status cmeta_compile_declaration_expression(
    cmeta_program_builder *builder, salts_xml_node node,
    vxml_cmeta_declaration_row *declaration,
    const vxml_cmeta_expr_compile_scope *scopes, size_t scope_count) {
    const salts_xml_attribute expression = cmeta_attribute(node, "expr");
    vxml_status status;
    if (expression.impl == NULL) return VXML_OK;
    status = cmeta_append_expression(
        builder, expression, scopes, scope_count,
        false, &declaration->expression);
    if (status != VXML_OK) return status;
    if (!cmeta_value_compatible(
            builder->profile->scopes[declaration->scope]
                .schema.slots[declaration->slot].value,
            &builder->profile->expressions[
                    declaration->expression]))
        return cmeta_program_fail(
            builder->diagnostic, VXML_SEMANTIC_ERROR,
            salts_xml_attribute_location(expression),
            "VoiceXML declaration expression has an incompatible type");
    return VXML_OK;
}

static vxml_status cmeta_lower_prompt_mark_nameexprs_recursive(
    cmeta_program_builder *builder,
    salts_xml_node node,
    size_t prompt_index,
    size_t range_first_segment,
    size_t range_segment_count,
    size_t parent_foreach,
    const vxml_cmeta_expr_compile_scope *scopes,
    size_t scope_count,
    size_t foreach_end,
    size_t *foreach_cursor,
    size_t *mark_cursor,
    size_t *dynamic_count) {
    size_t child_index;
    const size_t range_end =
        range_first_segment + range_segment_count;
    if (builder == NULL || foreach_cursor == NULL ||
        mark_cursor == NULL || dynamic_count == NULL ||
        range_first_segment > SIZE_MAX - range_segment_count)
        return VXML_INVALID_ARGUMENT;

    for (child_index = 0u;
         child_index < salts_xml_node_child_count(node);
         ++child_index) {
        const salts_xml_node child =
            salts_xml_node_child_at(node, child_index);
        const salts_xml_attribute nameexpr =
            cmeta_attribute(child, "nameexpr");
        vxml_status status;

        if (cmeta_node_named(child, "foreach")) {
            size_t row_index;
            const vxml_cmeta_prompt_foreach_row *foreach_row;
            if (*foreach_cursor >= foreach_end ||
                *foreach_cursor >=
                    builder->profile->prompt_foreach_count ||
                builder->profile->prompt_foreach == NULL)
                return cmeta_program_fail(
                    builder->diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(child),
                    "VoiceXML foreach rows changed between lowering passes");
            row_index = (*foreach_cursor)++;
            foreach_row =
                &builder->profile->prompt_foreach[row_index];
            if (foreach_row->prompt != prompt_index ||
                foreach_row->parent_foreach != parent_foreach ||
                foreach_row->segment_count == 0u ||
                foreach_row->first_segment < range_first_segment ||
                foreach_row->first_segment >= range_end ||
                foreach_row->segment_count >
                    range_end - foreach_row->first_segment)
                return cmeta_program_fail(
                    builder->diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(child),
                    "VoiceXML nested foreach ownership changed between lowering passes");
            status = cmeta_lower_prompt_mark_nameexprs_recursive(
                builder, child, prompt_index,
                foreach_row->first_segment,
                foreach_row->segment_count,
                row_index,
                scopes, scope_count,
                foreach_end, foreach_cursor,
                mark_cursor, dynamic_count);
            if (status != VXML_OK) return status;
            continue;
        }

        if (!cmeta_node_named(child, "mark") ||
            nameexpr.impl == NULL)
            continue;

        if (*mark_cursor >=
                builder->profile->prompt_mark_expr_count ||
            builder->profile->prompt_mark_exprs == NULL)
            return cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_node_location(child),
                "VoiceXML dynamic mark count changed between lowering passes");
        {
            vxml_cmeta_prompt_mark_expr_row *row =
                &builder->profile->prompt_mark_exprs[
                    (*mark_cursor)++];
            if (row->segment_index < range_first_segment ||
                row->segment_index >= range_end ||
                row->expression != VXML_CMETA_NO_INDEX)
                return cmeta_program_fail(
                    builder->diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(child),
                    "VoiceXML dynamic mark row is invalid");
            status = cmeta_append_expression(
                builder, nameexpr, scopes, scope_count,
                false, &row->expression);
            if (status != VXML_OK) return status;
            if (!cmeta_expression_require_kind(&builder->profile->expressions[
                        row->expression], VXML_CMETA_VALUE_STRING))
                return cmeta_program_fail(
                    builder->diagnostic, VXML_SEMANTIC_ERROR,
                    salts_xml_attribute_location(nameexpr),
                    "VoiceXML mark nameexpr must produce STRING");
        }
        ++*dynamic_count;
    }
    return VXML_OK;
}

static vxml_status cmeta_lower_prompt_mark_nameexprs(
    cmeta_program_builder *builder,
    salts_xml_node prompt_node,
    vxml_cmeta_prompt_row *prompt,
    const vxml_cmeta_expr_compile_scope *scopes,
    size_t scope_count) {
    size_t prompt_index;
    size_t foreach_cursor;
    size_t foreach_end;
    size_t mark_cursor = 0u;
    size_t dynamic_count = 0u;
    vxml_status status;
    if (builder == NULL || prompt == NULL)
        return VXML_INVALID_ARGUMENT;
    if (prompt->dynamic_mark_count == 0u)
        return VXML_OK;
    if (builder->profile->prompts == NULL ||
        prompt < builder->profile->prompts ||
        prompt >=
            builder->profile->prompts +
                builder->profile->prompt_count ||
        builder->profile->prompt_mark_exprs == NULL ||
        builder->profile->prompt_mark_expr_count == 0u ||
        prompt->first_segment >
            SIZE_MAX - prompt->segment_count ||
        prompt->first_foreach >
            SIZE_MAX - prompt->foreach_count)
        return cmeta_program_fail(
            builder->diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_node_location(prompt_node),
            "VoiceXML prompt lowering rows are invalid");
    prompt_index =
        (size_t)(prompt - builder->profile->prompts);
    foreach_cursor = prompt->first_foreach;
    foreach_end =
        prompt->first_foreach + prompt->foreach_count;

    while (mark_cursor <
               builder->profile->prompt_mark_expr_count &&
           builder->profile->prompt_mark_exprs[
               mark_cursor].segment_index <
               prompt->first_segment)
        ++mark_cursor;

    status = cmeta_lower_prompt_mark_nameexprs_recursive(
        builder, prompt_node, prompt_index,
        prompt->first_segment, prompt->segment_count,
        VXML_CMETA_NO_INDEX,
        scopes, scope_count,
        foreach_end, &foreach_cursor,
        &mark_cursor, &dynamic_count);
    if (status != VXML_OK) return status;
    if (foreach_cursor != foreach_end ||
        dynamic_count != prompt->dynamic_mark_count)
        return cmeta_program_fail(
            builder->diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_node_location(prompt_node),
            "VoiceXML recursive prompt lowering rows disappeared");
    return VXML_OK;
}

static const vxml_cmeta_fetchaudio_policy *
cmeta_fetchaudio_policy_for_scopes(
    const cmeta_program_builder *builder,
    const vxml_cmeta_expr_compile_scope *scopes,
    size_t scope_count) {
    size_t index;
    if (builder == NULL || builder->profile == NULL)
        return NULL;
    for (index = 0u; index < scope_count; ++index) {
        const size_t scope = scopes[index].scope_id;
        if (scope < builder->profile->scope_count &&
            builder->profile->scopes[scope].kind ==
                VXML_CMETA_SCOPE_FORM) {
            const size_t form =
                builder->profile->scopes[scope].owner;
            if (form < builder->profile->form_count &&
                builder->profile->forms != NULL)
                return &builder->profile->forms[form].fetchaudio;
            return NULL;
        }
    }
    return &builder->profile->document_fetchaudio;
}


static const vxml_cmeta_data_fetch_policy *
cmeta_data_fetch_policy_for_scopes(
    const cmeta_program_builder *builder,
    const vxml_cmeta_expr_compile_scope *scopes,
    size_t scope_count) {
    size_t index;
    if (builder == NULL || builder->profile == NULL)
        return NULL;
    for (index = 0u; index < scope_count; ++index) {
        const size_t scope = scopes[index].scope_id;
        if (scope < builder->profile->scope_count &&
            builder->profile->scopes[scope].kind ==
                VXML_CMETA_SCOPE_FORM) {
            const size_t form =
                builder->profile->scopes[scope].owner;
            if (form < builder->profile->form_count &&
                builder->profile->forms != NULL)
                return &builder->profile->forms[form].data_fetch;
            return NULL;
        }
    }
    return &builder->profile->document_data_fetch;
}

static bool cmeta_data_request_value_supported(
    const cmeta_data_desc *value) {
    if (!cmeta_data_desc_valid(value))
        return false;
    switch (value->kind) {
    case CMETA_DATA_BOOL:
    case CMETA_DATA_SINT:
    case CMETA_DATA_UINT:
    case CMETA_DATA_STRING:
        return true;
    default:
        return false;
    }
}

static vxml_status cmeta_lower_data_namelist(
    cmeta_program_builder *builder,
    salts_xml_attribute attribute,
    const vxml_cmeta_expr_compile_scope *scopes,
    size_t scope_count,
    size_t *out_first,
    size_t *out_count) {
    cmeta_decoded_value decoded = {0};
    salts_xml_string_view list;
    const salts_xml_location location =
        salts_xml_attribute_location(attribute);
    salts_xml_string_view name;
    size_t cursor = 0u;
    vxml_status status;

    if (builder == NULL || out_first == NULL || out_count == NULL ||
        builder->profile == NULL ||
        builder->profile->max_data_namelist_fields == 0u)
        return VXML_INVALID_ARGUMENT;

    status = cmeta_decode_temporary(
        builder, salts_xml_attribute_value(attribute),
        location, &decoded);
    if (status != VXML_OK) return status;
    list = decoded.view;
    *out_first = builder->location_index;
    *out_count = 0u;

    while (cmeta_namelist_next(list, &cursor, &name)) {
        size_t prior_cursor = 0u;
        size_t prior_count = 0u;
        size_t location_index = VXML_CMETA_NO_INDEX;
        const vxml_cmeta_location_row *row;

        if (*out_count >=
            builder->profile->max_data_namelist_fields) {
            status = cmeta_program_fail(
                builder->diagnostic, VXML_LIMIT_EXCEEDED,
                location,
                "VoiceXML data namelist exceeds configured field count");
            goto done;
        }

        while (prior_count < *out_count) {
            salts_xml_string_view prior;
            if (!cmeta_namelist_next(
                    list, &prior_cursor, &prior)) {
                status = cmeta_program_fail(
                    builder->diagnostic,
                    VXML_INVALID_STRUCTURE,
                    location,
                    "VoiceXML data namelist changed during lowering");
                goto done;
            }
            if (prior.size == name.size &&
                memcmp(prior.data, name.data, name.size) == 0) {
                status = cmeta_program_fail(
                    builder->diagnostic,
                    VXML_INVALID_STRUCTURE,
                    location,
                    "VoiceXML data namelist contains a duplicate name");
                goto done;
            }
            ++prior_count;
        }

        status = cmeta_append_location_view(
            builder, name, location,
            scopes, scope_count,
            false, &location_index);
        if (status != VXML_OK) goto done;
        if (location_index >=
                builder->profile->location_count ||
            builder->profile->locations == NULL) {
            status = VXML_INVALID_STRUCTURE;
            goto done;
        }
        row = &builder->profile->locations[location_index];
        if (!cmeta_data_request_value_supported(row->value)) {
            status = cmeta_program_fail(
                builder->diagnostic,
                VXML_SEMANTIC_ERROR,
                location,
                "VoiceXML data namelist admits bool/integer/string values; float canonicalization is not available in this slice");
            goto done;
        }
        ++*out_count;
    }

    if (*out_count == 0u)
        status = cmeta_program_fail(
            builder->diagnostic,
            VXML_INVALID_STRUCTURE,
            location,
            "VoiceXML data namelist must not be empty");
    else
        status = VXML_OK;

done:
    cmeta_decoded_value_destroy(&decoded);
    return status;
}

static vxml_status cmeta_lower_external_data_request(
    cmeta_program_builder *builder,
    salts_xml_node node,
    vxml_cmeta_external_data_row *row,
    const vxml_cmeta_expr_compile_scope *scopes,
    size_t scope_count) {
    const salts_xml_attribute srcexpr =
        cmeta_attribute(node, "srcexpr");
    const salts_xml_attribute namelist =
        cmeta_attribute(node, "namelist");
    vxml_status status;

    if (builder == NULL || row == NULL ||
        scopes == NULL || scope_count == 0u)
        return VXML_INVALID_ARGUMENT;

    if (srcexpr.impl != NULL) {
        if (row->uri != NULL || row->uri_size != 0u ||
            row->uri_expression != VXML_CMETA_NO_INDEX)
            return cmeta_program_fail(
                builder->diagnostic,
                VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(srcexpr),
                "VoiceXML data srcexpr changed between compiler passes");
        status = cmeta_append_expression(
            builder, srcexpr,
            scopes, scope_count, false,
            &row->uri_expression);
        if (status != VXML_OK) return status;
        if (!cmeta_expression_require_kind(&builder->profile->expressions[
                    row->uri_expression], VXML_CMETA_VALUE_STRING))
            return cmeta_program_fail(
                builder->diagnostic,
                VXML_SEMANTIC_ERROR,
                salts_xml_attribute_location(srcexpr),
                "VoiceXML data srcexpr must produce STRING");
    } else if (row->uri == NULL || row->uri_size == 0u ||
               row->uri_expression != VXML_CMETA_NO_INDEX) {
        return cmeta_program_fail(
            builder->diagnostic,
            VXML_INVALID_STRUCTURE,
            salts_xml_node_location(node),
            "VoiceXML data URI changed between compiler passes");
    }

    if (namelist.impl != NULL) {
        status = cmeta_lower_data_namelist(
            builder, namelist,
            scopes, scope_count,
            &row->first_location,
            &row->location_count);
        if (status != VXML_OK) return status;
    } else {
        row->first_location = VXML_CMETA_NO_INDEX;
        row->location_count = 0u;
    }

    return VXML_OK;
}

static void cmeta_action_init(vxml_cmeta_action_row *action) {
    memset(action, 0, sizeof(*action));
    action->scope = VXML_CMETA_NO_INDEX;
    action->slot = VXML_CMETA_NO_INDEX;
    action->target = VXML_CMETA_NO_INDEX;
    action->expression = VXML_CMETA_NO_INDEX;
    action->first_location = VXML_CMETA_NO_INDEX;
    action->first_branch = VXML_CMETA_NO_INDEX;
    action->data_index = VXML_CMETA_NO_INDEX;
}

static bool cmeta_prior_var_action(
    const cmeta_program_builder *builder, size_t first_action,
    size_t scope, size_t slot) {
    size_t index;
    for (index = first_action; index < builder->action_index; ++index) {
        const vxml_cmeta_action_row *action =
            &builder->profile->actions[index];
        if (action->kind == VXML_CMETA_ACTION_VAR &&
            action->scope == scope && action->slot == slot)
            return true;
    }
    return false;
}

static vxml_status cmeta_lower_namelist(
    cmeta_program_builder *builder, salts_xml_attribute attribute,
    const vxml_cmeta_expr_compile_scope *scopes, size_t scope_count,
    size_t *out_first, size_t *out_count) {
    cmeta_decoded_value decoded = {0};
    salts_xml_string_view list;
    const salts_xml_location location =
        salts_xml_attribute_location(attribute);
    salts_xml_string_view name;
    size_t cursor = 0u;
    vxml_status status = cmeta_decode_temporary(
        builder, salts_xml_attribute_value(attribute), location, &decoded);
    if (status != VXML_OK) return status;
    list = decoded.view;
    *out_first = builder->location_index;
    *out_count = 0u;
    while (cmeta_namelist_next(list, &cursor, &name)) {
        size_t ignored_location;
        status = cmeta_append_location_view(
            builder, name, location, scopes, scope_count,
            false, &ignored_location);
        if (status != VXML_OK) goto done;
        ++*out_count;
    }
    if (*out_count == 0u)
        status = cmeta_program_fail(
            builder->diagnostic, VXML_INVALID_STRUCTURE, location,
            "VoiceXML namelist must contain at least one name");
done:
    cmeta_decoded_value_destroy(&decoded);
    return status;
}

static vxml_status cmeta_lower_executable(
    cmeta_program_builder *builder, salts_xml_node node,
    size_t execution_scope,
    const vxml_cmeta_expr_compile_scope *scopes,
    size_t scope_count,
    size_t first_action, size_t conditional_depth);

static const vxml_cmeta_field_row *cmeta_form_field_by_name(
    const vxml_cmeta_program_data *program,
    const vxml_cmeta_form_row *form,
    salts_xml_string_view name,
    size_t *out_field_index) {
    size_t offset;
    if (program == NULL || form == NULL ||
        !range_valid(form->first_field, form->field_count,
                     program->field_count) ||
        (form->field_count != 0u && program->fields == NULL))
        return NULL;
    for (offset = 0u; offset < form->field_count; ++offset) {
        const size_t index = form->first_field + offset;
        const vxml_cmeta_field_row *field =
            &program->fields[index];
        if (field->name != NULL &&
            field->name_size == name.size &&
            memcmp(field->name, name.data, name.size) == 0) {
            if (out_field_index != NULL) *out_field_index = index;
            return field;
        }
    }
    return NULL;
}


static const vxml_cmeta_record_row *cmeta_form_record_by_name(
    const vxml_cmeta_program_data *program,
    const vxml_cmeta_form_row *form,
    salts_xml_string_view name,
    size_t *out_record_index) {
    size_t offset;
    if (program == NULL || form == NULL ||
        !range_valid(
            form->first_record, form->record_count,
            program->record_count) ||
        (form->record_count != 0u &&
         program->records == NULL))
        return NULL;
    for (offset = 0u; offset < form->record_count; ++offset) {
        const size_t index = form->first_record + offset;
        const vxml_cmeta_record_row *record =
            &program->records[index];
        if (record->name != NULL &&
            record->name_size == name.size &&
            memcmp(record->name, name.data, name.size) == 0) {
            if (out_record_index != NULL)
                *out_record_index = index;
            return record;
        }
    }
    return NULL;
}

static vxml_status cmeta_submit_recording_shadow_token(
    cmeta_program_builder *builder,
    salts_xml_string_view name,
    const vxml_cmeta_expr_compile_scope *scopes,
    size_t scope_count,
    salts_xml_location location,
    bool *out_recording) {
    static const char application_owner[] =
        "application.lastresult";
    salts_xml_string_view owner = {0};
    size_t form_index;
    if (out_recording != NULL) *out_recording = false;
    if (builder == NULL || scopes == NULL ||
        scope_count == 0u || out_recording == NULL)
        return VXML_INVALID_ARGUMENT;
    if (!cmeta_shadow_property(
            name, "recording", &owner))
        return VXML_OK;
    if (owner.size == sizeof(application_owner) - 1u &&
        memcmp(
            owner.data, application_owner,
            sizeof(application_owner) - 1u) == 0) {
        *out_recording = true;
        return VXML_OK;
    }
    if (!cmeta_ascii_ncname(owner))
        return cmeta_program_fail(
            builder->diagnostic, VXML_SEMANTIC_ERROR,
            location,
            "VoiceXML submit recording shadow owner must be application.lastresult or a field NCName");
    form_index = cmeta_expression_form_from_scopes(
        builder->profile, scopes, scope_count);
    if (form_index == VXML_CMETA_NO_INDEX ||
        form_index >= builder->profile->form_count ||
        builder->profile->forms == NULL)
        return cmeta_program_fail(
            builder->diagnostic, VXML_SEMANTIC_ERROR,
            location,
            "VoiceXML submit field recording shadow requires form scope");
    if (cmeta_form_field_by_name(
            builder->profile,
            &builder->profile->forms[form_index],
            owner, NULL) == NULL)
        return cmeta_program_fail(
            builder->diagnostic, VXML_SEMANTIC_ERROR,
            location,
            "VoiceXML submit recording shadow field does not exist in the active form");
    *out_recording = true;
    return VXML_OK;
}

static vxml_status cmeta_append_submit_recording_location(
    cmeta_program_builder *builder,
    salts_xml_string_view name,
    salts_xml_location location,
    size_t *out_location) {
    vxml_cmeta_location_row *row;
    if (builder == NULL || out_location == NULL ||
        builder->location_index >=
            builder->profile->location_count ||
        builder->profile->locations == NULL)
        return VXML_INVALID_ARGUMENT;
    row = &builder->profile->locations[
        builder->location_index];
    memset(row, 0, sizeof(*row));
    row->location = location;
    row->first_candidate = builder->candidate_index;
    row->name = cmeta_retain_view(builder, name);
    row->name_size = name.size;
    if (row->name == NULL)
        return cmeta_program_fail(
            builder->diagnostic, VXML_LIMIT_EXCEEDED,
            location,
            "VoiceXML retained submit recording name storage overflow");
    *out_location = builder->location_index++;
    return VXML_OK;
}

static vxml_status cmeta_lower_submit_namelist(
    cmeta_program_builder *builder,
    salts_xml_attribute attribute,
    const vxml_cmeta_expr_compile_scope *scopes,
    size_t scope_count,
    bool multipart,
    size_t *out_first,
    size_t *out_count,
    size_t *out_recording_count) {
    cmeta_decoded_value decoded = {0};
    salts_xml_string_view list;
    const salts_xml_location location =
        salts_xml_attribute_location(attribute);
    salts_xml_string_view name;
    size_t cursor = 0u;
    size_t scalar_count = 0u;
    size_t recording_count = 0u;
    vxml_status status =
        cmeta_decode_temporary(
            builder,
            salts_xml_attribute_value(attribute),
            location, &decoded);
    if (status != VXML_OK) return status;
    list = decoded.view;
    *out_first = builder->location_index;
    *out_count = 0u;
    *out_recording_count = 0u;

    while (cmeta_namelist_next(
               list, &cursor, &name)) {
        size_t prior_cursor = 0u;
        size_t prior_count = 0u;
        bool shadow_recording = false;
        bool record_item = false;
        size_t ignored_location = VXML_CMETA_NO_INDEX;
        const size_t form_index =
            cmeta_expression_form_from_scopes(
                builder->profile,
                scopes, scope_count);

        while (prior_count < *out_count) {
            salts_xml_string_view prior;
            if (!cmeta_namelist_next(
                    list, &prior_cursor, &prior)) {
                status = cmeta_program_fail(
                    builder->diagnostic,
                    VXML_INVALID_STRUCTURE,
                    location,
                    "VoiceXML submit namelist changed during lowering");
                goto done;
            }
            if (prior.size == name.size &&
                memcmp(prior.data, name.data, name.size) == 0) {
                status = cmeta_program_fail(
                    builder->diagnostic,
                    VXML_INVALID_STRUCTURE,
                    location,
                    "VoiceXML submit namelist contains a duplicate name");
                goto done;
            }
            ++prior_count;
        }

        status = cmeta_submit_recording_shadow_token(
            builder, name,
            scopes, scope_count,
            location, &shadow_recording);
        if (status != VXML_OK) goto done;

        if (!shadow_recording &&
            form_index != VXML_CMETA_NO_INDEX &&
            form_index < builder->profile->form_count &&
            builder->profile->forms != NULL)
            record_item =
                cmeta_form_record_by_name(
                    builder->profile,
                    &builder->profile->forms[form_index],
                    name, NULL) != NULL;

        if (shadow_recording || record_item) {
            if (!multipart ||
                !cmeta_submit_multipart_options_valid(
                    builder->options)) {
                status = cmeta_program_fail(
                    builder->diagnostic,
                    VXML_UNSUPPORTED_FEATURE,
                    location,
                    "VoiceXML recording submit values require multipart/form-data");
                goto done;
            }
            if (name.size >
                    builder->options
                        ->max_submit_recording_name_bytes ||
                recording_count >=
                    builder->options->max_submit_recordings) {
                status = cmeta_program_fail(
                    builder->diagnostic,
                    VXML_LIMIT_EXCEEDED,
                    location,
                    "VoiceXML submit recording selection exceeds configured bounds");
                goto done;
            }
            status = cmeta_append_submit_recording_location(
                builder, name, location,
                &ignored_location);
            if (status != VXML_OK) goto done;
            ++recording_count;
        } else {
            status = cmeta_append_location_view(
                builder, name, location,
                scopes, scope_count,
                false, &ignored_location);
            if (status != VXML_OK) goto done;
            if (ignored_location >=
                    builder->profile->location_count ||
                builder->profile->locations == NULL) {
                status = VXML_INVALID_STRUCTURE;
                goto done;
            }
            /*
             * Keep #258 semantics: reflected scalar type is resolved at
             * compile time, but bool/integer/string admission happens from
             * the staged runtime value immediately before submit publication.
             */
            ++scalar_count;
        }
        ++*out_count;
    }

    if (*out_count == 0u) {
        status = cmeta_program_fail(
            builder->diagnostic,
            VXML_INVALID_STRUCTURE,
            location,
            "VoiceXML submit namelist must not be empty");
        goto done;
    }
    if (scalar_count >
            builder->options->max_submit_fields ||
        (multipart &&
         *out_count >
             builder->options->max_submit_parts)) {
        status = cmeta_program_fail(
            builder->diagnostic,
            VXML_LIMIT_EXCEEDED,
            location,
            "VoiceXML submit namelist exceeds scalar/part bounds");
        goto done;
    }
    if (multipart && recording_count == 0u) {
        status = cmeta_program_fail(
            builder->diagnostic,
            VXML_INVALID_STRUCTURE,
            location,
            "VoiceXML multipart submit requires at least one recording selection");
        goto done;
    }
    if (!multipart && recording_count != 0u) {
        status = cmeta_program_fail(
            builder->diagnostic,
            VXML_INVALID_STRUCTURE,
            location,
            "VoiceXML recording selection requires multipart/form-data");
        goto done;
    }
    *out_recording_count = recording_count;
    status = VXML_OK;

done:
    cmeta_decoded_value_destroy(&decoded);
    return status;
}

static const vxml_cmeta_subdialog_row *cmeta_form_subdialog_by_name(
    const vxml_cmeta_program_data *program,
    const vxml_cmeta_form_row *form,
    salts_xml_string_view name,
    size_t *out_subdialog_index) {
    size_t offset;
    if (program == NULL || form == NULL ||
        !range_valid(
            form->first_subdialog, form->subdialog_count,
            program->subdialog_count) ||
        (form->subdialog_count != 0u && program->subdialogs == NULL))
        return NULL;
    for (offset = 0u; offset < form->subdialog_count; ++offset) {
        const size_t index = form->first_subdialog + offset;
        const vxml_cmeta_subdialog_row *subdialog =
            &program->subdialogs[index];
        if (subdialog->name != NULL &&
            subdialog->name_size == name.size &&
            memcmp(subdialog->name, name.data, name.size) == 0) {
            if (out_subdialog_index != NULL)
                *out_subdialog_index = index;
            return subdialog;
        }
    }
    return NULL;
}

static const vxml_cmeta_transfer_row *cmeta_form_transfer_by_name(
    const vxml_cmeta_program_data *program,
    const vxml_cmeta_form_row *form,
    salts_xml_string_view name,
    size_t *out_transfer_index) {
    size_t offset;
    if (program == NULL || form == NULL ||
        !range_valid(
            form->first_transfer, form->transfer_count,
            program->transfer_count) ||
        (form->transfer_count != 0u && program->transfers == NULL))
        return NULL;
    for (offset = 0u; offset < form->transfer_count; ++offset) {
        const size_t index = form->first_transfer + offset;
        const vxml_cmeta_transfer_row *transfer =
            &program->transfers[index];
        if (transfer->name != NULL &&
            transfer->name_size == name.size &&
            memcmp(transfer->name, name.data, name.size) == 0) {
            if (out_transfer_index != NULL)
                *out_transfer_index = index;
            return transfer;
        }
    }
    return NULL;
}

static vxml_status cmeta_append_filled_transfer_target(
    cmeta_program_builder *builder,
    vxml_cmeta_filled_row *row,
    size_t transfer_index,
    salts_xml_location location) {
    size_t index;
    if (builder->filled_transfer_target_index >=
        builder->profile->filled_transfer_target_count)
        return cmeta_program_fail(
            builder->diagnostic, VXML_LIMIT_EXCEEDED, location,
            "VoiceXML filled transfer target rows changed between passes");
    for (index = 0u; index < row->transfer_target_count; ++index) {
        if (builder->profile->filled_transfer_targets[
                row->first_transfer_target + index] == transfer_index)
            return cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE, location,
                "VoiceXML filled namelist contains a duplicate transfer");
    }
    builder->profile->filled_transfer_targets[
        builder->filled_transfer_target_index++] = transfer_index;
    ++row->transfer_target_count;
    return VXML_OK;
}

static vxml_status cmeta_append_filled_target(
    cmeta_program_builder *builder,
    vxml_cmeta_filled_row *row,
    size_t root_field,
    salts_xml_location location) {
    size_t index;
    if (builder->filled_target_index >=
        builder->profile->filled_root_field_count)
        return cmeta_program_fail(
            builder->diagnostic, VXML_LIMIT_EXCEEDED, location,
            "VoiceXML filled target rows changed between passes");
    for (index = 0u; index < row->target_count; ++index) {
        if (builder->profile->filled_root_fields[
                row->first_target + index] == root_field)
            return cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE, location,
                "VoiceXML filled namelist contains a duplicate field");
    }
    builder->profile->filled_root_fields[
        builder->filled_target_index++] = root_field;
    ++row->target_count;
    return VXML_OK;
}

static vxml_status cmeta_lower_filled_targets(
    cmeta_program_builder *builder,
    salts_xml_node node,
    const vxml_cmeta_form_row *form,
    vxml_cmeta_filled_row *row) {
    const salts_xml_attribute namelist =
        cmeta_attribute(node, "namelist");
    vxml_status status = VXML_OK;
    row->first_target = builder->filled_target_index;
    row->target_count = 0u;
    row->first_transfer_target =
        builder->filled_transfer_target_index;
    row->transfer_target_count = 0u;
    if (namelist.impl == NULL) {
        size_t offset;
        for (offset = 0u; offset < form->field_count; ++offset) {
            const vxml_cmeta_field_row *field =
                &builder->profile->fields[
                    form->first_field + offset];
            status = cmeta_append_filled_target(
                builder, row, field->root_field,
                salts_xml_node_location(node));
            if (status != VXML_OK) return status;
        }
        for (offset = 0u; offset < form->subdialog_count; ++offset) {
            const vxml_cmeta_subdialog_row *subdialog =
                &builder->profile->subdialogs[
                    form->first_subdialog + offset];
            status = cmeta_append_filled_target(
                builder, row, subdialog->root_field,
                salts_xml_node_location(node));
            if (status != VXML_OK) return status;
        }
        for (offset = 0u; offset < form->transfer_count; ++offset) {
            status = cmeta_append_filled_transfer_target(
                builder, row, form->first_transfer + offset,
                salts_xml_node_location(node));
            if (status != VXML_OK) return status;
        }
        return row->target_count != 0u ||
                row->transfer_target_count != 0u
            ? VXML_OK
            : cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_node_location(node),
                "VoiceXML filled has no result-bearing form items");
    }

    {
        cmeta_decoded_value decoded = {0};
        salts_xml_string_view list;
        salts_xml_string_view name;
        size_t cursor = 0u;
        status = cmeta_decode_temporary(
            builder, salts_xml_attribute_value(namelist),
            salts_xml_attribute_location(namelist), &decoded);
        if (status != VXML_OK) return status;
        list = decoded.view;
        while (cmeta_namelist_next(list, &cursor, &name)) {
            const vxml_cmeta_field_row *field;
            const vxml_cmeta_subdialog_row *subdialog;
            const vxml_cmeta_transfer_row *transfer;
            size_t transfer_index = VXML_CMETA_NO_INDEX;
            size_t root_field;
            if (!cmeta_is_ncname(name)) {
                status = cmeta_program_fail(
                    builder->diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_attribute_location(namelist),
                    "VoiceXML filled namelist requires form-item NCNames");
                break;
            }
            field = cmeta_form_field_by_name(
                builder->profile, form, name, NULL);
            subdialog = field == NULL
                ? cmeta_form_subdialog_by_name(
                    builder->profile, form, name, NULL)
                : NULL;
            transfer = field == NULL && subdialog == NULL
                ? cmeta_form_transfer_by_name(
                    builder->profile, form, name, &transfer_index)
                : NULL;
            if (field == NULL && subdialog == NULL &&
                transfer == NULL) {
                status = cmeta_program_fail(
                    builder->diagnostic, VXML_SEMANTIC_ERROR,
                    salts_xml_attribute_location(namelist),
                    "VoiceXML filled namelist references an unknown result-bearing form item");
                break;
            }
            if (transfer != NULL)
                status = cmeta_append_filled_transfer_target(
                    builder, row, transfer_index,
                    salts_xml_attribute_location(namelist));
            else {
                root_field = field != NULL
                    ? field->root_field : subdialog->root_field;
                status = cmeta_append_filled_target(
                    builder, row, root_field,
                    salts_xml_attribute_location(namelist));
            }
            if (status != VXML_OK) break;
        }
        cmeta_decoded_value_destroy(&decoded);
    }
    if (status == VXML_OK &&
        row->target_count == 0u &&
        row->transfer_target_count == 0u)
        status = cmeta_program_fail(
            builder->diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_attribute_location(namelist),
            "VoiceXML filled namelist must not be empty");
    return status;
}

static vxml_status cmeta_lower_filled_actions(
    cmeta_program_builder *builder,
    salts_xml_node node,
    const vxml_cmeta_form_row *form,
    vxml_cmeta_filled_row *row) {
    const vxml_cmeta_expr_compile_scope scopes[2] = {
        {form->scope,
         &builder->profile->scopes[form->scope].schema},
        {builder->profile->document_scope,
         &builder->profile->scopes[
             builder->profile->document_scope].schema}};
    size_t index;
    vxml_status status;
    if (row->mode != VXML_CMETA_FILLED_FIELD) {
        status = cmeta_lower_filled_targets(
            builder, node, form, row);
        if (status != VXML_OK) return status;
    }
    row->first_action = builder->action_index;
    for (index = 0u; index < salts_xml_node_child_count(node); ++index) {
        const salts_xml_node child =
            salts_xml_node_child_at(node, index);
        if (cmeta_node_ignorable(child)) continue;
        status = cmeta_lower_executable(
            builder, child, form->scope,
            scopes, 2u, row->first_action, 0u);
        if (status != VXML_OK) return status;
    }
    row->action_end = builder->action_index;
    return VXML_OK;
}

static vxml_status cmeta_retain_event_attribute(
    cmeta_program_builder *builder,
    salts_xml_attribute attribute,
    const char **out_event,
    size_t *out_size) {
    cmeta_decoded_value decoded = {0};
    vxml_status status;
    if (!cmeta_event_options_valid(builder->options) ||
        attribute.impl == NULL || out_event == NULL || out_size == NULL)
        return cmeta_program_fail(
            builder->diagnostic, VXML_INVALID_CONTRACT,
            attribute.impl != NULL
                ? salts_xml_attribute_location(attribute)
                : (salts_xml_location){0},
            "VoiceXML Event requires enabled Event limits");
    status = cmeta_decode_temporary(
        builder, salts_xml_attribute_value(attribute),
        salts_xml_attribute_location(attribute), &decoded);
    if (status != VXML_OK) return status;
    if (decoded.view.size == 0u ||
        decoded.view.size > builder->options->max_event_name_bytes ||
        !vxml_cmeta_event_token_valid(
            decoded.view.data, decoded.view.size)) {
        cmeta_decoded_value_destroy(&decoded);
        return cmeta_program_fail(
            builder->diagnostic,
            decoded.view.size > builder->options->max_event_name_bytes
                ? VXML_LIMIT_EXCEEDED : VXML_INVALID_STRUCTURE,
            salts_xml_attribute_location(attribute),
            "VoiceXML Event name is invalid");
    }
    cmeta_decoded_value_destroy(&decoded);
    return cmeta_retain_decoded_view(
        builder, salts_xml_attribute_value(attribute),
        salts_xml_attribute_location(attribute),
        out_event, out_size);
}

static vxml_status cmeta_lower_simple_action(
    cmeta_program_builder *builder, salts_xml_node node,
    size_t execution_scope,
    const vxml_cmeta_expr_compile_scope *scopes,
    size_t scope_count,
    size_t first_action) {
    vxml_cmeta_action_row *action;
    vxml_status status;
    if (builder->action_index >= builder->profile->action_count)
        return cmeta_program_fail(
            builder->diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_node_location(node),
            "VoiceXML action count changed between passes");
    action = &builder->profile->actions[builder->action_index];
    cmeta_action_init(action);
    action->location = salts_xml_node_location(node);
    if (cmeta_node_named(node, "script")) {
        action->kind = VXML_CMETA_ACTION_SCRIPT;
        status = cmeta_append_script(builder, node, &action->expression);
        if (status != VXML_OK) return status;
    } else if (cmeta_node_named(node, "data")) {
        const salts_xml_attribute name_attribute =
            cmeta_attribute(node, "name");
        const vxml_cmeta_data_fetch_policy *inherited =
            cmeta_data_fetch_policy_for_scopes(
                builder, scopes, scope_count);
        cmeta_decoded_value decoded_name = {0};
        const cmeta_scope_slot *slot;
        size_t slot_index = VXML_CMETA_NO_INDEX;
        size_t data_index;
        vxml_cmeta_external_data_row *row;

        if (inherited == NULL ||
            execution_scope >= builder->profile->scope_count ||
            name_attribute.impl == NULL ||
            builder->external_data_index >=
                builder->profile->external_data_count ||
            builder->profile->external_data == NULL)
            return cmeta_program_fail(
                builder->diagnostic,
                VXML_INVALID_STRUCTURE,
                salts_xml_node_location(node),
                "VoiceXML executable data rows changed between compiler passes");

        status = cmeta_decode_temporary(
            builder,
            salts_xml_attribute_value(name_attribute),
            salts_xml_attribute_location(name_attribute),
            &decoded_name);
        if (status != VXML_OK) return status;
        slot = cmeta_scope_find(
            &builder->profile->scopes[
                execution_scope].schema,
            decoded_name.view.data,
            decoded_name.view.size,
            &slot_index);
        if (slot == NULL) {
            cmeta_decoded_value_destroy(&decoded_name);
            return cmeta_program_fail(
                builder->diagnostic,
                VXML_INVALID_STRUCTURE,
                salts_xml_attribute_location(name_attribute),
                "VoiceXML executable data destination changed between passes");
        }
        cmeta_decoded_value_destroy(&decoded_name);

        data_index = builder->external_data_index++;
        row = &builder->profile->external_data[data_index];
        status = cmeta_compile_external_data(
            builder, (salts_xml_node){0}, node,
            inherited,
            VXML_CMETA_DATA_DESTINATION_SCOPE,
            execution_scope, slot_index,
            false, row);
        if (status != VXML_OK) return status;
        status = cmeta_lower_external_data_request(
            builder, node, row, scopes, scope_count);
        if (status != VXML_OK) return status;

        action->kind = VXML_CMETA_ACTION_DATA;
        action->data_index = data_index;
    } else if (cmeta_node_named(node, "var")) {
        const salts_xml_attribute name_attribute = cmeta_attribute(node, "name");
        const salts_xml_attribute expression = cmeta_attribute(node, "expr");
        cmeta_decoded_value decoded_name = {0};
        const cmeta_scope_slot *slot;
        size_t slot_index = VXML_CMETA_NO_INDEX;
        status = cmeta_decode_temporary(
            builder, salts_xml_attribute_value(name_attribute),
            salts_xml_attribute_location(name_attribute), &decoded_name);
        if (status != VXML_OK) return status;
        slot = cmeta_scope_find(
            &builder->profile->scopes[execution_scope].schema,
            decoded_name.view.data, decoded_name.view.size, &slot_index);
        if (slot == NULL) {
            cmeta_decoded_value_destroy(&decoded_name);
            return cmeta_program_fail(
                builder->diagnostic, VXML_INVALID_STRUCTURE,
                salts_xml_node_location(node),
                "VoiceXML executable declaration changed between passes");
        }
        if (cmeta_prior_var_action(
                builder, first_action, execution_scope, slot_index)) {
            action->kind = VXML_CMETA_ACTION_ASSIGN;
            action->scope = execution_scope;
            action->slot = slot_index;
            status = cmeta_append_location(
                builder, name_attribute, scopes, scope_count, &action->target);
            if (status != VXML_OK) {
                cmeta_decoded_value_destroy(&decoded_name);
                return status;
            }
        } else {
            action->kind = VXML_CMETA_ACTION_VAR;
            action->scope = execution_scope;
            action->slot = slot_index;
        }
        if (expression.impl != NULL) {
            status = cmeta_append_expression(
                builder, expression, scopes, scope_count, false,
                &action->expression);
            if (status != VXML_OK) {
                cmeta_decoded_value_destroy(&decoded_name);
                return status;
            }
            if (!cmeta_value_compatible(
                    slot->value,
                    &builder->profile->expressions[
                            action->expression])) {
                cmeta_decoded_value_destroy(&decoded_name);
                return cmeta_program_fail(
                    builder->diagnostic, VXML_SEMANTIC_ERROR,
                    salts_xml_attribute_location(expression),
                    "VoiceXML executable var expression has an incompatible type");
            }
        }
        cmeta_decoded_value_destroy(&decoded_name);
    } else if (cmeta_node_named(node, "assign")) {
            const salts_xml_attribute name_attribute =
                cmeta_attribute(node, "name");
            const salts_xml_attribute expression =
                cmeta_attribute(node, "expr");
            action->kind = VXML_CMETA_ACTION_ASSIGN;
            if (name_attribute.impl == NULL || expression.impl == NULL)
                return cmeta_program_fail(
                    builder->diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(node),
                    "VoiceXML assign requires name and expr");
            status = cmeta_append_location(
                builder, name_attribute, scopes, scope_count, &action->target);
            if (status != VXML_OK) return status;
            status = cmeta_append_expression(
                builder, expression, scopes, scope_count, false,
                &action->expression);
            if (status != VXML_OK) return status;
            if (!cmeta_value_compatible(
                    builder->profile->locations[action->target].value,
                    &builder->profile->expressions[
                            action->expression]))
                return cmeta_program_fail(
                    builder->diagnostic, VXML_SEMANTIC_ERROR,
                    salts_xml_attribute_location(expression),
                    "VoiceXML assignment expression has an incompatible type");
    } else if (cmeta_node_named(node, "clear")) {
            const salts_xml_attribute namelist =
                cmeta_attribute(node, "namelist");
            action->kind = VXML_CMETA_ACTION_CLEAR;
            action->clear_all_form_items = namelist.impl == NULL;
            if (namelist.impl != NULL) {
                status = cmeta_lower_namelist(
                    builder, namelist, scopes, scope_count,
                    &action->first_location, &action->location_count);
                if (status != VXML_OK) return status;
            }
    } else if (cmeta_node_named(node, "goto")) {
            const salts_xml_attribute next =
                cmeta_attribute(node, "next");
            const salts_xml_attribute fetchaudio =
                cmeta_attribute(node, "fetchaudio");
            const vxml_cmeta_fetchaudio_policy *inherited =
                cmeta_fetchaudio_policy_for_scopes(
                    builder, scopes, scope_count);
            action->kind = VXML_CMETA_ACTION_GOTO;
            if (next.impl == NULL || inherited == NULL)
                return cmeta_program_fail(
                    builder->diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(node),
                    "VoiceXML goto target/policy changed between compiler passes");
            status = cmeta_retain_decoded_view(
                builder, salts_xml_attribute_value(next),
                salts_xml_attribute_location(next),
                &action->navigation_uri,
                &action->navigation_uri_size);
            if (status != VXML_OK) return status;
            if (action->navigation_uri_size == 0u)
                return cmeta_program_fail(
                    builder->diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_attribute_location(next),
                    "VoiceXML goto next disappeared between compiler passes");
            action->fetchaudio = *inherited;
            if (action->navigation_uri[0] == '#') {
                action->fetchaudio =
                    (vxml_cmeta_fetchaudio_policy){0};
            } else if (fetchaudio.impl != NULL) {
                status = cmeta_retain_decoded_view(
                    builder,
                    salts_xml_attribute_value(fetchaudio),
                    salts_xml_attribute_location(fetchaudio),
                    &action->fetchaudio.uri,
                    &action->fetchaudio.uri_size);
                if (status != VXML_OK) return status;
                if (action->fetchaudio.uri_size == 0u)
                    return cmeta_program_fail(
                        builder->diagnostic,
                        VXML_INVALID_STRUCTURE,
                        salts_xml_attribute_location(fetchaudio),
                        "VoiceXML goto fetchaudio disappeared between compiler passes");
            }
    } else if (cmeta_node_named(node, "submit")) {
            const salts_xml_attribute next =
                cmeta_attribute(node, "next");
            const salts_xml_attribute method =
                cmeta_attribute(node, "method");
            const salts_xml_attribute namelist =
                cmeta_attribute(node, "namelist");
            const salts_xml_attribute enctype =
                cmeta_attribute(node, "enctype");
            const salts_xml_attribute fetchtimeout =
                cmeta_attribute(node, "fetchtimeout");
            const salts_xml_attribute fetchaudio =
                cmeta_attribute(node, "fetchaudio");
            const bool multipart =
                enctype.impl != NULL &&
                cmeta_decoded_equal(
                    salts_xml_attribute_value(enctype),
                    "multipart/form-data");
            bool has_timeout = false;
            uint64_t timeout_us = UINT64_C(0);
            action->kind = VXML_CMETA_ACTION_SUBMIT;
            action->submit_method = VXML_SUBMIT_METHOD_GET;
            action->submit_enctype =
                VXML_SUBMIT_ENCTYPE_URLENCODED;
            if (cmeta_submit_multipart_options_valid(
                    builder->options)) {
                const vxml_cmeta_fetchaudio_policy *inherited =
                    cmeta_fetchaudio_policy_for_scopes(
                        builder, scopes, scope_count);
                if (inherited == NULL)
                    return cmeta_program_fail(
                        builder->diagnostic,
                        VXML_INVALID_STRUCTURE,
                        salts_xml_node_location(node),
                        "VoiceXML submit fetchaudio scope changed between compiler passes");
                action->fetchaudio = *inherited;
                if (action->fetchaudio.uri_size >
                    builder->options
                        ->max_submit_fetchaudio_uri_bytes)
                    return cmeta_program_fail(
                        builder->diagnostic,
                        VXML_LIMIT_EXCEEDED,
                        salts_xml_node_location(node),
                        "VoiceXML inherited submit fetchaudio exceeds configured URI bound");
            }
            if (!cmeta_submit_options_valid(
                    builder->options) ||
                next.impl == NULL)
                return cmeta_program_fail(
                    builder->diagnostic,
                    VXML_INVALID_CONTRACT,
                    salts_xml_node_location(node),
                    "VoiceXML typed submit bounds/target changed between compiler passes");
            if ((multipart ||
                 fetchtimeout.impl != NULL ||
                 fetchaudio.impl != NULL) &&
                !cmeta_submit_multipart_options_valid(
                    builder->options))
                return cmeta_program_fail(
                    builder->diagnostic,
                    VXML_INVALID_CONTRACT,
                    salts_xml_node_location(node),
                    "VoiceXML multipart/policy submit bounds changed between compiler passes");
            status = cmeta_retain_decoded_view(
                builder,
                salts_xml_attribute_value(next),
                salts_xml_attribute_location(next),
                &action->navigation_uri,
                &action->navigation_uri_size);
            if (status != VXML_OK) return status;
            if (action->navigation_uri_size == 0u ||
                action->navigation_uri_size >
                    builder->options->max_submit_uri_bytes)
                return cmeta_program_fail(
                    builder->diagnostic,
                    action->navigation_uri_size >
                            builder->options->max_submit_uri_bytes
                        ? VXML_LIMIT_EXCEEDED
                        : VXML_INVALID_STRUCTURE,
                    salts_xml_attribute_location(next),
                    "VoiceXML submit next changed between compiler passes");
            if (method.impl != NULL) {
                if (cmeta_decoded_equal(
                        salts_xml_attribute_value(method),
                        "post"))
                    action->submit_method =
                        VXML_SUBMIT_METHOD_POST;
                else if (!cmeta_decoded_equal(
                             salts_xml_attribute_value(method),
                             "get"))
                    return cmeta_program_fail(
                        builder->diagnostic,
                        VXML_INVALID_STRUCTURE,
                        salts_xml_attribute_location(method),
                        "VoiceXML submit method changed between compiler passes");
            }
            if (enctype.impl != NULL) {
                if (action->submit_method !=
                    VXML_SUBMIT_METHOD_POST)
                    return cmeta_program_fail(
                        builder->diagnostic,
                        VXML_INVALID_STRUCTURE,
                        salts_xml_attribute_location(enctype),
                        "VoiceXML submit enctype requires POST");
                if (multipart)
                    action->submit_enctype =
                        VXML_SUBMIT_ENCTYPE_MULTIPART_FORM_DATA;
                else if (!cmeta_decoded_equal(
                             salts_xml_attribute_value(enctype),
                             "application/x-www-form-urlencoded"))
                    return cmeta_program_fail(
                        builder->diagnostic,
                        VXML_INVALID_STRUCTURE,
                        salts_xml_attribute_location(enctype),
                        "VoiceXML submit enctype changed between compiler passes");
            }
            if (fetchtimeout.impl != NULL) {
                status = cmeta_parse_prompt_timeout(
                    fetchtimeout,
                    &has_timeout, &timeout_us,
                    builder->diagnostic);
                if (status != VXML_OK) return status;
                if (!has_timeout ||
                    timeout_us >
                        builder->options
                            ->max_submit_timeout_us)
                    return cmeta_program_fail(
                        builder->diagnostic,
                        timeout_us >
                                builder->options
                                    ->max_submit_timeout_us
                            ? VXML_LIMIT_EXCEEDED
                            : VXML_INVALID_STRUCTURE,
                        salts_xml_attribute_location(
                            fetchtimeout),
                        "VoiceXML submit timeout changed between compiler passes");
                action->submit_has_timeout = true;
                action->submit_timeout_us = timeout_us;
            }
            if (fetchaudio.impl != NULL) {
                status = cmeta_retain_decoded_view(
                    builder,
                    salts_xml_attribute_value(fetchaudio),
                    salts_xml_attribute_location(fetchaudio),
                    &action->fetchaudio.uri,
                    &action->fetchaudio.uri_size);
                if (status != VXML_OK) return status;
                if (action->fetchaudio.uri_size == 0u ||
                    action->fetchaudio.uri_size >
                        builder->options
                            ->max_submit_fetchaudio_uri_bytes)
                    return cmeta_program_fail(
                        builder->diagnostic,
                        action->fetchaudio.uri_size >
                                builder->options
                                    ->max_submit_fetchaudio_uri_bytes
                            ? VXML_LIMIT_EXCEEDED
                            : VXML_INVALID_STRUCTURE,
                        salts_xml_attribute_location(fetchaudio),
                        "VoiceXML submit fetchaudio changed between compiler passes");
            }
            if (namelist.impl != NULL) {
                status = cmeta_lower_submit_namelist(
                    builder, namelist,
                    scopes, scope_count,
                    multipart,
                    &action->first_location,
                    &action->location_count,
                    &action->submit_recording_count);
                if (status != VXML_OK) return status;
                action->submit_part_count =
                    multipart ? action->location_count : 0u;
            } else {
                action->first_location =
                    VXML_CMETA_NO_INDEX;
                action->location_count = 0u;
                action->submit_recording_count = 0u;
                action->submit_part_count = 0u;
                if (multipart)
                    return cmeta_program_fail(
                        builder->diagnostic,
                        VXML_INVALID_STRUCTURE,
                        salts_xml_node_location(node),
                        "VoiceXML multipart submit requires a recording namelist");
            }
    } else if (cmeta_node_named(node, "exit")) {
            const salts_xml_attribute expression =
                cmeta_attribute(node, "expr");
            const salts_xml_attribute namelist =
                cmeta_attribute(node, "namelist");
            action->kind = VXML_CMETA_ACTION_EXIT;
            if (expression.impl != NULL && namelist.impl != NULL)
                return cmeta_program_fail(
                    builder->diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(node),
                    "error.badfetch: exit expr and namelist are mutually exclusive");
            action->exit_kind = expression.impl != NULL
                ? VXML_CMETA_EXIT_EXPRESSION
                : namelist.impl != NULL
                    ? VXML_CMETA_EXIT_NAMELIST : VXML_CMETA_EXIT_EMPTY;
            if (expression.impl != NULL) {
                status = cmeta_append_expression(
                    builder, expression, scopes, scope_count, false,
                    &action->expression);
                if (status != VXML_OK) return status;
            }
            if (namelist.impl != NULL) {
                status = cmeta_lower_namelist(
                    builder, namelist, scopes, scope_count,
                    &action->first_location, &action->location_count);
                if (status != VXML_OK) return status;
            }
            if (builder->generic_action_index >= builder->impl->action_count)
                return cmeta_program_fail(
                    builder->diagnostic, VXML_LIMIT_EXCEEDED,
                    action->location,
                    "VoiceXML exit count changed between passes");
            builder->impl->actions[builder->generic_action_index++].kind =
                VXML_ACTION_EXIT;
    } else if (cmeta_node_named(node, "return")) {
            const salts_xml_attribute event =
                cmeta_attribute(node, "event");
            const salts_xml_attribute namelist =
                cmeta_attribute(node, "namelist");
            action->kind = VXML_CMETA_ACTION_RETURN;
            action->exit_kind = namelist.impl != NULL
                ? VXML_CMETA_EXIT_NAMELIST : VXML_CMETA_EXIT_EMPTY;
            if (event.impl != NULL) {
                status = cmeta_retain_event_attribute(
                    builder, event,
                    &action->event_name, &action->event_name_size);
                if (status != VXML_OK) return status;
            } else if (namelist.impl != NULL) {
                status = cmeta_lower_namelist(
                    builder, namelist, scopes, scope_count,
                    &action->first_location, &action->location_count);
                if (status != VXML_OK) return status;
            } else {
                return cmeta_program_fail(
                    builder->diagnostic, VXML_INVALID_STRUCTURE,
                    action->location,
                    "VoiceXML return target changed between compiler passes");
            }
            if (builder->generic_action_index >= builder->impl->action_count)
                return cmeta_program_fail(
                    builder->diagnostic, VXML_LIMIT_EXCEEDED,
                    action->location,
                    "VoiceXML terminal count changed between passes");
            builder->impl->actions[builder->generic_action_index++].kind =
                VXML_ACTION_RETURN;
    } else if (cmeta_node_named(node, "disconnect")) {
            action->kind = VXML_CMETA_ACTION_DISCONNECT;
            action->exit_kind = VXML_CMETA_EXIT_EMPTY;
            if (builder->generic_action_index >= builder->impl->action_count)
                return cmeta_program_fail(
                    builder->diagnostic, VXML_LIMIT_EXCEEDED,
                    action->location,
                    "VoiceXML terminal count changed between passes");
            builder->impl->actions[builder->generic_action_index++].kind =
                VXML_ACTION_DISCONNECT;
    } else if (cmeta_node_named(node, "throw")) {
        const salts_xml_attribute event =
            cmeta_attribute(node, "event");
        action->kind = VXML_CMETA_ACTION_THROW;
        status = cmeta_retain_event_attribute(
            builder, event,
            &action->event_name, &action->event_name_size);
        if (status != VXML_OK) return status;
    } else if (cmeta_node_named(node, "rethrow")) {
        action->kind = VXML_CMETA_ACTION_RETHROW;
    } else if (cmeta_node_named(node, "reprompt")) {
        action->kind = VXML_CMETA_ACTION_REPROMPT;
    } else {
        return cmeta_program_fail(
            builder->diagnostic, VXML_UNSUPPORTED_FEATURE,
            salts_xml_node_location(node),
            "unsupported VoiceXML executable element");
    }
    action->next_action = builder->action_index + 1u;
    ++builder->action_index;
    return VXML_OK;
}

static vxml_status cmeta_lower_conditional(
    cmeta_program_builder *builder, salts_xml_node node,
    size_t execution_scope,
    const vxml_cmeta_expr_compile_scope *scopes,
    size_t scope_count,
    size_t first_action, size_t conditional_depth) {
    const salts_xml_attribute condition = cmeta_attribute(node, "cond");
    vxml_cmeta_action_row *action;
    size_t action_index;
    size_t branch_count = 1u;
    size_t branch_offset = 0u;
    size_t child_index;
    vxml_status status;
    if (conditional_depth > builder->options->max_conditional_depth)
        return cmeta_program_fail(
            builder->diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_node_location(node),
            "VoiceXML conditional depth exceeds max_conditional_depth");
    for (child_index = 0u;
         child_index < salts_xml_node_child_count(node); ++child_index) {
        const salts_xml_node child = salts_xml_node_child_at(node, child_index);
        if (cmeta_node_named(child, "elseif") ||
            cmeta_node_named(child, "else")) {
            if (!cmeta_measure_increment(&branch_count))
                return cmeta_program_fail(
                    builder->diagnostic, VXML_LIMIT_EXCEEDED,
                    salts_xml_node_location(child),
                    "VoiceXML conditional branch count overflow");
        }
    }
    if (builder->action_index >= builder->profile->action_count ||
        builder->branch_index > builder->profile->branch_count ||
        branch_count > builder->profile->branch_count - builder->branch_index)
        return cmeta_program_fail(
            builder->diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_node_location(node),
            "VoiceXML conditional rows changed between passes");
    action_index = builder->action_index++;
    action = &builder->profile->actions[action_index];
    cmeta_action_init(action);
    action->kind = VXML_CMETA_ACTION_IF;
    action->location = salts_xml_node_location(node);
    action->first_branch = builder->branch_index;
    action->branch_count = branch_count;
    builder->branch_index += branch_count;
    for (child_index = 0u; child_index < branch_count; ++child_index) {
        vxml_cmeta_branch_row *branch =
            &builder->profile->branches[action->first_branch + child_index];
        branch->condition = VXML_CMETA_NO_INDEX;
    }
    {
        vxml_cmeta_branch_row *branch =
            &builder->profile->branches[action->first_branch];
        branch->location = salts_xml_node_location(node);
        branch->first_action = builder->action_index;
        status = cmeta_append_expression(
            builder, condition, scopes, scope_count, true, &branch->condition);
        if (status != VXML_OK) return status;
    }
    for (child_index = 0u;
         child_index < salts_xml_node_child_count(node); ++child_index) {
        const salts_xml_node child = salts_xml_node_child_at(node, child_index);
        vxml_cmeta_branch_row *branch =
            &builder->profile->branches[action->first_branch + branch_offset];
        if (cmeta_node_ignorable(child)) continue;
        if (cmeta_node_named(child, "elseif") ||
            cmeta_node_named(child, "else")) {
            branch->action_end = builder->action_index;
            ++branch_offset;
            branch = &builder->profile->branches[
                action->first_branch + branch_offset];
            branch->location = salts_xml_node_location(child);
            branch->first_action = builder->action_index;
            if (cmeta_node_named(child, "elseif")) {
                status = cmeta_append_expression(
                    builder, cmeta_attribute(child, "cond"), scopes, scope_count,
                    true, &branch->condition);
                if (status != VXML_OK) return status;
            }
            continue;
        }
        status = cmeta_lower_executable(
            builder, child, execution_scope, scopes, scope_count,
            first_action, conditional_depth);
        if (status != VXML_OK) return status;
    }
    builder->profile->branches[
        action->first_branch + branch_offset].action_end =
            builder->action_index;
    action->next_action = builder->action_index;
    return VXML_OK;
}

static vxml_status cmeta_lower_executable(
    cmeta_program_builder *builder, salts_xml_node node,
    size_t execution_scope,
    const vxml_cmeta_expr_compile_scope *scopes,
    size_t scope_count,
    size_t first_action, size_t conditional_depth) {
    if (cmeta_node_named(node, "if")) {
        if (conditional_depth == SIZE_MAX)
            return cmeta_program_fail(
                builder->diagnostic, VXML_LIMIT_EXCEEDED,
                salts_xml_node_location(node),
                "VoiceXML conditional depth overflow");
        return cmeta_lower_conditional(
            builder, node, execution_scope, scopes, scope_count,
            first_action, conditional_depth + 1u);
    }
    return cmeta_lower_simple_action(
        builder, node, execution_scope, scopes, scope_count,
        first_action);
}

static vxml_status cmeta_lower_block_actions(
    cmeta_program_builder *builder, salts_xml_node block_node,
    size_t block_index) {
    vxml_cmeta_block_row *block = &builder->profile->blocks[block_index];
    vxml_block_row *base_block = &builder->impl->blocks[block_index];
    vxml_cmeta_expr_compile_scope scopes[3];
    size_t child_index;
    vxml_status status;
    cmeta_compile_scope_chain(builder->profile, block_index, scopes);
    {
        const salts_xml_attribute expression =
            cmeta_attribute(block_node, "expr");
        const salts_xml_attribute condition =
            cmeta_attribute(block_node, "cond");
        if (expression.impl != NULL) {
            status = cmeta_append_expression(
                builder, expression, scopes, 3u, true,
                &block->initial_expression);
            if (status != VXML_OK) return status;
        }
        if (condition.impl != NULL) {
            status = cmeta_append_expression(
                builder, condition, scopes, 3u, true,
                &block->condition);
            if (status != VXML_OK) return status;
        }
    }
    block->first_action = builder->action_index;
    base_block->first_action = builder->generic_action_index;
    for (child_index = 0u;
         child_index < salts_xml_node_child_count(block_node);
         ++child_index) {
        const salts_xml_node node =
            salts_xml_node_child_at(block_node, child_index);
        if (cmeta_node_ignorable(node)) continue;
        status = cmeta_lower_executable(
            builder, node, block->scope, scopes, 3u,
            block->first_action, 0u);
        if (status != VXML_OK) return status;
    }
    block->action_end = builder->action_index;
    base_block->action_count =
        builder->generic_action_index - base_block->first_action;
    return VXML_OK;
}

static vxml_status cmeta_lower_catch(
    cmeta_program_builder *builder,
    salts_xml_node node,
    vxml_cmeta_event_scope_kind scope_kind,
    size_t owner,
    size_t execution_scope,
    const vxml_cmeta_expr_compile_scope *scopes,
    size_t scope_count) {
    vxml_cmeta_event_handler_row *row;
    const salts_xml_attribute event =
        cmeta_attribute(node, "event");
    const salts_xml_attribute count =
        cmeta_attribute(node, "count");
    size_t child_index;
    vxml_status status;
    if (builder->event_handler_index >=
        builder->profile->event_handler_count)
        return cmeta_program_fail(
            builder->diagnostic, VXML_LIMIT_EXCEEDED,
            salts_xml_node_location(node),
            "VoiceXML catch rows changed between compiler passes");
    row = &builder->profile->event_handlers[
        builder->event_handler_index++];
    memset(row, 0, sizeof(*row));
    row->scope_kind = scope_kind;
    row->owner = owner;
    row->count = 1u;
    if (cmeta_node_named(node, "help") ||
        cmeta_node_named(node, "noinput") ||
        cmeta_node_named(node, "nomatch")) {
        const salts_xml_string_view shorthand_event =
            cmeta_node_named(node, "help")
                ? (salts_xml_string_view){"help", sizeof("help") - 1u}
                : cmeta_node_named(node, "noinput")
                    ? (salts_xml_string_view){"noinput", sizeof("noinput") - 1u}
                    : (salts_xml_string_view){"nomatch", sizeof("nomatch") - 1u};
        row->event = cmeta_retain_view(builder, shorthand_event);
        row->event_size = shorthand_event.size;
        if (row->event == NULL)
            return cmeta_program_fail(
                builder->diagnostic, VXML_LIMIT_EXCEEDED,
                salts_xml_node_location(node),
                "VoiceXML shorthand Event retention overflow");
    } else {
        status = cmeta_retain_event_attribute(
            builder, event, &row->event, &row->event_size);
        if (status != VXML_OK) return status;
    }
    status = cmeta_parse_count_attribute(
        count, &row->count, builder->diagnostic);
    if (status != VXML_OK) return status;
    row->first_action = builder->action_index;
    for (child_index = 0u;
         child_index < salts_xml_node_child_count(node);
         ++child_index) {
        const salts_xml_node child =
            salts_xml_node_child_at(node, child_index);
        if (cmeta_node_ignorable(child)) continue;
        status = cmeta_lower_executable(
            builder, child, execution_scope,
            scopes, scope_count, row->first_action, 0u);
        if (status != VXML_OK) return status;
    }
    row->action_end = builder->action_index;
    return VXML_OK;
}

static vxml_status cmeta_lower_program(
    cmeta_program_builder *builder, salts_xml_node root) {
    size_t document_data_offset = 0u;
    size_t declaration_index = 0u;
    size_t form_index = 0u;
    size_t field_index = 0u;
    size_t initial_index = 0u;
    size_t subdialog_index = 0u;
    size_t record_index = 0u;
    size_t transfer_index = 0u;
    size_t block_index = 0u;
    size_t root_child;
    vxml_status status;
    for (root_child = 0u;
         root_child < salts_xml_node_child_count(root); ++root_child) {
        const salts_xml_node child =
            salts_xml_node_child_at(root, root_child);
        if (cmeta_node_ignorable(child)) continue;
        if (cmeta_node_named(child, "property") || cmeta_node_named(child, "script"))
            continue;
        if (cmeta_node_named(child, "data")) {
            const vxml_cmeta_expr_compile_scope scope = {
                0u, &builder->profile->scopes[0].schema};
            size_t data_index;
            vxml_cmeta_external_data_row *row;
            if (document_data_offset >=
                    builder->profile->document_data_count ||
                builder->profile->first_document_data >
                    builder->profile->external_data_count ||
                document_data_offset >
                    builder->profile->external_data_count -
                        builder->profile->first_document_data ||
                builder->profile->external_data == NULL)
                return cmeta_program_fail(
                    builder->diagnostic,
                    VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(child),
                    "VoiceXML document data rows changed during lowering");
            data_index =
                builder->profile->first_document_data +
                document_data_offset++;
            if (data_index >=
                builder->profile->external_data_count)
                return cmeta_program_fail(
                    builder->diagnostic,
                    VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(child),
                    "VoiceXML document data index changed during lowering");
            row = &builder->profile->external_data[data_index];
            status = cmeta_lower_external_data_request(
                builder, child, row, &scope, 1u);
            if (status != VXML_OK) return status;
            continue;
        }
        if (cmeta_node_named(child, "catch") ||
            cmeta_node_named(child, "help") ||
            cmeta_node_named(child, "noinput") ||
            cmeta_node_named(child, "nomatch")) {
            const vxml_cmeta_expr_compile_scope scope = {
                0u, &builder->profile->scopes[0].schema};
            status = cmeta_lower_catch(
                builder, child,
                VXML_CMETA_EVENT_DOCUMENT, 0u,
                0u, &scope, 1u);
            if (status != VXML_OK) return status;
            continue;
        }
        if (cmeta_node_named(child, "var")) {
            const vxml_cmeta_expr_compile_scope scope = {
                0u, &builder->profile->scopes[0].schema};
            status = cmeta_compile_declaration_expression(
                builder, child,
                &builder->profile->declarations[declaration_index++],
                &scope, 1u);
            if (status != VXML_OK) return status;
            continue;
        }
        if (cmeta_node_named(child, "menu")) {
            if (form_index >= builder->profile->form_count ||
                builder->profile->forms[form_index].menu ==
                    VXML_CMETA_NO_INDEX)
                return cmeta_program_fail(
                    builder->diagnostic, VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(child),
                    "VoiceXML menu form ownership changed during lowering");
            ++form_index;
            continue;
        }
        if (cmeta_node_named(child, "form")) {
            vxml_cmeta_form_row *form =
                &builder->profile->forms[form_index];
            const vxml_cmeta_expr_compile_scope scopes[2] = {
                {form->scope,
                 &builder->profile->scopes[form->scope].schema},
                {0u, &builder->profile->scopes[0].schema}};
            size_t form_child;
            size_t form_data_offset = 0u;
            size_t form_filled_offset = 0u;
            for (form_child = 0u;
                 form_child < salts_xml_node_child_count(child);
                 ++form_child) {
                const salts_xml_node item =
                    salts_xml_node_child_at(child, form_child);
                if (cmeta_node_ignorable(item)) continue;
                if (cmeta_node_named(item, "property") || cmeta_node_named(item, "script"))
                    continue;
                if (cmeta_node_named(item, "data")) {
                    size_t data_index;
                    vxml_cmeta_external_data_row *row;
                    if (form_data_offset >= form->data_count ||
                        form->first_data >
                            builder->profile->external_data_count ||
                        form_data_offset >
                            builder->profile->external_data_count -
                                form->first_data ||
                        builder->profile->external_data == NULL)
                        return cmeta_program_fail(
                            builder->diagnostic,
                            VXML_INVALID_STRUCTURE,
                            salts_xml_node_location(item),
                            "VoiceXML form data rows changed during lowering");
                    data_index =
                        form->first_data + form_data_offset++;
                    if (data_index >=
                        builder->profile->external_data_count)
                        return cmeta_program_fail(
                            builder->diagnostic,
                            VXML_INVALID_STRUCTURE,
                            salts_xml_node_location(item),
                            "VoiceXML form data index changed during lowering");
                    row = &builder->profile->external_data[
                        data_index];
                    status = cmeta_lower_external_data_request(
                        builder, item, row, scopes, 2u);
                    if (status != VXML_OK) return status;
                    continue;
                }
                if (cmeta_node_named(item, "var")) {
                    status = cmeta_compile_declaration_expression(
                        builder, item,
                        &builder->profile->declarations[
                            declaration_index++],
                        scopes, 2u);
                    if (status != VXML_OK) return status;
                } else if (cmeta_node_named(item, "grammar")) {
                    const salts_xml_attribute srcexpr =
                        cmeta_attribute(item, "srcexpr");
                    if (srcexpr.impl != NULL) {
                        if (form->grammar_expression !=
                                VXML_CMETA_NO_INDEX)
                            return cmeta_program_fail(
                                builder->diagnostic,
                                VXML_INVALID_STRUCTURE,
                                salts_xml_attribute_location(srcexpr),
                                "form grammar srcexpr changed between passes");
                        status = cmeta_append_expression(
                            builder, srcexpr, scopes, 2u, false,
                            &form->grammar_expression);
                        if (status != VXML_OK) return status;
                        if (!cmeta_expression_require_kind(&builder->profile->expressions[
                                    form->grammar_expression], VXML_CMETA_VALUE_STRING))
                            return cmeta_program_fail(
                                builder->diagnostic,
                                VXML_SEMANTIC_ERROR,
                                salts_xml_attribute_location(srcexpr),
                                "VoiceXML grammar srcexpr must produce STRING");
                    }
                    continue;
                } else if (cmeta_node_named(item, "initial")) {
                    vxml_cmeta_initial_row *initial;
                    const salts_xml_attribute expression =
                        cmeta_attribute(item, "expr");
                    const salts_xml_attribute condition =
                        cmeta_attribute(item, "cond");
                    if (initial_index >= builder->profile->initial_count ||
                        builder->profile->initials == NULL)
                        return cmeta_program_fail(
                            builder->diagnostic, VXML_INVALID_STRUCTURE,
                            salts_xml_node_location(item),
                            "VoiceXML initial rows changed during lowering");
                    initial = &builder->profile->initials[initial_index++];
                    if (initial->form != form_index)
                        return cmeta_program_fail(
                            builder->diagnostic, VXML_INVALID_STRUCTURE,
                            salts_xml_node_location(item),
                            "VoiceXML initial form ownership changed during lowering");
                    if (expression.impl != NULL) {
                        status = cmeta_append_expression(
                            builder, expression, scopes, 2u, true,
                            &initial->initial_expression);
                        if (status != VXML_OK) return status;
                    }
                    if (condition.impl != NULL) {
                        status = cmeta_append_expression(
                            builder, condition, scopes, 2u, true,
                            &initial->condition);
                        if (status != VXML_OK) return status;
                    }
                    {
                        const size_t current_initial_index = (size_t)(
                            initial - builder->profile->initials);
                        size_t nested_index;
                        size_t prompt_offset = 0u;
                        if (!range_valid(
                                initial->first_prompt,
                                initial->prompt_count,
                                builder->profile->prompt_count) ||
                            (initial->prompt_count != 0u &&
                             builder->profile->prompts == NULL))
                            return cmeta_program_fail(
                                builder->diagnostic,
                                VXML_INVALID_STRUCTURE,
                                salts_xml_node_location(item),
                                "VoiceXML initial prompt range is invalid");
                        for (nested_index = 0u;
                             nested_index <
                                 salts_xml_node_child_count(item);
                             ++nested_index) {
                            const salts_xml_node nested =
                                salts_xml_node_child_at(
                                    item, nested_index);
                            if (cmeta_node_ignorable(nested))
                                continue;
                            if (cmeta_node_named(nested, "prompt")) {
                                vxml_cmeta_prompt_row *prompt;
                                const salts_xml_attribute prompt_cond =
                                    cmeta_attribute(nested, "cond");
                                if (prompt_offset >= initial->prompt_count)
                                    return cmeta_program_fail(
                                        builder->diagnostic,
                                        VXML_INVALID_STRUCTURE,
                                        salts_xml_node_location(nested),
                                        "VoiceXML initial prompt count changed during lowering");
                                prompt = &builder->profile->prompts[
                                    initial->first_prompt + prompt_offset++];
                                if (prompt->owner_kind !=
                                        VXML_CMETA_PROMPT_OWNER_INITIAL ||
                                    prompt->owner != current_initial_index)
                                    return cmeta_program_fail(
                                        builder->diagnostic,
                                        VXML_INVALID_STRUCTURE,
                                        salts_xml_node_location(nested),
                                        "VoiceXML initial prompt ownership changed during lowering");
                                if (prompt_cond.impl != NULL) {
                                    status = cmeta_append_expression(
                                        builder, prompt_cond,
                                        scopes, 2u, true,
                                        &prompt->condition);
                                    if (status != VXML_OK) return status;
                                }
                                status =
                                    cmeta_lower_prompt_mark_nameexprs(
                                        builder, nested, prompt,
                                        scopes, 2u);
                                if (status != VXML_OK) return status;
                                continue;
                            }
                            if (!cmeta_node_named(nested, "catch") &&
                                !cmeta_node_named(nested, "help") &&
                                !cmeta_node_named(nested, "noinput") &&
                                !cmeta_node_named(nested, "nomatch"))
                                continue;
                            status = cmeta_lower_catch(
                                builder, nested,
                                VXML_CMETA_EVENT_INITIAL,
                                current_initial_index,
                                form->scope, scopes, 2u);
                            if (status != VXML_OK) return status;
                        }
                        if (prompt_offset != initial->prompt_count)
                            return cmeta_program_fail(
                                builder->diagnostic,
                                VXML_INVALID_STRUCTURE,
                                salts_xml_node_location(item),
                                "VoiceXML initial prompt rows changed between compiler passes");
                    }
                } else if (cmeta_node_named(item, "subdialog")) {
                    vxml_cmeta_subdialog_row *subdialog;
                    const size_t current_subdialog_index = subdialog_index;
                    const salts_xml_attribute condition =
                        cmeta_attribute(item, "cond");
                    size_t nested_index;
                    size_t param_offset = 0u;
                    if (subdialog_index >=
                            builder->profile->subdialog_count ||
                        builder->profile->subdialogs == NULL)
                        return cmeta_program_fail(
                            builder->diagnostic, VXML_INVALID_STRUCTURE,
                            salts_xml_node_location(item),
                            "VoiceXML subdialog rows changed during lowering");
                    subdialog =
                        &builder->profile->subdialogs[subdialog_index++];
                    if (subdialog->form != form_index ||
                        !range_valid(
                            subdialog->first_param, subdialog->param_count,
                            builder->profile->subdialog_param_count) ||
                        (subdialog->param_count != 0u &&
                         builder->profile->subdialog_params == NULL))
                        return cmeta_program_fail(
                            builder->diagnostic, VXML_INVALID_STRUCTURE,
                            salts_xml_node_location(item),
                            "VoiceXML subdialog form/parameter ownership changed during lowering");
                    if (condition.impl != NULL) {
                        status = cmeta_append_expression(
                            builder, condition, scopes, 2u, true,
                            &subdialog->condition);
                        if (status != VXML_OK) return status;
                    }
                    for (nested_index = 0u;
                         nested_index < salts_xml_node_child_count(item);
                         ++nested_index) {
                        const salts_xml_node nested =
                            salts_xml_node_child_at(item, nested_index);
                        vxml_cmeta_subdialog_param_row *param;
                        const salts_xml_attribute expression =
                            cmeta_attribute(nested, "expr");
                        if (cmeta_node_ignorable(nested)) continue;
                        if (cmeta_node_named(nested, "catch") ||
                            cmeta_node_named(nested, "help") ||
                            cmeta_node_named(nested, "noinput") ||
                            cmeta_node_named(nested, "nomatch")) {
                            status = cmeta_lower_catch(
                                builder, nested,
                                VXML_CMETA_EVENT_SUBDIALOG,
                                current_subdialog_index,
                                form->scope, scopes, 2u);
                            if (status != VXML_OK) return status;
                            continue;
                        }
                        if (cmeta_node_named(nested, "filled")) {
                            if (subdialog->filled == VXML_CMETA_NO_INDEX ||
                                subdialog->filled >=
                                    builder->profile->filled_count ||
                                builder->profile->filled == NULL)
                                return cmeta_program_fail(
                                    builder->diagnostic,
                                    VXML_INVALID_STRUCTURE,
                                    salts_xml_node_location(nested),
                                    "VoiceXML subdialog filled row changed between passes");
                            status = cmeta_lower_filled_actions(
                                builder, nested, form,
                                &builder->profile->filled[
                                    subdialog->filled]);
                            if (status != VXML_OK) return status;
                            continue;
                        }
                        if (!cmeta_node_named(nested, "param") ||
                            param_offset >= subdialog->param_count)
                            return cmeta_program_fail(
                                builder->diagnostic, VXML_INVALID_STRUCTURE,
                                salts_xml_node_location(nested),
                                "VoiceXML subdialog parameter rows changed during lowering");
                        param = &builder->profile->subdialog_params[
                            subdialog->first_param + param_offset++];
                        if (param->subdialog != current_subdialog_index)
                            return cmeta_program_fail(
                                builder->diagnostic, VXML_INVALID_STRUCTURE,
                                salts_xml_node_location(nested),
                                "VoiceXML subdialog parameter owner changed during lowering");
                        if (param->source ==
                                VXML_CMETA_SUBDIALOG_PARAM_TYPED) {
                            if (expression.impl == NULL)
                                return cmeta_program_fail(
                                    builder->diagnostic,
                                    VXML_INVALID_STRUCTURE,
                                    salts_xml_node_location(nested),
                                    "VoiceXML typed param expression disappeared between passes");
                            status = cmeta_append_expression(
                                builder, expression, scopes, 2u, false,
                                &param->expression);
                            if (status != VXML_OK) return status;
                        } else if (param->source ==
                                       VXML_CMETA_SUBDIALOG_PARAM_LITERAL) {
                            if (expression.impl != NULL ||
                                param->literal == NULL)
                                return cmeta_program_fail(
                                    builder->diagnostic,
                                    VXML_INVALID_STRUCTURE,
                                    salts_xml_node_location(nested),
                                    "VoiceXML literal param changed between passes");
                        } else {
                            return cmeta_program_fail(
                                builder->diagnostic,
                                VXML_INVALID_STRUCTURE,
                                salts_xml_node_location(nested),
                                "VoiceXML param source is invalid");
                        }
                    }
                    if (param_offset != subdialog->param_count)
                        return cmeta_program_fail(
                            builder->diagnostic, VXML_INVALID_STRUCTURE,
                            salts_xml_node_location(item),
                            "VoiceXML subdialog parameter count changed during lowering");
                } else if (cmeta_node_named(item, "record")) {
                    vxml_cmeta_record_row *record;
                    const size_t current_record_index = record_index;
                    const salts_xml_attribute condition =
                        cmeta_attribute(item, "cond");
                    size_t nested_index;
                    if (record_index >= builder->profile->record_count ||
                        builder->profile->records == NULL)
                        return cmeta_program_fail(
                            builder->diagnostic,
                            VXML_INVALID_STRUCTURE,
                            salts_xml_node_location(item),
                            "VoiceXML record rows changed during lowering");
                    record = &builder->profile->records[record_index++];
                    if (record->form != form_index ||
                        record->form_item_slot == VXML_CMETA_NO_INDEX)
                        return cmeta_program_fail(
                            builder->diagnostic,
                            VXML_INVALID_STRUCTURE,
                            salts_xml_node_location(item),
                            "VoiceXML record form ownership changed during lowering");
                    if (condition.impl != NULL) {
                        status = cmeta_append_expression(
                            builder, condition, scopes, 2u, true,
                            &record->condition);
                        if (status != VXML_OK) return status;
                    }
                    for (nested_index = 0u;
                         nested_index <
                             salts_xml_node_child_count(item);
                         ++nested_index) {
                        const salts_xml_node nested =
                            salts_xml_node_child_at(item, nested_index);
                        if (cmeta_node_ignorable(nested)) continue;
                        if (cmeta_node_named(nested, "catch") ||
                            cmeta_node_named(nested, "help") ||
                            cmeta_node_named(nested, "noinput") ||
                            cmeta_node_named(nested, "nomatch")) {
                            status = cmeta_lower_catch(
                                builder, nested,
                                VXML_CMETA_EVENT_RECORD,
                                current_record_index,
                                form->scope, scopes, 2u);
                            if (status != VXML_OK) return status;
                            continue;
                        }
                        if (cmeta_node_named(nested, "filled")) {
                            if (record->filled == VXML_CMETA_NO_INDEX ||
                                record->filled >=
                                    builder->profile->filled_count ||
                                builder->profile->filled == NULL)
                                return cmeta_program_fail(
                                    builder->diagnostic,
                                    VXML_INVALID_STRUCTURE,
                                    salts_xml_node_location(nested),
                                    "VoiceXML record filled row changed between passes");
                            status = cmeta_lower_filled_actions(
                                builder, nested, form,
                                &builder->profile->filled[
                                    record->filled]);
                            if (status != VXML_OK) return status;
                            continue;
                        }
                        return cmeta_program_fail(
                            builder->diagnostic,
                            VXML_INVALID_STRUCTURE,
                            salts_xml_node_location(nested),
                            "VoiceXML record child changed during lowering");
                    }
                } else if (cmeta_node_named(item, "transfer")) {
                    vxml_cmeta_transfer_row *transfer;
                    const size_t current_transfer_index = transfer_index;
                    const salts_xml_attribute condition =
                        cmeta_attribute(item, "cond");
                    size_t nested_index;
                    if (transfer_index >= builder->profile->transfer_count ||
                        builder->profile->transfers == NULL)
                        return cmeta_program_fail(
                            builder->diagnostic,
                            VXML_INVALID_STRUCTURE,
                            salts_xml_node_location(item),
                            "VoiceXML transfer rows changed during lowering");
                    transfer =
                        &builder->profile->transfers[transfer_index++];
                    if (transfer->form != form_index ||
                        transfer->form_item_slot == VXML_CMETA_NO_INDEX)
                        return cmeta_program_fail(
                            builder->diagnostic,
                            VXML_INVALID_STRUCTURE,
                            salts_xml_node_location(item),
                            "VoiceXML transfer form ownership changed during lowering");
                    if (condition.impl != NULL) {
                        status = cmeta_append_expression(
                            builder, condition, scopes, 2u, true,
                            &transfer->condition);
                        if (status != VXML_OK) return status;
                    }
                    for (nested_index = 0u;
                         nested_index <
                             salts_xml_node_child_count(item);
                         ++nested_index) {
                        const salts_xml_node nested =
                            salts_xml_node_child_at(item, nested_index);
                        if (cmeta_node_ignorable(nested)) continue;
                        if (cmeta_node_named(nested, "catch") ||
                            cmeta_node_named(nested, "help") ||
                            cmeta_node_named(nested, "noinput") ||
                            cmeta_node_named(nested, "nomatch")) {
                            status = cmeta_lower_catch(
                                builder, nested,
                                VXML_CMETA_EVENT_TRANSFER,
                                current_transfer_index,
                                form->scope, scopes, 2u);
                            if (status != VXML_OK) return status;
                            continue;
                        }
                        if (cmeta_node_named(nested, "filled")) {
                            if (transfer->filled == VXML_CMETA_NO_INDEX ||
                                transfer->filled >=
                                    builder->profile->filled_count ||
                                builder->profile->filled == NULL)
                                return cmeta_program_fail(
                                    builder->diagnostic,
                                    VXML_INVALID_STRUCTURE,
                                    salts_xml_node_location(nested),
                                    "VoiceXML transfer filled row changed between passes");
                            status = cmeta_lower_filled_actions(
                                builder, nested, form,
                                &builder->profile->filled[
                                    transfer->filled]);
                            if (status != VXML_OK) return status;
                            continue;
                        }
                        return cmeta_program_fail(
                            builder->diagnostic,
                            VXML_INVALID_STRUCTURE,
                            salts_xml_node_location(nested),
                            "VoiceXML transfer child changed during lowering");
                    }
                } else if (cmeta_node_named(item, "catch") ||
                           cmeta_node_named(item, "help") ||
                           cmeta_node_named(item, "noinput") ||
                           cmeta_node_named(item, "nomatch")) {
                    status = cmeta_lower_catch(
                        builder, item,
                        VXML_CMETA_EVENT_FORM, form_index,
                        form->scope, scopes, 2u);
                    if (status != VXML_OK) return status;
                } else if (cmeta_node_named(item, "field")) {
                    vxml_cmeta_field_row *field;
                    const salts_xml_attribute cond =
                        cmeta_attribute(item, "cond");
                    if (field_index >= builder->profile->field_count)
                        return cmeta_program_fail(
                            builder->diagnostic, VXML_INVALID_STRUCTURE,
                            salts_xml_node_location(item),
                            "VoiceXML field rows changed during lowering");
                    {
                        const size_t current_field_index = field_index;
                        field = &builder->profile->fields[field_index++];
                        if (field->form != form_index)
                        return cmeta_program_fail(
                            builder->diagnostic, VXML_INVALID_STRUCTURE,
                            salts_xml_node_location(item),
                            "VoiceXML field form ownership changed during lowering");
                    if (cond.impl != NULL) {
                        status = cmeta_append_expression(
                            builder, cond, scopes, 2u, true,
                            &field->condition);
                        if (status != VXML_OK) return status;
                    }
                    {
                        size_t nested_index;
                        for (nested_index = 0u;
                             nested_index <
                                 salts_xml_node_child_count(item);
                             ++nested_index) {
                            const salts_xml_node nested =
                                salts_xml_node_child_at(
                                    item, nested_index);
                            const salts_xml_attribute srcexpr =
                                cmeta_attribute(nested, "srcexpr");
                            if (!cmeta_node_named(
                                    nested, "grammar") ||
                                srcexpr.impl == NULL)
                                continue;
                            if (field->grammar_expression !=
                                    VXML_CMETA_NO_INDEX)
                                return cmeta_program_fail(
                                    builder->diagnostic,
                                    VXML_INVALID_STRUCTURE,
                                    salts_xml_attribute_location(
                                        srcexpr),
                                    "field grammar srcexpr changed between passes");
                            status = cmeta_append_expression(
                                builder, srcexpr, scopes, 2u,
                                false,
                                &field->grammar_expression);
                            if (status != VXML_OK) return status;
                            if (!cmeta_expression_require_kind(&builder->profile->expressions[
                                        field->grammar_expression], VXML_CMETA_VALUE_STRING))
                                return cmeta_program_fail(
                                    builder->diagnostic,
                                    VXML_SEMANTIC_ERROR,
                                    salts_xml_attribute_location(
                                        srcexpr),
                                    "VoiceXML grammar srcexpr must produce STRING");
                            break;
                        }
                    }
                    {
                        size_t nested_index;
                        size_t prompt_offset = 0u;
                        if (!range_valid(
                                field->first_prompt, field->prompt_count,
                                builder->profile->prompt_count) ||
                            (field->prompt_count != 0u &&
                             builder->profile->prompts == NULL))
                            return cmeta_program_fail(
                                builder->diagnostic,
                                VXML_INVALID_STRUCTURE,
                                salts_xml_node_location(item),
                                "VoiceXML prompt range is invalid");
                        for (nested_index = 0u;
                             nested_index <
                                 salts_xml_node_child_count(item);
                             ++nested_index) {
                            const salts_xml_node nested =
                                salts_xml_node_child_at(item, nested_index);
                            vxml_cmeta_prompt_row *prompt;
                            const salts_xml_attribute prompt_cond =
                                cmeta_attribute(nested, "cond");
                            if (!cmeta_node_named(nested, "prompt"))
                                continue;
                            if (prompt_offset >= field->prompt_count)
                                return cmeta_program_fail(
                                    builder->diagnostic,
                                    VXML_INVALID_STRUCTURE,
                                    salts_xml_node_location(nested),
                                    "VoiceXML prompt count changed during lowering");
                            prompt = &builder->profile->prompts[
                                field->first_prompt + prompt_offset++];
                            if (prompt->owner_kind !=
                                    VXML_CMETA_PROMPT_OWNER_FIELD ||
                                prompt->owner != current_field_index)
                                return cmeta_program_fail(
                                    builder->diagnostic,
                                    VXML_INVALID_STRUCTURE,
                                    salts_xml_node_location(nested),
                                    "VoiceXML prompt ownership changed during lowering");
                            if (prompt_cond.impl != NULL) {
                                status = cmeta_append_expression(
                                    builder, prompt_cond,
                                    scopes, 2u, true,
                                    &prompt->condition);
                                if (status != VXML_OK) return status;
                            }
                            status =
                                cmeta_lower_prompt_mark_nameexprs(
                                    builder, nested, prompt,
                                    scopes, 2u);
                            if (status != VXML_OK) return status;
                        }
                        if (prompt_offset != field->prompt_count)
                            return cmeta_program_fail(
                                builder->diagnostic,
                                VXML_INVALID_STRUCTURE,
                                salts_xml_node_location(item),
                                "VoiceXML prompt rows changed between compiler passes");
                    }
                    if (field->filled != VXML_CMETA_NO_INDEX) {
                        size_t nested_index;
                        salts_xml_node filled_node = {0};
                        if (field->filled >= builder->profile->filled_count)
                            return cmeta_program_fail(
                                builder->diagnostic, VXML_INVALID_STRUCTURE,
                                salts_xml_node_location(item),
                                "VoiceXML field filled index is invalid");
                        for (nested_index = 0u;
                             nested_index < salts_xml_node_child_count(item);
                             ++nested_index) {
                            const salts_xml_node nested =
                                salts_xml_node_child_at(item, nested_index);
                            if (cmeta_node_named(nested, "filled")) {
                                filled_node = nested;
                                break;
                            }
                        }
                        if (filled_node.impl == NULL)
                            return cmeta_program_fail(
                                builder->diagnostic, VXML_INVALID_STRUCTURE,
                                salts_xml_node_location(item),
                                "VoiceXML field filled disappeared between passes");
                        status = cmeta_lower_filled_actions(
                            builder, filled_node, form,
                            &builder->profile->filled[field->filled]);
                        if (status != VXML_OK) return status;
                    }
                    {
                        size_t nested_index;
                        for (nested_index = 0u;
                             nested_index < salts_xml_node_child_count(item);
                             ++nested_index) {
                            const salts_xml_node nested =
                                salts_xml_node_child_at(item, nested_index);
                            if (!cmeta_node_named(nested, "catch") &&
                                !cmeta_node_named(nested, "help") &&
                                !cmeta_node_named(nested, "noinput") &&
                                !cmeta_node_named(nested, "nomatch"))
                                continue;
                            status = cmeta_lower_catch(
                                builder, nested,
                                VXML_CMETA_EVENT_FIELD,
                                current_field_index,
                                form->scope, scopes, 2u);
                            if (status != VXML_OK) return status;
                        }
                    }
                    }
                } else if (cmeta_node_named(item, "filled")) {
                    vxml_cmeta_filled_row *filled;
                    if (form->first_filled == VXML_CMETA_NO_INDEX ||
                        form_filled_offset >= form->filled_count)
                        return cmeta_program_fail(
                            builder->diagnostic, VXML_INVALID_STRUCTURE,
                            salts_xml_node_location(item),
                            "VoiceXML form filled range is invalid");
                    filled = &builder->profile->filled[
                        form->first_filled + form_filled_offset++];
                    status = cmeta_lower_filled_actions(
                        builder, item, form, filled);
                    if (status != VXML_OK) return status;
                } else if (cmeta_node_named(item, "block")) {
                    status = cmeta_lower_block_actions(
                        builder, item, block_index++);
                    if (status != VXML_OK) return status;
                }
            }
            if (form_data_offset != form->data_count)
                return cmeta_program_fail(
                    builder->diagnostic,
                    VXML_INVALID_STRUCTURE,
                    salts_xml_node_location(child),
                    "VoiceXML form data rows disappeared during lowering");
            ++form_index;
        }
    }
    if (document_data_offset !=
            builder->profile->document_data_count)
        return cmeta_program_fail(
            builder->diagnostic,
            VXML_INVALID_STRUCTURE,
            salts_xml_node_location(root),
            "VoiceXML document data rows disappeared during lowering");
    if (field_index != builder->profile->field_count ||
        initial_index != builder->profile->initial_count ||
        subdialog_index != builder->profile->subdialog_count ||
        record_index != builder->profile->record_count ||
        transfer_index != builder->profile->transfer_count)
        return cmeta_program_fail(
            builder->diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_node_location(root),
            "VoiceXML directed form-item rows changed between compiler passes");
    return VXML_OK;
}

static void cmeta_program_impl_destroy(vxml_program_impl *impl) {
    if (impl == NULL) return;
    vxml_free(impl->actions);
    vxml_free(impl->blocks);
    vxml_free(impl->forms);
    vxml_free(impl);
}

static vxml_status cmeta_write_program(
    const char *bytes, size_t size, const vxml_limits *limits,
    const vxml_cmeta_compile_options_v1 *options,
    const cmeta_program_measurement *measurement,
    const vxml_cmeta_expression_backend *backend, const void *backend_user,
    vxml_program *out, vxml_diagnostic *diagnostic) {
    salts_xml_document document = {0};
    salts_xml_diagnostic xml_diagnostic = {0};
    salts_xml_status xml_status;
    vxml_program_impl *impl = NULL;
    vxml_cmeta_program_data *profile = NULL;
    cmeta_program_builder builder = {0};
    vxml_status status;
    xml_status = salts_xml_parse(
        &document, bytes, size, &limits->xml, &xml_diagnostic);
    if (xml_status != SALTS_XML_OK)
        return cmeta_program_fail(
            diagnostic, map_cmeta_xml_status(xml_status),
            xml_diagnostic.location, xml_diagnostic.message);
    if (!cmeta_allocate_rows(
            measurement, size, options, backend != NULL && backend->qualified_locations, &impl, &profile)) {
        const salts_xml_location location =
            salts_xml_node_location(salts_xml_document_root(&document));
        salts_xml_document_destroy(&document);
        return cmeta_program_fail(
            diagnostic, VXML_ALLOCATION_FAILED, location,
            "VoiceXML CMeta immutable row allocation failed");
    }
    if (backend != NULL) profile->expression_backend = *backend;
    builder.backend_user = backend_user;
    builder.impl = impl;
    builder.profile = profile;
    builder.options = options;
    builder.diagnostic = diagnostic;
    status = cmeta_build_schemas(
        &builder, salts_xml_document_root(&document), measurement);
    if (status == VXML_OK)
        status = cmeta_lower_program(
            &builder, salts_xml_document_root(&document));
    if (status == VXML_OK &&
        (builder.external_data_index != measurement->external_data_count ||
         builder.form_index != measurement->form_count ||
         builder.menu_index != measurement->menu_count ||
         builder.menu_choice_index != measurement->menu_choice_count ||
         builder.menu_speech_policy_index !=
             measurement->menu_speech_policy_count ||
         builder.menu_grammar_index != measurement->menu_grammar_count ||
         builder.field_index != measurement->field_count ||
         builder.initial_index != measurement->initial_count ||
         builder.subdialog_index != measurement->subdialog_count ||
         builder.subdialog_param_index != measurement->subdialog_param_count ||
         builder.record_index != measurement->record_count ||
         builder.transfer_index != measurement->transfer_count ||
         builder.form_item_index != measurement->form_item_count ||
         builder.prompt_index != measurement->prompt_count ||
         builder.prompt_segment_index != measurement->prompt_segment_count ||
         builder.prompt_mark_expr_index !=
             measurement->prompt_mark_expr_count ||
         builder.prompt_foreach_index != measurement->prompt_foreach_count ||
         builder.prompt_fallback_index != measurement->prompt_fallback_count ||
         builder.filled_index != measurement->filled_count ||
         builder.filled_target_index >
             measurement->filled_target_count ||
         builder.filled_transfer_target_index >
             measurement->filled_target_count ||
         builder.filled_target_index >
             measurement->filled_target_count -
                 builder.filled_transfer_target_index ||
         builder.filled_target_index +
                 builder.filled_transfer_target_index !=
             measurement->filled_target_count ||
         builder.event_handler_index != measurement->event_handler_count ||
         builder.block_index != measurement->block_count ||
         builder.declaration_index != measurement->declaration_count ||
         builder.initializer_index != measurement->initializer_count ||
         builder.action_index != measurement->action_count ||
         builder.branch_index != measurement->branch_count ||
         builder.expression_index != measurement->expression_count ||
         builder.location_index != measurement->location_count ||
         builder.generic_action_index != measurement->exit_count))
        status = cmeta_program_fail(
            diagnostic, VXML_INVALID_STRUCTURE,
            salts_xml_node_location(salts_xml_document_root(&document)),
            "VoiceXML CMeta document changed between compiler passes");
    if (status == VXML_OK) {
        profile->location_candidate_count = builder.candidate_index;
        profile->filled_root_field_count =
            builder.filled_target_index;
        profile->filled_transfer_target_count =
            builder.filled_transfer_target_index;
        profile->string_size = builder.string_index;
        impl->storage = profile->strings;
        impl->storage_size = profile->string_size;
        impl->profile_kind = VXML_PROFILE_CMETA;
        impl->profile_data = profile;
        impl->profile_session_init = vxml_cmeta_session_init_profile;
        impl->profile_session_start = vxml_cmeta_session_start_profile;
        impl->profile_session_start_at = vxml_cmeta_session_start_profile_at;
        impl->profile_session_raise_event =
            vxml_cmeta_session_raise_event_profile;
        impl->profile_session_destroy = vxml_cmeta_session_destroy_profile;
        impl->profile_program_destroy = vxml_cmeta_program_destroy_profile;
        out->impl = impl;
        profile = NULL;
        impl = NULL;
    }
    cmeta_program_data_destroy(profile);
    cmeta_program_impl_destroy(impl);
    salts_xml_document_destroy(&document);
    return status;
}

vxml_status vxml_compile_cmeta_backend(
    const void *bytes, size_t size, const vxml_limits *limits,
    const vxml_cmeta_compile_options_v1 *options,
    const vxml_cmeta_expression_backend *backend, const void *backend_user,
    vxml_program *out, vxml_diagnostic *diagnostic) {
    const vxml_limits active_limits =
        limits != NULL ? *limits : vxml_default_limits();
    cmeta_program_measurement measurement = {0};
    vxml_status status;

    if (out != NULL) out->impl = NULL;
    if (backend != NULL && (backend->compile == NULL || backend->destroy == NULL ||
        backend->scratch_bytes == NULL || backend->evaluate == NULL))
        return VXML_INVALID_CONTRACT;
    if (!compile_options_valid(options)) return VXML_INVALID_CONTRACT;
    if (bytes == NULL || size == 0u || out == NULL)
        return VXML_INVALID_CONTRACT;
    status = admit_cmeta_datamodel(
        (const char *)bytes, size, &active_limits, diagnostic);
    if (status != VXML_OK) return status;
    status = cmeta_measure_program(
        (const char *)bytes, size, &active_limits, options,
        &measurement, backend != NULL, diagnostic);
    if (status != VXML_OK) return status;
    return cmeta_write_program(
        (const char *)bytes, size, &active_limits, options,
        &measurement, backend, backend_user, out, diagnostic);
}

vxml_status vxml_compile_cmeta(
    const void *bytes, size_t size, const vxml_limits *limits,
    const vxml_cmeta_compile_options_v1 *options,
    vxml_program *out, vxml_diagnostic *diagnostic) {
    return vxml_compile_cmeta_backend(bytes, size, limits, options,
        NULL, NULL, out, diagnostic);
}

void vxml_cmeta_program_destroy_profile(vxml_program_impl *program) {
    vxml_cmeta_program_data *profile;
    if (program == NULL) return;
    profile = (vxml_cmeta_program_data *)program->profile_data;
    if (profile == NULL) return;
    cmeta_program_data_destroy(profile);
    vxml_free(program->actions);
    vxml_free(program->blocks);
    vxml_free(program->forms);
    program->actions = NULL;
    program->blocks = NULL;
    program->forms = NULL;
    program->storage = NULL;
    program->profile_data = NULL;
}
