#include <voicexml/quickjs.h>
#include <voicexml/script_resource.h>
#include <voicexml/dialog_manager.h>
#include <cmeta/data_reflect.h>
#include <core/tstr.h>

#include "tinytest.h"
#include "voicexml_internal.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef struct voice_quickjs_state {
    int value;
} voice_quickjs_state;

cmeta_reflect_value(voice_quickjs_state, "test.voicexml.quickjs.reflected-state",
    cmeta_field(int, value)
);
typedef struct voice_quickjs_view { int value; } voice_quickjs_view;
cmeta_reflect_data(voice_quickjs_view, "test.voicexml.quickjs.view",
    cmeta_field(int, value)
);
typedef struct voice_quickjs_view_parent { voice_quickjs_view child; } voice_quickjs_view_parent;
cmeta_reflect_value(voice_quickjs_view_parent, "test.voicexml.quickjs.view-parent",
    cmeta_data_field(voice_quickjs_view, child, cmeta_reflected_data(voice_quickjs_view),
        cmeta_reflected_storage(voice_quickjs_view))
);

/* Native owners may retain resources outside the script-visible projection. */
typedef struct voice_quickjs_owned_state {
    tstr resource;
    voice_quickjs_state visible;
} voice_quickjs_owned_state;

static struct {
    size_t copy_attempts;
    size_t copies;
    size_t moves;
    size_t destroys;
    size_t live;
    bool fail_copy;
} owned_state_probe;

static bool owned_state_copy(void *destination, const void *source) {
    voice_quickjs_owned_state *out = destination;
    const voice_quickjs_owned_state *initial = source;
    ++owned_state_probe.copy_attempts;
    *out = (voice_quickjs_owned_state){0};
    if (owned_state_probe.fail_copy) return false;
    out->resource = tstr_new_len(initial->resource, tstr_len(initial->resource));
    if (out->resource == NULL) return false;
    out->visible = initial->visible;
    ++owned_state_probe.copies;
    ++owned_state_probe.live;
    return true;
}

static void owned_state_move(void *destination, void *source) {
    ++owned_state_probe.moves;
    *(voice_quickjs_owned_state *)destination = *(voice_quickjs_owned_state *)source;
    *(voice_quickjs_owned_state *)source = (voice_quickjs_owned_state){0};
}

static void owned_state_destroy(void *object) {
    voice_quickjs_owned_state *state = object;
    ++owned_state_probe.destroys;
    if (state->resource != NULL) {
        tstr_free(state->resource);
        --owned_state_probe.live;
    }
    *state = (voice_quickjs_owned_state){0};
}

static const cmeta_type_traits owned_state_traits = {
    .flags = CMETA_TRAIT_COPY | CMETA_TRAIT_MOVE | CMETA_TRAIT_DESTROY,
    .copy_construct = owned_state_copy,
    .move_construct = owned_state_move,
    .destroy = owned_state_destroy};
static const cmeta_type_identity owned_state_identity =
    CMETA_TYPE_ID_ATOM_INIT("test.voicexml.quickjs.owned-state");
static const cmeta_type_desc owned_state_type = {
    .name = "voice_quickjs_owned_state",
    .size = sizeof(voice_quickjs_owned_state),
    .align = _Alignof(voice_quickjs_owned_state),
    .kind = CMETA_T_OBJECT,
    .traits = &owned_state_traits,
    .identity = &owned_state_identity};
typedef struct quickjs_script_probe {
    size_t open_calls;
    size_t close_calls;
    vxml_script_resource_status open_status;
    bool publish_on_failure;
    const char *first_body;
    size_t first_body_size;
    const char *second_body;
    size_t second_body_size;
    char last_uri[256];
    size_t last_uri_size;
} quickjs_script_probe;

static vxml_script_resource_status quickjs_script_open(
    void *user,
    const char *resolved_uri,
    size_t resolved_uri_size,
    const char *charset,
    size_t charset_size,
    size_t max_bytes,
    vxml_script_source *out_source) {
    quickjs_script_probe *probe =
        (quickjs_script_probe *)user;
    const char *body;
    size_t body_size;
    if (probe == NULL || resolved_uri == NULL ||
        resolved_uri_size == 0u ||
        resolved_uri_size >= sizeof(probe->last_uri) ||
        charset == NULL || charset_size == 0u ||
        out_source == NULL)
        return VXML_SCRIPT_RESOURCE_INVALID_ARGUMENT;
    ++probe->open_calls;
    memcpy(
        probe->last_uri, resolved_uri,
        resolved_uri_size);
    probe->last_uri[resolved_uri_size] = '\0';
    probe->last_uri_size = resolved_uri_size;
    if (probe->open_calls == 1u) {
        body = probe->first_body;
        body_size = probe->first_body_size;
    } else {
        body = probe->second_body;
        body_size = probe->second_body_size;
    }
    if (body_size > max_bytes)
        return VXML_SCRIPT_RESOURCE_LIMIT_EXCEEDED;
    if (probe->open_status != VXML_SCRIPT_RESOURCE_OK) {
        if (probe->publish_on_failure) {
            *out_source = (vxml_script_source){
                .data = body,
                .size = body_size,
                .lease = probe};
        }
        return probe->open_status;
    }
    *out_source = (vxml_script_source){
        .data = body,
        .size = body_size,
        .lease = probe};
    return VXML_SCRIPT_RESOURCE_OK;
}

static void quickjs_script_close(
    void *user, vxml_script_source *source) {
    quickjs_script_probe *probe =
        (quickjs_script_probe *)user;
    if (probe != NULL && source != NULL &&
        source->lease == probe)
        ++probe->close_calls;
    if (source != NULL)
        *source = (vxml_script_source){0};
}

static const vxml_script_resource_adapter_v1
quickjs_script_adapter = {
    .abi_version = VXML_SCRIPT_RESOURCE_ADAPTER_ABI_V1,
    .struct_size =
        sizeof(vxml_script_resource_adapter_v1),
    .open = quickjs_script_open,
    .close = quickjs_script_close
};


#define QUICKJS_DATA_PROBE_CALLS 8u
#define QUICKJS_DATA_PROBE_FIELDS 8u

typedef struct quickjs_data_probe {
    size_t open_calls;
    size_t close_calls;
    vxml_cmeta_data_format format;
    vxml_status open_status;
    bool publish_on_failure;
    bool ignore_max_bytes;
    const void *body;
    size_t body_size;

    char uris[QUICKJS_DATA_PROBE_CALLS][256];
    size_t uri_sizes[QUICKJS_DATA_PROBE_CALLS];
    vxml_submit_method methods[QUICKJS_DATA_PROBE_CALLS];
    vxml_submit_enctype enctypes[QUICKJS_DATA_PROBE_CALLS];

    bool last_has_timeout;
    uint64_t last_timeout_us;
    vxml_cmeta_data_fetch_hint last_fetch_hint;
    bool last_has_max_age;
    uint64_t last_max_age_seconds;
    bool last_has_max_stale;
    uint64_t last_max_stale_seconds;

    size_t last_field_count;
    char field_names[QUICKJS_DATA_PROBE_FIELDS][64];
    char field_values[QUICKJS_DATA_PROBE_FIELDS][128];
} quickjs_data_probe;

static vxml_status quickjs_data_open(
    void *user,
    const vxml_cmeta_data_request_v3 *request,
    vxml_cmeta_data_resource_v1 *out) {
    quickjs_data_probe *probe =
        (quickjs_data_probe *)user;
    size_t call_index;
    size_t field;
    if (probe == NULL || request == NULL ||
        request->abi_version !=
            VXML_CMETA_DATA_REQUEST_ABI_V3 ||
        request->struct_size != sizeof(*request) ||
        request->uri == NULL ||
        request->uri_size == 0u ||
        request->uri_size >=
            sizeof(probe->uris[0]) ||
        request->field_count >
            QUICKJS_DATA_PROBE_FIELDS ||
        (request->field_count != 0u &&
         request->fields == NULL) ||
        out == NULL)
        return VXML_INVALID_ARGUMENT;

    call_index = probe->open_calls;
    ++probe->open_calls;
    if (call_index < QUICKJS_DATA_PROBE_CALLS) {
        memcpy(
            probe->uris[call_index],
            request->uri,
            request->uri_size);
        probe->uris[call_index][request->uri_size] = '\0';
        probe->uri_sizes[call_index] = request->uri_size;
        probe->methods[call_index] = request->method;
        probe->enctypes[call_index] = request->enctype;
    }
    probe->last_has_timeout = request->has_timeout;
    probe->last_timeout_us = request->timeout_us;
    probe->last_fetch_hint = request->fetch_hint;
    probe->last_has_max_age = request->has_max_age;
    probe->last_max_age_seconds =
        request->max_age_seconds;
    probe->last_has_max_stale = request->has_max_stale;
    probe->last_max_stale_seconds =
        request->max_stale_seconds;
    probe->last_field_count = request->field_count;
    for (field = 0u; field < request->field_count; ++field) {
        const vxml_cmeta_data_field_v1 *source =
            &request->fields[field];
        if (source->name == NULL ||
            source->name_size == 0u ||
            source->name_size >=
                sizeof(probe->field_names[field]) ||
            source->value == NULL ||
            source->value_size >=
                sizeof(probe->field_values[field]))
            return VXML_INVALID_ARGUMENT;
        memcpy(
            probe->field_names[field],
            source->name, source->name_size);
        probe->field_names[field][source->name_size] = '\0';
        memcpy(
            probe->field_values[field],
            source->value, source->value_size);
        probe->field_values[field][source->value_size] = '\0';
    }

    if (!probe->ignore_max_bytes &&
        probe->body_size > request->max_bytes)
        return VXML_LIMIT_EXCEEDED;
    if (probe->open_status != VXML_OK) {
        if (probe->publish_on_failure) {
            *out = (vxml_cmeta_data_resource_v1){
                .data = probe->body,
                .size = probe->body_size,
                .format = VXML_CMETA_DATA_JSON,
                .lease = probe};
        }
        return probe->open_status;
    }
    *out = (vxml_cmeta_data_resource_v1){
        .data = probe->body,
        .size = probe->body_size,
        .format = probe->format ? probe->format : VXML_CMETA_DATA_JSON,
        .lease = probe};
    return VXML_OK;
}

static void quickjs_data_close(
    void *user,
    vxml_cmeta_data_resource_v1 *resource) {
    quickjs_data_probe *probe =
        (quickjs_data_probe *)user;
    if (probe != NULL && resource != NULL &&
        resource->lease == probe)
        ++probe->close_calls;
    if (resource != NULL)
        *resource = (vxml_cmeta_data_resource_v1){0};
}

static const vxml_cmeta_data_resource_adapter_v1
quickjs_data_adapter = {
    .abi_version =
        VXML_CMETA_DATA_RESOURCE_ADAPTER_ABI_V1,
    .struct_size =
        sizeof(vxml_cmeta_data_resource_adapter_v1),
    .open = quickjs_data_open,
    .close = quickjs_data_close
};

typedef struct quickjs_fetch_audio_probe {
    size_t begin_calls;
    size_t finish_calls;
    vxml_fetch_audio_begin_result result;
    char uri[256];
    size_t uri_size;
    bool has_delay;
    uint64_t delay_us;
    bool has_minimum;
    uint64_t minimum_us;
} quickjs_fetch_audio_probe;

static void quickjs_fetch_audio_finish(void *user) {
    quickjs_fetch_audio_probe *probe =
        (quickjs_fetch_audio_probe *)user;
    if (probe != NULL)
        ++probe->finish_calls;
}

static vxml_fetch_audio_begin_result
quickjs_fetch_audio_begin(
    void *user,
    const vxml_fetch_audio_request_v1 *request,
    vxml_fetch_audio_ticket_v1 *out_ticket) {
    quickjs_fetch_audio_probe *probe =
        (quickjs_fetch_audio_probe *)user;
    if (probe == NULL || request == NULL ||
        out_ticket == NULL ||
        request->uri == NULL ||
        request->uri_size == 0u ||
        request->uri_size >= sizeof(probe->uri))
        return VXML_FETCH_AUDIO_SKIPPED;
    ++probe->begin_calls;
    memcpy(probe->uri, request->uri, request->uri_size);
    probe->uri[request->uri_size] = '\0';
    probe->uri_size = request->uri_size;
    probe->has_delay = request->has_delay;
    probe->delay_us = request->delay_us;
    probe->has_minimum = request->has_minimum;
    probe->minimum_us = request->minimum_us;
    if (probe->result == VXML_FETCH_AUDIO_STARTED) {
        *out_ticket = (vxml_fetch_audio_ticket_v1){
            .finish = quickjs_fetch_audio_finish,
            .user = probe};
    } else {
        *out_ticket = (vxml_fetch_audio_ticket_v1){0};
    }
    return probe->result;
}

static const vxml_fetch_audio_adapter_v1
quickjs_fetch_audio_adapter = {
    .abi_version = VXML_FETCH_AUDIO_ADAPTER_ABI_V1,
    .struct_size = sizeof(vxml_fetch_audio_adapter_v1),
    .begin = quickjs_fetch_audio_begin
};

static vxml_dialog_manager_status quickjs_unused_document_open(
    void *user,
    const char *source, size_t source_size,
    const char *media_type, size_t media_type_size,
    size_t max_bytes,
    const vxml_document_fetch_policy_v1 *policy,
    vxml_dialog_document *out_document) {
    if (policy != NULL && policy->has_timeout)
        return VXML_DIALOG_MANAGER_DOCUMENT_ERROR;
    (void)user;
    (void)source;
    (void)source_size;
    (void)media_type;
    (void)media_type_size;
    (void)max_bytes;
    if (out_document != NULL)
        *out_document = (vxml_dialog_document){0};
    return VXML_DIALOG_MANAGER_DOCUMENT_ERROR;
}

static void quickjs_unused_document_close(
    void *user, vxml_dialog_document *document) {
    (void)user;
    if (document != NULL)
        *document = (vxml_dialog_document){0};
}

static const vxml_dialog_document_adapter_v1
quickjs_document_adapter = {
    .abi_version = VXML_DIALOG_DOCUMENT_ADAPTER_ABI_V1,
    .struct_size =
        sizeof(vxml_dialog_document_adapter_v1),
    .open = quickjs_unused_document_open,
    .close = quickjs_unused_document_close
};

static void quickjs_init_resolver(
    vxml_document_store *store) {
    vxml_document_store_config_v1 config = {
        .abi_version = VXML_DOCUMENT_STORE_CONFIG_ABI_V1,
        .struct_size =
            sizeof(vxml_document_store_config_v1),
        .application_uri =
            "https://voice.example/app/root.vxml",
        .application_uri_size =
            sizeof("https://voice.example/app/root.vxml") - 1u,
        .capacity = 1u,
        .max_uri_bytes = 255u,
        .max_document_bytes = 1024u,
        .max_cache_bytes = 2048u,
        .documents = &quickjs_document_adapter
    };
    config.voice_limits = vxml_default_limits();
    check_equal(
        vxml_document_store_init(store, &config),
        VXML_DOCUMENT_STORE_OK);
}

static vxml_quickjs_compile_options_v1
typed_compile_options(void) {
    vxml_quickjs_compile_options_v1 options =
        vxml_quickjs_default_compile_options();
    options.root = cmeta_reflected_data(voice_quickjs_state);
    return options;
}

static vxml_quickjs_session_options_v1
typed_session_options(
    const voice_quickjs_state *initial) {
    vxml_quickjs_session_options_v1 options =
        vxml_quickjs_default_session_options();
    options.initial_state = initial;
    return options;
}


static vxml_quickjs_session_options_v1
data_session_options(quickjs_data_probe *probe) {
    vxml_quickjs_session_options_v1 options =
        vxml_quickjs_default_session_options();
    options.data_resources = &quickjs_data_adapter;
    options.data_resource_user = probe;
    return options;
}

static vxml_quickjs_session_options_v1
typed_data_session_options(
    const voice_quickjs_state *initial,
    quickjs_data_probe *probe) {
    vxml_quickjs_session_options_v1 options =
        typed_session_options(initial);
    options.data_resources = &quickjs_data_adapter;
    options.data_resource_user = probe;
    return options;
}

static vxml_quickjs_script_execution_v1
script_execution(vxml_document_store *store) {
    vxml_quickjs_script_execution_v1 execution =
        VXML_QUICKJS_SCRIPT_EXECUTION_V1_INIT;
    execution.resolver = store;
    execution.script_resources = &quickjs_script_adapter;
    execution.base_document_uri =
        "https://voice.example/app/dialogs/current.vxml";
    execution.base_document_uri_size =
        sizeof("https://voice.example/app/dialogs/current.vxml") - 1u;
    return execution;
}

static vxml_quickjs_session_options_v1 session_options(void) {
    return vxml_quickjs_default_session_options();
}

/* The application owns the profile adapters; DialogManager only sees its
 * neutral factory and the DocumentStore. All resources outlive the manager. */
typedef struct quickjs_dialog_probe {
    vxml_document_store store;
    vxml_dialog_manager manager;
    quickjs_script_probe scripts;
    const char *documents[2];
    size_t opens, closes, inits, executions, submits, submit_closes;
    size_t event_count;
    tstr event_names[4];
    vxml_status event_status[4];
    tstr last_base;
    int committed_value;
    bool full, no_progress;
} quickjs_dialog_probe;

static const char *const quickjs_dialog_uris[] = {
    "https://voice.example/app/dialogs/current.vxml",
    "https://voice.example/app/next/result.vxml"};

static vxml_dialog_manager_status quickjs_dialog_open(
    void *user, const char *uri, size_t uri_size,
    const char *media, size_t media_size, size_t max_bytes,
    const vxml_document_fetch_policy_v1 *policy,
    vxml_dialog_document *out) {
    if (policy != NULL && policy->has_timeout)
        return VXML_DIALOG_MANAGER_DOCUMENT_ERROR;
    quickjs_dialog_probe *probe = user;
    (void)media; (void)media_size;
    for (size_t i = 0u; i < 2u; ++i) {
        if (strlen(quickjs_dialog_uris[i]) != uri_size ||
            memcmp(quickjs_dialog_uris[i], uri, uri_size) != 0)
            continue;
        if (probe->documents[i] == NULL || strlen(probe->documents[i]) > max_bytes)
            return VXML_DIALOG_MANAGER_DOCUMENT_ERROR;
        ++probe->opens;
        *out = (vxml_dialog_document){.data = probe->documents[i],
            .size = strlen(probe->documents[i]), .lease = probe};
        return VXML_DIALOG_MANAGER_OK;
    }
    return VXML_DIALOG_MANAGER_DOCUMENT_ERROR;
}

static void quickjs_dialog_close_document(void *user, vxml_dialog_document *document) {
    quickjs_dialog_probe *probe = user;
    if (document->lease == probe) ++probe->closes;
    *document = (vxml_dialog_document){0};
}

static vxml_status quickjs_dialog_compile(void *user, const void *source,
    size_t size, vxml_program *program, vxml_diagnostic *diagnostic) {
    vxml_quickjs_compile_options_v1 options = typed_compile_options();
    (void)user;
    return vxml_compile_quickjs_script_profile(source, size, NULL,
        &options, program, diagnostic);
}

static vxml_status quickjs_dialog_init_session(void *user, vxml_session *session,
    const vxml_program *program) {
    quickjs_dialog_probe *probe = user;
    const voice_quickjs_state initial = {1};
    vxml_quickjs_session_options_v1 options = typed_session_options(&initial);
    ++probe->inits;
    return vxml_session_init_quickjs(session, program, &options);
}

static vxml_status quickjs_dialog_execute(void *user, vxml_session *session,
    const char *uri, size_t uri_size) {
    quickjs_dialog_probe *probe = user;
    const void *state = NULL;
    vxml_quickjs_script_execution_v1 execution = script_execution(&probe->store);
    ++probe->executions;
    if (probe->no_progress) return VXML_OK;
    tstr_free(probe->last_base);
    probe->last_base = tstr_new_len(uri, uri_size);
    if (probe->last_base == NULL) return VXML_ALLOCATION_FAILED;
    execution.base_document_uri = uri;
    execution.base_document_uri_size = uri_size;
    execution.script_resource_user = &probe->scripts;
    vxml_status status = vxml_quickjs_session_execute_script(session, &execution);
    if (vxml_quickjs_session_state(session, &state) == VXML_OK)
        probe->committed_value = ((const voice_quickjs_state *)state)->value;
    return status;
}

static vxml_dialog_event_sink_status quickjs_dialog_event(
    void *user, const vxml_dialog_event_v1 *event) {
    quickjs_dialog_probe *probe = user;
    if (probe->full) return VXML_DIALOG_EVENT_FULL;
    if (probe->event_count >= 4u) return VXML_DIALOG_EVENT_FULL;
    tstr name = tstr_new_len(event->name, event->name_size);
    if (name == NULL) return VXML_DIALOG_EVENT_FULL;
    probe->event_names[probe->event_count] = name;
    probe->event_status[probe->event_count++] = event->voice_status;
    return VXML_DIALOG_EVENT_ACCEPTED;
}

static scxml_adapter_status quickjs_dialog_accept(void *user,
    const ccxml_accept_request *request, cflow_statechart_effect_ticket *ticket,
    const char **error) {
    (void)user; (void)request; (void)ticket; (void)error;
    return SCXML_ADAPTER_ERROR_EXECUTION;
}
static void quickjs_dialog_close_upstream(void *user) { (void)user; }
static bool quickjs_dialog_quiescent(void *user) { (void)user; return true; }

static vxml_submit_resource_status quickjs_dialog_submit(void *user,
    const vxml_submit_wire_request_v2 *request, vxml_submit_response *out) {
    quickjs_dialog_probe *probe = user;
    (void)request;
    ++probe->submits;
    *out = (vxml_submit_response){
        .data = probe->documents[1], .size = strlen(probe->documents[1]),
        .media_type = "application/voicexml+xml",
        .media_type_size = sizeof("application/voicexml+xml") - 1u,
        .effective_uri = quickjs_dialog_uris[1],
        .effective_uri_size = strlen(quickjs_dialog_uris[1]), .lease = probe};
    return VXML_SUBMIT_RESOURCE_OK;
}

static void quickjs_dialog_close_submit(void *user, vxml_submit_response *response) {
    quickjs_dialog_probe *probe = user;
    if (response->lease == probe) ++probe->submit_closes;
    *response = (vxml_submit_response){0};
}

static vxml_dialog_manager_config_v4 quickjs_dialog_config(quickjs_dialog_probe *probe) {
    static const ccxml_telephony_adapter_v1 upstream = {
        .abi_version = CCXML_TELEPHONY_ADAPTER_ABI_V1, .struct_size = sizeof(upstream),
        .prepare_accept = quickjs_dialog_accept, .close = quickjs_dialog_close_upstream,
        .is_quiescent = quickjs_dialog_quiescent};
    static const vxml_dialog_event_sink_v1 events = {
        .abi_version = VXML_DIALOG_EVENT_SINK_ABI_V1, .struct_size = sizeof(events),
        .try_publish = quickjs_dialog_event};
    vxml_dialog_manager_config_v4 config = vxml_dialog_manager_default_config_v4();
    config.capacity = 1u;
    config.upstream = &upstream;
    config.document_store = &probe->store;
    config.events = &events;
    config.event_user = probe;
    config.session_factory_user = probe;
    return config;
}

static void quickjs_dialog_start(quickjs_dialog_probe *probe) {
    const ccxml_telephony_adapter_v1 *adapter = vxml_dialog_manager_ccxml_adapter();
    ccxml_dialog_start_request request = {
        .source = "dialogs/current.vxml", .source_size = sizeof("dialogs/current.vxml") - 1u,
        .media_type = "application/voicexml+xml", .media_type_size = sizeof("application/voicexml+xml") - 1u,
        .connection_id = "call-js", .connection_id_size = sizeof("call-js") - 1u};
    ccxml_string_view id = {0};
    cflow_statechart_effect_ticket ticket = {0};
    check_equal(adapter->prepare_dialog_start(vxml_dialog_manager_ccxml_user(&probe->manager),
        &request, &id, &ticket, NULL), SCXML_ADAPTER_ACCEPTED);
    ticket.commit(ticket.user);
}

spec("VoiceXML QuickJS DialogManager handoffs") {
    static quickjs_dialog_probe probe;
    static vxml_session_factory_v1 factory;
    static vxml_dialog_manager_config_v4 config;
    static size_t processed;
    before_each() {
        static const vxml_dialog_document_adapter_v1 documents = {
            .abi_version = VXML_DIALOG_DOCUMENT_ADAPTER_ABI_V1, .struct_size = sizeof(documents),
            .open = quickjs_dialog_open, .close = quickjs_dialog_close_document};
        static const vxml_document_compile_adapter_v1 compiler = {
            .abi_version = VXML_DOCUMENT_COMPILE_ADAPTER_ABI_V1, .struct_size = sizeof(compiler),
            .compile = quickjs_dialog_compile};
        probe = (quickjs_dialog_probe){0};
        processed = 0u;
        probe.documents[0] =
            "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1'><form>"
            "<block><script src='scripts/first.js'/></block>"
            "<block><script srcexpr=\"'scripts/'+value+'.js'\"/></block>"
            "<block><exit/></block></form></vxml>";
        probe.scripts = (quickjs_script_probe){
            .first_body = "value = 7;", .first_body_size = sizeof("value = 7;") - 1u,
            .second_body = "value = 9;", .second_body_size = sizeof("value = 9;") - 1u};
        vxml_document_store_config_v1 store_config = {
            .abi_version = VXML_DOCUMENT_STORE_CONFIG_ABI_V1, .struct_size = sizeof(store_config),
            .application_uri = "https://voice.example/app/root.vxml",
            .application_uri_size = sizeof("https://voice.example/app/root.vxml") - 1u,
            .capacity = 2u, .max_uri_bytes = 255u, .max_document_bytes = 1024u,
            .max_cache_bytes = 4096u, .documents = &documents, .document_user = &probe,
            .compiler = &compiler};
        store_config.voice_limits = vxml_default_limits();
        check_equal(vxml_document_store_init(&probe.store, &store_config), VXML_DOCUMENT_STORE_OK);
        factory = (vxml_session_factory_v1){
            .abi_version = VXML_SESSION_FACTORY_ABI_V1, .struct_size = sizeof(factory),
            .init = quickjs_dialog_init_session, .execute_script = quickjs_dialog_execute,
            .max_script_steps = 2u};
        config = quickjs_dialog_config(&probe);
        config.session_factory = &factory;
    }
    after_each() {
        if (probe.manager.impl != NULL) {
            vxml_dialog_manager_close(&probe.manager);
            check_equal(vxml_dialog_manager_destroy(&probe.manager), VXML_DIALOG_MANAGER_OK);
        }
        check_equal(vxml_document_store_destroy(&probe.store), VXML_DOCUMENT_STORE_OK);
        check_equal(probe.opens, probe.closes);
        check_equal(probe.scripts.open_calls, probe.scripts.close_calls);
        tstr_free(probe.last_base);
        for (size_t i = 0u; i < 4u; ++i) tstr_free(probe.event_names[i]);
    }
    it("executes static and dynamic scripts once despite event backpressure") {
        probe.full = true;
        check_equal(vxml_dialog_manager_init_v4(&probe.manager, &config), VXML_DIALOG_MANAGER_OK);
        /* The manager must own a table copy, not a borrow of this local table. */
        factory.execute_script = NULL;
        quickjs_dialog_start(&probe);
        check_equal(probe.executions, (size_t)0u);
        check_equal(probe.opens, (size_t)0u);
        check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed), VXML_DIALOG_MANAGER_EVENT_FULL);
        check_equal(probe.executions, (size_t)2u);
        check_equal(probe.committed_value, 9);
        check_equal(probe.scripts.last_uri, "https://voice.example/app/dialogs/scripts/7.js");
        check_equal(probe.scripts.close_calls, (size_t)2u);
        check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed), VXML_DIALOG_MANAGER_EVENT_FULL);
        probe.full = false;
        check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed), VXML_DIALOG_MANAGER_OK);
        check_equal(probe.executions, (size_t)2u);
        check_equal(probe.event_count, (size_t)2u);
        check_equal(probe.event_names[0], "dialog.started");
        check_equal(probe.event_names[1], "dialog.exit");
        check_equal(probe.opens, (size_t)1u);
        /* A reused row receives a fresh script budget. */
        quickjs_dialog_start(&probe);
        check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed), VXML_DIALOG_MANAGER_OK);
        check_equal(probe.executions, (size_t)4u);
        check_equal(probe.event_count, (size_t)4u);
        check_equal(probe.event_names[3], "dialog.exit");
    }
    it("settles a throwing script and publishes its failure without retrying") {
        probe.scripts.first_body = "value = 8; throw new Error('stop');";
        probe.scripts.first_body_size = strlen(probe.scripts.first_body);
        probe.full = true;
        check_equal(vxml_dialog_manager_init_v4(&probe.manager, &config), VXML_DIALOG_MANAGER_OK);
        quickjs_dialog_start(&probe);
        check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed), VXML_DIALOG_MANAGER_EVENT_FULL);
        check_equal(probe.committed_value, 1);
        check_equal(probe.scripts.close_calls, (size_t)1u);
        probe.full = false;
        check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed), VXML_DIALOG_MANAGER_OK);
        check_equal(probe.executions, (size_t)1u);
        check_equal(probe.event_count, (size_t)1u);
        check_equal(probe.event_names[0], "error.dialog.notstarted");
        check_equal(probe.event_status[0], VXML_SEMANTIC_ERROR);
    }
    it("bounds a callback that returns success without advancing its Session") {
        probe.no_progress = true;
        check_equal(vxml_dialog_manager_init_v4(&probe.manager, &config), VXML_DIALOG_MANAGER_OK);
        quickjs_dialog_start(&probe);
        check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed), VXML_DIALOG_MANAGER_OK);
        check_equal(probe.executions, (size_t)2u);
        check_equal(probe.scripts.open_calls, (size_t)0u);
        check_equal(probe.event_count, (size_t)1u);
        check_equal(probe.event_names[0], "error.dialog.notstarted");
        check_equal(probe.event_status[0], VXML_LIMIT_EXCEEDED);
    }
    it("resolves scripts against the navigated document and preserves the dialog budget") {
        probe.documents[0] =
            "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1'><form>"
            "<block><script src='first.js'/></block>"
            "<block><goto next='../next/result.vxml'/></block></form></vxml>";
        probe.documents[1] =
            "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1'><form>"
            "<block><script src='second.js'/></block>"
            "<block><script src='third.js'/></block><block><exit/></block></form></vxml>";
        check_equal(vxml_dialog_manager_init_v4(&probe.manager, &config), VXML_DIALOG_MANAGER_OK);
        quickjs_dialog_start(&probe);
        check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed), VXML_DIALOG_MANAGER_OK);
        check_equal(probe.inits, (size_t)2u);
        check_equal(probe.executions, (size_t)2u);
        check_equal(probe.last_base, quickjs_dialog_uris[1]);
        check_equal(probe.scripts.last_uri, "https://voice.example/app/next/second.js");
        check_equal(probe.event_names[0], "error.dialog.notstarted");
        check_equal(probe.event_status[0], VXML_LIMIT_EXCEEDED);
    }
    it("executes scripts from a submit-response Program using its effective URI") {
        static const vxml_submit_resource_adapter_v2 submit = {
            .abi_version = VXML_SUBMIT_RESOURCE_ADAPTER_ABI_V2, .struct_size = sizeof(submit),
            .execute = quickjs_dialog_submit, .close = quickjs_dialog_close_submit};
        vxml_dialog_manager_config_v4 submit_config = vxml_dialog_manager_default_config_v4();
        submit_config.capacity = 1u;
        submit_config.upstream = config.upstream;
        submit_config.document_store = config.document_store;
        submit_config.events = config.events;
        submit_config.event_user = &probe;
        submit_config.session_factory = &factory;
        submit_config.session_factory_user = &probe;
        submit_config.submit = &submit;
        submit_config.submit_user = &probe;
        submit_config.max_navigation_hops = 1u;
        probe.documents[0] =
            "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1'><form>"
            "<block><script src='first.js'/></block>"
            "<block><submit next='../submit' method='post'/></block></form></vxml>";
        probe.documents[1] =
            "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1'><form>"
            "<block><script src='second.js'/></block><block><exit/></block></form></vxml>";
        check_equal(vxml_dialog_manager_init_v4(&probe.manager, &submit_config), VXML_DIALOG_MANAGER_OK);
        quickjs_dialog_start(&probe);
        check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed), VXML_DIALOG_MANAGER_OK);
        check_equal(probe.inits, (size_t)2u);
        check_equal(probe.executions, (size_t)2u);
        check_equal(probe.submits, (size_t)1u);
        check_equal(probe.submit_closes, (size_t)1u);
        check_equal(probe.last_base, quickjs_dialog_uris[1]);
        check_equal(probe.scripts.last_uri, "https://voice.example/app/next/second.js");
        check_equal(probe.event_count, (size_t)2u);
        check_equal(probe.event_names[0], "dialog.started");
        check_equal(probe.event_names[1], "dialog.exit");
    }
    it("keeps explicit manual script handoff when the factory callback is omitted") {
        factory.execute_script = NULL;
        factory.max_script_steps = 0u;
        check_equal(vxml_dialog_manager_init_v4(&probe.manager, &config), VXML_DIALOG_MANAGER_OK);
        quickjs_dialog_start(&probe);
        check_equal(vxml_dialog_manager_run_ready(&probe.manager, 1u, &processed), VXML_DIALOG_MANAGER_OK);
        check_equal(probe.executions, (size_t)0u);
        check_equal(probe.event_count, (size_t)1u);
        check_equal(probe.event_names[0], "dialog.started");
    }
    it("rejects partial script tails and unpaired callbacks or budgets") {
        factory.struct_size = offsetof(vxml_session_factory_v1, max_script_steps);
        check_equal(vxml_dialog_manager_init_v4(&probe.manager, &config), VXML_DIALOG_MANAGER_INVALID_ARGUMENT);
        check_null(probe.manager.impl);
        factory.struct_size = sizeof(factory);
        factory.max_script_steps = 0u;
        check_equal(vxml_dialog_manager_init_v4(&probe.manager, &config), VXML_DIALOG_MANAGER_INVALID_ARGUMENT);
        factory.max_script_steps = 2u;
        factory.execute_script = NULL;
        check_equal(vxml_dialog_manager_init_v4(&probe.manager, &config), VXML_DIALOG_MANAGER_INVALID_ARGUMENT);
        factory.max_script_steps = 0u;
        check_equal(vxml_dialog_manager_init_v4(&probe.manager, &config), VXML_DIALOG_MANAGER_OK);
    }
}

spec("VoiceXML QuickJS script target profile") {
    group("typed state admission") {
        static const char document[] =
            "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1'>"
            "<form><block><script srcexpr=\"'scripts/' + value + '.js'\"/>"
            "</block></form></vxml>";
        static vxml_program program;
        static vxml_session session;
        static vxml_diagnostic diagnostic;
        static vxml_quickjs_compile_options_v1 compile;
        before_each() {
            program = (vxml_program){0};
            session = (vxml_session){0};
            diagnostic = (vxml_diagnostic){0};
            compile = typed_compile_options();
        }
        after_each() {
            vxml_session_destroy(&session);
            vxml_program_destroy(&program);
        }
        it("rejects read-only roots and nested views during compilation") {
            const cmeta_data_desc *roots[] = {
                cmeta_reflected_data(voice_quickjs_view),
                cmeta_reflected_data(voice_quickjs_view_parent)};
            for (size_t index = 0u; index < sizeof(roots) / sizeof(roots[0]); ++index) {
                compile.root = roots[index];
                check_equal(vxml_compile_quickjs_script_profile(document, sizeof(document) - 1u,
                    NULL, &compile, &program, &diagnostic), VXML_INVALID_CONTRACT);
                check_null(program.impl);
                check_equal(diagnostic.status, VXML_INVALID_CONTRACT);
                check_contains(diagnostic.message, "snapshot lifecycle");
            }
        }
        it("rejects an invalid native owner projection and budgets the whole backing object") {
            compile.state_owner = &owned_state_type;
            compile.state_root_offset = 1u;
            check_equal(vxml_compile_quickjs_script_profile(document, sizeof(document) - 1u,
                NULL, &compile, &program, &diagnostic), VXML_INVALID_CONTRACT);
            check_null(program.impl);
            compile.state_root_offset = sizeof(voice_quickjs_owned_state);
            check_equal(vxml_compile_quickjs_script_profile(document, sizeof(document) - 1u,
                NULL, &compile, &program, &diagnostic), VXML_INVALID_CONTRACT);
            check_null(program.impl);
            compile.state_root_offset = offsetof(voice_quickjs_owned_state, visible);
            compile.max_snapshot_bytes = sizeof(voice_quickjs_owned_state) - 1u;
            check_equal(vxml_compile_quickjs_script_profile(document, sizeof(document) - 1u,
                NULL, &compile, &program, &diagnostic), VXML_LIMIT_EXCEEDED);
            check_null(program.impl);
        }
        it("rejects an impossible root snapshot budget before Session init") {
            compile.max_snapshot_bytes = sizeof(voice_quickjs_state) - 1u;
            check_equal(vxml_compile_quickjs_script_profile(document, sizeof(document) - 1u,
                NULL, &compile, &program, &diagnostic), VXML_LIMIT_EXCEEDED);
            check_null(program.impl);
            check_equal(diagnostic.status, VXML_LIMIT_EXCEEDED);
            check_contains(diagnostic.message, "max_snapshot_bytes");
        }
        it("admits a reflected VALUE at the exact snapshot bound and owns its copy") {
            voice_quickjs_state initial = {7};
            vxml_quickjs_session_options_v1 options = typed_session_options(&initial);
            const void *state = NULL;
            vxml_external_script_target_v1 target = {0};
            compile.root = cmeta_reflected_data(voice_quickjs_state);
            compile.max_snapshot_bytes = sizeof(initial);
            check_equal(vxml_compile_quickjs_script_profile(document, sizeof(document) - 1u,
                NULL, &compile, &program, &diagnostic), VXML_OK);
            check_equal(vxml_session_init_quickjs(&session, &program, &options), VXML_OK);
            initial.value = 9;
            check_equal(vxml_session_start(&session), VXML_OK);
            check_equal(vxml_quickjs_session_state(&session, &state), VXML_OK);
            check_not_null(state);
            check_equal(((const voice_quickjs_state *)state)->value, 7);
            check_equal(vxml_session_script(&session, &target), VXML_OK);
            check_equal(target.src_size, sizeof("scripts/7.js") - 1u);
            check_equal(memcmp(target.src, "scripts/7.js", target.src_size), 0);
        }
    }

    group("owned state initialization rollback") {
        /* Static targets defer VM creation until Session init, after state copy. */
        static const char document[] =
            "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1'>"
            "<form><block><script src='scripts/static.js'/></block></form></vxml>";
        static vxml_program program;
        static vxml_session session;
        static voice_quickjs_owned_state initial;
        static vxml_quickjs_compile_options_v1 compile;
        static vxml_quickjs_session_options_v1 options;
        before_each() {
            program = (vxml_program){0};
            session = (vxml_session){0};
            memset(&owned_state_probe, 0, sizeof(owned_state_probe));
            initial = (voice_quickjs_owned_state){.resource = tstr_dup("caller-owned"), .visible = {7}};
            check_not_null(initial.resource);
            compile = vxml_quickjs_default_compile_options();
            compile.root = cmeta_reflected_data(voice_quickjs_state);
            compile.state_owner = &owned_state_type;
            compile.state_root_offset = offsetof(voice_quickjs_owned_state, visible);
            options = vxml_quickjs_default_session_options();
            options.initial_state = &initial;
        }
        after_each() {
            vxml_session_destroy(&session);
            vxml_program_destroy(&program);
            tstr_free(initial.resource);
            initial = (voice_quickjs_owned_state){0};
            check_equal(owned_state_probe.live, (size_t)0u);
        }
        it("keeps failed copies unpublished and retries with an independent owned value") {
            const void *state = NULL;
            check_equal(vxml_compile_quickjs_script_profile(
                document, sizeof(document) - 1u, NULL, &compile, &program, NULL), VXML_OK);
            owned_state_probe.fail_copy = true;
            check_equal(vxml_session_init_quickjs(&session, &program, &options),
                VXML_ALLOCATION_FAILED);
            check_null(session.impl);
            check_equal(owned_state_probe.copy_attempts, (size_t)1u);
            check_equal(owned_state_probe.live, (size_t)0u);
            check_equal(owned_state_probe.destroys, (size_t)0u);
            check_equal(initial.visible.value, 7);
            check_equal(initial.resource, "caller-owned");

            owned_state_probe.fail_copy = false;
            check_equal(vxml_session_init_quickjs(&session, &program, &options), VXML_OK);
            check_equal(owned_state_probe.copy_attempts, (size_t)2u);
            check_equal(owned_state_probe.live, (size_t)1u);
            check_equal(vxml_quickjs_session_state(&session, &state), VXML_OK);
            check_not_null(state);
            const voice_quickjs_owned_state *committed = state;
            check_true(committed->resource != initial.resource);
            initial.visible.value = 9;
            initial.resource[0] = 'C';
            check_equal(committed->visible.value, 7);
            check_equal(committed->resource, "caller-owned");
            check_equal(vxml_session_start(&session), VXML_OK);

            vxml_session_destroy(&session);
            check_null(session.impl);
            check_equal(owned_state_probe.live, (size_t)0u);
            check_equal(owned_state_probe.destroys, (size_t)1u);
            vxml_session_destroy(&session);
            check_equal(owned_state_probe.destroys, (size_t)1u);
            check_equal(initial.resource, "Caller-owned");
        }
        it("releases the copied owner exactly once when VM creation fails") {
            compile.max_heap_bytes = 1u;
            check_equal(vxml_compile_quickjs_script_profile(
                document, sizeof(document) - 1u, NULL, &compile, &program, NULL), VXML_OK);
            for (size_t attempt = 1u; attempt <= 2u; ++attempt) {
                check_equal(vxml_session_init_quickjs(&session, &program, &options),
                    VXML_ALLOCATION_FAILED);
                check_null(session.impl);
                check_equal(owned_state_probe.copy_attempts, attempt);
                check_equal(owned_state_probe.live, (size_t)0u);
                check_equal(owned_state_probe.destroys, attempt);
                check_equal(initial.visible.value, 7);
                check_equal(initial.resource, "caller-owned");
                vxml_session_destroy(&session);
                check_equal(owned_state_probe.destroys, attempt);
            }
        }
    }

    group("owned state script transactions") {
        static const char document[] =
            "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1'>"
            "<form><block><script src='scripts/first.js'/></block>"
            "<block><script src='scripts/second.js'/></block>"
            "<block><exit/></block></form></vxml>";
        static const char first_body[] =
            "if (typeof resource !== 'undefined') throw new Error('hidden owner exposed'); value = 8;";
        static const struct {
            const char *name;
            const char *body;
            bool fail_copy;
            vxml_status status;
        } cases[] = {
            {"publishes a second managed value", "value = 9;", false, VXML_OK},
            {"discards a throwing script", "value = 99; throw new Error('rollback');",
                false, VXML_SEMANTIC_ERROR},
            {"discards non-integral state export", "value = 1.5;", false, VXML_SEMANTIC_ERROR},
            {"settles the lease after snapshot copy fails", "value = 9;", true,
                VXML_ALLOCATION_FAILED}};
        static vxml_program program;
        static vxml_session session;
        static vxml_document_store store;
        static voice_quickjs_owned_state initial;
        static quickjs_script_probe probe;
        static vxml_quickjs_script_execution_v1 execution;
        before_each() {
            vxml_quickjs_compile_options_v1 compile = vxml_quickjs_default_compile_options();
            vxml_quickjs_session_options_v1 options = vxml_quickjs_default_session_options();
            program = (vxml_program){0};
            session = (vxml_session){0};
            store = (vxml_document_store){0};
            memset(&owned_state_probe, 0, sizeof(owned_state_probe));
            initial = (voice_quickjs_owned_state){.resource = tstr_dup("caller-owned"), .visible = {7}};
            check_not_null(initial.resource);
            probe = (quickjs_script_probe){
                .open_status = VXML_SCRIPT_RESOURCE_OK,
                .first_body = first_body,
                .first_body_size = sizeof(first_body) - 1u};
            quickjs_init_resolver(&store);
            execution = script_execution(&store);
            execution.script_resource_user = &probe;
            compile.root = cmeta_reflected_data(voice_quickjs_state);
            compile.state_owner = &owned_state_type;
            compile.state_root_offset = offsetof(voice_quickjs_owned_state, visible);
            options.initial_state = &initial;
            check_equal(vxml_compile_quickjs_script_profile(
                document, sizeof(document) - 1u, NULL, &compile, &program, NULL), VXML_OK);
            check_equal(vxml_session_init_quickjs(&session, &program, &options), VXML_OK);
            check_equal(vxml_session_start(&session), VXML_OK);
        }
        after_each() {
            vxml_session_destroy(&session);
            vxml_program_destroy(&program);
            const vxml_document_store_status store_status = vxml_document_store_destroy(&store);
            tstr_free(initial.resource);
            initial = (voice_quickjs_owned_state){0};
            check_equal(store_status, VXML_DOCUMENT_STORE_OK);
            check_equal(owned_state_probe.live, (size_t)0u);
            check_equal(owned_state_probe.destroys, owned_state_probe.copies);
            check_equal(probe.close_calls, probe.open_calls);
        }
        for (size_t index = 0u; index < sizeof(cases) / sizeof(cases[0]); ++index) {
            it("%s", cases[index].name) {
                const void *state = NULL;
                const char *event = NULL;
                size_t event_size = 0u;
                probe.second_body = cases[index].body;
                probe.second_body_size = strlen(cases[index].body);
                check_equal(vxml_quickjs_session_execute_script(&session, &execution), VXML_OK);
                check_equal(vxml_session_get_state(&session), VXML_SESSION_SCRIPTING);
                check_equal(vxml_quickjs_session_state(&session, &state), VXML_OK);
                check_not_null(state);
                check_equal(((const voice_quickjs_owned_state *)state)->visible.value, 8);
                check_equal(owned_state_probe.copies, (size_t)2u);
                check_equal(owned_state_probe.moves, (size_t)1u);
                check_equal(owned_state_probe.destroys, (size_t)1u);
                check_equal(owned_state_probe.live, (size_t)1u);

                owned_state_probe.fail_copy = cases[index].fail_copy;
                check_equal(vxml_quickjs_session_execute_script(&session, &execution), cases[index].status);
                const bool succeeded = cases[index].status == VXML_OK;
                check_equal(vxml_session_get_state(&session),
                    succeeded ? VXML_SESSION_EXITED : VXML_SESSION_FAILED);
                check_equal(vxml_quickjs_session_state(&session, &state), VXML_OK);
                check_not_null(state);
                const voice_quickjs_owned_state *committed = state;
                check_equal(committed->visible.value, succeeded ? 9 : 8);
                check_equal(committed->resource, "caller-owned");
                check_true(committed->resource != initial.resource);
                check_equal(initial.visible.value, 7);
                check_equal(initial.resource, "caller-owned");
                check_equal(owned_state_probe.copy_attempts, (size_t)3u);
                check_equal(owned_state_probe.copies, cases[index].fail_copy ? (size_t)2u : (size_t)3u);
                check_equal(owned_state_probe.moves, succeeded ? (size_t)2u : (size_t)1u);
                check_equal(owned_state_probe.destroys, cases[index].fail_copy ? (size_t)1u : (size_t)2u);
                check_equal(owned_state_probe.live, (size_t)1u);
                check_equal(probe.open_calls, (size_t)2u);
                check_equal(probe.close_calls, (size_t)2u);
                check_equal(vxml_quickjs_session_last_event(&session, &event, &event_size),
                    succeeded ? VXML_INVALID_STATE : VXML_OK);
                if (!succeeded) {
                    check_equal(event_size, sizeof("error.semantic") - 1u);
                    check_equal(memcmp(event, "error.semantic", event_size), 0);
                }
                check_equal(vxml_quickjs_session_execute_script(&session, &execution), VXML_INVALID_STATE);
                check_equal(probe.open_calls, (size_t)2u);
                check_equal(probe.close_calls, (size_t)2u);
                check_equal(owned_state_probe.copy_attempts, (size_t)3u);
            }
        }
    }

    it("executes static and dynamic scripts transactionally and resumes after each action") {
        static const char document[] =
            "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1'>"
            "<form>"
            "<block><script src='scripts/first.js'/></block>"
            "<block><script srcexpr=\"'scripts/'+value+'.js'\"/></block>"
            "<block><exit/></block>"
            "</form></vxml>";
        static const char first_body[] = "value = 7;";
        static const char second_body[] = "value = 9;";
        vxml_quickjs_compile_options_v1 compile =
            typed_compile_options();
        const voice_quickjs_state initial = {1};
        vxml_quickjs_session_options_v1 options =
            typed_session_options(&initial);
        quickjs_script_probe probe = {
            .open_status = VXML_SCRIPT_RESOURCE_OK,
            .first_body = first_body,
            .first_body_size = sizeof(first_body) - 1u,
            .second_body = second_body,
            .second_body_size = sizeof(second_body) - 1u};
        vxml_program program = {0};
        vxml_session session = {0};
        vxml_document_store store = {0};
        vxml_quickjs_script_execution_v1 execution;
        vxml_external_script_target_v1 target = {0};
        const void *state = NULL;

        quickjs_init_resolver(&store);
        execution = script_execution(&store);
        execution.script_resource_user = &probe;

        check_equal(
            vxml_compile_quickjs_script_profile(
                document, sizeof(document) - 1u,
                NULL, &compile, &program, NULL),
            VXML_OK);
        check_equal(
            vxml_session_init_quickjs(
                &session, &program, &options),
            VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(
            vxml_session_get_state(&session),
            VXML_SESSION_SCRIPTING);
        check_equal(
            vxml_session_script(&session, &target),
            VXML_OK);
        check_equal(target.src_size, sizeof("scripts/first.js") - 1u);
        check_equal(
            memcmp(
                target.src, "scripts/first.js",
                target.src_size),
            0);
        check_equal(
            vxml_quickjs_session_state(&session, &state),
            VXML_OK);
        check_equal(
            ((const voice_quickjs_state *)state)->value,
            1);

        vxml_script_resource_adapter_v1 invalid = quickjs_script_adapter;
        execution.struct_size = sizeof(execution) + 1u;
        check_equal(vxml_quickjs_session_execute_script(&session, &execution),
                    VXML_INVALID_ARGUMENT);
        execution.struct_size = sizeof(execution);
        invalid.struct_size = sizeof(invalid) + 1u;
        execution.script_resources = &invalid;
        check_equal(vxml_quickjs_session_execute_script(&session, &execution),
                    VXML_INVALID_ARGUMENT);
        execution.script_resources = &quickjs_script_adapter;
        check_equal(probe.open_calls, (size_t)0u);
        check_equal(probe.close_calls, (size_t)0u);
        check_equal(vxml_session_get_state(&session), VXML_SESSION_SCRIPTING);
        check_equal(
            vxml_quickjs_session_execute_script(
                &session, &execution),
            VXML_OK);
        check_equal(probe.open_calls, (size_t)1u);
        check_equal(probe.close_calls, (size_t)1u);
        check_equal(
            vxml_session_get_state(&session),
            VXML_SESSION_SCRIPTING);
        target = (vxml_external_script_target_v1){0};
        check_equal(
            vxml_session_script(&session, &target),
            VXML_OK);
        check_equal(target.src_size, sizeof("scripts/7.js") - 1u);
        check_equal(
            memcmp(
                target.src, "scripts/7.js",
                target.src_size),
            0);
        state = NULL;
        check_equal(
            vxml_quickjs_session_state(&session, &state),
            VXML_OK);
        check_equal(
            ((const voice_quickjs_state *)state)->value,
            7);

        check_equal(
            vxml_quickjs_session_execute_script(
                &session, &execution),
            VXML_OK);
        check_equal(probe.open_calls, (size_t)2u);
        check_equal(probe.close_calls, (size_t)2u);
        check_equal(
            vxml_session_get_state(&session),
            VXML_SESSION_EXITED);
        state = NULL;
        check_equal(
            vxml_quickjs_session_state(&session, &state),
            VXML_OK);
        check_equal(
            ((const voice_quickjs_state *)state)->value,
            9);
        check_equal(
            probe.last_uri,
            "https://voice.example/app/dialogs/scripts/7.js");

        vxml_session_destroy(&session);
        vxml_program_destroy(&program);
        check_equal(
            vxml_document_store_destroy(&store),
            VXML_DOCUMENT_STORE_OK);
    }

    it("rolls back committed CMeta state and closes the lease when script throws") {
        static const char document[] =
            "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1'>"
            "<form><block><script src='scripts/fail.js'/></block>"
            "<block><exit/></block></form></vxml>";
        static const char body[] =
            "value = 77; throw new Error('boom');";
        vxml_quickjs_compile_options_v1 compile =
            typed_compile_options();
        const voice_quickjs_state initial = {3};
        vxml_quickjs_session_options_v1 options =
            typed_session_options(&initial);
        quickjs_script_probe probe = {
            .open_status = VXML_SCRIPT_RESOURCE_OK,
            .first_body = body,
            .first_body_size = sizeof(body) - 1u};
        vxml_program program = {0};
        vxml_session session = {0};
        vxml_document_store store = {0};
        vxml_quickjs_script_execution_v1 execution;
        const void *state = NULL;
        const char *event = NULL;
        size_t event_size = 0u;

        quickjs_init_resolver(&store);
        execution = script_execution(&store);
        execution.script_resource_user = &probe;

        check_equal(
            vxml_compile_quickjs_script_profile(
                document, sizeof(document) - 1u,
                NULL, &compile, &program, NULL),
            VXML_OK);
        check_equal(
            vxml_session_init_quickjs(
                &session, &program, &options),
            VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(
            vxml_quickjs_session_execute_script(
                &session, &execution),
            VXML_SEMANTIC_ERROR);
        check_equal(
            vxml_session_get_state(&session),
            VXML_SESSION_FAILED);
        check_equal(probe.open_calls, (size_t)1u);
        check_equal(probe.close_calls, (size_t)1u);
        check_equal(
            vxml_quickjs_session_state(&session, &state),
            VXML_OK);
        check_equal(
            ((const voice_quickjs_state *)state)->value,
            3);
        check_equal(
            vxml_quickjs_session_last_event(
                &session, &event, &event_size),
            VXML_OK);
        check_equal(
            event_size, sizeof("error.semantic") - 1u);
        check_equal(
            memcmp(event, "error.semantic", event_size),
            0);

        vxml_session_destroy(&session);
        vxml_program_destroy(&program);
        check_equal(
            vxml_document_store_destroy(&store),
            VXML_DOCUMENT_STORE_OK);
    }

    it("interrupts a timed-out external script, closes its lease, and rolls back state") {
        static const char document[] =
            "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1'>"
            "<form><block><script src='scripts/spin.js'/></block>"
            "<block><exit/></block></form></vxml>";
        static const char body[] =
            "value = 77; for (;;) {}";
        vxml_quickjs_compile_options_v1 compile =
            typed_compile_options();
        const voice_quickjs_state initial = {4};
        vxml_quickjs_session_options_v1 options =
            typed_session_options(&initial);
        quickjs_script_probe probe = {
            .open_status = VXML_SCRIPT_RESOURCE_OK,
            .first_body = body,
            .first_body_size = sizeof(body) - 1u};
        vxml_program program = {0};
        vxml_session session = {0};
        vxml_document_store store = {0};
        vxml_quickjs_script_execution_v1 execution;
        const void *state = NULL;
        const char *event = NULL;
        size_t event_size = 0u;

        /* This budget also covers VM initialization. Leave sanitizer/scheduler
         * headroom; the infinite script must still terminate at the deadline. */
        compile.max_eval_milliseconds = UINT64_C(1000);
        quickjs_init_resolver(&store);
        execution = script_execution(&store);
        execution.script_resource_user = &probe;

        check_equal(
            vxml_compile_quickjs_script_profile(
                document, sizeof(document) - 1u,
                NULL, &compile, &program, NULL),
            VXML_OK);
        check_equal(
            vxml_session_init_quickjs(
                &session, &program, &options),
            VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(
            vxml_quickjs_session_execute_script(
                &session, &execution),
            VXML_LIMIT_EXCEEDED);
        check_equal(
            vxml_session_get_state(&session),
            VXML_SESSION_FAILED);
        check_equal(probe.open_calls, (size_t)1u);
        check_equal(probe.close_calls, (size_t)1u);
        check_equal(
            vxml_quickjs_session_state(&session, &state),
            VXML_OK);
        check_equal(
            ((const voice_quickjs_state *)state)->value,
            4);
        check_equal(
            vxml_quickjs_session_last_event(
                &session, &event, &event_size),
            VXML_OK);
        check_equal(
            event_size, sizeof("error.semantic") - 1u);
        check_equal(
            memcmp(event, "error.semantic", event_size),
            0);

        vxml_session_destroy(&session);
        vxml_program_destroy(&program);
        check_equal(
            vxml_document_store_destroy(&store),
            VXML_DOCUMENT_STORE_OK);
    }

    it("rolls back typed state and closes the lease when external script exhausts the QuickJS heap") {
        static const char document[] =
            "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1'>"
            "<form><block><script src='scripts/oom.js'/></block>"
            "<block><exit/></block></form></vxml>";
        static const char body[] =
            "value = 77; let exhausted = 'x'.repeat(64 * 1024 * 1024);";
        vxml_quickjs_compile_options_v1 compile =
            typed_compile_options();
        const voice_quickjs_state initial = {6};
        vxml_quickjs_session_options_v1 options =
            typed_session_options(&initial);
        quickjs_script_probe probe = {
            .open_status = VXML_SCRIPT_RESOURCE_OK,
            .first_body = body,
            .first_body_size = sizeof(body) - 1u};
        vxml_program program = {0};
        vxml_session session = {0};
        vxml_document_store store = {0};
        vxml_quickjs_script_execution_v1 execution;
        const void *state = NULL;
        const char *event = NULL;
        size_t event_size = 0u;

        /*
         * Keep the normal 8 MiB heap hard limit but make the wall-clock bound
         * deliberately generous so this case qualifies memory exhaustion,
         * not the independent deadline path.
         */
        compile.max_eval_milliseconds = UINT64_C(5000);

        quickjs_init_resolver(&store);
        execution = script_execution(&store);
        execution.script_resource_user = &probe;

        check_equal(
            vxml_compile_quickjs_script_profile(
                document, sizeof(document) - 1u,
                NULL, &compile, &program, NULL),
            VXML_OK);
        check_equal(
            vxml_session_init_quickjs(
                &session, &program, &options),
            VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);

        check_equal(
            vxml_quickjs_session_execute_script(
                &session, &execution),
            VXML_SEMANTIC_ERROR);
        check_equal(
            vxml_session_get_state(&session),
            VXML_SESSION_FAILED);
        check_equal(probe.open_calls, (size_t)1u);
        check_equal(probe.close_calls, (size_t)1u);

        check_equal(
            vxml_quickjs_session_state(&session, &state),
            VXML_OK);
        check_not_null(state);
        check_equal(
            ((const voice_quickjs_state *)state)->value,
            6);

        check_equal(
            vxml_quickjs_session_last_event(
                &session, &event, &event_size),
            VXML_OK);
        check_equal(
            event_size, sizeof("error.semantic") - 1u);
        check_equal(
            memcmp(event, "error.semantic", event_size),
            0);

        vxml_session_destroy(&session);
        vxml_program_destroy(&program);
        check_equal(
            vxml_document_store_destroy(&store),
            VXML_DOCUMENT_STORE_OK);
    }

    it("uses a fresh hardened context for each external script activation") {
        static const char document[] =
            "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1'>"
            "<form>"
            "<block><script src='scripts/first.js'/></block>"
            "<block><script src='scripts/second.js'/></block>"
            "<block><exit/></block>"
            "</form></vxml>";
        static const char first_body[] =
            "globalThis.leakedAcrossActions = 1; value = 7;";
        static const char second_body[] =
            "if (typeof leakedAcrossActions !== 'undefined') "
            "throw new Error('context leaked'); value = 9;";
        vxml_quickjs_compile_options_v1 compile =
            typed_compile_options();
        const voice_quickjs_state initial = {1};
        vxml_quickjs_session_options_v1 options =
            typed_session_options(&initial);
        quickjs_script_probe probe = {
            .open_status = VXML_SCRIPT_RESOURCE_OK,
            .first_body = first_body,
            .first_body_size = sizeof(first_body) - 1u,
            .second_body = second_body,
            .second_body_size = sizeof(second_body) - 1u};
        vxml_program program = {0};
        vxml_session session = {0};
        vxml_document_store store = {0};
        vxml_quickjs_script_execution_v1 execution;
        const void *state = NULL;

        quickjs_init_resolver(&store);
        execution = script_execution(&store);
        execution.script_resource_user = &probe;

        check_equal(
            vxml_compile_quickjs_script_profile(
                document, sizeof(document) - 1u,
                NULL, &compile, &program, NULL),
            VXML_OK);
        check_equal(
            vxml_session_init_quickjs(
                &session, &program, &options),
            VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(
            vxml_quickjs_session_execute_script(
                &session, &execution),
            VXML_OK);
        check_equal(
            vxml_session_get_state(&session),
            VXML_SESSION_SCRIPTING);
        check_equal(
            vxml_quickjs_session_state(&session, &state),
            VXML_OK);
        check_equal(
            ((const voice_quickjs_state *)state)->value,
            7);

        check_equal(
            vxml_quickjs_session_execute_script(
                &session, &execution),
            VXML_OK);
        check_equal(
            vxml_session_get_state(&session),
            VXML_SESSION_EXITED);
        check_equal(probe.open_calls, (size_t)2u);
        check_equal(probe.close_calls, (size_t)2u);
        state = NULL;
        check_equal(
            vxml_quickjs_session_state(&session, &state),
            VXML_OK);
        check_equal(
            ((const voice_quickjs_state *)state)->value,
            9);

        vxml_session_destroy(&session);
        vxml_program_destroy(&program);
        check_equal(
            vxml_document_store_destroy(&store),
            VXML_DOCUMENT_STORE_OK);
    }

    it("projects ScriptResource failure event and keeps committed state unchanged") {
        static const char document[] =
            "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1'>"
            "<form><block><script src='scripts/missing.js'/></block>"
            "</form></vxml>";
        static const char body[] = "value = 88;";
        vxml_quickjs_compile_options_v1 compile =
            typed_compile_options();
        const voice_quickjs_state initial = {5};
        vxml_quickjs_session_options_v1 options =
            typed_session_options(&initial);
        quickjs_script_probe probe = {
            .open_status = VXML_SCRIPT_RESOURCE_PROVIDER_ERROR,
            .publish_on_failure = true,
            .first_body = body,
            .first_body_size = sizeof(body) - 1u};
        vxml_program program = {0};
        vxml_session session = {0};
        vxml_document_store store = {0};
        vxml_quickjs_script_execution_v1 execution;
        const void *state = NULL;
        const char *event = NULL;
        size_t event_size = 0u;

        quickjs_init_resolver(&store);
        execution = script_execution(&store);
        execution.script_resource_user = &probe;

        check_equal(
            vxml_compile_quickjs_script_profile(
                document, sizeof(document) - 1u,
                NULL, &compile, &program, NULL),
            VXML_OK);
        check_equal(
            vxml_session_init_quickjs(
                &session, &program, &options),
            VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(
            vxml_quickjs_session_execute_script(
                &session, &execution),
            VXML_SEMANTIC_ERROR);
        check_equal(probe.open_calls, (size_t)1u);
        check_equal(probe.close_calls, (size_t)1u);
        check_equal(
            vxml_quickjs_session_state(&session, &state),
            VXML_OK);
        check_equal(
            ((const voice_quickjs_state *)state)->value,
            5);
        check_equal(
            vxml_quickjs_session_last_event(
                &session, &event, &event_size),
            VXML_OK);
        check_equal(
            event_size, sizeof("error.badfetch") - 1u);
        check_equal(
            memcmp(event, "error.badfetch", event_size),
            0);

        vxml_session_destroy(&session);
        vxml_program_destroy(&program);
        check_equal(
            vxml_document_store_destroy(&store),
            VXML_DOCUMENT_STORE_OK);
    }


    it("executes document form and executable data rows once in phase order") {
        static const char document[] =
            "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1'>"
            "<data src='doc.json'/>"
            "<form id='main'>"
            "<data src='form.json'/>"
            "<block><data src='action.json'/></block>"
            "<block><exit/></block>"
            "</form></vxml>";
        static const char body[] = "{}";
        vxml_quickjs_compile_options_v1 compile =
            vxml_quickjs_default_compile_options();
        quickjs_data_probe probe = {
            .open_status = VXML_OK,
            .body = body,
            .body_size = sizeof(body) - 1u};
        vxml_quickjs_session_options_v1 options =
            data_session_options(&probe);
        vxml_program program = {0};
        vxml_session session = {0};

        check_equal(
            vxml_compile_quickjs_script_profile(
                document, sizeof(document) - 1u,
                NULL, &compile, &program, NULL),
            VXML_OK);
        check_equal(
            vxml_session_init_quickjs(
                &session, &program, &options),
            VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(
            vxml_session_get_state(&session),
            VXML_SESSION_EXITED);
        check_equal(probe.open_calls, (size_t)3u);
        check_equal(probe.close_calls, (size_t)3u);
        check_equal(probe.uris[0], "doc.json");
        check_equal(probe.uris[1], "form.json");
        check_equal(probe.uris[2], "action.json");

        vxml_session_destroy(&session);
        vxml_program_destroy(&program);
    }

    group("data request and script target context lifetime") {
        static const char document[] =
            "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1'>"
            "<form><block>"
            "<data srcexpr=\"globalThis.requestValue = 'request.json'\"/>"
            "</block><block>"
            "<script srcexpr=\"typeof requestValue + '.js'\"/>"
            "</block></form></vxml>";
        static const voice_quickjs_state initial = {7};
        static vxml_program program;
        static vxml_session session;
        static quickjs_data_probe probe;
        before_each() {
            program = (vxml_program){0};
            session = (vxml_session){0};
            probe = (quickjs_data_probe){
                .open_status = VXML_OK,
                .body = "{}",
                .body_size = 2u};
        }
        after_each() {
            vxml_session_destroy(&session);
            vxml_program_destroy(&program);
        }
        for (size_t typed = 0u; typed < 2u; ++typed) {
            it("keeps request variables local with typed state %zu", typed) {
                vxml_quickjs_compile_options_v1 compile =
                    typed != 0u ? typed_compile_options() : vxml_quickjs_default_compile_options();
                vxml_quickjs_session_options_v1 options =
                    typed != 0u ? typed_data_session_options(&initial, &probe) : data_session_options(&probe);
                vxml_external_script_target_v1 target = {0};
                check_equal(vxml_compile_quickjs_script_profile(
                    document, sizeof(document) - 1u, NULL, &compile, &program, NULL), VXML_OK);
                check_equal(vxml_session_init_quickjs(&session, &program, &options), VXML_OK);
                check_equal(vxml_session_start(&session), VXML_OK);
                check_equal(probe.open_calls, (size_t)1u);
                check_equal(probe.close_calls, (size_t)1u);
                check_equal(probe.uris[0], "request.json");
                check_equal(probe.last_field_count, (size_t)0u);
                check_equal(vxml_session_get_state(&session), VXML_SESSION_SCRIPTING);
                check_equal(vxml_session_script(&session, &target), VXML_OK);
                check_equal(target.src_size, sizeof("undefined.js") - 1u);
                check_equal(memcmp(target.src, "undefined.js", target.src_size), 0);
            }
        }
    }

    for (size_t final = 0u; final < 2u; ++final) {
    it("projects dynamic data URI namelist and fetch policy into one V3 attempt (final=%zu)", final) {
        static const char document[] =
            "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1'>"
            "<property name='datafetchhint' value='safe'/>"
            "<property name='datamaxstale' value='9'/>"
            "<property name='fetchaudiodelay' value='250ms'/>"
            "<property name='fetchaudiominimum' value='1s'/>"
            "<form><block>"
            "<data srcexpr=\"'dynamic/' + value + '.json'\" "
            "method='post' "
            "enctype='application/x-www-form-urlencoded' "
            "namelist='value' "
            "fetchaudio='wait.wav' "
            "fetchtimeout='1.5s' maxage='3'/>"
            "</block><block><exit/></block></form></vxml>";
        static const char body[] = "discarded";
        vxml_quickjs_compile_options_v1 compile =
            typed_compile_options();
        const voice_quickjs_state initial = {7};
        quickjs_data_probe probe = {
            .open_status = VXML_OK,
            .body = body,
            .body_size = sizeof(body) - 1u};
        quickjs_fetch_audio_probe audio = {
            .result = VXML_FETCH_AUDIO_STARTED};
        vxml_quickjs_session_options_v1 options =
            typed_data_session_options(&initial, &probe);
        vxml_program program = {0};
        vxml_session session = {0};

        options.data_fetch_audio =
            &quickjs_fetch_audio_adapter;
        options.data_fetch_audio_user = &audio;

        check_equal(
            vxml_compile_quickjs_script_profile(
                document, sizeof(document) - 1u,
                NULL, &compile, &program, NULL),
            VXML_OK);
        check_equal(
            vxml_session_init_quickjs(
                &session, &program, &options),
            VXML_OK);
        ((vxml_session_impl *)session.impl)->final_processing = final != 0u;
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(
            vxml_session_get_state(&session),
            VXML_SESSION_EXITED);

        check_equal(probe.open_calls, (size_t)1u);
        check_equal(probe.close_calls, (size_t)1u);
        check_equal(probe.uris[0], "dynamic/7.json");
        check_equal(
            probe.methods[0], VXML_SUBMIT_METHOD_POST);
        check_equal(
            probe.enctypes[0],
            VXML_SUBMIT_ENCTYPE_URLENCODED);
        check_equal(probe.last_field_count, (size_t)1u);
        check_equal(probe.field_names[0], "value");
        check_equal(probe.field_values[0], "7");
        check_true(probe.last_has_timeout);
        check_equal(
            probe.last_timeout_us, UINT64_C(1500000));
        check_equal(
            probe.last_fetch_hint,
            VXML_CMETA_DATA_FETCH_HINT_SAFE);
        check_true(probe.last_has_max_age);
        check_equal(
            probe.last_max_age_seconds, UINT64_C(3));
        check_true(probe.last_has_max_stale);
        check_equal(
            probe.last_max_stale_seconds, UINT64_C(9));

        const size_t expected_audio = final != 0u ? 0u : 1u;
        check_equal(audio.begin_calls, expected_audio);
        check_equal(audio.finish_calls, expected_audio);
        if (final == 0u) {
            check_equal(audio.uri, "wait.wav");
            check_true(audio.has_delay);
            check_equal(audio.delay_us, UINT64_C(250000));
            check_true(audio.has_minimum);
            check_equal(audio.minimum_us, UINT64_C(1000000));
        }

        vxml_session_destroy(&session);
        vxml_program_destroy(&program);
    }

    }
    it("exposes authorized XML through read-only document and form bindings after lease close") {
        static const char document[] =
            "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1'>"
            "<data name='quote' src='quote.xml'/>"
            "<form id='start'><data name='local' src='local.xml'/>"
            "<block><script src='scripts/read.js'/></block>"
            "<block><goto next='#next'/></block></form>"
            "<form id='next'><block><script src='scripts/check.js'/></block>"
            "<block><exit/></block></form></vxml>";
        char xml[] = "<?xml version='1.0'?><q xmlns='urn:q' xmlns:p='urn:p' p:id='a&amp;b'>"
            " <last>4&#50;</last><!--note--><p:more><![CDATA[&amp;]]></p:more></q>";
        static const char read[] =
            "const q=quote.documentElement, items=q.getElementsByTagNameNS('urn:q','last');"
            "const t=items.item(0).firstChild, id=q.attributes.getNamedItemNS('urn:p','id');"
            "if(quote.nodeType!==Node.DOCUMENT_NODE || q.parentNode!==quote || "
            "items.length!==1 || items.item(1)!==null || t.ownerDocument!==quote || "
            "q.firstChild.data!==' ' || t.parentNode.nextSibling.data!=='note' || "
            "q.lastChild.firstChild.nodeType!==Node.CDATA_SECTION_NODE || "
            "q.lastChild.firstChild.data!=='&amp;' || id.ownerElement!==q || "
            "id.value!=='a&b' || !q.hasAttribute('p:id') || "
            "q.getAttributeNS('urn:p','id')!==id.value || "
            "local.documentElement.getElementsByTagName('*').length!==2) throw 1;"
            "try{t.data='0';throw 2;}catch(e){if(e.code!==DOMException.NO_MODIFICATION_ALLOWED_ERR)throw e;}"
            "try{q.appendChild(t);throw 3;}catch(e){if(e.code!==7)throw e;}"
            "value=Number(t.data);";
        static const char verify[] =
            "if(typeof local!=='undefined'||quote.getElementsByTagName('last')[0].firstChild.data!=='42')throw 4;"
            "value+=1;";
        const vxml_quickjs_compile_options_v1 compile = typed_compile_options();
        const voice_quickjs_state initial = {0};
        quickjs_data_probe data = {.format = VXML_CMETA_DATA_XML_DOM,
            .body = xml, .body_size = sizeof(xml) - 1u};
        quickjs_script_probe scripts = {.open_status = VXML_SCRIPT_RESOURCE_OK,
            .first_body = read, .first_body_size = sizeof(read) - 1u,
            .second_body = verify, .second_body_size = sizeof(verify) - 1u};
        const vxml_quickjs_session_options_v1 options = typed_data_session_options(&initial, &data);
        vxml_document_store store = {0};
        vxml_program program = {0};
        vxml_session session = {0};
        quickjs_init_resolver(&store);
        vxml_quickjs_script_execution_v1 execution = script_execution(&store);
        execution.script_resource_user = &scripts;
        check_equal(vxml_compile_quickjs_script_profile(document, sizeof(document) - 1u,
            NULL, &compile, &program, NULL), VXML_OK);
        check_equal(vxml_session_init_quickjs(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(data.open_calls, (size_t)2u);
        check_equal(data.close_calls, (size_t)2u);
        memset(xml, 'x', sizeof(xml));
        check_equal(vxml_quickjs_session_execute_script(&session, &execution), VXML_OK);
        check_equal(vxml_quickjs_session_execute_script(&session, &execution), VXML_OK);
        check_equal(vxml_session_get_state(&session), VXML_SESSION_EXITED);
        const void *state = NULL;
        check_equal(vxml_quickjs_session_state(&session, &state), VXML_OK);
        check_equal(((const voice_quickjs_state *)state)->value, 43);
        vxml_session_destroy(&session);
        vxml_program_destroy(&program);
        check_equal(vxml_document_store_destroy(&store), VXML_DOCUMENT_STORE_OK);
    }

    it("rejects unauthorized or invalid named XML and closes each lease once") {
        static const char document[] =
            "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1'>"
            "<data name='quote' src='quote.xml'/><form><block><exit/></block></form></vxml>";
        static const struct {
            vxml_cmeta_data_format format;
            const char *body;
            vxml_status status;
            const char *event;
        } cases[] = {
            {VXML_CMETA_DATA_XML, "<q/>", VXML_UNSUPPORTED_FEATURE, "error.noauthorization"},
            {VXML_CMETA_DATA_JSON, "{}", VXML_UNSUPPORTED_FEATURE, "error.badfetch"},
            {VXML_CMETA_DATA_XML_DOM, "", VXML_XML_ERROR, "error.badfetch"},
            {VXML_CMETA_DATA_XML_DOM, "<q>", VXML_XML_ERROR, "error.badfetch"},
            {VXML_CMETA_DATA_XML_DOM, "<q>&bogus;</q>", VXML_XML_ERROR, "error.badfetch"},
            {VXML_CMETA_DATA_XML_DOM, "<!DOCTYPE q><q/>", VXML_UNSUPPORTED_FEATURE, "error.badfetch"}
        };
        vxml_program program = {0};
        check_equal(vxml_compile_quickjs_script_profile(document, sizeof(document) - 1u,
            NULL, NULL, &program, NULL), VXML_OK);
        for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); ++i) {
            quickjs_data_probe probe = {.format = cases[i].format,
                .body = cases[i].body, .body_size = strlen(cases[i].body)};
            const vxml_quickjs_session_options_v1 options = data_session_options(&probe);
            vxml_session session = {0};
            const char *event = NULL;
            size_t size = 0u;
            info("XML admission case %zu", i);
            check_equal(vxml_session_init_quickjs(&session, &program, &options), VXML_OK);
            check_equal(vxml_session_start(&session), cases[i].status);
            check_equal(vxml_session_get_state(&session), VXML_SESSION_FAILED);
            check_equal(probe.open_calls, (size_t)1u);
            check_equal(probe.close_calls, (size_t)1u);
            check_equal(vxml_quickjs_session_last_event(&session, &event, &size), VXML_OK);
            check_equal(size, strlen(cases[i].event));
            check_equal(memcmp(event, cases[i].event, size), 0);
            vxml_session_destroy(&session);
        }
        vxml_program_destroy(&program);
    }

    it("bounds all live named XML together and replaces an existing same-scope binding") {
        static const char *const documents[] = {
            "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1'>"
            "<data name='a' src='a.xml'/><data name='a' src='b.xml'/>"
            "<form><block><exit/></block></form></vxml>",
            "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1'>"
            "<data name='a' src='a.xml'/><data name='b' src='b.xml'/>"
            "<form><block><exit/></block></form></vxml>"
        };
        for (size_t i = 0; i < 2u; ++i) {
            quickjs_data_probe probe = {
                .format = VXML_CMETA_DATA_XML_DOM, .body = "<q/>", .body_size = 4u};
            vxml_quickjs_session_options_v1 options = data_session_options(&probe);
            options.max_data_bytes = 4u;
            vxml_session session = {0};
            vxml_program program = {0};
            check_equal(vxml_compile_quickjs_script_profile(documents[i], strlen(documents[i]),
                NULL, NULL, &program, NULL), VXML_OK);
            check_equal(vxml_session_init_quickjs(&session, &program, &options), VXML_OK);
            check_equal(vxml_session_start(&session), i == 0u ? VXML_OK : VXML_LIMIT_EXCEEDED);
            check_equal(probe.close_calls, (size_t)2u);
            vxml_session_destroy(&session);
            vxml_program_destroy(&program);
        }
    }

    it("rejects executable-scope named data before provider admission with the exact Event") {
        static const char document[] =
            "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1'>"
            "<form><block><data name='result' src='x.json'/></block>"
            "</form></vxml>";
        static const char body[] = "{}";
        vxml_quickjs_compile_options_v1 compile =
            vxml_quickjs_default_compile_options();
        quickjs_data_probe probe = {
            .open_status = VXML_OK,
            .body = body,
            .body_size = sizeof(body) - 1u};
        vxml_quickjs_session_options_v1 options =
            data_session_options(&probe);
        vxml_program program = {0};
        vxml_session session = {0};
        const char *event = NULL;
        size_t event_size = 0u;

        check_equal(
            vxml_compile_quickjs_script_profile(
                document, sizeof(document) - 1u,
                NULL, &compile, &program, NULL),
            VXML_OK);
        check_equal(
            vxml_session_init_quickjs(
                &session, &program, &options),
            VXML_OK);
        check_equal(
            vxml_session_start(&session),
            VXML_UNSUPPORTED_FEATURE);
        check_equal(
            vxml_session_get_state(&session),
            VXML_SESSION_FAILED);
        check_equal(probe.open_calls, (size_t)0u);
        check_equal(probe.close_calls, (size_t)0u);
        check_equal(
            vxml_quickjs_session_last_event(
                &session, &event, &event_size),
            VXML_OK);
        check_equal(
            event_size,
            sizeof("error.unsupported.data.name") - 1u);
        check_equal(
            memcmp(
                event, "error.unsupported.data.name",
                event_size),
            0);

        vxml_session_destroy(&session);
        vxml_program_destroy(&program);
    }

    it("closes provider output published on failure and never retries") {
        static const char document[] =
            "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1'>"
            "<form><block><data src='fail.json' method='post'/></block>"
            "</form></vxml>";
        static const char body[] = "partial";
        vxml_quickjs_compile_options_v1 compile =
            vxml_quickjs_default_compile_options();
        quickjs_data_probe probe = {
            .open_status = VXML_SEMANTIC_ERROR,
            .publish_on_failure = true,
            .body = body,
            .body_size = sizeof(body) - 1u};
        vxml_quickjs_session_options_v1 options =
            data_session_options(&probe);
        vxml_program program = {0};
        vxml_session session = {0};
        const char *event = NULL;
        size_t event_size = 0u;

        check_equal(
            vxml_compile_quickjs_script_profile(
                document, sizeof(document) - 1u,
                NULL, &compile, &program, NULL),
            VXML_OK);
        check_equal(
            vxml_session_init_quickjs(
                &session, &program, &options),
            VXML_OK);
        check_equal(
            vxml_session_start(&session),
            VXML_SEMANTIC_ERROR);
        check_equal(probe.open_calls, (size_t)1u);
        check_equal(probe.close_calls, (size_t)1u);
        check_equal(
            vxml_quickjs_session_last_event(
                &session, &event, &event_size),
            VXML_OK);
        check_equal(
            event_size, sizeof("error.badfetch") - 1u);
        check_equal(
            memcmp(event, "error.badfetch", event_size),
            0);

        vxml_session_destroy(&session);
        vxml_program_destroy(&program);
    }

    it("does not replay document or form data after external script resume") {
        static const char document[] =
            "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1'>"
            "<data src='doc.json'/>"
            "<form>"
            "<data src='form.json'/>"
            "<block><script src='scripts/set.js'/></block>"
            "<block><data src='after.json'/></block>"
            "<block><exit/></block>"
            "</form></vxml>";
        static const char data_body[] = "{}";
        static const char script_body[] = "value = 2;";
        vxml_quickjs_compile_options_v1 compile =
            typed_compile_options();
        const voice_quickjs_state initial = {1};
        quickjs_data_probe data_probe = {
            .open_status = VXML_OK,
            .body = data_body,
            .body_size = sizeof(data_body) - 1u};
        quickjs_script_probe script_probe = {
            .open_status = VXML_SCRIPT_RESOURCE_OK,
            .first_body = script_body,
            .first_body_size = sizeof(script_body) - 1u};
        vxml_quickjs_session_options_v1 options =
            typed_data_session_options(
                &initial, &data_probe);
        vxml_document_store store = {0};
        vxml_quickjs_script_execution_v1 execution;
        vxml_program program = {0};
        vxml_session session = {0};

        quickjs_init_resolver(&store);
        execution = script_execution(&store);
        execution.script_resource_user = &script_probe;

        check_equal(
            vxml_compile_quickjs_script_profile(
                document, sizeof(document) - 1u,
                NULL, &compile, &program, NULL),
            VXML_OK);
        check_equal(
            vxml_session_init_quickjs(
                &session, &program, &options),
            VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(
            vxml_session_get_state(&session),
            VXML_SESSION_SCRIPTING);
        check_equal(data_probe.open_calls, (size_t)2u);
        check_equal(data_probe.close_calls, (size_t)2u);

        check_equal(
            vxml_quickjs_session_execute_script(
                &session, &execution),
            VXML_OK);
        check_equal(
            vxml_session_get_state(&session),
            VXML_SESSION_EXITED);
        check_equal(script_probe.open_calls, (size_t)1u);
        check_equal(script_probe.close_calls, (size_t)1u);
        check_equal(data_probe.open_calls, (size_t)3u);
        check_equal(data_probe.close_calls, (size_t)3u);
        check_equal(data_probe.uris[0], "doc.json");
        check_equal(data_probe.uris[1], "form.json");
        check_equal(data_probe.uris[2], "after.json");

        vxml_session_destroy(&session);
        vxml_program_destroy(&program);
        check_equal(
            vxml_document_store_destroy(&store),
            VXML_DOCUMENT_STORE_OK);
    }

    it("fails unsupported namelist values and byte overflow before provider admission") {
        static const char function_document[] =
            "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1'>"
            "<form><block><data src='x.json' namelist='Object'/></block>"
            "</form></vxml>";
        static const char value_document[] =
            "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1'>"
            "<form><block><data src='x.json' namelist='value'/></block>"
            "</form></vxml>";
        static const char body[] = "{}";
        vxml_quickjs_compile_options_v1 compile =
            typed_compile_options();
        const voice_quickjs_state initial = {123};
        size_t case_index;

        for (case_index = 0u; case_index < 2u; ++case_index) {
            quickjs_data_probe probe = {
                .open_status = VXML_OK,
                .body = body,
                .body_size = sizeof(body) - 1u};
            vxml_quickjs_session_options_v1 options =
                typed_data_session_options(
                    &initial, &probe);
            vxml_program program = {0};
            vxml_session session = {0};
            const char *event = NULL;
            size_t event_size = 0u;
            const char *document =
                case_index == 0u
                    ? function_document : value_document;
            const vxml_status expected =
                case_index == 0u
                    ? VXML_SEMANTIC_ERROR
                    : VXML_LIMIT_EXCEEDED;

            if (case_index == 1u)
                options.max_data_request_value_bytes = 2u;

            check_equal(
                vxml_compile_quickjs_script_profile(
                    document, strlen(document),
                    NULL, &compile, &program, NULL),
                VXML_OK);
            check_equal(
                vxml_session_init_quickjs(
                    &session, &program, &options),
                VXML_OK);
            check_equal(
                vxml_session_start(&session),
                expected);
            check_equal(probe.open_calls, (size_t)0u);
            check_equal(probe.close_calls, (size_t)0u);
            check_equal(
                vxml_quickjs_session_last_event(
                    &session, &event, &event_size),
                VXML_OK);
            check_equal(
                event_size, sizeof("error.semantic") - 1u);
            check_equal(
                memcmp(
                    event, "error.semantic",
                    event_size),
                0);

            vxml_session_destroy(&session);
            vxml_program_destroy(&program);
        }
    }

    it("rejects truncated options and keeps explicitly disabled data fail-closed") {
        static const char script_document[] =
            "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1'>"
            "<form><block><script srcexpr=\"'scripts/main.js'\"/></block>"
            "</form></vxml>";
        static const char data_document[] =
            "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1'>"
            "<form><block><data src='x.json'/></block></form></vxml>";
        vxml_quickjs_compile_options_v1 compile =
            typed_compile_options();
        const voice_quickjs_state initial = {5};
        vxml_quickjs_session_options_v1 options =
            typed_session_options(&initial);
        vxml_program program = {0};
        vxml_session session = {0};

        compile.struct_size = sizeof(compile) - 1u;
        check_equal(vxml_compile_quickjs_script_profile(
            script_document, sizeof(script_document) - 1u,
            NULL, &compile, &program, NULL), VXML_INVALID_ARGUMENT);
        check_null(program.impl);
        compile.struct_size = sizeof(compile);
        compile.max_data_rows = 0u;
        compile.max_data_uri_bytes = 0u;
        compile.max_data_namelist_fields = 0u;
        check_equal(vxml_compile_quickjs_script_profile(
            script_document, sizeof(script_document) - 1u,
            NULL, &compile, &program, NULL), VXML_OK);
        options.struct_size = sizeof(options) - 1u;
        check_equal(vxml_session_init_quickjs(&session, &program, &options),
            VXML_INVALID_ARGUMENT);
        check_null(session.impl);
        options.struct_size = sizeof(options);
        check_equal(vxml_session_init_quickjs(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(
            vxml_session_get_state(&session),
            VXML_SESSION_SCRIPTING);
        vxml_session_destroy(&session);
        vxml_program_destroy(&program);

        check_equal(
            vxml_compile_quickjs_script_profile(
                data_document,
                sizeof(data_document) - 1u,
                NULL, &compile, &program, NULL),
            VXML_UNSUPPORTED_FEATURE);
        check_null(program.impl);
    }

    it("keeps base and static script profiles fail-closed for srcexpr") {
        static const char document[] =
            "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1'>"
            "<form><block><script srcexpr=\"'scripts/main.js'\"/>"
            "</block></form></vxml>";
        vxml_program program = {0};

        check_equal(
            vxml_compile(
                document, sizeof(document) - 1u,
                NULL, &program, NULL),
            VXML_UNSUPPORTED_FEATURE);
        check_null(program.impl);
        check_equal(
            vxml_compile_external_script_profile(
                document, sizeof(document) - 1u,
                NULL, &program, NULL),
            VXML_UNSUPPORTED_FEATURE);
        check_null(program.impl);
    }

    it("compiles immutable srcexpr metadata and validates syntax") {
        char document[] =
            "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1'>"
            "<form><block><script "
            "srcexpr=\"'scripts/' + 'main.js'\" charset='utf-8'/>"
            "</block></form></vxml>";
        const vxml_quickjs_compile_options_v1 options =
            vxml_quickjs_default_compile_options();
        vxml_program program = {0};

        check_equal(
            vxml_compile_quickjs_script_profile(
                document, strlen(document),
                NULL, &options, &program, NULL),
            VXML_OK);
        memset(document, 'x', sizeof(document) - 1u);
        {
            const vxml_program_impl *impl =
                (const vxml_program_impl *)program.impl;
            const vxml_action_row *action;
            check_not_null(impl);
            check_equal(impl->profile_kind, VXML_PROFILE_QUICKJS);
            check_equal(impl->action_count, (size_t)1u);
            action = &impl->actions[0];
            check_equal(action->kind, VXML_ACTION_SCRIPT_EXTERNAL);
            check_null(action->script_src);
            check_equal(action->script_src_size, (size_t)0u);
            check_not_null(action->script_srcexpr);
            check_equal(
                action->script_srcexpr_size,
                sizeof("'scripts/' + 'main.js'") - 1u);
            check_equal(
                memcmp(
                    action->script_srcexpr,
                    "'scripts/' + 'main.js'",
                    action->script_srcexpr_size),
                0);
            check_equal(
                action->script_charset_size,
                sizeof("UTF-8") - 1u);
            check_equal(
                memcmp(
                    action->script_charset, "UTF-8",
                    action->script_charset_size),
                0);
        }
        vxml_program_destroy(&program);
    }

    group("static script metadata admission") {
        static vxml_program program;
        static vxml_session session;
        before_each() {
            static const char document[] =
                "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1'>"
                "<form><block><script src='worker.js'/></block></form></vxml>";
            program = (vxml_program){0};
            session = (vxml_session){0};
            const vxml_quickjs_compile_options_v1 compile =
                vxml_quickjs_default_compile_options();
            check_equal(vxml_compile_quickjs_script_profile(
                document, sizeof(document) - 1u, NULL, &compile, &program, NULL),
                VXML_OK);
        }
        after_each() {
            vxml_session_destroy(&session);
            vxml_program_destroy(&program);
        }
        for (size_t variant = 0u; variant != 3u; ++variant) {
            it("rejects inconsistent static metadata variant %zu before publishing a target", variant) {
                vxml_program_impl *impl = (vxml_program_impl *)program.impl;
                check_equal(impl->action_count, (size_t)1u);
                vxml_action_row *action = &impl->actions[0];
                /* All storage remains valid. Exercise the logical Program
                 * consistency checks without evaluating JavaScript. */
                if (variant == 0u) {
                    action->script_src_size = 0u;
                } else if (variant == 1u) {
                    --action->script_src_size;
                } else {
                    action->script_srcexpr = action->script_src;
                    action->script_srcexpr_size = action->script_src_size;
                }
                const vxml_quickjs_session_options_v1 options =
                    vxml_quickjs_default_session_options();
                check_equal(vxml_session_init_quickjs(&session, &program, &options),
                            VXML_OK);
                check_equal(vxml_session_start(&session), VXML_INVALID_STRUCTURE);
                check_equal(vxml_session_get_state(&session), VXML_SESSION_FAILED);
                const char *event = NULL;
                size_t event_size = 0u;
                check_equal(vxml_quickjs_session_last_event(&session, &event, &event_size),
                            VXML_OK);
                check_equal(event_size, sizeof("error.semantic") - 1u);
                check_equal(memcmp(event, "error.semantic", event_size), 0);
            }
        }
    }

    it("keeps static src target handoff unchanged") {
        static const char document[] =
            "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1'>"
            "<form><block><script src='scripts/main.js'/></block>"
            "</form></vxml>";
        const vxml_quickjs_compile_options_v1 compile =
            vxml_quickjs_default_compile_options();
        const vxml_quickjs_session_options_v1 options =
            session_options();
        vxml_program program = {0};
        vxml_session session = {0};
        vxml_external_script_target_v1 target = {0};

        check_equal(
            vxml_compile_quickjs_script_profile(
                document, sizeof(document) - 1u,
                NULL, &compile, &program, NULL),
            VXML_OK);
        check_equal(
            vxml_session_init_quickjs(
                &session, &program, &options),
            VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(
            vxml_session_get_state(&session),
            VXML_SESSION_SCRIPTING);
        check_equal(
            vxml_session_script(&session, &target), VXML_OK);
        check_equal(
            target.src_size, sizeof("scripts/main.js") - 1u);
        check_equal(
            memcmp(
                target.src, "scripts/main.js",
                target.src_size),
            0);
        check_equal(
            target.charset_size, sizeof("UTF-8") - 1u);
        check_equal(
            memcmp(target.charset, "UTF-8", target.charset_size),
            0);

        vxml_session_destroy(&session);
        vxml_program_destroy(&program);
    }

    it("evaluates srcexpr once and publishes Session-owned target bytes") {
        char document[] =
            "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1'>"
            "<form><block><script "
            "srcexpr=\"(globalThis.n=(globalThis.n||0)+1,"
            "'scripts/'+globalThis.n+'.js')\"/>"
            "</block></form></vxml>";
        const vxml_quickjs_compile_options_v1 compile =
            vxml_quickjs_default_compile_options();
        const vxml_quickjs_session_options_v1 options =
            session_options();
        vxml_program program = {0};
        vxml_session session = {0};
        vxml_external_script_target_v1 first = {0};
        vxml_external_script_target_v1 second = {0};

        check_equal(
            vxml_compile_quickjs_script_profile(
                document, strlen(document),
                NULL, &compile, &program, NULL),
            VXML_OK);
        memset(document, 'x', sizeof(document) - 1u);
        check_equal(
            vxml_session_init_quickjs(
                &session, &program, &options),
            VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(
            vxml_session_get_state(&session),
            VXML_SESSION_SCRIPTING);
        check_equal(
            vxml_session_script(&session, &first), VXML_OK);
        check_equal(
            first.src_size, sizeof("scripts/1.js") - 1u);
        check_equal(
            memcmp(first.src, "scripts/1.js", first.src_size), 0);
        check_equal(
            vxml_session_script(&session, &second), VXML_OK);
        check_equal(first.src, second.src);
        check_equal(first.src_size, second.src_size);
        check_equal(
            memcmp(second.src, "scripts/1.js", second.src_size), 0);

        vxml_session_destroy(&session);
        vxml_program_destroy(&program);
    }

    it("rejects invalid srcexpr language and syntax before Session init") {
        static const char *const documents[] = {
            "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1'>"
            "<form><block><script src='a.js' srcexpr=\"'b.js'\"/>"
            "</block></form></vxml>",
            "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1'>"
            "<form><block><script srcexpr='('/></block></form></vxml>",
            "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1'>"
            "<form><block><script srcexpr=\"'a.js'\">inline()</script>"
            "</block></form></vxml>"
        };
        static const vxml_status expected[] = {
            VXML_INVALID_STRUCTURE,
            VXML_SEMANTIC_ERROR,
            VXML_INVALID_STRUCTURE
        };
        const vxml_quickjs_compile_options_v1 options =
            vxml_quickjs_default_compile_options();
        size_t index;

        for (index = 0u;
             index < sizeof(documents) / sizeof(documents[0]);
             ++index) {
            vxml_program program = {0};
            vxml_diagnostic diagnostic = {0};
            check_equal(
                vxml_compile_quickjs_script_profile(
                    documents[index], strlen(documents[index]),
                    NULL, &options, &program, &diagnostic),
                expected[index]);
            check_null(program.impl);
            check_equal(diagnostic.status, expected[index]);
        }
    }

    it("rejects srcexpr source overflow during compile") {
        static const char document[] =
            "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1'>"
            "<form><block><script srcexpr=\"'scripts/main.js'\"/>"
            "</block></form></vxml>";
        vxml_quickjs_compile_options_v1 options =
            vxml_quickjs_default_compile_options();
        vxml_program program = {0};
        vxml_diagnostic diagnostic = {0};

        options.max_expression_bytes = 4u;
        check_equal(
            vxml_compile_quickjs_script_profile(
                document, sizeof(document) - 1u,
                NULL, &options, &program, &diagnostic),
            VXML_LIMIT_EXCEEDED);
        check_null(program.impl);
        check_equal(diagnostic.status, VXML_LIMIT_EXCEEDED);
    }

    it("fails non-string empty exception and deadline expressions before target publication") {
        static const char *const expressions[] = {
            "42",
            "''",
            "(()=>{throw new Error('boom')})()",
            "(()=>{for(;;){} })()"
        };
        static const vxml_status expected[] = {
            VXML_SEMANTIC_ERROR,
            VXML_SEMANTIC_ERROR,
            VXML_SEMANTIC_ERROR,
            VXML_LIMIT_EXCEEDED
        };
        size_t index;

        for (index = 0u;
             index < sizeof(expressions) / sizeof(expressions[0]);
             ++index) {
            char document[512];
            vxml_quickjs_compile_options_v1 compile =
                vxml_quickjs_default_compile_options();
            const vxml_quickjs_session_options_v1 options =
                session_options();
            vxml_program program = {0};
            vxml_session session = {0};
            const char *event = NULL;
            size_t event_size = 0u;
            int written;

            /* Compilation and Session init share this configured budget.
             * Test termination, not a 5ms startup latency on CI runners. */
            compile.max_eval_milliseconds = UINT64_C(1000);
            written = snprintf(
                document, sizeof(document),
                "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1'>"
                "<form><block><script srcexpr=\"%s\"/></block>"
                "</form></vxml>",
                expressions[index]);
            check_true(written > 0);
            check_true((size_t)written < sizeof(document));
            check_equal(
                vxml_compile_quickjs_script_profile(
                    document, (size_t)written,
                    NULL, &compile, &program, NULL),
                VXML_OK);
            check_equal(
                vxml_session_init_quickjs(
                    &session, &program, &options),
                VXML_OK);
            check_equal(
                vxml_session_start(&session),
                expected[index]);
            check_equal(
                vxml_session_get_state(&session),
                VXML_SESSION_FAILED);
            check_equal(
                vxml_quickjs_session_last_event(
                    &session, &event, &event_size),
                VXML_OK);
            check_equal(
                event_size, sizeof("error.semantic") - 1u);
            check_equal(
                memcmp(event, "error.semantic", event_size), 0);
            vxml_session_destroy(&session);
            vxml_program_destroy(&program);
        }
    }

    it("rejects oversized dynamic URI before SCRIPTING target publication") {
        static const char document[] =
            "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1'>"
            "<form><block><script srcexpr=\"'abcde'\"/></block>"
            "</form></vxml>";
        vxml_quickjs_compile_options_v1 compile =
            vxml_quickjs_default_compile_options();
        const vxml_quickjs_session_options_v1 options =
            session_options();
        vxml_program program = {0};
        vxml_session session = {0};
        vxml_external_script_target_v1 target = {0};

        compile.max_dynamic_script_uri_bytes = 4u;
        check_equal(
            vxml_compile_quickjs_script_profile(
                document, sizeof(document) - 1u,
                NULL, &compile, &program, NULL),
            VXML_OK);
        check_equal(
            vxml_session_init_quickjs(
                &session, &program, &options),
            VXML_OK);
        check_equal(
            vxml_session_start(&session),
            VXML_LIMIT_EXCEEDED);
        check_equal(
            vxml_session_get_state(&session),
            VXML_SESSION_FAILED);
        check_equal(
            vxml_session_script(&session, &target),
            VXML_INVALID_STATE);

        vxml_session_destroy(&session);
        vxml_program_destroy(&program);
    }
}
