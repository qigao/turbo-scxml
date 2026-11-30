#ifndef TURBO_VOICEXML_DIALOG_MANAGER_H
#define TURBO_VOICEXML_DIALOG_MANAGER_H

#include <ccxml/ccxml.h>
#include <voicexml/resource.h>
#include <voicexml/submit_resource.h>
#include <voicexml/voicexml.h>

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define VXML_DIALOG_MANAGER_CONFIG_ABI_V4 4u
#define VXML_DIALOG_EVENT_SINK_ABI_V1 1u

typedef enum vxml_dialog_event_sink_status {
    VXML_DIALOG_EVENT_ACCEPTED = 0,
    VXML_DIALOG_EVENT_FULL,
    VXML_DIALOG_EVENT_CLOSED,
    VXML_DIALOG_EVENT_INVALID_ARGUMENT
} vxml_dialog_event_sink_status;

/** Callback-scoped manager Event. Copy any retained bytes and typed result
 * entries before returning. A successful dialog.exit may carry expr or
 * namelist; dialog.disconnect may carry namelist. FULL retains the owning
 * Session unchanged. ACCEPTED releases an exited Session, but a disconnect
 * Session remains suspended until termination, confirmed detach, or manager
 * close. connection_id_size == 0 denotes no associated Connection. */
typedef struct vxml_dialog_event_v1 {
    uint32_t abi_version;
    size_t struct_size;
    const char *name;
    size_t name_size;
    const char *dialog_id;
    size_t dialog_id_size;
    const char *connection_id;
    size_t connection_id_size;
    vxml_status voice_status;
    vxml_exit_result_view result;
    /* Exact VoiceXML status identifier on failure; absent on success.
     * Project this byte view to CCXML event$.reason without translation. */
    const char *reason;
    size_t reason_size;
} vxml_dialog_event_v1;

/**
 * Nonblocking Event publication boundary.
 *
 * FULL publishes nothing and leaves the manager row pending for a later
 * run_ready(). CLOSED publishes nothing and makes progress visibly fail.
 */
typedef struct vxml_dialog_event_sink_v1 {
    uint32_t abi_version;
    size_t struct_size;
    vxml_dialog_event_sink_status (*try_publish)(
        void *user, const vxml_dialog_event_v1 *event);
} vxml_dialog_event_sink_v1;

typedef struct vxml_document_store vxml_document_store;

#define VXML_SESSION_FACTORY_ABI_V1 1u

typedef struct vxml_session_factory_v1 {
    uint32_t abi_version;
    size_t struct_size;
    vxml_status (*init)(
        void *user,
        vxml_session *session,
        const vxml_program *program);

    /**
     * Optional synchronous SCRIPTING handoff. The callback borrows
     * session and the current absolute document URI only until return; it must
     * settle all script-resource leases and must not reenter the manager.
     * Execute one pending script and resume the Session, returning its status.
     * A failure publishes error.dialog.notstarted before dialog.started,
     * or error.dialog after it, with that status. No script is
     * executed by effect-ticket commit or retried because the Event sink is FULL.
     *
     * Supply this callback together with a nonzero max_script_steps, or leave
     * both zero. The full current factory layout is required. The manager copies the table and borrows
     * user until destruction. See docs/specs/voicexml-dialog-manager.md for a
     * QuickJS adapter example.
     */
    vxml_status (*execute_script)(
        void *user,
        vxml_session *session,
        const char *current_document_uri,
        size_t current_document_uri_size);
    /** Total callback invocations per dialog, including navigation/submit. */
    size_t max_script_steps;

    /**
     * Optional bounded, single-owner asynchronous profile progress. Visit at
     * most one completion or provider admission per call; never wait for a
     * completion. Set out_progressed false when idle. The manager observes
     * Session state after return and follows navigation/submit/script or
     * publishes the terminal Event. It does not repeat dialog.started.
     * No progress callback runs while an Event is blocked by FULL.
     *
     * Supply run_ready and quiesce together, or omit both for manual
     * asynchronous progress.
     */
    vxml_status (*run_ready)(
        void *user, vxml_session *session, bool *out_progressed);
    /**
     * Before every initialized Session is closed/replaced, stop and join its
     * external completion producers. May block; must return only when no
     * producer can enter this Session again. Do not destroy the Session or
     * its providers, or reenter the manager. Session close then settles its
     * tickets/leases through the existing provider cancellation contracts.
     */
    void (*quiesce)(void *user, vxml_session *session);
} vxml_session_factory_v1;

/* A complete factory may pair a DocumentStore compiler with its matching
 * Session initializer. Without a factory the base VoiceXML Session is used. */
/**
 * Canonical DocumentStore-backed configuration. A zero navigation-hop bound
 * disables external navigation and initial fragments. A NULL submit provider
 * disables submit; otherwise navigation and all submit bounds must be positive.
 * The caller owns the Store, which owns immutable fetched Programs. Each
 * dialog retains its generation-safe ref. Submit responses compile through
 * the same Store compiler but remain transient dialog-owned Programs.
 * max_source_bytes also bounds URI-resolution scratch.
 */
typedef struct vxml_dialog_manager_config_v4 {
    uint32_t abi_version;
    size_t struct_size;

    size_t capacity;
    size_t max_source_bytes;
    size_t max_media_type_bytes;
    size_t max_connection_id_bytes;
    size_t max_dialog_id_bytes;
    size_t max_navigation_hops;
    size_t max_submit_response_bytes;
    vxml_limits voice_limits;

    const ccxml_telephony_adapter_v1 *upstream;
    void *upstream_user;

    vxml_document_store *document_store;

    const vxml_submit_resource_adapter_v2 *submit;
    void *submit_user;

    const vxml_dialog_event_sink_v1 *events;
    void *event_user;

    /* Optional runtime profile factory. */
    const vxml_session_factory_v1 *session_factory;
    void *session_factory_user;

    /*
     * Multipart SubmitResource bounds, required when submit is enabled.
     */
    size_t max_submit_body_bytes;
    size_t max_submit_parts;
    size_t max_submit_boundary_bytes;
    size_t max_submit_header_bytes;
    size_t max_submit_segments;
} vxml_dialog_manager_config_v4;

typedef struct vxml_dialog_manager_stats {
    size_t capacity;
    size_t active;
    size_t reserved;
    size_t pending;
    size_t prepared;
    size_t event_pending;
    uint64_t accepted_operations;
    uint64_t discarded_operations;
    uint64_t rejected_full;
    uint64_t stale_operations;
    bool closed;
} vxml_dialog_manager_stats;

typedef struct vxml_dialog_manager {
    void *impl;
} vxml_dialog_manager;

/** Defaults include bounded capacities but no provider pointers. */
vxml_dialog_manager_config_v4 vxml_dialog_manager_default_config_v4(void);

const char *vxml_dialog_manager_status_string(
    vxml_dialog_manager_status status);

vxml_dialog_manager_status vxml_dialog_manager_init_v4(
    vxml_dialog_manager *manager,
    const vxml_dialog_manager_config_v4 *config);

/**
 * Full-size CCXML telephony decorator. Non-dialog operations forward to the
 * configured upstream adapter. Dialog operations are owned by the manager.
 */
const ccxml_telephony_adapter_v1 *vxml_dialog_manager_ccxml_adapter(void);

/** Use this as ccxml_session_config.telephony_user. */
void *vxml_dialog_manager_ccxml_user(vxml_dialog_manager *manager);

/**
 * Serialized owner ingress after the media/telephony owner has confirmed
 * removal of the dialog's current Connection association. Both IDs must
 * match the live dialog, and its disconnect Event must already be accepted.
 * This is not an unjoin request or completion producer: the caller owns the
 * authoritative bridge terminal and its CCXML events. On acceptance, clear
 * the Connection association and schedule normal final processing of the
 * same Session on run_ready(). No user code or event publication runs here.
 * No implicit retry, reattach, or call disconnect is performed.
 */
vxml_dialog_manager_status vxml_dialog_manager_confirm_detach(
    vxml_dialog_manager *manager,
    const char *dialog_id, size_t dialog_id_size,
    const char *connection_id, size_t connection_id_size);

/**
 * Explicit serialized progress point.
 *
 * Visits up to max_work eligible rows, including idle asynchronous progress
 * callbacks, in round-robin order and at most once per row per call.
 * max_work must be positive. This
 * function performs document acquisition, VoiceXML compile/start and Event
 * publication; no such work occurs in effect-ticket commit callbacks.
 */
vxml_dialog_manager_status vxml_dialog_manager_run_ready(
    vxml_dialog_manager *manager,
    size_t max_work,
    size_t *out_processed);

bool vxml_dialog_manager_get_stats(
    const vxml_dialog_manager *manager,
    vxml_dialog_manager_stats *out_stats);

/**
 * Stop new dialog admission, release every manager-owned dialog/program/session
 * row, then close the upstream telephony adapter exactly once.
 */
void vxml_dialog_manager_close(vxml_dialog_manager *manager);

bool vxml_dialog_manager_is_quiescent(
    const vxml_dialog_manager *manager);

/**
 * Destroy only after close and quiescence. Borrowed providers remain caller
 * owned and are never destroyed by the manager.
 */
vxml_dialog_manager_status vxml_dialog_manager_destroy(
    vxml_dialog_manager *manager);

#ifdef __cplusplus
}
#endif

#endif /* TURBO_VOICEXML_DIALOG_MANAGER_H */
