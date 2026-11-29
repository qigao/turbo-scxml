#ifndef SCXML_SEQUENCE_H
#define SCXML_SEQUENCE_H

#include "scxml_expr.h"

typedef struct scxml_sequence_program {
    const cmeta_data_desc *root;
    const cmeta_data_desc *collection;
    const cmeta_data_desc *element;
    size_t offset;
    size_t storage_size;
} scxml_sequence_program;

scxml_expr_status scxml_sequence_compile(
    scxml_sequence_program *out,
    const char *location, size_t location_size,
    const cmeta_data_desc *root, size_t max_path_depth,
    scxml_expr_diagnostic *diagnostic);

/* Open a provider-owned borrowed cursor for an admitted concrete sequence.
 * Borrowed elements remain valid under the provider's lifetime/version
 * contract. Foreach copies them into owned snapshot storage before executing
 * any child action. Failure leaves both outputs unchanged. */
scxml_expr_status scxml_sequence_open(
    const scxml_sequence_program *program,
    const void *root_object,
    cmeta_data_collection_borrow_cursor *out_cursor, size_t *out_length,
    scxml_expr_diagnostic *diagnostic);

#endif
