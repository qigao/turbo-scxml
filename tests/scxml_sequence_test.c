#include "scxml_sequence.h"

#include <cstl/typed.h>
#include <cmeta/data_reflect.h>
#include "tinytest.h"

#include <string.h>

cmeta_type(Vec, SequenceIntVec, int);
cmeta_type(Set, SequenceIntSet, int);

typedef struct scxml_sequence_root {
    SequenceIntVec values;
    SequenceIntSet members;
    int item;
} scxml_sequence_root;

cmeta_reflect_data(scxml_sequence_root, "test.scxml.sequence.root",
    cmeta_data_field(SequenceIntVec, values, &SequenceIntVec_collection_data,
        &SequenceIntVec_cmeta_type)
    cmeta_data_field(SequenceIntSet, members, &SequenceIntSet_collection_data,
        &SequenceIntSet_cmeta_type)
    cmeta_field(int, item)
);

spec("TurboSCXML CMeta reflected sequence bridge") {
  it("resolves a concrete Vec and borrows its ordered elements") {
    scxml_sequence_root root = {0};
    scxml_sequence_program program = {0};
    scxml_expr_diagnostic diagnostic = {0};
    cmeta_data_collection_borrow_cursor cursor = {0};
    size_t length = 0u;
    const void *value = NULL;

    check_equal(SequenceIntVec_construct_init_zero(&root.values), CMETA_OK);
    check_equal(SequenceIntVec_init(&root.values, 2u), STL_OK);
    check_equal(SequenceIntVec_push(&root.values, 17), STL_OK);
    check_equal(SequenceIntVec_push(&root.values, 29), STL_OK);
    check_equal(scxml_sequence_compile(&program, "values", 6u,
        cmeta_reflected_data(scxml_sequence_root), 8u, &diagnostic), SCXML_EXPR_OK);
    check_true(program.collection == &SequenceIntVec_collection_data);
    check_true(program.element == &cmeta_data_int);
    check_equal(program.offset, offsetof(scxml_sequence_root, values));
    check_equal(scxml_sequence_open(&program, &root, &cursor, &length, &diagnostic),
        SCXML_EXPR_OK);
    check_equal(length, (size_t)2u);
    check_equal(cmeta_data_collection_borrow_next(&cursor, &value), CMETA_GEN_VALUE);
    check_equal(*(const int *)value, 17);
    check_equal(cmeta_data_collection_borrow_next(&cursor, &value),
        CMETA_GEN_VALUE_AND_DONE);
    check_equal(*(const int *)value, 29);
    check_equal(cmeta_data_collection_borrow_next(&cursor, &value), CMETA_GEN_DONE);
    SequenceIntVec_destroy(&root.values);
  }

  it("rejects malformed unresolved scalar and non-sequence locations") {
    static const char *const invalid[] = {
        "", ".values", "values.", "missing", "item", "members"};
    static const scxml_expr_status expected[] = {
        SCXML_EXPR_INVALID_ARGUMENT,
        SCXML_EXPR_SYNTAX_ERROR,
        SCXML_EXPR_SYNTAX_ERROR,
        SCXML_EXPR_UNKNOWN_LOCATION,
        SCXML_EXPR_TYPE_MISMATCH,
        SCXML_EXPR_TYPE_MISMATCH};
    size_t index;

    for (index = 0u; index < sizeof(invalid) / sizeof(invalid[0]); ++index) {
        scxml_sequence_program program = {0};
        scxml_expr_diagnostic diagnostic = {0};
        const scxml_expr_status status =
            scxml_sequence_compile(
                &program, invalid[index], strlen(invalid[index]),
                cmeta_reflected_data(scxml_sequence_root), 8u, &diagnostic);
        info("location=%s", invalid[index]);
        check_equal(status, expected[index]);
        check_null(program.root);
    }
  }

}
