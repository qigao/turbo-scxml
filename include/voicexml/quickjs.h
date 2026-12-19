#ifndef TURBO_VOICEXML_QUICKJS_H
#define TURBO_VOICEXML_QUICKJS_H

#include <voicexml/voicexml.h>
#include <voicexml/data_resource.h>
#include <voicexml/resource.h>
#include <voicexml/script_resource.h>
#include <cmeta/data.h>

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define VXML_QUICKJS_COMPILE_OPTIONS_ABI_V1 1u
#define VXML_QUICKJS_SESSION_OPTIONS_ABI_V1 1u
#define VXML_QUICKJS_SCRIPT_EXECUTION_ABI_V1 1u

/**
 * Bounded limits for the opt-in VoiceXML QuickJS script-target profile.
 *
 * No QuickJS ABI type crosses this boundary. These limits bound dynamic
 * expressions, external scripts and the enabled state/data profiles.
 * Each script@srcexpr activation uses a fresh context, importing committed
 * state when configured. A data request shares one context across its URI
 * expression and namelist; its temporary JS variables do not persist into
 * later requests or script targets.
 *
 * The profile does not expose or claim a deterministic QuickJS bytecode
 * instruction-count quota. Runtime safety uses explicit heap/stack bounds,
 * monotonic max_eval_milliseconds, and the conversion/snapshot limits below.
 */
typedef struct vxml_quickjs_compile_options_v1 {
    uint32_t abi_version;
    size_t struct_size;
    size_t max_expression_bytes;
    size_t max_dynamic_script_uri_bytes;
    size_t max_heap_bytes;
    size_t max_stack_bytes;
    uint64_t max_eval_milliseconds;

    /*
     * Optional transactional state. root describes the complete script-visible
     * Reflection VALUE subobject (no VIEW or legacy partial record). With
     * state_owner == NULL, the root is also the entire owned state and
     * state_root_offset must be zero.
     *
     * For a native backing object with hidden resources, state_owner must
     * declare full copy/move/destroy traits; state_root_offset identifies an
     * actual embedded instance of root's native storage type. The caller
     * attests that field identity. The whole backing object is snapshotted
     * and budgeted, but only that subobject is imported/exported.
     * Both descriptors and all provider callbacks remain borrowed by Program.
     */
    const cmeta_data_desc *root;
    const cmeta_type_desc *state_owner;
    size_t state_root_offset;
    size_t max_conversion_depth;
    size_t max_properties;
    size_t max_array_items;
    size_t max_snapshot_bytes;
    size_t max_state_string_bytes;

    /* External source acquisition bounds used by #235 execution. */
    size_t max_resolved_script_uri_bytes;
    size_t max_script_source_bytes;

    /*
     * Optional VoiceXML 2.1 external <data> compiler profile.
     *
     * All three bounds must be positive to enable <data>; all zero disables it.
     */
    size_t max_data_rows;
    size_t max_data_uri_bytes;
    size_t max_data_namelist_fields;
} vxml_quickjs_compile_options_v1;

/**
 * Runtime options for one VoiceXML QuickJS session.
 *
 * External-script execution remains an explicit handoff API. The optional
 * <data> profile uses bounded provider requests. Only authorized XML can
 * supply a named read-only DOM at document or form scope.
 */
typedef struct vxml_quickjs_session_options_v1 {
    uint32_t abi_version;
    size_t struct_size;

    /*
     * Optional initial committed state or complete native backing object.
     * Required when the Program was compiled with a non-NULL root and copied
     * transactionally into Session-owned storage during init.
     */
    const void *initial_state;

    /*
     * Optional external <data> runtime provider.
     *
     * The Session copies the provider operation table and borrows only the
     * user pointer. Unnamed responses are discarded. Named data requires
     * VXML_CMETA_DATA_XML_DOM after provider authorization. Plain XML raises
     * error.noauthorization. The Session owns decoded nodes after lease
     * close. max_data_bytes bounds both one response and the sum of source
     * sizes for all live bindings. Form bindings expire on form re-entry.
     */
    const vxml_cmeta_data_resource_adapter_v1 *data_resources;
    void *data_resource_user;
    size_t max_data_bytes;
    size_t max_data_request_value_bytes;

    /* Optional fetch-audio handoff around one real data provider attempt. */
    const vxml_fetch_audio_adapter_v1 *data_fetch_audio;
    void *data_fetch_audio_user;
} vxml_quickjs_session_options_v1;

/**
 * One explicit external-script execution attempt.
 *
 * The resolver/provider/base URI are borrowed only for this call. The profile
 * performs exactly one ScriptResource acquisition and closes any published
 * lease exactly once before returning.
 */
typedef struct vxml_quickjs_script_execution_v1 {
    uint32_t abi_version;
    size_t struct_size;
    const vxml_document_store *resolver;
    const vxml_script_resource_adapter_v1 *script_resources;
    void *script_resource_user;
    const char *base_document_uri;
    size_t base_document_uri_size;
} vxml_quickjs_script_execution_v1;

#define VXML_QUICKJS_SCRIPT_EXECUTION_V1_INIT \
    {VXML_QUICKJS_SCRIPT_EXECUTION_ABI_V1, \
     sizeof(vxml_quickjs_script_execution_v1), \
     NULL, NULL, NULL, NULL, 0u}

vxml_quickjs_compile_options_v1
vxml_quickjs_default_compile_options(void);

vxml_quickjs_session_options_v1
vxml_quickjs_default_session_options(void);

/**
 * Compile the explicit VoiceXML QuickJS script-target profile.
 *
 * Accepts static script@src plus VoiceXML 2.1 script@srcexpr and the bounded
 * external <data> profile when its explicit bounds are enabled. Dynamic
 * expressions are retained in Program-owned storage and
 * validated once. Base vxml_compile() and
 * vxml_compile_external_script_profile() remain fail-closed for these
 * QuickJS-only additions.
 *
 * With a non-NULL root, compilation rejects unsupported owning snapshot
 * lifecycle with VXML_INVALID_CONTRACT and complete backing storage larger than
 * max_snapshot_bytes with VXML_LIMIT_EXCEEDED. Both failures leave out empty
 * and populate diagnostic when supplied. Session allocation and state copy
 * can still fail at runtime.
 */
vxml_status vxml_compile_quickjs_script_profile(
    const void *bytes, size_t size,
    const vxml_limits *limits,
    const vxml_quickjs_compile_options_v1 *options,
    vxml_program *out,
    vxml_diagnostic *diagnostic);

/**
 * Initialize one Session for a program compiled by this profile.
 *
 * A Program containing <data> requires the data runtime bounds and a
 * V3-capable neutral data-resource adapter. The Session copies adapter
 * operations and owns request scratch; provider user pointers remain borrowed.
 */
vxml_status vxml_session_init_quickjs(
    vxml_session *session,
    const vxml_program *program,
    const vxml_quickjs_session_options_v1 *options);

/**
 * Acquire, execute and settle the currently exposed external script target.
 *
 * Requires VXML_SESSION_SCRIPTING and a Program compiled with a typed CMeta
 * root. Source execution uses a fresh hardened context imported from committed
 * state, exports into typed scratch, publishes atomically, closes the resource
 * lease exactly once, and resumes after the script action.
 */
vxml_status vxml_quickjs_session_execute_script(
    vxml_session *session,
    const vxml_quickjs_script_execution_v1 *execution);

/**
 * Borrow the current committed state (the full native backing object if configured).
 *
 * Valid only for a Session whose Program enabled typed state. The
 * returned object is Session-owned and may change only after a successful
 * transactional script publication.
 */
vxml_status vxml_quickjs_session_state(
    const vxml_session *session,
    const void **out_state);

/** Query the exact Event produced by the last profile-level failure. */
vxml_status vxml_quickjs_session_last_event(
    const vxml_session *session,
    const char **out_event,
    size_t *out_event_size);

#ifdef __cplusplus
}
#endif

#endif
