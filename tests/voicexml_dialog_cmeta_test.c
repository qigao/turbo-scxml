#include <voicexml/cmeta.h>
#include <voicexml/dialog_manager.h>
#include <voicexml/document_store.h>
#include <tinytest.h>
#include <stdio.h>
#include <string.h>
#ifdef TURBOSCXML_TEST_QUICKJS_FIA
#include "voicexml_quickjs_fia.h"
#include "voicexml_internal.h"
#include <ccxml/quickjs.h>
#include <cmeta/data_reflect.h>
#include <cmeta/core_data.h>
#endif

typedef struct dialog_value { int value; } dialog_value;
static const cmeta_type_identity root_identity = CMETA_TYPE_ID_ATOM_INIT("test.dialog.cmeta");
static const cmeta_type_traits root_traits = {
    .flags = CMETA_TRAIT_TRIVIAL_COPY | CMETA_TRAIT_TRIVIAL_DESTROY};
static const cmeta_type_desc root_type = {
    .name = "dialog_value", .size = sizeof(dialog_value), .align = _Alignof(dialog_value),
    .kind = CMETA_T_OBJECT, .traits = &root_traits, .identity = &root_identity};
static const cmeta_field_desc layout_fields[] = {
    {"value", "int", offsetof(dialog_value, value), sizeof(int), _Alignof(int), &cmeta_type_int, NULL}};
static const cmeta_struct_desc layout = {
    .name = "dialog_value", .size = sizeof(dialog_value), .align = _Alignof(dialog_value),
    .fields = layout_fields, .field_count = 1u};
static const cmeta_data_field_desc fields[] = {
    {"test.dialog.cmeta.value", "value", offsetof(dialog_value, value), &cmeta_data_int}};
static const cmeta_data_reflection_shape shape = {
    .structure = {.layout = &layout, .fields = fields, .field_count = 1u},
    .struct_size = sizeof(cmeta_data_reflection_shape),
    .mode = CMETA_DATA_REFLECTION_VALUE};
static const cmeta_data_desc root_data = {
    .struct_size = sizeof(cmeta_data_desc), .abi_version = CMETA_DATA_DESC_REFLECTION_ABI_VERSION,
    .stable_id = "test.dialog.cmeta", .display_name = "dialog_value",
    .kind = CMETA_DATA_STRUCT, .storage_type = &root_type, .shape = &shape};

enum { DIALOG_CAPACITY = 2, EVENT_CAPACITY = 8 };
typedef struct dialog_probe dialog_probe;
typedef struct collect_probe {
    dialog_probe *owner;
    vxml_session *session;
    uint64_t generation;
    size_t prepares, commits, cancels, progress_calls, barriers;
    bool stopped;
#ifdef TURBOSCXML_TEST_QUICKJS_FIA
    char bound_uri[256];
#endif
} collect_probe;
struct dialog_probe {
    vxml_document_store store;
    vxml_dialog_manager manager;
    collect_probe collect[DIALOG_CAPACITY];
    size_t inits, opens, closes, event_count;
    size_t data_opens, data_closes, audio_begins, audio_finishes;
    const char *source;
    const char *next_source;
    const char *events[EVENT_CAPACITY];
    vxml_status statuses[EVENT_CAPACITY];
    bool full;
    vxml_status progress_status;
    int64_t last_exit_value;
    vxml_cmeta_exit_kind last_exit_kind;
    size_t last_exit_count;
    char last_exit_name[32];
    char accepted_dialog_id[256], accepted_connection_id[256], accepted_result_name[32];
    char accepted_reason[64];
    vxml_cmeta_exit_entry accepted_result_entry;
    vxml_exit_result_view accepted_result;
#ifdef TURBOSCXML_TEST_QUICKJS_FIA
    const char *script;
    size_t script_opens, script_closes;
    vxml_script_resource_status script_status;
    size_t submit_opens, submit_closes;
    char script_uri[256];
#endif
};

#ifdef TURBOSCXML_TEST_QUICKJS_FIA
static vxml_script_resource_status open_script(void *user, const char *uri, size_t size,
    const char *charset, size_t charset_size, size_t max_bytes, vxml_script_source *out) {
    dialog_probe *probe = user;
    check_less(size, sizeof(probe->script_uri));
    memcpy(probe->script_uri, uri, size);
    probe->script_uri[size] = '\0';
    check_equal(charset_size, (size_t)5u);
    check_equal(charset, "UTF-8", 5u);
    check_not_null(probe->script);
    check_less_equal(strlen(probe->script), max_bytes);
    ++probe->script_opens;
    *out = (vxml_script_source){probe->script, strlen(probe->script), probe};
    return probe->script_status;
}
static void close_script(void *user, vxml_script_source *source) {
    dialog_probe *probe = user;
    check_true(source->lease == probe);
    ++probe->script_closes;
    *source = (vxml_script_source){0};
}
static const vxml_script_resource_adapter_v1 script_adapter = {
    .abi_version = VXML_SCRIPT_RESOURCE_ADAPTER_ABI_V1, .struct_size = sizeof(script_adapter),
    .open = open_script, .close = close_script};
static vxml_submit_resource_status submit_response(void *user,
    const vxml_submit_wire_request_v2 *request, vxml_submit_response *out) {
    dialog_probe *probe = user;
    check_equal(request->method, VXML_SUBMIT_METHOD_POST);
    check_equal(request->uri_size, strlen("https://voice.example/submit"));
    check_equal(request->uri, "https://voice.example/submit", request->uri_size);
    check_equal(request->body_size, (size_t)7u);
    check_equal(request->segment_count, (size_t)1u);
    check_equal(request->segments[0].size, (size_t)7u);
    check_equal(request->segments[0].data, "value=7", 7u);
    ++probe->submit_opens;
    static const char effective_uri[] = "https://voice.example/replies/final.vxml";
    static const char media_type[] = "application/voicexml+xml";
    *out = (vxml_submit_response){.data = probe->next_source, .size = strlen(probe->next_source),
        .media_type = media_type, .media_type_size = sizeof(media_type) - 1u,
        .effective_uri = effective_uri, .effective_uri_size = sizeof(effective_uri) - 1u, .lease = probe};
    return VXML_SUBMIT_RESOURCE_OK;
}
static void close_submit(void *user, vxml_submit_response *response) {
    dialog_probe *probe = user;
    check_true(response->lease == probe);
    ++probe->submit_closes;
    *response = (vxml_submit_response){0};
}
static const vxml_submit_resource_adapter_v2 submit_adapter = {
    .abi_version = VXML_SUBMIT_RESOURCE_ADAPTER_ABI_V2, .struct_size = sizeof(submit_adapter),
    .execute = submit_response, .close = close_submit};
#endif

static vxml_status open_data(void *user, const vxml_cmeta_data_request_v3 *request,
    vxml_cmeta_data_resource_v1 *out) {
    dialog_probe *probe = user;
    static const char payload[] = "23";
    check_equal(request->method, VXML_SUBMIT_METHOD_GET);
    check_equal(request->uri_size, sizeof("config.json") - 1u);
    check_equal(request->uri, "config.json", request->uri_size);
    check_less_equal(sizeof(payload) - 1u, request->max_bytes);
    ++probe->data_opens;
    *out = (vxml_cmeta_data_resource_v1){payload, sizeof(payload) - 1u,
        VXML_CMETA_DATA_JSON, probe};
    return VXML_OK;
}
static void close_data(void *user, vxml_cmeta_data_resource_v1 *resource) {
    dialog_probe *probe = user;
    check_true(resource->lease == probe);
    ++probe->data_closes;
    *resource = (vxml_cmeta_data_resource_v1){0};
}
static const vxml_cmeta_data_resource_adapter_v1 data_adapter = {
    .abi_version = VXML_CMETA_DATA_RESOURCE_ADAPTER_ABI_V1, .struct_size = sizeof(data_adapter),
    .open = open_data, .close = close_data};
static void finish_audio(void *user) { ++((dialog_probe *)user)->audio_finishes; }
static vxml_fetch_audio_begin_result begin_audio(void *user,
    const vxml_fetch_audio_request_v1 *request, vxml_fetch_audio_ticket_v1 *ticket) {
    dialog_probe *probe = user;
    check_equal(request->uri_size, sizeof("wait.wav") - 1u);
    check_equal(request->uri, "wait.wav", request->uri_size);
    ++probe->audio_begins;
    ticket->finish = finish_audio;
    ticket->user = user;
    return VXML_FETCH_AUDIO_STARTED;
}
static const vxml_fetch_audio_adapter_v1 audio_adapter = {
    .abi_version = VXML_FETCH_AUDIO_ADAPTER_ABI_V1, .struct_size = sizeof(audio_adapter),
    .begin = begin_audio};

static void collect_commit(void *user) { ++((collect_probe *)user)->commits; }
static void collect_discard(void *user) { (void)user; }
static void collect_cancel(void *user, uint64_t generation) {
    collect_probe *probe = user;
    check_true(probe->stopped);
    check_equal(generation, probe->generation);
    ++probe->cancels;
}
static vxml_status collect_prepare(void *user, const vxml_cmeta_collect_request_v2 *request,
    vxml_cmeta_collect_ticket_v1 *ticket, const char **error) {
    collect_probe *probe = user;
    (void)error;
    ++probe->prepares;
    probe->generation = request->generation;
    *ticket = (vxml_cmeta_collect_ticket_v1){collect_commit, collect_discard, probe};
    return VXML_OK;
}
static const vxml_cmeta_collect_adapter_v2 collect_adapter = {
    .abi_version = VXML_CMETA_COLLECT_ADAPTER_ABI_V2, .struct_size = sizeof(collect_adapter),
    .capabilities = VXML_CMETA_COLLECT_CAP_SRGS_XML,
    .prepare = collect_prepare, .cancel = collect_cancel};

static vxml_status compile_document(void *user, const void *bytes, size_t size,
    vxml_program *program, vxml_diagnostic *diagnostic) {
    (void)user;
    const vxml_cmeta_compile_options_v1 options = {
        .abi_version = VXML_CMETA_COMPILE_OPTIONS_ABI_V1, .struct_size = sizeof(options),
        .root = &root_data, .max_expression_bytes = 1024u, .max_expression_instructions = 256u,
        .max_expression_operands = 32u, .max_expression_depth = 16u, .max_path_depth = 8u,
        .max_literal_bytes = 1024u, .max_string_bytes = 1024u, .max_scope_slots = 32u,
        .max_scope_storage_bytes = 4096u, .max_conditional_depth = 8u,
        .max_fields = 4u, .max_grammar_bytes = 256u,
        .max_submit_fields = 4u, .max_submit_value_bytes = 128u,
        .max_submit_uri_bytes = 255u,
        .max_external_data_resources = 4u, .max_data_uri_bytes = 128u,
        .max_data_bind_depth = 16u, .max_data_bind_items = 128u,
        .max_data_namelist_fields = 4u, .max_data_request_value_bytes = 128u,
        .max_event_handlers = 8u, .max_event_name_bytes = 64u};
#ifdef TURBOSCXML_TEST_QUICKJS_FIA
    const vxml_quickjs_fia_limits limits = {
        .engine = {1024u, 1024u, 4u * 1024u * 1024u, 256u * 1024u, 100u},
        .values = {16u, 128u, 128u, 4096u, 1024u}};
    vxml_status status = vxml_compile_cmeta_backend(bytes, size, NULL, &options,
        &vxml_quickjs_fia_backend, &limits, program, diagnostic);
#else
    vxml_status status = vxml_compile_cmeta(bytes, size, NULL, &options, program, diagnostic);
#endif
    check(status == VXML_OK, "%s", diagnostic != NULL ? diagnostic->message : "compile failed");
    return status;
}
static vxml_dialog_manager_status open_document(void *user, const char *uri, size_t uri_size,
    const char *media, size_t media_size, size_t max_bytes, const vxml_document_fetch_policy_v1 *policy,
    vxml_dialog_document *out) {
    if (policy != NULL && policy->has_timeout)
        return VXML_DIALOG_MANAGER_DOCUMENT_ERROR;
    dialog_probe *probe = user;
    (void)media; (void)media_size;
    const char *source = probe->source;
    const char suffix[] = "/next.vxml";
    if (probe->next_source != NULL && uri_size >= sizeof(suffix) - 1u &&
        memcmp(uri + uri_size - (sizeof(suffix) - 1u), suffix, sizeof(suffix) - 1u) == 0)
        source = probe->next_source;
    if (strlen(source) > max_bytes) return VXML_DIALOG_MANAGER_DOCUMENT_ERROR;
    ++probe->opens;
    *out = (vxml_dialog_document){.data = source, .size = strlen(source), .lease = probe};
    return VXML_DIALOG_MANAGER_OK;
}
static void close_document(void *user, vxml_dialog_document *document) {
    ++((dialog_probe *)user)->closes;
    *document = (vxml_dialog_document){0};
}
static vxml_status init_session(void *user, vxml_session *session, const vxml_program *program) {
    dialog_probe *probe = user;
    if (probe->inits >= DIALOG_CAPACITY) return VXML_LIMIT_EXCEEDED;
    collect_probe *collect = &probe->collect[probe->inits++];
    collect->session = session;
    collect->owner = probe;
    static const dialog_value initial = {0};
    static const vxml_cmeta_name_view undefined[] = {{"value", 5u}};
    const vxml_cmeta_session_options_v1 options = {
        .abi_version = VXML_CMETA_SESSION_OPTIONS_ABI_V1, .struct_size = sizeof(options),
        .initial_root = &initial, .initially_undefined = undefined, .initially_undefined_count = 1u,
        .max_transaction_bytes = 4096u, .max_execution_steps = 128u,
        .collect = &collect_adapter, .collect_user = collect,
        .data_resources = &data_adapter, .data_resource_user = probe,
        .max_data_bytes = 1024u, .max_data_owned_bytes = 1024u,
        .data_fetch_audio = &audio_adapter, .data_fetch_audio_user = probe,
        .max_event_counters = 16u, .max_event_name_bytes = 64u, .max_event_dispatch_depth = 8u};
#ifdef TURBOSCXML_TEST_QUICKJS_FIA
    const vxml_quickjs_fia_scripts scripts = {&script_adapter, probe, 255u, 1024u};
    vxml_status status = vxml_session_init_quickjs_fia(session, program, &options, &scripts);
#else
    vxml_status status = vxml_session_init_cmeta(session, program, &options);
#endif
    check_equal(status, VXML_OK);
    return status;
}
static collect_probe *find_collect(dialog_probe *probe, vxml_session *session) {
    for (size_t i = 0u; i < probe->inits; ++i)
        if (probe->collect[i].session == session && !probe->collect[i].stopped) return &probe->collect[i];
    return NULL;
}
static vxml_status progress_session(void *user, vxml_session *session, bool *progressed) {
    dialog_probe *probe = user;
    collect_probe *collect = find_collect(probe, session);
    if (collect == NULL) return VXML_INVALID_STATE;
#ifdef TURBOSCXML_TEST_QUICKJS_FIA
    const vxml_session_document_context *document = &((vxml_session_impl *)session->impl)->document_context;
    if (collect->bound_uri[0] == '\0') {
        check_less(document->uri_size, sizeof(collect->bound_uri));
        memcpy(collect->bound_uri, document->uri, document->uri_size);
        collect->bound_uri[document->uri_size] = '\0';
    }
#endif
    ++collect->progress_calls;
    *progressed = false;
    if (probe->progress_status != VXML_OK) return probe->progress_status;
    return vxml_session_cmeta_run_ready(session, progressed);
}
static void quiesce_session(void *user, vxml_session *session) {
    collect_probe *collect = find_collect(user, session);
    check_not_null(collect);
    check_not_null(session->impl);
#ifdef TURBOSCXML_TEST_QUICKJS_FIA
    if (collect->bound_uri[0] != '\0')
        check_equal(((vxml_session_impl *)session->impl)->document_context.uri, collect->bound_uri);
#endif
    ++collect->barriers;
    collect->stopped = true;
}
/* Observe callback-scoped data, including rejected FULL attempts. Only copy
 * scalar data and name bytes; never retain Session-owned pointers. */
static void observe_exit(dialog_probe *probe, const vxml_dialog_event_v1 *event) {
    if ((strcmp(event->name, "dialog.exit") != 0 &&
         strcmp(event->name, "dialog.disconnect") != 0) ||
        event->voice_status != VXML_OK) {
        check_equal(event->result.kind, VXML_CMETA_EXIT_EMPTY);
        check_equal(event->result.count, (size_t)0u);
        return;
    }
    probe->last_exit_kind = event->result.kind;
    probe->last_exit_count = event->result.count;
    probe->last_exit_name[0] = '\0';
    if (event->result.kind == VXML_CMETA_EXIT_EMPTY) {
        check_equal(event->result.count, (size_t)0u);
        return;
    }
    check_equal(event->result.count, (size_t)1u);
    check_not_null(event->result.entries);
    const vxml_cmeta_exit_entry *entry = &event->result.entries[0];
    if (event->result.kind == VXML_CMETA_EXIT_EXPRESSION) {
        check_equal(entry->name.size, (size_t)0u);
        check_null(entry->name.data);
    } else {
        check_equal(event->result.kind, VXML_CMETA_EXIT_NAMELIST);
        check_less(entry->name.size, sizeof(probe->last_exit_name));
        memcpy(probe->last_exit_name, entry->name.data, entry->name.size);
        probe->last_exit_name[entry->name.size] = '\0';
    }
    check_equal(entry->value.kind, VXML_CMETA_VALUE_SINT);
    probe->last_exit_value = entry->value.data.sint;
}

static vxml_dialog_event_sink_status publish(void *user, const vxml_dialog_event_v1 *event) {
    dialog_probe *probe = user;
    observe_exit(probe, event);
    if (probe->full) return VXML_DIALOG_EVENT_FULL;
    if (probe->event_count == EVENT_CAPACITY) return VXML_DIALOG_EVENT_FULL;
    /* Copy the accepted result and identity before Session destruction.
       This existing fixture retains one scalar or one named integer. */
    check_less(event->dialog_id_size, sizeof(probe->accepted_dialog_id));
    check_less(event->connection_id_size, sizeof(probe->accepted_connection_id));
    memcpy(probe->accepted_dialog_id, event->dialog_id, event->dialog_id_size);
    probe->accepted_dialog_id[event->dialog_id_size] = '\0';
    if (event->connection_id_size != 0u)
        memcpy(probe->accepted_connection_id, event->connection_id, event->connection_id_size);
    probe->accepted_connection_id[event->connection_id_size] = '\0';
    check_less(event->reason_size, sizeof(probe->accepted_reason));
    if (event->reason_size != 0u)
        memcpy(probe->accepted_reason, event->reason, event->reason_size);
    probe->accepted_reason[event->reason_size] = '\0';
    probe->accepted_result = (vxml_exit_result_view){0};
    probe->accepted_result_entry = (vxml_cmeta_exit_entry){0};
    if (event->result.kind != VXML_CMETA_EXIT_EMPTY) {
        const vxml_cmeta_exit_entry *entry = &event->result.entries[0];
        probe->accepted_result_entry.value = entry->value;
        if (entry->name.size != 0u) {
            check_less(entry->name.size, sizeof(probe->accepted_result_name));
            memcpy(probe->accepted_result_name, entry->name.data, entry->name.size);
            probe->accepted_result_entry.name = (vxml_cmeta_name_view){
                probe->accepted_result_name, entry->name.size};
        }
        probe->accepted_result = (vxml_exit_result_view){
            event->result.kind, &probe->accepted_result_entry, 1u};
    }
    /* Manager event names have static lifetime. */
    probe->events[probe->event_count] = event->name;
    probe->statuses[probe->event_count++] = event->voice_status;
    return VXML_DIALOG_EVENT_ACCEPTED;
}
static scxml_adapter_status accept_call(void *user, const ccxml_accept_request *request,
    cflow_statechart_effect_ticket *ticket, const char **error) {
    (void)user; (void)request; (void)ticket; (void)error;
    return SCXML_ADAPTER_ERROR_EXECUTION;
}
static void result_accept_commit(void *user) { ++*(size_t *)user; }
static void result_accept_discard(void *user) { (void)user; }
static scxml_adapter_status result_accept(void *user, const ccxml_accept_request *request,
    cflow_statechart_effect_ticket *ticket, const char **error) {
    (void)error;
    check_equal(request->connection_id_size, (size_t)4u);
    check_equal(request->connection_id, "call", 4u);
    *ticket = (cflow_statechart_effect_ticket){
        result_accept_commit, result_accept_discard, user};
    return SCXML_ADAPTER_ACCEPTED;
}
static void close_upstream(void *user) { (void)user; }
static bool upstream_quiescent(void *user) { (void)user; return true; }
static vxml_dialog_manager_config_v4 setup(dialog_probe *probe, vxml_session_factory_v1 *factory) {
    static const vxml_dialog_document_adapter_v1 documents = {
        .abi_version = VXML_DIALOG_DOCUMENT_ADAPTER_ABI_V1, .struct_size = sizeof(documents),
        .open = open_document, .close = close_document};
    static const vxml_document_compile_adapter_v1 compiler = {
        .abi_version = VXML_DOCUMENT_COMPILE_ADAPTER_ABI_V1, .struct_size = sizeof(compiler),
        .compile = compile_document};
    static const ccxml_telephony_adapter_v1 upstream = {
        .abi_version = CCXML_TELEPHONY_ADAPTER_ABI_V1, .struct_size = sizeof(upstream),
        .prepare_accept = accept_call, .close = close_upstream, .is_quiescent = upstream_quiescent};
    static const vxml_dialog_event_sink_v1 events = {
        .abi_version = VXML_DIALOG_EVENT_SINK_ABI_V1, .struct_size = sizeof(events), .try_publish = publish};
    vxml_document_store_config_v1 store = {
        .abi_version = VXML_DOCUMENT_STORE_CONFIG_ABI_V1, .struct_size = sizeof(store),
        .application_uri = "https://voice.example/root.vxml",
        .capacity = 2u, .max_uri_bytes = 255u, .max_document_bytes = 4096u,
        .max_cache_bytes = 8192u, .documents = &documents, .document_user = probe, .compiler = &compiler};
    store.application_uri_size = strlen(store.application_uri);
    store.voice_limits = vxml_default_limits();
    check_equal(vxml_document_store_init(&probe->store, &store), VXML_DOCUMENT_STORE_OK);
    *factory = (vxml_session_factory_v1){
        .abi_version = VXML_SESSION_FACTORY_ABI_V1, .struct_size = sizeof(*factory),
        .init = init_session, .run_ready = progress_session, .quiesce = quiesce_session};
    vxml_dialog_manager_config_v4 config = vxml_dialog_manager_default_config_v4();
    config.capacity = DIALOG_CAPACITY;
    config.upstream = &upstream;
    config.document_store = &probe->store;
    config.events = &events;
    config.event_user = probe;
    config.session_factory = factory;
    config.session_factory_user = probe;
    return config;
}
static ccxml_string_view start_dialog(dialog_probe *probe) {
    const ccxml_telephony_adapter_v1 *adapter = vxml_dialog_manager_ccxml_adapter();
    const ccxml_dialog_start_request request = {
        .source = "dialog.vxml", .source_size = sizeof("dialog.vxml") - 1u,
        .media_type = "application/voicexml+xml", .media_type_size = sizeof("application/voicexml+xml") - 1u,
        .connection_id = "call", .connection_id_size = sizeof("call") - 1u};
    ccxml_string_view id = {0};
    cflow_statechart_effect_ticket ticket = {0};
    check_equal(adapter->prepare_dialog_start(vxml_dialog_manager_ccxml_user(&probe->manager),
        &request, &id, &ticket, NULL), SCXML_ADAPTER_ACCEPTED);
    ticket.commit(ticket.user);
    return id;
}
static void tick(dialog_probe *probe) {
    size_t processed = 0u;
    check_equal(vxml_dialog_manager_run_ready(&probe->manager, 1u, &processed), VXML_DIALOG_MANAGER_OK);
    check_equal(processed, (size_t)1u);
}
static void complete(collect_probe *probe, int value) {
    vxml_cmeta_collect_result_slot_v1 completion_slot = {
        .name = {"value", sizeof("value") - 1u},
        .data = &cmeta_data_int,
        .value = &value
    };
    const vxml_cmeta_collect_completion_v3 completion = {
        .abi_version = VXML_CMETA_COLLECT_COMPLETION_ABI_V3, .struct_size = sizeof(completion),
        .generation = probe->generation,
        .slots = &completion_slot, .slot_count = 1u};
    check_equal(vxml_session_cmeta_collect_try_complete(probe->session, &completion),
        VXML_CMETA_COLLECT_INGRESS_ACCEPTED);
}

#ifdef TURBOSCXML_TEST_QUICKJS_FIA
typedef struct language_state {
    tstr id; tstr second_id; int count;
    int expected_first, expected_second, named_result, disconnect_enabled;
} language_state;
cmeta_reflect_value(language_state, "test.dialog.language",
    cmeta_data_field(tstr, id, CMETA_TSTR_DATA_REF, CMETA_TSTR_TYPE_REF)
    cmeta_data_field(tstr, second_id, CMETA_TSTR_DATA_REF, CMETA_TSTR_TYPE_REF)
    cmeta_field(int, count)
    cmeta_field(int, expected_first)
    cmeta_field(int, expected_second)
    cmeta_field(int, named_result)
    cmeta_field(int, disconnect_enabled)
);
typedef struct language_probe {
    dialog_probe *owner;
    language_state state;
    ccxml_quickjs_datamodel datamodel;
    ccxml_program program;
    ccxml_session session;
    tstr name, dialog_id, connection_id;
    vxml_cmeta_exit_entry result_entry;
    char result_name[32];
    char reason[64];
    size_t reason_size;
    vxml_exit_result_view result;
    vxml_status voice_status;
    size_t published, received, disconnects;
    bool pending, full;
} language_probe;

static void language_release_event(language_probe *probe) {
    tstr_free(probe->name);
    tstr_free(probe->dialog_id);
    tstr_free(probe->connection_id);
    probe->name = probe->dialog_id = probe->connection_id = NULL;
    probe->reason_size = 0u;
    probe->result = (vxml_exit_result_view){0};
    probe->result_entry = (vxml_cmeta_exit_entry){0};
    probe->pending = false;
}
/* Test-local single-owner inbox: identity strings and one owned typed result.
 * FULL publishes nothing. Dispatch occurs only after run_ready returns, never
 * by reentering the manager from its sink. Teardown releases an unconsumed row. */
static vxml_dialog_event_sink_status language_publish(void *user, const vxml_dialog_event_v1 *event) {
    language_probe *probe = user;
    observe_exit(probe->owner, event);
    if (probe->full || probe->pending) return VXML_DIALOG_EVENT_FULL;
    check_less_equal(event->name_size, (size_t)64u);
    check_less_equal(event->dialog_id_size, (size_t)255u);
    check_less_equal(event->connection_id_size, (size_t)255u);
    probe->name = tstr_new_len(event->name, event->name_size);
    probe->dialog_id = tstr_new_len(event->dialog_id, event->dialog_id_size);
    probe->connection_id = tstr_new_len(event->connection_id, event->connection_id_size);
    if (probe->name == NULL || probe->dialog_id == NULL || probe->connection_id == NULL) {
        language_release_event(probe);
        return VXML_DIALOG_EVENT_CLOSED;
    }
    if (event->result.kind != VXML_CMETA_EXIT_EMPTY) {
        /* These witnesses return one integer, including a named integer on
           hangup. Copy the name and value before the manager releases Session. */
        check_equal(event->result.count, (size_t)1u);
        const vxml_cmeta_exit_entry *entry = &event->result.entries[0];
        check_equal(entry->value.kind, VXML_CMETA_VALUE_SINT);
        probe->result_entry.value = entry->value;
        if (event->result.kind == VXML_CMETA_EXIT_NAMELIST) {
            check_less(entry->name.size, sizeof(probe->result_name));
            memcpy(probe->result_name, entry->name.data, entry->name.size);
            probe->result_entry.name = (vxml_cmeta_name_view){
                probe->result_name, entry->name.size};
        }
        probe->result = (vxml_exit_result_view){
            event->result.kind, &probe->result_entry, 1u};
    }
    check_less(event->reason_size, sizeof(probe->reason));
    if (event->reason_size != 0u)
        memcpy(probe->reason, event->reason, event->reason_size);
    probe->reason[event->reason_size] = '\0';
    probe->reason_size = event->reason_size;
    probe->voice_status = event->voice_status;
    probe->pending = true;
    ++probe->published;
    return VXML_DIALOG_EVENT_ACCEPTED;
}
static void language_accept_commit(void *user) { ++((language_probe *)user)->received; }
static void language_accept_discard(void *user) { (void)user; }
static scxml_adapter_status language_accept(void *user, const ccxml_accept_request *request,
    cflow_statechart_effect_ticket *ticket, const char **error) {
    (void)error;
    check_equal(request->connection_id_size, (size_t)4u);
    check_equal(request->connection_id, "call", 4u);
    *ticket = (cflow_statechart_effect_ticket){language_accept_commit, language_accept_discard, user};
    return SCXML_ADAPTER_ACCEPTED;
}
static void language_disconnect_commit(void *user) {
    language_probe *probe = user;
    ++probe->received;
    ++probe->disconnects;
}
static scxml_adapter_status language_disconnect(void *user, const ccxml_disconnect_request *request,
    cflow_statechart_effect_ticket *ticket, const char **error) {
    (void)error;
    check_equal(request->connection_id_size, (size_t)4u);
    check_equal(request->connection_id, "call", 4u);
    *ticket = (cflow_statechart_effect_ticket){
        language_disconnect_commit, language_accept_discard, user};
    return SCXML_ADAPTER_ACCEPTED;
}
static void language_init(language_probe *language, dialog_probe *probe,
    vxml_dialog_manager_config_v4 *config) {
    language->owner = probe;
    static const vxml_dialog_event_sink_v1 sink = {
        .abi_version = VXML_DIALOG_EVENT_SINK_ABI_V1, .struct_size = sizeof(sink),
        .try_publish = language_publish};
    static const ccxml_telephony_adapter_v1 upstream = {
        .abi_version = CCXML_TELEPHONY_ADAPTER_ABI_V1, .struct_size = sizeof(upstream),
        .prepare_accept = language_accept, .prepare_disconnect = language_disconnect,
        .close = close_upstream, .is_quiescent = upstream_quiescent};
    static const char source[] =
        "<ccxml xmlns='http://www.w3.org/2002/09/ccxml' version='1.0'><eventprocessor>"
        "<transition event='go'><dialogstart dialogid='id' src=\"('app'+count+'.vxml')\" "
        "connectionid='event$.connectionid'/></transition>"
        "<transition event='go2'><dialogstart dialogid='second_id' src=\"('app'+count+'.vxml')\" "
        "connectionid='event$.connectionid'/></transition>"
        "<transition event='stop'><dialogterminate dialogid='id'/></transition>"
        "<transition event='abort'><dialogterminate dialogid='id' immediate='true'/></transition>"
        "<transition event='dialog.disconnect' cond=\"disconnect_enabled === 1 "
        "&amp;&amp; event$.dialogid === id &amp;&amp; event$.connectionid === 'call' "
        "&amp;&amp; event$.values.value === 7\"><disconnect/></transition>"
        "<transition event='connection.disconnected'><dialogterminate dialogid='id'/></transition>"
        "<transition event='dialog.started' cond=\"event$.name === 'dialog.started' "
        "&amp;&amp; event$.connectionid === 'call' "
        "&amp;&amp; (event$.dialogid === id || event$.dialogid === second_id)\"><accept/></transition>"
        "<transition event='dialog.exit' cond=\"event$.name === 'dialog.exit' "
        "&amp;&amp; event$.connectionid === 'call' "
        "&amp;&amp; ((event$.dialogid === id &amp;&amp; "
        "(named_result === 2 ? event$.values === undefined : "
        "(named_result ? event$.values.value === expected_first : event$.values === expected_first))) "
        "|| (event$.dialogid === second_id &amp;&amp; event$.values === expected_second))\">"
        "<accept/></transition>"
        "<transition event='error.dialog' cond=\"event$.name === 'error.dialog' "
        "&amp;&amp; event$.reason === 'VXML_SEMANTIC_ERROR' "
        "&amp;&amp; event$.connectionid === 'call' "
        "&amp;&amp; (event$.dialogid === id || event$.dialogid === second_id)\"><accept/></transition>"
        "</eventprocessor></ccxml>";
    config->events = &sink;
    config->event_user = language;
    config->upstream = &upstream;
    config->upstream_user = language;
    check_equal(vxml_dialog_manager_init_v4(&probe->manager, config), VXML_DIALOG_MANAGER_OK);
    language->state.count = 7;
    language->state.expected_first = 49;
    language->state.expected_second = 81;
    ccxml_quickjs_datamodel_config_v1 datamodel = ccxml_quickjs_default_datamodel_config();
    datamodel.state_config.root = cmeta_reflected_data(language_state);
    datamodel.state_config.state = &language->state;
    datamodel.state_config.max_string_bytes = 255u;
    check_equal(ccxml_quickjs_datamodel_init(&language->datamodel, &datamodel), CCXML_OK);
    check_equal(ccxml_compile(&language->program, source, sizeof(source) - 1u, NULL, NULL), CCXML_OK);
    const ccxml_session_config session = {
        .program = &language->program,
        .datamodel = ccxml_quickjs_datamodel_adapter(), .datamodel_user = &language->datamodel,
        .telephony = vxml_dialog_manager_ccxml_adapter(),
        .telephony_user = vxml_dialog_manager_ccxml_user(&probe->manager)};
    check_equal(ccxml_session_init(&language->session, &session), CCXML_OK);
}
static void language_dispatch(language_probe *probe, const char *name) {
    const ccxml_event event = {.name = name, .name_size = strlen(name),
        .connection_id = "call", .connection_id_size = 4u};
    check_equal(ccxml_session_dispatch(&probe->session, &event), CCXML_OK);
}
static void language_receive(language_probe *probe, const char *name,
    vxml_status status, const char *expected_id) {
    check_true(probe->pending);
    check_equal(probe->name, name);
    check_equal(probe->dialog_id, expected_id);
    check_equal(probe->connection_id, "call");
    check_equal(probe->voice_status, status);
    const ccxml_event event = {.name = probe->name, .name_size = tstr_len(probe->name),
        .connection_id = probe->connection_id, .connection_id_size = tstr_len(probe->connection_id),
        .dialog_id = probe->dialog_id, .dialog_id_size = tstr_len(probe->dialog_id),
        .result = probe->result, .reason = probe->reason_size != 0u ? probe->reason : NULL,
        .reason_size = probe->reason_size};
    const size_t received = probe->received;
    check_equal(ccxml_session_dispatch(&probe->session, &event), CCXML_OK);
    const bool ignored_disconnect =
        strcmp(name, "dialog.disconnect") == 0 && probe->state.disconnect_enabled == 0;
    check_equal(probe->received, received + (ignored_disconnect ? 0u : 1u));
    language_release_event(probe);
}
static void language_collect(language_probe *language, dialog_probe *probe) {
    language_dispatch(language, "go");
    check_not_null(language->state.id);
    check_greater(tstr_len(language->state.id), (size_t)0u);
    tick(probe);
    language_receive(language, "dialog.started", VXML_OK, language->state.id);
    tick(probe);
    check_equal(probe->collect[0].commits, (size_t)1u);
    check_equal(probe->collect[0].bound_uri, "https://voice.example/app7.vxml");
    check_equal(probe->script_opens, (size_t)0u);
}

spec("CCXML language with asynchronous QuickJS FIA dialogs") {
    static dialog_probe probe;
    static language_probe language;
    static vxml_session_factory_v1 factory;
    static vxml_dialog_manager_config_v4 config;
    before_each() {
        probe = (dialog_probe){0};
        language = (language_probe){0};
        probe.source = "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1' datamodel='cmeta'>"
            "<form><field name='value'><grammar type='application/srgs+xml' src='a'/>"
            "<filled><script src='scripts/filled.js'/><exit expr='value'/></filled></field></form></vxml>";
        probe.script = "dialog.value = application.value ** 2;";
        config = setup(&probe, &factory);
        language_init(&language, &probe, &config);
    }
    after_each() {
        ccxml_session_close(&language.session);
        check_equal(ccxml_session_destroy(&language.session), CCXML_OK);
        ccxml_program_destroy(&language.program);
        ccxml_quickjs_datamodel_destroy(&language.datamodel);
        vxml_dialog_manager_close(&probe.manager);
        check_equal(vxml_dialog_manager_destroy(&probe.manager), VXML_DIALOG_MANAGER_OK);
        check_equal(vxml_document_store_destroy(&probe.store), VXML_DOCUMENT_STORE_OK);
        language_release_event(&language);
        tstr_free(language.state.id);
        tstr_free(language.state.second_id);
        check_equal(probe.opens, probe.closes);
        check_equal(probe.script_opens, probe.script_closes);
        for (size_t i = 0u; i < probe.inits; ++i)
            check_equal(probe.collect[i].barriers, (size_t)1u);
    }
    it("delivers delayed script exit to CCXML once despite started and exit backpressure") {
        language_dispatch(&language, "go");
        check_not_null(language.state.id);
        language.full = true;
        size_t processed = 0u;
        for (size_t i = 0u; i < 2u; ++i)
            check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed), VXML_DIALOG_MANAGER_EVENT_FULL);
        check_equal(language.published, (size_t)0u);
        check_equal(probe.inits, (size_t)1u);
        check_equal(probe.opens, (size_t)1u);
        check_equal(probe.collect[0].commits, (size_t)0u);
        language.full = false;
        tick(&probe);
        language_receive(&language, "dialog.started", VXML_OK, language.state.id);
        tick(&probe);
        check_equal(probe.collect[0].bound_uri, "https://voice.example/app7.vxml");
        check_equal(probe.collect[0].commits, (size_t)1u);
        tick(&probe);
        check_equal(language.published, (size_t)1u);
        check_equal(probe.script_opens, (size_t)0u);
        complete(&probe.collect[0], 7);
        language.full = true;
        check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed), VXML_DIALOG_MANAGER_EVENT_FULL);
        const size_t progress_calls = probe.collect[0].progress_calls;
        check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed), VXML_DIALOG_MANAGER_EVENT_FULL);
        check_equal(probe.collect[0].progress_calls, progress_calls);
        check_equal(probe.script_opens, (size_t)1u);
        check_equal(probe.script_closes, (size_t)1u);
        check_equal(probe.last_exit_value, (int64_t)49);
        check_equal(language.received, (size_t)1u);
        language.full = false;
        tick(&probe);
        vxml_dialog_manager_stats stats = {0};
        check_true(vxml_dialog_manager_get_stats(&probe.manager, &stats));
        check_equal(stats.active, (size_t)0u);
        language_receive(&language, "dialog.exit", VXML_OK, language.state.id);
        check_equal(language.received, (size_t)2u);
        check_equal(language.published, (size_t)2u);
        check_equal(probe.collect[0].cancels, (size_t)0u);
    }
    it("returns a recovered external-script failure through dialog.exit to CCXML") {
        probe.source = "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1' datamodel='cmeta'>"
            "<form><field name='value'><grammar type='application/srgs+xml' src='a'/>"
            "<filled><script src='missing.js'/></filled>"
            "<catch event='error.badfetch'><script>value = 13;</script><exit expr='value'/></catch>"
            "</field></form></vxml>";
        probe.script_status = VXML_SCRIPT_RESOURCE_PROVIDER_ERROR;
        language.state.expected_first = 13;
        language_collect(&language, &probe);
        complete(&probe.collect[0], 7);
        tick(&probe);
        language_receive(&language, "dialog.exit", VXML_OK, language.state.id);
        check_equal(probe.last_exit_value, (int64_t)13);
        check_equal(probe.script_opens, (size_t)1u);
        check_equal(probe.script_closes, (size_t)1u);
        check_equal(language.received, (size_t)2u);
    }
    it("routes an unhandled JavaScript failure to the CCXML error transition") {
        probe.script = "throw new Error('failed');";
        language_collect(&language, &probe);
        complete(&probe.collect[0], 7);
        tick(&probe);
        language_receive(&language, "error.dialog", VXML_SEMANTIC_ERROR, language.state.id);
        check_equal(probe.script_opens, (size_t)1u);
        check_equal(probe.script_closes, (size_t)1u);
        check_equal(language.received, (size_t)2u);
    }
    for (size_t mode = 0u; mode < 2u; ++mode) {
    it("terminates pending collection using the CCXML-owned dialog ID (%s)",
        mode != 0u ? "immediate" : "normal") {
        probe.source = "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1' datamodel='cmeta'>"
            "<form><field name='value'><grammar type='application/srgs+xml' src='a'/></field>"
            "<catch event='connection.disconnect.hangup'><assign name='value' expr='23'/>"
            "<exit namelist='value'/></catch></form></vxml>";
        language.state.named_result = mode != 0u ? 2 : 1;
        language.state.expected_first = 23;
        language_collect(&language, &probe);
        language_dispatch(&language, mode != 0u ? "abort" : "stop");
        check_equal(probe.collect[0].barriers, (size_t)0u);
        language.full = true;
        size_t processed = 0u;
        check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed), VXML_DIALOG_MANAGER_EVENT_FULL);
        if (mode != 0u) {
            check_equal(probe.last_exit_kind, VXML_CMETA_EXIT_EMPTY);
            check_equal(probe.last_exit_count, (size_t)0u);
            check_equal(probe.collect[0].barriers, (size_t)1u);
            check_equal(probe.collect[0].cancels, (size_t)1u);
        } else {
            check_equal(probe.last_exit_kind, VXML_CMETA_EXIT_NAMELIST);
            check_equal(probe.last_exit_count, (size_t)1u);
            check_equal(probe.last_exit_name, "value");
            check_equal(probe.last_exit_value, (int64_t)23);
        }
        check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed), VXML_DIALOG_MANAGER_EVENT_FULL);
        check_equal(probe.last_exit_count, mode != 0u ? (size_t)0u : (size_t)1u);
        language.full = false;
        tick(&probe);
        language_receive(&language, "dialog.exit", VXML_OK, language.state.id);
        if (mode == 0u) check_equal(probe.last_exit_value, (int64_t)23);
        check_equal(probe.collect[0].barriers, (size_t)1u);
        check_equal(probe.collect[0].cancels, (size_t)1u);
        check_equal(probe.script_opens, (size_t)0u);
        check_equal(language.published, (size_t)2u);
        check_equal(language.received, (size_t)2u);
    }
    }
    for (size_t decision = 0u; decision < 2u; ++decision) {
    it("routes VoiceXML disconnect through CCXML without premature exit (%s)",
        decision != 0u ? "disconnect" : "ignore") {
        probe.source = "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1' datamodel='cmeta'>"
            "<form><field name='value'><grammar type='application/srgs+xml' src='a'/>"
            "<filled><disconnect namelist='value'/></filled></field>"
            "<catch event='connection.disconnect.hangup'><assign name='value' expr='23'/>"
            "<exit namelist='value'/></catch></form></vxml>";
        language.state.disconnect_enabled = decision != 0u ? 1 : 0;
        language.state.named_result = decision != 0u ? 1 : 2;
        language.state.expected_first = 23;
        language_collect(&language, &probe);
        complete(&probe.collect[0], 7);
        language.full = true;
        size_t processed = 0u;
        check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed),
            VXML_DIALOG_MANAGER_EVENT_FULL);
        const size_t calls = probe.collect[0].progress_calls;
        check_equal(language.published, (size_t)1u);
        check_equal(language.disconnects, (size_t)0u);
        check_equal(probe.last_exit_kind, VXML_CMETA_EXIT_NAMELIST);
        check_equal(probe.last_exit_name, "value");
        check_equal(probe.last_exit_value, (int64_t)7);
        check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed),
            VXML_DIALOG_MANAGER_EVENT_FULL);
        check_equal(probe.last_exit_value, (int64_t)7);
        check_equal(probe.collect[0].progress_calls, calls);
        language.full = false;
        tick(&probe);
        check_equal(language.disconnects, (size_t)0u);
        check_equal(language.result.kind, VXML_CMETA_EXIT_NAMELIST);
        check_equal(language.result_entry.value.data.sint, (int64_t)7);
        language_receive(&language, "dialog.disconnect", VXML_OK, language.state.id);
        check_equal(language.disconnects, decision != 0u ? (size_t)1u : (size_t)0u);
        vxml_dialog_manager_stats stats = {0};
        check_true(vxml_dialog_manager_get_stats(&probe.manager, &stats));
        check_equal(stats.active, (size_t)1u);
        check_equal(stats.event_pending, (size_t)0u);
        check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed),
            VXML_DIALOG_MANAGER_OK);
        check_equal(processed, (size_t)0u);
        check_equal(language.published, (size_t)2u);
        check_equal(probe.collect[0].progress_calls, calls);
        check_equal(probe.collect[0].barriers, (size_t)1u);

        /* Only an application decision ends the retained dialog. */
        language_dispatch(&language, decision != 0u ? "connection.disconnected" : "abort");
        tick(&probe);
        language_receive(&language, "dialog.exit", VXML_OK, language.state.id);
        if (decision != 0u) {
            check_equal(probe.last_exit_kind, VXML_CMETA_EXIT_NAMELIST);
            check_equal(probe.last_exit_value, (int64_t)23);
        } else {
            check_equal(probe.last_exit_kind, VXML_CMETA_EXIT_EMPTY);
        }
        check_equal(probe.collect[0].barriers, (size_t)1u);
        check_equal(language.published, (size_t)3u);
        check_true(vxml_dialog_manager_get_stats(&probe.manager, &stats));
        check_equal(stats.active, (size_t)0u);
    }
    }
    it("retains started before exit when the CCXML event consumer is delayed") {
        language_dispatch(&language, "go");
        tick(&probe);
        check_true(language.pending);
        tick(&probe);
        complete(&probe.collect[0], 7);
        size_t processed = 0u;
        check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed), VXML_DIALOG_MANAGER_EVENT_FULL);
        check_equal(language.published, (size_t)1u);
        check_equal(language.received, (size_t)0u);
        check_equal(probe.script_opens, (size_t)1u);
        language_receive(&language, "dialog.started", VXML_OK, language.state.id);
        tick(&probe);
        language_receive(&language, "dialog.exit", VXML_OK, language.state.id);
        check_equal(language.published, (size_t)2u);
        check_equal(language.received, (size_t)2u);
        check_equal(probe.script_opens, (size_t)1u);
        check_equal(probe.last_exit_value, (int64_t)49);
    }
    it("correlates two live dialogs on one connection through actual CCXML conditions") {
        language_collect(&language, &probe);
        language_dispatch(&language, "go2");
        check_not_null(language.state.second_id);
        check_not_equal(language.state.id, language.state.second_id);
        tick(&probe);
        language_receive(&language, "dialog.started", VXML_OK, language.state.second_id);
        tick(&probe); /* first dialog remains waiting */
        tick(&probe); /* second dialog prepares collect */
        check_equal(probe.inits, (size_t)2u);
        check_equal(probe.collect[0].commits, (size_t)1u);
        check_equal(probe.collect[1].commits, (size_t)1u);

        const ccxml_event foreign = {.name = "dialog.exit",
            .name_size = sizeof("dialog.exit") - 1u,
            .connection_id = "call", .connection_id_size = 4u,
            .dialog_id = "foreign", .dialog_id_size = sizeof("foreign") - 1u};
        check_equal(ccxml_session_dispatch(&language.session, &foreign), CCXML_OK);
        check_equal(language.received, (size_t)2u);

        complete(&probe.collect[1], 9);
        tick(&probe); /* first dialog still awaits its own terminal */
        tick(&probe);
        language_receive(&language, "dialog.exit", VXML_OK, language.state.second_id);
        check_equal(probe.last_exit_value, (int64_t)81);
        check_equal(probe.collect[0].barriers, (size_t)0u);
        check_equal(probe.collect[1].barriers, (size_t)1u);
        complete(&probe.collect[0], 7);
        tick(&probe);
        language_receive(&language, "dialog.exit", VXML_OK, language.state.id);
        check_equal(probe.last_exit_value, (int64_t)49);
        check_equal(language.published, (size_t)4u);
        check_equal(language.received, (size_t)4u);
        check_equal(probe.script_opens, (size_t)2u);
        check_equal(probe.script_closes, (size_t)2u);
    }
    it("quiesces pending media when the owning CCXML Session closes") {
        language_collect(&language, &probe);
        ccxml_session_close(&language.session);
        check_equal(probe.collect[0].barriers, (size_t)1u);
        check_equal(probe.collect[0].cancels, (size_t)1u);
        check_equal(probe.script_opens, (size_t)0u);
        check_equal(language.published, (size_t)1u);
        check_equal(ccxml_session_destroy(&language.session), CCXML_OK);
    }
}
#endif

spec("DialogManager asynchronous CMeta ownership") {
    static dialog_probe probe;
    static vxml_session_factory_v1 factory;
    static vxml_dialog_manager_config_v4 config;
    before_each() {
        probe = (dialog_probe){0};
        probe.source = "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1' datamodel='cmeta'>"
            "<form><field name='value'><grammar type='application/srgs+xml' src='a'/>"
#ifdef TURBOSCXML_TEST_QUICKJS_FIA
            "<filled><script>value = Math.pow(value, 2);</script><exit expr='value'/></filled>"
            "</field></form></vxml>";
#else
            "<filled><exit expr='value'/></filled></field></form></vxml>";
#endif
        config = setup(&probe, &factory);
    }
    after_each() {
        if (probe.manager.impl != NULL) {
            vxml_dialog_manager_close(&probe.manager);
            check_equal(vxml_dialog_manager_destroy(&probe.manager), VXML_DIALOG_MANAGER_OK);
        }
        check_equal(vxml_document_store_destroy(&probe.store), VXML_DOCUMENT_STORE_OK);
        check_equal(probe.opens, probe.closes);
#ifdef TURBOSCXML_TEST_QUICKJS_FIA
        check_equal(probe.script_opens, probe.script_closes);
        check_equal(probe.submit_opens, probe.submit_closes);
#endif
        const size_t expected_barriers = factory.quiesce == NULL ? 0u : 1u;
        for (size_t i = 0; i < probe.inits; ++i) check_equal(probe.collect[i].barriers, expected_barriers);
    }
    it("publishes exit after a real collect completion and does not replay work on FULL") {
        check_equal(vxml_dialog_manager_init_v4(&probe.manager, &config), VXML_DIALOG_MANAGER_OK);
        factory.run_ready = NULL;
        start_dialog(&probe);
        tick(&probe);
        check_equal(probe.events[0], "dialog.started");
        tick(&probe);
        check_equal(probe.collect[0].commits, (size_t)1u);
        tick(&probe);
        check_equal(probe.event_count, (size_t)1u);
        complete(&probe.collect[0], 7);
        probe.full = true;
        size_t processed = 0u;
        check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed), VXML_DIALOG_MANAGER_EVENT_FULL);
        const size_t calls = probe.collect[0].progress_calls;
        check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed), VXML_DIALOG_MANAGER_EVENT_FULL);
        check_equal(probe.collect[0].progress_calls, calls);
        check_equal(probe.collect[0].barriers, (size_t)0u);
        probe.full = false;
        tick(&probe);
        check_equal(probe.events[1], "dialog.exit");
        check_equal(probe.last_exit_kind, VXML_CMETA_EXIT_EXPRESSION);
        check_equal(probe.last_exit_count, (size_t)1u);
#ifdef TURBOSCXML_TEST_QUICKJS_FIA
        check_equal(probe.last_exit_value, (int64_t)49);
#else
        check_equal(probe.last_exit_value, (int64_t)7);
#endif
        check_equal(probe.collect[0].barriers, (size_t)1u);
        check_equal(probe.collect[0].cancels, (size_t)0u);
    }
    it("rotates past idle dialogs and consumes distinct named results through native CCXML") {
        probe.source = "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1' datamodel='cmeta'>"
            "<form><field name='value'><grammar type='application/srgs+xml' src='a'/>"
            "<filled><exit namelist='value'/></filled></field></form></vxml>";
        check_equal(vxml_dialog_manager_init_v4(&probe.manager, &config), VXML_DIALOG_MANAGER_OK);
        char first_id[256], second_id[256];
        const ccxml_string_view first = start_dialog(&probe);
        check_less(first.size, sizeof(first_id));
        memcpy(first_id, first.data, first.size);
        first_id[first.size] = '\0';
        tick(&probe); tick(&probe);
        const ccxml_string_view second = start_dialog(&probe);
        check_less(second.size, sizeof(second_id));
        memcpy(second_id, second.data, second.size);
        second_id[second.size] = '\0';
        tick(&probe);
        check_equal(probe.inits, (size_t)2u);
        tick(&probe); tick(&probe);

        /* A separate native CCXML owner consumes the sink's copied result
           only after the manager has released the originating Session. */
        char source[1600];
        const int length = snprintf(source, sizeof(source),
            "<ccxml xmlns='http://www.w3.org/2002/09/ccxml' version='1.0'>"
            "<eventprocessor><transition event='dialog.exit' cond='"
            "event$.connectionid == &quot;call&quot; &amp;&amp; "
            "((event$.dialogid == &quot;%s&quot; &amp;&amp; event$.values.value == 7) || "
            "(event$.dialogid == &quot;%s&quot; &amp;&amp; event$.values.value == 9))'>"
            "<accept/></transition></eventprocessor></ccxml>", first_id, second_id);
        check_true(length > 0 && (size_t)length < sizeof(source));
        ccxml_program program = {0};
        ccxml_session session = {0};
        ccxml_cmeta_datamodel datamodel = {0};
        dialog_value state = {0};
        size_t accepted = 0u;
        static const ccxml_exit_result_field fields[] = {
            {.name = {"value", 5u}, .kind = VXML_CMETA_VALUE_SINT}};
        const ccxml_cmeta_datamodel_config_v1 data_config = {
            .abi_version = CCXML_CMETA_DATAMODEL_CONFIG_ABI_V1, .struct_size = sizeof(data_config),
            .root = &root_data, .state = &state, .max_path_depth = 4u,
            .max_string_bytes = 255u, .result_fields = fields, .result_field_count = 1u};
        static const ccxml_telephony_adapter_v1 telephony = {
            .abi_version = CCXML_TELEPHONY_ADAPTER_ABI_V1, .struct_size = sizeof(telephony),
            .prepare_accept = result_accept, .close = close_upstream, .is_quiescent = upstream_quiescent};
        const ccxml_session_config ccxml_config = {
            .program = &program, .datamodel = ccxml_cmeta_datamodel_adapter(),
            .datamodel_user = &datamodel, .telephony = &telephony, .telephony_user = &accepted};
        check_equal(ccxml_compile(&program, source, (size_t)length, NULL, NULL), CCXML_OK);
        check_equal(ccxml_cmeta_datamodel_init(&datamodel, &data_config), CCXML_OK);
        check_equal(ccxml_session_init(&session, &ccxml_config), CCXML_OK);

        complete(&probe.collect[1], 9);
        tick(&probe); tick(&probe);
        check_equal(probe.events[2], "dialog.exit");
        check_equal(probe.accepted_dialog_id, second_id);
        check_equal(probe.last_exit_value, (int64_t)9);
        check_equal(probe.collect[0].barriers, (size_t)0u);
        check_equal(probe.collect[1].barriers, (size_t)1u);
        ccxml_event event = {.name = "dialog.exit", .name_size = 11u,
            .connection_id = probe.accepted_connection_id,
            .connection_id_size = strlen(probe.accepted_connection_id),
            .dialog_id = first_id, .dialog_id_size = strlen(first_id),
            .result = probe.accepted_result};
        /* Same connection, wrong dialog/result pairing must not commit. */
        check_equal(ccxml_session_dispatch(&session, &event), CCXML_OK);
        check_equal(accepted, (size_t)0u);
        event.dialog_id = probe.accepted_dialog_id;
        event.dialog_id_size = strlen(probe.accepted_dialog_id);
        check_equal(ccxml_session_dispatch(&session, &event), CCXML_OK);
        check_equal(accepted, (size_t)1u);

        complete(&probe.collect[0], 7);
        tick(&probe);
        check_equal(probe.events[3], "dialog.exit");
        check_equal(probe.accepted_dialog_id, first_id);
        check_equal(probe.last_exit_value, (int64_t)7);
        event.dialog_id_size = strlen(probe.accepted_dialog_id);
        event.result = probe.accepted_result;
        check_equal(ccxml_session_dispatch(&session, &event), CCXML_OK);
        check_equal(accepted, (size_t)2u);
        check_equal(ccxml_session_destroy(&session), CCXML_OK);
        ccxml_cmeta_datamodel_destroy(&datamodel);
        ccxml_program_destroy(&program);
    }
    it("quiesces producers before close cancels the in-flight collect") {
        check_equal(vxml_dialog_manager_init_v4(&probe.manager, &config), VXML_DIALOG_MANAGER_OK);
        start_dialog(&probe); tick(&probe); tick(&probe);
        vxml_dialog_manager_close(&probe.manager);
        check_equal(probe.collect[0].barriers, (size_t)1u);
        check_equal(probe.collect[0].cancels, (size_t)1u);
    }
    it("quiesces once before normal dialog termination dispatches hangup") {
        check_equal(vxml_dialog_manager_init_v4(&probe.manager, &config), VXML_DIALOG_MANAGER_OK);
        const ccxml_string_view id = start_dialog(&probe);
        tick(&probe); tick(&probe);
        const ccxml_dialog_terminate_request request = {
            .dialog_id = id.data, .dialog_id_size = id.size};
        cflow_statechart_effect_ticket ticket = {0};
        check_equal(vxml_dialog_manager_ccxml_adapter()->prepare_dialog_terminate(
            vxml_dialog_manager_ccxml_user(&probe.manager), &request, &ticket, NULL), SCXML_ADAPTER_ACCEPTED);
        ticket.commit(ticket.user);
        check_equal(probe.collect[0].barriers, (size_t)0u);
        tick(&probe);
        check_equal(probe.events[1], "dialog.exit");
        check_equal(probe.collect[0].barriers, (size_t)1u);
        check_equal(probe.collect[0].cancels, (size_t)1u);
    }
    for (size_t mode = 0u; mode < 4u; ++mode) {
    it("consumes startup disconnect and completes final FIA (%s)",
        mode == 0u ? "goto exit" : mode == 1u ? "waiting boundary" :
        mode == 2u ? "resume block result" : "resume block exhaustion") {
        const bool navigate = mode < 2u;
        const bool has_result = mode == 0u || mode == 2u;
        const size_t sessions = navigate ? 2u : 1u;
        probe.source = navigate
            ? "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1' datamodel='cmeta'>"
              "<form><block><assign name='value' expr='17'/>"
              "<disconnect namelist='value'/></block>"
              "<catch event='connection.disconnect.hangup'><goto next='next.vxml'/></catch></form></vxml>"
            : mode == 2u
                ? "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1' datamodel='cmeta'>"
                  "<form><block><assign name='value' expr='17'/>"
                  "<disconnect namelist='value'/></block>"
                  "<block><exit expr='value + 1'/></block>"
                  "<catch event='connection.disconnect.hangup'><assign name='value' expr='value + 6'/>"
                  "</catch></form></vxml>"
                : "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1' datamodel='cmeta'>"
                  "<form><block><assign name='value' expr='17'/>"
                  "<disconnect namelist='value'/></block>"
                  "<block><assign name='value' expr='value + 1'/></block>"
                  "<catch event='connection.disconnect.hangup'><assign name='value' expr='value + 6'/>"
                  "</catch></form></vxml>";
        probe.next_source = !navigate ? NULL : mode == 1u
            ? "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1' datamodel='cmeta'>"
              "<form><field name='value'><grammar type='application/srgs+xml' src='a'/>"
              "<filled><exit expr='99'/></filled></field></form></vxml>"
            : "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1' datamodel='cmeta'>"
              "<form><block><exit expr='23'/></block></form></vxml>";
        check_equal(vxml_dialog_manager_init_v4(&probe.manager, &config), VXML_DIALOG_MANAGER_OK);
        const ccxml_string_view id = start_dialog(&probe);
        probe.full = true;
        size_t processed = 0u;
        check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed),
            VXML_DIALOG_MANAGER_EVENT_FULL);
        check_equal(probe.event_count, (size_t)0u);
        probe.full = false;
        tick(&probe);
        check_equal(probe.event_count, (size_t)2u);
        check_equal(probe.events[0], "dialog.started");
        check_equal(probe.events[1], "dialog.disconnect");
        check_equal(probe.last_exit_kind, VXML_CMETA_EXIT_NAMELIST);
        check_equal(probe.last_exit_value, (int64_t)17);
        check_equal(probe.collect[0].barriers, (size_t)1u);

        /* Consume the copied request data through the native expression engine.
           The hangup handler later publishes a different final result. */
        static const char source[] =
            "<ccxml xmlns='http://www.w3.org/2002/09/ccxml' version='1.0'>"
            "<eventprocessor><transition event='dialog.disconnect' "
            "cond='event$.values.value == 17'><accept/></transition>"
            "</eventprocessor></ccxml>";
        static const ccxml_exit_result_field fields[] = {
            {.name = {"value", 5u}, .kind = VXML_CMETA_VALUE_SINT}};
        static const ccxml_telephony_adapter_v1 telephony = {
            .abi_version = CCXML_TELEPHONY_ADAPTER_ABI_V1, .struct_size = sizeof(telephony),
            .prepare_accept = result_accept, .close = close_upstream,
            .is_quiescent = upstream_quiescent};
        ccxml_program program = {0};
        ccxml_session session = {0};
        ccxml_cmeta_datamodel datamodel = {0};
        dialog_value state = {0};
        size_t accepted = 0u;
        const ccxml_cmeta_datamodel_config_v1 data_config = {
            .abi_version = CCXML_CMETA_DATAMODEL_CONFIG_ABI_V1, .struct_size = sizeof(data_config),
            .root = &root_data, .state = &state, .max_path_depth = 4u,
            .max_string_bytes = 255u, .result_fields = fields, .result_field_count = 1u};
        const ccxml_session_config ccxml_config = {
            .program = &program, .datamodel = ccxml_cmeta_datamodel_adapter(),
            .datamodel_user = &datamodel, .telephony = &telephony, .telephony_user = &accepted};
        const ccxml_event event = {
            .name = "dialog.disconnect", .name_size = sizeof("dialog.disconnect") - 1u,
            .connection_id = probe.accepted_connection_id,
            .connection_id_size = strlen(probe.accepted_connection_id),
            .dialog_id = probe.accepted_dialog_id,
            .dialog_id_size = strlen(probe.accepted_dialog_id),
            .result = probe.accepted_result};
        check_equal(ccxml_compile(&program, source, sizeof(source) - 1u, NULL, NULL), CCXML_OK);
        check_equal(ccxml_cmeta_datamodel_init(&datamodel, &data_config), CCXML_OK);
        check_equal(ccxml_session_init(&session, &ccxml_config), CCXML_OK);
        check_equal(ccxml_session_dispatch(&session, &event), CCXML_OK);
        check_equal(accepted, (size_t)1u);
        check_equal(ccxml_session_destroy(&session), CCXML_OK);
        ccxml_cmeta_datamodel_destroy(&datamodel);
        ccxml_program_destroy(&program);

        check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed),
            VXML_DIALOG_MANAGER_OK);
        check_equal(processed, (size_t)0u);
        const ccxml_dialog_terminate_request request = {
            .dialog_id = id.data, .dialog_id_size = id.size};
        cflow_statechart_effect_ticket ticket = {0};
        check_equal(vxml_dialog_manager_ccxml_adapter()->prepare_dialog_terminate(
            vxml_dialog_manager_ccxml_user(&probe.manager), &request, &ticket, NULL),
            SCXML_ADAPTER_ACCEPTED);
        ticket.discard(ticket.user);
        check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed),
            VXML_DIALOG_MANAGER_OK);
        check_equal(processed, (size_t)0u);
        check_equal(vxml_dialog_manager_ccxml_adapter()->prepare_dialog_terminate(
            vxml_dialog_manager_ccxml_user(&probe.manager), &request, &ticket, NULL),
            SCXML_ADAPTER_ACCEPTED);
        ticket.commit(ticket.user);
        probe.full = true;
        check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed),
            VXML_DIALOG_MANAGER_EVENT_FULL);
        check_equal(probe.inits, sessions);
        check_equal(probe.opens, sessions);
        for (size_t i = 0u; i < sessions; ++i) {
            check_equal(probe.collect[i].progress_calls, (size_t)0u);
            check_equal(probe.collect[i].commits, (size_t)0u);
        }
        check_equal(probe.collect[0].barriers, (size_t)1u);
        check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed),
            VXML_DIALOG_MANAGER_EVENT_FULL);
        check_equal(probe.opens, sessions);
        check_equal(probe.inits, sessions);
        probe.full = false;
        tick(&probe);
        check_equal(probe.event_count, (size_t)3u);
        check_equal(probe.events[2], "dialog.exit");
        check_equal(probe.statuses[2], VXML_OK);
        check_equal(probe.last_exit_kind, has_result
            ? VXML_CMETA_EXIT_EXPRESSION : VXML_CMETA_EXIT_EMPTY);
        if (has_result)
            check_equal(probe.last_exit_value, mode == 2u ? (int64_t)24 : (int64_t)23);
        for (size_t i = 0u; i < sessions; ++i) {
            check_equal(probe.collect[i].barriers, (size_t)1u);
            check_equal(probe.collect[i].commits, (size_t)0u);
        }
    }
    }
    for (size_t placement = 0u; placement < 3u; ++placement) {
    for (size_t final = 0u; final < 2u; ++final) {
    it("fetches data once with correct media admission (%zu, final=%zu)", placement, final) {
        static const char *const sources[] = {
            "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1' datamodel='cmeta'>"
            "<data name='value' src='config.json' fetchaudio='wait.wav'/>"
            "<form><block><exit expr='value'/></block></form></vxml>",
            "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1' datamodel='cmeta'>"
            "<form><data name='value' src='config.json' fetchaudio='wait.wav'/>"
            "<block><exit expr='value'/></block></form></vxml>",
            "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1' datamodel='cmeta'>"
            "<form><block><data name='value' src='config.json' fetchaudio='wait.wav'/>"
            "<exit expr='value'/></block></form></vxml>"};
        probe.source = final != 0u
            ? "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1' datamodel='cmeta'>"
              "<form><block><disconnect/></block>"
              "<catch event='connection.disconnect.hangup'><goto next='next.vxml'/></catch>"
              "</form></vxml>"
            : sources[placement];
        probe.next_source = final != 0u ? sources[placement] : NULL;
        check_equal(vxml_dialog_manager_init_v4(&probe.manager, &config), VXML_DIALOG_MANAGER_OK);
        const ccxml_string_view id = start_dialog(&probe);
        size_t processed = 0u;
        if (final != 0u) {
            tick(&probe);
            check_equal(probe.event_count, (size_t)2u);
            check_equal(probe.events[1], "dialog.disconnect");
            check_equal(probe.data_opens, (size_t)0u);
            const ccxml_dialog_terminate_request request = {
                .dialog_id = id.data, .dialog_id_size = id.size};
            cflow_statechart_effect_ticket ticket = {0};
            check_equal(vxml_dialog_manager_ccxml_adapter()->prepare_dialog_terminate(
                vxml_dialog_manager_ccxml_user(&probe.manager), &request, &ticket, NULL),
                SCXML_ADAPTER_ACCEPTED);
            ticket.commit(ticket.user);
        }
        probe.full = true;
        check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed),
            VXML_DIALOG_MANAGER_EVENT_FULL);
        check_equal(probe.data_opens, (size_t)1u);
        check_equal(probe.data_closes, (size_t)1u);
        const size_t expected_audio = final != 0u ? 0u : 1u;
        check_equal(probe.audio_begins, expected_audio);
        check_equal(probe.audio_finishes, expected_audio);
        check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed),
            VXML_DIALOG_MANAGER_EVENT_FULL);
        probe.full = false;
        tick(&probe);
        check_equal(probe.event_count, final != 0u ? (size_t)3u : (size_t)2u);
        check_equal(probe.events[probe.event_count - 1u], "dialog.exit");
        check_equal(probe.statuses[probe.event_count - 1u], VXML_OK);
        check_equal(probe.last_exit_kind, VXML_CMETA_EXIT_EXPRESSION);
        check_equal(probe.last_exit_value, (int64_t)23);
        check_equal(probe.data_opens, (size_t)1u);
        check_equal(probe.data_closes, (size_t)1u);
        check_equal(probe.audio_begins, expected_audio);
        check_equal(probe.audio_finishes, expected_audio);
    }
    }
    }
    it("resumes the retained final FIA only after confirmed detach") {
        probe.source = "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1' datamodel='cmeta'>"
            "<form><block><assign name='value' expr='17'/>"
            "<disconnect namelist='value'/></block>"
            "<block><exit expr='value + 1'/></block>"
            "<catch event='connection.disconnect.hangup'><assign name='value' expr='value + 6'/>"
            "</catch></form></vxml>";
        check_equal(vxml_dialog_manager_init_v4(&probe.manager, &config), VXML_DIALOG_MANAGER_OK);
        const ccxml_string_view id = start_dialog(&probe);
        char old_id[256];
        check_less(id.size, sizeof(old_id));
        memcpy(old_id, id.data, id.size);
        old_id[id.size] = '\0';
        size_t processed = 0u;
        probe.full = true;
        check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed),
            VXML_DIALOG_MANAGER_EVENT_FULL);
        check_equal(vxml_dialog_manager_confirm_detach(&probe.manager, old_id, id.size,
            "call", 4u), VXML_DIALOG_MANAGER_INVALID_STATE);
        probe.full = false;
        tick(&probe);
        check_equal(probe.event_count, (size_t)2u);
        check_equal(probe.events[1], "dialog.disconnect");
        check_equal(probe.accepted_connection_id, "call");
        check_equal(probe.last_exit_value, (int64_t)17);
        check_equal(probe.collect[0].barriers, (size_t)1u);

        /* Ignoring the request does not advance the retained Session. */
        check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed),
            VXML_DIALOG_MANAGER_OK);
        check_equal(processed, (size_t)0u);
        check_equal(vxml_dialog_manager_confirm_detach(&probe.manager, old_id, id.size,
            "wrong", 5u), VXML_DIALOG_MANAGER_NOT_FOUND);
        const ccxml_dialog_terminate_request request = {
            .dialog_id = old_id, .dialog_id_size = id.size};
        cflow_statechart_effect_ticket ticket = {0};
        check_equal(vxml_dialog_manager_ccxml_adapter()->prepare_dialog_terminate(
            vxml_dialog_manager_ccxml_user(&probe.manager), &request, &ticket, NULL),
            SCXML_ADAPTER_ACCEPTED);
        check_equal(vxml_dialog_manager_confirm_detach(&probe.manager, old_id, id.size,
            "call", 4u), VXML_DIALOG_MANAGER_INVALID_STATE);
        ticket.discard(ticket.user);
        check_equal(vxml_dialog_manager_confirm_detach(&probe.manager, old_id, id.size,
            "call", 4u), VXML_DIALOG_MANAGER_OK);
        check_equal(vxml_dialog_manager_confirm_detach(&probe.manager, old_id, id.size,
            "call", 4u), VXML_DIALOG_MANAGER_INVALID_STATE);
        check_equal(probe.event_count, (size_t)2u);
        check_equal(probe.last_exit_value, (int64_t)17);

        probe.full = true;
        check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed),
            VXML_DIALOG_MANAGER_EVENT_FULL);
        check_equal(probe.last_exit_kind, VXML_CMETA_EXIT_EXPRESSION);
        check_equal(probe.last_exit_value, (int64_t)24);
        check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed),
            VXML_DIALOG_MANAGER_EVENT_FULL);
        check_equal(probe.last_exit_value, (int64_t)24);
        check_equal(probe.inits, (size_t)1u);
        check_equal(probe.opens, (size_t)1u);
        check_equal(probe.collect[0].commits, (size_t)0u);
        check_equal(probe.collect[0].progress_calls, (size_t)0u);
        check_equal(probe.collect[0].barriers, (size_t)1u);
        probe.full = false;
        tick(&probe);
        check_equal(probe.event_count, (size_t)3u);
        check_equal(probe.events[2], "dialog.exit");
        check_equal(probe.statuses[2], VXML_OK);
        check_equal(probe.accepted_connection_id[0], '\0');
        check_equal(probe.accepted_dialog_id, old_id);

        /* A late confirmation for the retired generation cannot settle the
           next dialog, even though it uses the same Connection. */
        const ccxml_string_view next = start_dialog(&probe);
        tick(&probe);
        check_equal(probe.event_count, (size_t)5u);
        check_equal(probe.events[4], "dialog.disconnect");
        check_true(strcmp(next.data, old_id) != 0);
        check_equal(vxml_dialog_manager_confirm_detach(&probe.manager, old_id, id.size,
            "call", 4u), VXML_DIALOG_MANAGER_NOT_FOUND);
        check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed),
            VXML_DIALOG_MANAGER_OK);
        check_equal(processed, (size_t)0u);
        check_equal(probe.event_count, (size_t)5u);
        check_equal(probe.accepted_connection_id, "call");
    }
    it("selects a block before and after real field collection in source order") {
        probe.source = "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1' datamodel='cmeta'>"
            "<form><block name='before'/>"
            "<field name='value' cond='before'><grammar type='application/srgs+xml' src='a'/></field>"
            "<block><exit expr='value + 1'/></block></form></vxml>";
        check_equal(vxml_dialog_manager_init_v4(&probe.manager, &config), VXML_DIALOG_MANAGER_OK);
        start_dialog(&probe);
        tick(&probe);
        check_equal(probe.events[0], "dialog.started");
        tick(&probe);
        check_equal(probe.collect[0].commits, (size_t)1u);
        check_equal(probe.event_count, (size_t)1u);
        complete(&probe.collect[0], 7);
        probe.full = true;
        size_t processed = 0u;
        check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed),
            VXML_DIALOG_MANAGER_EVENT_FULL);
        check_equal(probe.last_exit_value, (int64_t)8);
        const size_t calls = probe.collect[0].progress_calls;
        check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed),
            VXML_DIALOG_MANAGER_EVENT_FULL);
        check_equal(probe.collect[0].progress_calls, calls);
        probe.full = false;
        tick(&probe);
        check_equal(probe.event_count, (size_t)2u);
        check_equal(probe.events[1], "dialog.exit");
        check_equal(probe.statuses[1], VXML_OK);
        check_equal(probe.last_exit_kind, VXML_CMETA_EXIT_EXPRESSION);
        check_equal(probe.last_exit_value, (int64_t)8);
        check_equal(probe.collect[0].commits, (size_t)1u);
        check_equal(probe.collect[0].barriers, (size_t)1u);
    }
    for (size_t waiting = 0u; waiting < 2u; ++waiting) {
    it("resumes mixed final FIA and stops at eligible waiting items (%zu)", waiting) {
        probe.source = waiting != 0u
            ? "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1' datamodel='cmeta'>"
              "<form><block><assign name='value' expr='17'/><disconnect namelist='value'/></block>"
              "<block name='transition'/>"
              "<field name='value' cond='transition'><grammar type='application/srgs+xml' src='a'/></field>"
              "<block><exit expr='99'/></block>"
              "<catch event='connection.disconnect.hangup'><clear namelist='value'/></catch>"
              "</form></vxml>"
            : "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1' datamodel='cmeta'>"
              "<form><block><assign name='value' expr='17'/><disconnect namelist='value'/></block>"
              "<block name='transition'><assign name='value' expr='value + 1'/></block>"
              "<field name='value' cond='transition'><grammar type='application/srgs+xml' src='a'/></field>"
              "<block><exit expr='value + 1'/></block>"
              "<catch event='connection.disconnect.hangup'><assign name='value' expr='value + 6'/></catch>"
              "</form></vxml>";
        check_equal(vxml_dialog_manager_init_v4(&probe.manager, &config), VXML_DIALOG_MANAGER_OK);
        const ccxml_string_view id = start_dialog(&probe);
        tick(&probe);
        check_equal(probe.event_count, (size_t)2u);
        check_equal(probe.events[1], "dialog.disconnect");
        check_equal(probe.last_exit_value, (int64_t)17);
        check_equal(vxml_dialog_manager_confirm_detach(&probe.manager, id.data, id.size,
            "call", 4u), VXML_DIALOG_MANAGER_OK);
        probe.full = true;
        size_t processed = 0u;
        check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed),
            VXML_DIALOG_MANAGER_EVENT_FULL);
        check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed),
            VXML_DIALOG_MANAGER_EVENT_FULL);
        probe.full = false;
        tick(&probe);
        check_equal(probe.event_count, (size_t)3u);
        check_equal(probe.events[2], "dialog.exit");
        check_equal(probe.statuses[2], VXML_OK);
        check_equal(probe.last_exit_kind, waiting != 0u
            ? VXML_CMETA_EXIT_EMPTY : VXML_CMETA_EXIT_EXPRESSION);
        if (waiting == 0u) check_equal(probe.last_exit_value, (int64_t)25);
        check_equal(probe.collect[0].commits, (size_t)0u);
        check_equal(probe.collect[0].progress_calls, (size_t)0u);
        check_equal(probe.collect[0].barriers, (size_t)1u);
        check_equal(probe.inits, (size_t)1u);
        check_equal(probe.opens, (size_t)1u);
    }
    }
    it("replaces an asynchronously navigating Session and publishes started only once") {
        probe.source = "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1' datamodel='cmeta'>"
            "<form><field name='value'><grammar type='application/srgs+xml' src='a'/>"
            "<filled><goto next='next.vxml'/></filled></field></form></vxml>";
        probe.next_source = "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1' datamodel='cmeta'>"
            "<form><block><exit/></block></form></vxml>";
        check_equal(vxml_dialog_manager_init_v4(&probe.manager, &config), VXML_DIALOG_MANAGER_OK);
        start_dialog(&probe); tick(&probe); tick(&probe);
        complete(&probe.collect[0], 7);
        tick(&probe);
        check_equal(probe.inits, (size_t)2u);
        check_equal(probe.event_count, (size_t)2u);
        check_equal(probe.events[0], "dialog.started");
        check_equal(probe.events[1], "dialog.exit");
        check_equal(probe.collect[0].barriers, (size_t)1u);
        check_equal(probe.collect[1].barriers, (size_t)1u);
    }
    it("retains exact progress failure across FULL and a later terminate request") {
        check_equal(vxml_dialog_manager_init_v4(&probe.manager, &config), VXML_DIALOG_MANAGER_OK);
        const ccxml_string_view id = start_dialog(&probe);
        tick(&probe); tick(&probe);
        probe.progress_status = VXML_LIMIT_EXCEEDED;
        probe.full = true;
        size_t processed = 0u;
        check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed),
            VXML_DIALOG_MANAGER_EVENT_FULL);
        check_equal(probe.event_count, (size_t)1u);
        const size_t calls = probe.collect[0].progress_calls;
        const ccxml_dialog_terminate_request request = {
            .dialog_id = id.data, .dialog_id_size = id.size};
        cflow_statechart_effect_ticket ticket = {0};
        check_equal(vxml_dialog_manager_ccxml_adapter()->prepare_dialog_terminate(
            vxml_dialog_manager_ccxml_user(&probe.manager), &request, &ticket, NULL),
            SCXML_ADAPTER_ACCEPTED);
        ticket.commit(ticket.user);
        check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed),
            VXML_DIALOG_MANAGER_EVENT_FULL);
        check_equal(probe.collect[0].progress_calls, calls);
        check_equal(probe.event_count, (size_t)1u);
        probe.full = false;
        tick(&probe);
        check_equal(probe.event_count, (size_t)2u);
        check_equal(probe.events[1], "error.dialog");
        check_equal(probe.statuses[1], VXML_LIMIT_EXCEEDED);
        check_equal(probe.accepted_reason, "VXML_LIMIT_EXCEEDED");
        check_equal(probe.collect[0].cancels, (size_t)1u);
        check_equal(probe.collect[0].barriers, (size_t)1u);
    }
    it("rejects partial progress tails and an unpaired quiescence barrier") {
        factory.struct_size = offsetof(vxml_session_factory_v1, quiesce);
        check_equal(vxml_dialog_manager_init_v4(&probe.manager, &config), VXML_DIALOG_MANAGER_INVALID_ARGUMENT);
        factory.struct_size = sizeof(factory);
        factory.quiesce = NULL;
        check_equal(vxml_dialog_manager_init_v4(&probe.manager, &config), VXML_DIALOG_MANAGER_INVALID_ARGUMENT);
    }
    it("keeps explicit manual asynchronous progress without progress callbacks") {
        factory.run_ready = NULL;
        factory.quiesce = NULL;
        check_equal(vxml_dialog_manager_init_v4(&probe.manager, &config), VXML_DIALOG_MANAGER_OK);
        start_dialog(&probe); tick(&probe);
        size_t processed = 1u;
        check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed), VXML_DIALOG_MANAGER_OK);
        check_equal(processed, (size_t)0u);
        check_equal(probe.collect[0].progress_calls, (size_t)0u);
        check_equal(probe.collect[0].commits, (size_t)0u);
    }
#ifdef TURBOSCXML_TEST_QUICKJS_FIA
    it("publishes a caught external failure once despite repeated FULL publication") {
        probe.script = "value = 99;";
        probe.script_status = VXML_SCRIPT_RESOURCE_PROVIDER_ERROR;
        probe.source = "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1' datamodel='cmeta'>"
            "<form><field name='value'><grammar type='application/srgs+xml' src='a'/>"
            "<filled><script src='scripts/missing.js'/></filled>"
            "<catch event='error.badfetch'><script>value = 13;</script><exit expr='value'/></catch>"
            "</field></form></vxml>";
        check_equal(vxml_dialog_manager_init_v4(&probe.manager, &config), VXML_DIALOG_MANAGER_OK);
        start_dialog(&probe); tick(&probe); tick(&probe);
        complete(&probe.collect[0], 7);
        probe.full = true;
        size_t processed = 0u;
        check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed), VXML_DIALOG_MANAGER_EVENT_FULL);
        check_equal(probe.script_opens, (size_t)1u);
        check_equal(probe.script_closes, (size_t)1u);
        check_equal(probe.last_exit_value, (int64_t)13);
        const size_t progress_calls = probe.collect[0].progress_calls;
        check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed), VXML_DIALOG_MANAGER_EVENT_FULL);
        check_equal(probe.collect[0].progress_calls, progress_calls);
        check_equal(probe.script_opens, (size_t)1u);
        probe.full = false;
        tick(&probe);
        check_equal(probe.events[1], "dialog.exit");
        check_equal(probe.statuses[1], VXML_OK);
        check_equal(probe.collect[0].barriers, (size_t)1u);
        check_equal(probe.collect[0].cancels, (size_t)0u);
    }
    it("executes external filled source once despite repeated FULL publication") {
        probe.script = "value = value ** 2;";
        probe.source = "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1' datamodel='cmeta'>"
            "<form><field name='value'><grammar type='application/srgs+xml' src='a'/>"
            "<filled><script src='scripts/filled.js'/><exit expr='value'/></filled></field></form></vxml>";
        check_equal(vxml_dialog_manager_init_v4(&probe.manager, &config), VXML_DIALOG_MANAGER_OK);
        start_dialog(&probe); tick(&probe); tick(&probe);
        complete(&probe.collect[0], 7);
        probe.full = true;
        size_t processed = 0u;
        check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed), VXML_DIALOG_MANAGER_EVENT_FULL);
        check_equal(probe.script_opens, (size_t)1u);
        check_equal(probe.script_closes, (size_t)1u);
        check_equal(probe.script_uri, "https://voice.example/scripts/filled.js");
        check_equal(probe.last_exit_value, (int64_t)49);
        check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed), VXML_DIALOG_MANAGER_EVENT_FULL);
        check_equal(probe.script_opens, (size_t)1u);
        probe.full = false;
        tick(&probe);
        check_equal(probe.events[1], "dialog.exit");
        check_equal(probe.collect[0].barriers, (size_t)1u);
    }
    it("binds the replacement document URI before external script execution after navigation") {
        probe.script = "value = 11;";
        probe.source = "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1' datamodel='cmeta'>"
            "<form><field name='value'><grammar type='application/srgs+xml' src='a'/>"
            "<filled><script src='scripts/first.js'/><goto next='nested/next.vxml'/></filled>"
            "</field></form></vxml>";
        probe.next_source = "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1' datamodel='cmeta'>"
            "<form><script src='scripts/second.js'/><block><exit expr='value'/></block></form></vxml>";
        check_equal(vxml_dialog_manager_init_v4(&probe.manager, &config), VXML_DIALOG_MANAGER_OK);
        start_dialog(&probe); tick(&probe); tick(&probe);
        complete(&probe.collect[0], 7);
        tick(&probe);
        check_equal(probe.inits, (size_t)2u);
        check_equal(probe.script_opens, (size_t)2u);
        check_equal(probe.script_closes, (size_t)2u);
        check_equal(probe.script_uri, "https://voice.example/nested/scripts/second.js");
        check_equal(probe.events[0], "dialog.started");
        check_equal(probe.events[1], "dialog.exit");
        check_equal(probe.collect[0].barriers, (size_t)1u);
        check_equal(probe.collect[1].barriers, (size_t)1u);
    }
    it("closes a dialog after external initialization without retaining its script lease") {
        probe.script = "value = undefined;";
        probe.source = "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1' datamodel='cmeta'>"
            "<script src='init.js'/><form><field name='value'>"
            "<grammar type='application/srgs+xml' src='a'/></field></form></vxml>";
        check_equal(vxml_dialog_manager_init_v4(&probe.manager, &config), VXML_DIALOG_MANAGER_OK);
        start_dialog(&probe); tick(&probe); tick(&probe);
        check_equal(probe.script_opens, (size_t)1u);
        check_equal(probe.script_closes, (size_t)1u);
        vxml_dialog_manager_close(&probe.manager);
        check_equal(probe.collect[0].barriers, (size_t)1u);
        check_equal(probe.collect[0].cancels, (size_t)1u);
        check_equal(probe.script_closes, (size_t)1u);
    }
    for (size_t final_processing = 0u; final_processing < 2u; ++final_processing) {
    it("uses submit response URI for scripts (%s)", final_processing != 0u ? "hangup" : "normal") {
        probe.script = "value = 12;";
        probe.source = final_processing != 0u
            ? "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1' datamodel='cmeta'>"
              "<form><field name='value'><grammar type='application/srgs+xml' src='a'/>"
              "<filled><disconnect namelist='value'/></filled></field>"
              "<catch event='connection.disconnect.hangup'>"
              "<submit next='submit' method='post' namelist='value'/></catch></form></vxml>"
            : "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1' datamodel='cmeta'>"
              "<form><field name='value'><grammar type='application/srgs+xml' src='a'/>"
              "<filled><submit next='submit' method='post' namelist='value'/></filled>"
              "</field></form></vxml>";
        probe.next_source = "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1' datamodel='cmeta'>"
            "<script src='scripts/response.js'/><form><block><exit expr='value'/></block></form></vxml>";
        vxml_dialog_manager_config_v4 submit = vxml_dialog_manager_default_config_v4();
        submit.capacity = config.capacity;
        submit.upstream = config.upstream;
        submit.upstream_user = config.upstream_user;
        submit.document_store = config.document_store;
        submit.events = config.events;
        submit.event_user = config.event_user;
        submit.session_factory = config.session_factory;
        submit.session_factory_user = config.session_factory_user;
        submit.submit = &submit_adapter;
        submit.submit_user = &probe;
        check_equal(vxml_dialog_manager_init_v4(&probe.manager, &submit), VXML_DIALOG_MANAGER_OK);
        const ccxml_string_view id = start_dialog(&probe);
        tick(&probe); tick(&probe);
        complete(&probe.collect[0], 7); tick(&probe);
        if (final_processing != 0u) {
            check_equal(probe.event_count, (size_t)2u);
            check_equal(probe.events[1], "dialog.disconnect");
            check_equal(probe.submit_opens, (size_t)0u);
            const ccxml_dialog_terminate_request request = {
                .dialog_id = id.data, .dialog_id_size = id.size};
            cflow_statechart_effect_ticket ticket = {0};
            check_equal(vxml_dialog_manager_ccxml_adapter()->prepare_dialog_terminate(
                vxml_dialog_manager_ccxml_user(&probe.manager), &request, &ticket, NULL), SCXML_ADAPTER_ACCEPTED);
            ticket.commit(ticket.user);
            probe.full = true;
            size_t processed = 0u;
            check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed),
                VXML_DIALOG_MANAGER_EVENT_FULL);
            check_equal(probe.submit_opens, (size_t)1u);
            check_equal(probe.script_opens, (size_t)1u);
            check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed),
                VXML_DIALOG_MANAGER_EVENT_FULL);
            probe.full = false;
            tick(&probe);
        }
        const size_t last = final_processing != 0u ? 2u : 1u;
        check_equal(probe.event_count, last + 1u);
        check_equal(probe.statuses[last], VXML_OK);
        check_equal(probe.inits, (size_t)2u);
        check_equal(probe.submit_opens, (size_t)1u);
        check_equal(probe.submit_closes, (size_t)1u);
        check_equal(probe.script_opens, (size_t)1u);
        check_equal(probe.script_uri, "https://voice.example/replies/scripts/response.js");
        check_equal(probe.events[last], "dialog.exit");
        check_equal(probe.last_exit_value, (int64_t)12);
        check_equal(probe.collect[1].progress_calls, (size_t)0u);
        check_equal(probe.collect[1].commits, (size_t)0u);
    }
    }
#endif
}
