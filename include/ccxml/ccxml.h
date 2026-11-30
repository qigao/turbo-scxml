#ifndef TURBO_CCXML_H
#define TURBO_CCXML_H

#include <scxml/scxml.h>
#include <voicexml/voicexml.h>

#ifdef __cplusplus
extern "C" {
#endif

#define CCXML_DIAGNOSTIC_CAPACITY 256u
#define CCXML_TELEPHONY_ADAPTER_ABI_V1 1u
#define CCXML_DATAMODEL_ADAPTER_ABI_V1 1u
#define CCXML_CMETA_DATAMODEL_CONFIG_ABI_V1 1u

typedef enum ccxml_status {
    CCXML_OK = 0,
    CCXML_INVALID_ARGUMENT,
    CCXML_XML_ERROR,
    CCXML_ALLOCATION_FAILED,
    CCXML_LIMIT_EXCEEDED,
    CCXML_INVALID_NAMESPACE,
    CCXML_INVALID_VERSION,
    CCXML_INVALID_STRUCTURE,
    CCXML_UNSUPPORTED_FEATURE,
    CCXML_INVALID_EVENT,
    CCXML_ADAPTER_ERROR,
    CCXML_INVALID_CONTRACT,
    CCXML_CLOSED,
    CCXML_BUSY
} ccxml_status;

typedef struct ccxml_limits {
    xml_limits xml;
    size_t max_transitions;
    size_t max_actions;
    /** Retained string budget; also bounds each dynamic send name/type result. */
    size_t max_name_bytes;
    /** Maximum body iterations permitted by one foreach dispatch. */
    size_t max_foreach_iterations;
    /** Maximum typed scope, snapshot, and scratch bytes for one foreach. */
    size_t max_foreach_storage_bytes;
} ccxml_limits;

typedef struct ccxml_diagnostic {
    ccxml_status status;
    xml_location location;
    char message[CCXML_DIAGNOSTIC_CAPACITY];
} ccxml_diagnostic;

typedef struct ccxml_program {
    void *impl;
} ccxml_program;

ccxml_limits ccxml_default_limits(void);

ccxml_status ccxml_compile(
    ccxml_program *out,
    const char *input,
    size_t input_size,
    const ccxml_limits *limits,
    ccxml_diagnostic *diagnostic);

void ccxml_program_destroy(ccxml_program *program);

/** Borrowed event fields valid only for one synchronous dispatch call.
 * Dialog identity is independent of connection and conference identity.
 * An absent optional ID has zero size; a nonempty ID is a NUL-free view.
 * Dialog exit and disconnect results use the same borrowed typed view as
 * VoiceXML. Copy all retained entry/name/string bytes before dispatch
 * returns. Only dialog.exit admits EXPRESSION; both dialog.exit and
 * dialog.disconnect admit NAMELIST. Other events carry EMPTY. */
typedef struct ccxml_event {
    const char *name;
    size_t name_size;
    const char *connection_id;
    size_t connection_id_size;
    const char *conference_id;
    size_t conference_id_size;
    const char *dialog_id;
    size_t dialog_id_size;
    vxml_exit_result_view result;
    /* Optional platform-specific error description, a NUL-free byte view. */
    const char *reason;
    size_t reason_size;
} ccxml_event;

typedef struct ccxml_string_view {
    const char *data;
    size_t size;
} ccxml_string_view;

/** Opaque single-owner condition compiled by a datamodel adapter. */
typedef struct ccxml_condition {
    void *impl;
} ccxml_condition;

/** Opaque single-owner string expression compiled by a datamodel adapter. */
typedef struct ccxml_string_expression {
    void *impl;
} ccxml_string_expression;

/** Borrowed request fields valid only during one prepare callback. */
typedef struct ccxml_accept_request {
    const char *connection_id;
    size_t connection_id_size;
} ccxml_accept_request;

/** Borrowed request fields valid only during one prepare callback. */
typedef struct ccxml_create_call_request {
    const char *destination;
    size_t destination_size;
} ccxml_create_call_request;

/** Borrowed request fields valid only during one prepare callback. */
typedef struct ccxml_disconnect_request {
    const char *connection_id;
    size_t connection_id_size;
} ccxml_disconnect_request;

/** Borrowed request fields valid only during one prepare callback. */
typedef struct ccxml_reject_request {
    const char *connection_id;
    size_t connection_id_size;
} ccxml_reject_request;

/** Borrowed request fields valid only during one prepare callback. */
typedef struct ccxml_redirect_request {
    const char *connection_id;
    size_t connection_id_size;
    const char *destination;
    size_t destination_size;
} ccxml_redirect_request;

/** Borrowed request fields valid only during one prepare callback. */
typedef struct ccxml_join_request {
    const char *id1;
    size_t id1_size;
    const char *id2;
    size_t id2_size;
} ccxml_join_request;

/** Borrowed request fields valid only during one prepare callback. */
typedef struct ccxml_unjoin_request {
    const char *id1;
    size_t id1_size;
    const char *id2;
    size_t id2_size;
} ccxml_unjoin_request;

/** Borrowed request fields valid only during one prepare callback. */
typedef struct ccxml_merge_request {
    const char *connection_id1;
    size_t connection_id1_size;
    const char *connection_id2;
    size_t connection_id2_size;
} ccxml_merge_request;

/** Borrowed request fields valid only during one prepare callback. */
typedef struct ccxml_create_conference_request {
    /** Optional provider lookup/attachment name; empty when omitted. */
    const char *conference_name;
    size_t conference_name_size;
} ccxml_create_conference_request;

/** Borrowed request fields valid only during one prepare callback. */
typedef struct ccxml_destroy_conference_request {
    const char *conference_id;
    size_t conference_id_size;
} ccxml_destroy_conference_request;

/** Borrowed request fields valid only during one prepare callback. */
typedef struct ccxml_dialog_prepare_request {
    const char *source;
    size_t source_size;
    const char *media_type;
    size_t media_type_size;
} ccxml_dialog_prepare_request;

/** Borrowed request fields valid only during one prepare callback. */
typedef struct ccxml_dialog_start_request {
    const char *source;
    size_t source_size;
    const char *media_type;
    size_t media_type_size;
    const char *connection_id;
    size_t connection_id_size;
} ccxml_dialog_start_request;

/** Borrowed request fields valid only during one prepare callback. */
typedef struct ccxml_prepared_dialog_start_request {
    const char *dialog_id;
    size_t dialog_id_size;
    const char *connection_id;
    size_t connection_id_size;
} ccxml_prepared_dialog_start_request;

/** Borrowed request fields valid only during one prepare callback. */
typedef struct ccxml_dialog_terminate_request {
    const char *dialog_id;
    size_t dialog_id_size;
    /** True skips dialog return values and normal hangup handling. */
    bool immediate;
} ccxml_dialog_terminate_request;

/**
 * Synchronous string datamodel boundary copied by session initialization.
 *
 * Validation runs once per compiled location before the session is published.
 * Assignment prepare must copy location/value bytes it retains and must not
 * mutate live state. ACCEPTED transfers one move-only effect ticket; commit
 * performs the already-prepared write without failure or allocation.
 * Neither write operation may retain pointers supplied by the core after
 * returning. Read operations are side-effect free and return bounded borrowed
 * views under the lifetime documented below. Payload reads are side-effect
 * free and return either one scalar or one borrowed CMeta object view.
 */
/* Exact current table. Programs require only the callback groups they use. */
typedef struct ccxml_datamodel_adapter_v1 {
    uint32_t abi_version;
    size_t struct_size;
    scxml_adapter_status (*validate_string_location)(
        void *user, const char *location, size_t location_size,
        const char **out_error);
    scxml_adapter_status (*prepare_assign_string)(
        void *user, const char *location, size_t location_size,
        const char *value, size_t value_size,
        cflow_statechart_effect_ticket *out_ticket,
        const char **out_error);
    /** Optional operations required by readable-location programs. */
    scxml_adapter_status (*validate_readable_string_location)(
        void *user, const char *location, size_t location_size,
        const char **out_error);
    /**
     * Return a borrowed value valid through the immediately following
     * consuming telephony or Event I/O prepare callback. The core does not
     * retain the view.
     */
    scxml_adapter_status (*read_string)(
        void *user, const char *location, size_t location_size,
        ccxml_string_view *out_value, const char **out_error);
    /** Optional operations required by transition-condition programs. */
    scxml_adapter_status (*compile_condition)(
        void *user, const char *source, size_t source_size,
        ccxml_condition *out_condition, const char **out_error);
    /** Evaluate without mutation; event fields are borrowed for this call. */
    scxml_adapter_status (*evaluate_condition)(
        void *user, const ccxml_condition *condition,
        const ccxml_event *event, bool *out_value,
        const char **out_error);
    /** Destroy one successfully compiled condition and clear its handle. */
    void (*destroy_condition)(
        void *user, ccxml_condition *condition);
    /** Optional operations required by non-empty send namelists. */
    scxml_adapter_status (*validate_payload_location)(
        void *user, const char *location, size_t location_size,
        const char **out_error);
    /**
     * Every view returned while materializing one namelist remains valid
     * through the immediately following Event I/O prepare callback. The core
     * and Event I/O provider must not retain any of those views.
     */
    scxml_adapter_status (*read_payload)(
        void *user, const char *location, size_t location_size,
        scxml_content_view *out_value, const char **out_error);
    /** Optional operations required by dynamic string expressions. */
    scxml_adapter_status (*compile_string_expression)(
        void *user, const char *source, size_t source_size,
        ccxml_string_expression *out_expression, const char **out_error);
    /** Return a borrowed string valid through the next provider prepare call. */
    scxml_adapter_status (*evaluate_string_expression)(
        void *user, const ccxml_string_expression *expression,
        const ccxml_event *event, ccxml_string_view *out_value,
        const char **out_error);
    /** Destroy one successfully compiled expression and clear its handle. */
    void (*destroy_string_expression)(
        void *user, ccxml_string_expression *expression);
} ccxml_datamodel_adapter_v1;

/** Opaque owner for the built-in synchronous CMeta datamodel adapter. */
typedef struct ccxml_cmeta_datamodel {
    void *impl;
} ccxml_cmeta_datamodel;

/** Static scalar type of a dialog.exit result. An empty name declares the
 * scalar expr result; a nonempty name declares an exact namelist key.
 * The type is one of the concrete VoiceXML value kinds (not UNDEFINED). */
typedef struct ccxml_exit_result_field {
    vxml_cmeta_name_view name;
    vxml_cmeta_value_kind kind;
} ccxml_exit_result_field;

/**
 * Borrowed CMeta state configuration. Root schema and mutable state must
 * outlive this owner and every session that uses it. Both limits are positive
 * hard bounds. The root must describe the supplied state as a struct.
 * Foreach uses the concrete collection's element data descriptor.
 * Optional result_fields declares all readable result keys/types, borrowed
 * for the lifetime of the adapter. Its count also bounds a named result
 * read; unknown, absent, duplicate or mismatched requested values fail.
 */
typedef struct ccxml_cmeta_datamodel_config_v1 {
    uint32_t abi_version;
    size_t struct_size;
    const cmeta_data_desc *root;
    void *state;
    size_t max_path_depth;
    size_t max_string_bytes;
    const ccxml_exit_result_field *result_fields;
    size_t result_field_count;
} ccxml_cmeta_datamodel_config_v1;

ccxml_status ccxml_cmeta_datamodel_init(
    ccxml_cmeta_datamodel *datamodel,
    const ccxml_cmeta_datamodel_config_v1 *config);

/** Static immutable operations; use the datamodel owner as adapter user. */
const ccxml_datamodel_adapter_v1 *ccxml_cmeta_datamodel_adapter(void);

/** Release adapter bookkeeping; borrowed schema and state are untouched. */
void ccxml_cmeta_datamodel_destroy(ccxml_cmeta_datamodel *datamodel);

/**
 * Versioned telephony bridge copied by session initialization.
 *
 * ACCEPTED transfers one move-only ticket with non-NULL commit and discard
 * callbacks. All retained request bytes must be copied before prepare returns.
 * Close is called exactly once after attachment. Destroy remains busy until
 * is_quiescent reports that no callback can reach the borrowed session/user.
 */
/* Exact current table; optional operations are selected by non-NULL callbacks,
 * never by struct_size prefixes. */
typedef struct ccxml_telephony_adapter_v1 {
    uint32_t abi_version;
    size_t struct_size;
    scxml_adapter_status (*prepare_accept)(
        void *user,
        const ccxml_accept_request *request,
        cflow_statechart_effect_ticket *out_ticket,
        const char **out_error);
    void (*close)(void *user);
    bool (*is_quiescent)(void *user);
    /** Optional operation, required by programs containing createcall. */
    scxml_adapter_status (*prepare_create_call)(
        void *user,
        const ccxml_create_call_request *request,
        cflow_statechart_effect_ticket *out_ticket,
        const char **out_error);
    /** Optional operation, required by programs containing disconnect. */
    scxml_adapter_status (*prepare_disconnect)(
        void *user,
        const ccxml_disconnect_request *request,
        cflow_statechart_effect_ticket *out_ticket,
        const char **out_error);
    /** Optional operation, required by programs containing reject. */
    scxml_adapter_status (*prepare_reject)(
        void *user,
        const ccxml_reject_request *request,
        cflow_statechart_effect_ticket *out_ticket,
        const char **out_error);
    /** Optional operation, required by programs containing redirect. */
    scxml_adapter_status (*prepare_redirect)(
        void *user,
        const ccxml_redirect_request *request,
        cflow_statechart_effect_ticket *out_ticket,
        const char **out_error);
    /** Optional operation, required by programs containing join. */
    scxml_adapter_status (*prepare_join)(
        void *user,
        const ccxml_join_request *request,
        cflow_statechart_effect_ticket *out_ticket,
        const char **out_error);
    /** Optional operation, required by programs containing unjoin. */
    scxml_adapter_status (*prepare_unjoin)(
        void *user,
        const ccxml_unjoin_request *request,
        cflow_statechart_effect_ticket *out_ticket,
        const char **out_error);
    /** Optional operation, required by programs containing merge. */
    scxml_adapter_status (*prepare_merge)(
        void *user,
        const ccxml_merge_request *request,
        cflow_statechart_effect_ticket *out_ticket,
        const char **out_error);
    /**
     * Optional operation, required by createconference programs.
     * ACCEPTED must publish a nonempty borrowed identifier as well as a valid
     * ticket. The identifier remains valid until that ticket is committed or
     * discarded; the core asks its datamodel adapter to copy the identifier
     * before resolving the provider ticket.
     */
    scxml_adapter_status (*prepare_create_conference)(
        void *user,
        const ccxml_create_conference_request *request,
        ccxml_string_view *out_conference_id,
        cflow_statechart_effect_ticket *out_ticket,
        const char **out_error);
    /** Optional operation, required by destroyconference programs. */
    scxml_adapter_status (*prepare_destroy_conference)(
        void *user,
        const ccxml_destroy_conference_request *request,
        cflow_statechart_effect_ticket *out_ticket,
        const char **out_error);
    /**
     * Optional operation, required by dialogstart programs.
     * ACCEPTED must publish a nonempty borrowed identifier as well as a valid
     * ticket. The identifier remains valid until that ticket is committed or
     * discarded; the core asks its datamodel adapter to copy the identifier
     * before resolving the provider ticket.
     */
    scxml_adapter_status (*prepare_dialog_start)(
        void *user,
        const ccxml_dialog_start_request *request,
        ccxml_string_view *out_dialog_id,
        cflow_statechart_effect_ticket *out_ticket,
        const char **out_error);
    /** Optional operation, required by dialogterminate programs. */
    scxml_adapter_status (*prepare_dialog_terminate)(
        void *user,
        const ccxml_dialog_terminate_request *request,
        cflow_statechart_effect_ticket *out_ticket,
        const char **out_error);
    /**
     * Optional operation, required by dialogprepare programs.
     * ACCEPTED must publish a nonempty borrowed identifier as well as a valid
     * ticket. The identifier remains valid until that ticket is committed or
     * discarded; the core asks its datamodel adapter to copy the identifier
     * before resolving the provider ticket.
     */
    scxml_adapter_status (*prepare_dialog_prepare)(
        void *user,
        const ccxml_dialog_prepare_request *request,
        ccxml_string_view *out_dialog_id,
        cflow_statechart_effect_ticket *out_ticket,
        const char **out_error);
    /** Optional operation, required by prepared dialogstart programs. */
    scxml_adapter_status (*prepare_prepared_dialog_start)(
        void *user,
        const ccxml_prepared_dialog_start_request *request,
        cflow_statechart_effect_ticket *out_ticket,
        const char **out_error);
} ccxml_telephony_adapter_v1;

typedef struct ccxml_session_config {
    /** Borrowed immutable program; it must outlive the session. */
    const ccxml_program *program;
    /** Operations are copied; user remains borrowed through destruction. */
    const ccxml_telephony_adapter_v1 *telephony;
    void *telephony_user;
    /** Required when the program reads/writes data or uses conditions. */
    const ccxml_datamodel_adapter_v1 *datamodel;
    void *datamodel_user;
    /**
     * Required by programs containing send or cancel. The shared table
     * supplies the ticket protocol; its user implements CCXML targettype,
     * delayed-send, and cancellation semantics.
     */
    const scxml_event_io_adapter *event_io;
    void *event_io_user;
} ccxml_session_config;

typedef struct ccxml_session {
    void *impl;
} ccxml_session;

ccxml_status ccxml_session_init(
    ccxml_session *session, const ccxml_session_config *config);

/** Dispatch one event and commit or roll back the selected transition. */
ccxml_status ccxml_session_dispatch(
    ccxml_session *session, const ccxml_event *event);

/** Stop accepting events and close each attached adapter exactly once. */
void ccxml_session_close(ccxml_session *session);

bool ccxml_session_is_terminated(const ccxml_session *session);

/** Close and destroy when every adapter is quiescent; otherwise return BUSY. */
ccxml_status ccxml_session_destroy(ccxml_session *session);

#ifdef __cplusplus
}
#endif

#endif /* TURBO_CCXML_H */
