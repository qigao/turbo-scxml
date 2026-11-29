#include "scxml_sequence.h"
#include "scxml_location.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

static scxml_expr_status sequence_report(
    scxml_expr_diagnostic *diagnostic,
    scxml_expr_status status, size_t byte_offset,
    const char *message) {
    if (diagnostic != NULL) {
        memset(diagnostic, 0, sizeof(*diagnostic));
        diagnostic->status = status;
        diagnostic->byte_offset = byte_offset;
        if (message != NULL)
            (void)snprintf(diagnostic->message, sizeof(diagnostic->message),
                           "%s", message);
    }
    return status;
}

scxml_expr_status scxml_sequence_compile(
    scxml_sequence_program *out,
    const char *location, size_t location_size,
    const cmeta_data_desc *root, size_t max_path_depth,
    scxml_expr_diagnostic *diagnostic) {
    scxml_location resolved = {0};
    const cmeta_data_collection_ops *ops;
    const cmeta_data_desc *element;
    scxml_expr_status status;
    if (out == NULL || out->root != NULL)
        return sequence_report(diagnostic, SCXML_EXPR_INVALID_ARGUMENT, 0u,
                               "invalid SCXML sequence compile arguments");
    status = scxml_location_compile(&resolved, location, location_size,
        root, max_path_depth, false, diagnostic);
    if (status != SCXML_EXPR_OK) return status;

    ops = cmeta_data_collection_ops_of(resolved.value);
    element = cmeta_data_collection_element_data(resolved.value);
    if (resolved.value->kind != CMETA_DATA_SEQUENCE || ops == NULL ||
        ops->borrow == NULL || ops->borrow->size == NULL ||
        (ops->flags & CMETA_DATA_COLLECTION_ORDERED) == 0u ||
        element == NULL || !cmeta_type_desc_valid(element->storage_type))
        return sequence_report(diagnostic, SCXML_EXPR_TYPE_MISMATCH, 0u,
                               "SCXML array requires a concrete ordered sequence");
    *out = (scxml_sequence_program){
        .root = root, .collection = resolved.value, .element = element,
        .offset = resolved.offset, .storage_size = resolved.storage_size
    };
    return sequence_report(diagnostic, SCXML_EXPR_OK, 0u, NULL);
}

scxml_expr_status scxml_sequence_open(
    const scxml_sequence_program *program,
    const void *root_object,
    cmeta_data_collection_borrow_cursor *out_cursor, size_t *out_length,
    scxml_expr_diagnostic *diagnostic) {
    cmeta_data_collection_borrow_cursor cursor = {0};
    size_t length;
    if (program == NULL || program->collection == NULL ||
        root_object == NULL || out_cursor == NULL || out_length == NULL)
        return sequence_report(diagnostic, SCXML_EXPR_INVALID_ARGUMENT, 0u,
                               "invalid SCXML sequence open arguments");
    if (cmeta_data_collection_borrow_begin(
            program->collection,
            (const unsigned char *)root_object + program->offset,
            &cursor) != CMETA_OK ||
        !cmeta_data_desc_equal(cursor.element, program->element) ||
        cmeta_data_collection_borrow_size(&cursor, &length) != CMETA_OK)
        return sequence_report(diagnostic, SCXML_EXPR_EVALUATION_ERROR, 0u,
                               "CMeta sequence borrow failed");
    *out_cursor = cursor;
    *out_length = length;
    return sequence_report(diagnostic, SCXML_EXPR_OK, 0u, NULL);
}
