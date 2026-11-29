#ifndef TURBOSCXML_QUICKJS_CMETA_BRIDGE_H
#define TURBOSCXML_QUICKJS_CMETA_BRIDGE_H

#include "cmeta_scope.h"
#include "quickjs_sandbox.h"

#include <cmeta/data.h>

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#if TURBOSCXML_HAS_QUICKJS
#include <quickjs.h>
#endif

typedef struct quickjs_cmeta_limits {
    size_t max_conversion_depth;
    size_t max_properties;
    size_t max_array_items;
    size_t max_snapshot_bytes;
    size_t max_string_bytes;
} quickjs_cmeta_limits;

typedef struct quickjs_cmeta_bridge quickjs_cmeta_bridge;

struct quickjs_cmeta_bridge {
#if TURBOSCXML_HAS_QUICKJS
    JSContext *context;
#endif
    quickjs_cmeta_limits limits;
    const cmeta_data_desc *root;
    size_t properties;
};

typedef enum quickjs_cmeta_state_lifecycle {
    QUICKJS_CMETA_STATE_INVALID = 0,
    QUICKJS_CMETA_STATE_TRIVIAL,
    QUICKJS_CMETA_STATE_NATIVE,
    QUICKJS_CMETA_STATE_REFLECTED
} quickjs_cmeta_state_lifecycle;

/* A successful snapshot owns its admitted descriptor and lifecycle until
 * publication or discard. No caller supplies a second descriptor at cleanup. */
typedef struct quickjs_cmeta_state_scratch {
    const cmeta_data_desc *descriptor;
    quickjs_cmeta_state_lifecycle lifecycle;
    void *allocation;
    void *value;
    bool live;
} quickjs_cmeta_state_scratch;

bool quickjs_cmeta_limits_valid(
    const quickjs_cmeta_limits *limits);

bool quickjs_cmeta_schema_supported(
    const cmeta_data_desc *root,
    const quickjs_cmeta_limits *limits,
    size_t supplemental_properties);

/* Admission for one typed FIA lexical binding, using the same schema walk. */
bool quickjs_cmeta_value_schema_supported(
    const cmeta_data_desc *descriptor,
    size_t depth,
    const quickjs_cmeta_limits *limits,
    size_t *properties);

bool quickjs_cmeta_bridge_init(
    quickjs_cmeta_bridge *bridge,
    quickjs_sandbox_runtime *runtime,
    const cmeta_data_desc *root,
    const quickjs_cmeta_limits *limits);

#if TURBOSCXML_HAS_QUICKJS
JSValue quickjs_cmeta_import_value(
    quickjs_cmeta_bridge *bridge,
    const cmeta_data_desc *descriptor,
    const cmeta_type_desc *storage_type,
    const void *object,
    size_t depth);

bool quickjs_cmeta_export_value(
    quickjs_cmeta_bridge *bridge,
    const cmeta_data_desc *descriptor,
    const cmeta_type_desc *storage_type,
    JSValueConst value,
    void *object,
    size_t depth);

bool quickjs_cmeta_import_root(
    quickjs_cmeta_bridge *bridge,
    const void *state);

bool quickjs_cmeta_export_root(
    quickjs_cmeta_bridge *bridge,
    void *state);
#endif

/* Uses the same owning lifecycle admission as state snapshots. */
bool quickjs_cmeta_state_lifecycle_supported(
    const cmeta_data_desc *root);

/* The same snapshot/move contract for a single lexical binding. */
quickjs_cmeta_state_lifecycle quickjs_cmeta_value_lifecycle_of(
    const cmeta_data_desc *value);

/* Destroy a bound value with its already admitted lifecycle. */
void quickjs_cmeta_value_destroy(
    const cmeta_data_desc *value, void *object,
    quickjs_cmeta_state_lifecycle lifecycle);

bool quickjs_cmeta_state_snapshot(
    quickjs_cmeta_state_scratch *scratch,
    const cmeta_data_desc *root,
    const void *committed,
    size_t max_snapshot_bytes);

bool quickjs_cmeta_value_snapshot(
    quickjs_cmeta_state_scratch *scratch,
    const cmeta_data_desc *value,
    const void *source,
    size_t max_snapshot_bytes);

/* Construct a previously unbound typed binding; no source object is borrowed. */
bool quickjs_cmeta_value_zero_snapshot(
    quickjs_cmeta_state_scratch *scratch,
    const cmeta_data_desc *value, size_t max_snapshot_bytes);

/* Move into unconstructed storage after lifecycle admission. */
void quickjs_cmeta_value_move_construct(
    void *destination, quickjs_cmeta_state_scratch *scratch);

void quickjs_cmeta_state_scratch_destroy(
    quickjs_cmeta_state_scratch *scratch);

void quickjs_cmeta_state_publish(
    void *committed, quickjs_cmeta_state_scratch *scratch);

#endif
