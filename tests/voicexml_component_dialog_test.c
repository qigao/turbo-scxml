#include <scxml/component.h>
#include <voicexml/dialog_manager.h>
#include <voicexml/component_resource.h>
#ifdef VXML_COMPONENT_TEST_CMETA
#include <voicexml/cmeta.h>
#endif
#ifdef VXML_COMPONENT_TEST_QUICKJS
#include <voicexml/quickjs.h>
#include <cmeta/data_reflect.h>
#endif
#include <cflow/actor.h>
#include <core/clock.h>
#include <threads/threads.h>
#include <core/tstr.h>
#include <tinytest.h>

#include <stdatomic.h>
#include <string.h>

/* P3 conformance fixture: the resource Interface is the existing canonical
 * scxml_text_resource_provider, projected from one Salts Component generation.
 * The VoiceXML DialogManager and CCXML ticket semantics remain authoritative.
 * Independent Host Actors below only schedule control work; they do not own
 * a second VoiceXML/CCXML language runtime or an additional provider lease. */
#define VOICE_STATIC_COMPONENT "VoiceComponentResourceFixture"

cmeta_component(VoiceComponentResourceFixture,
    cmeta_provides(scxml_text_resource_provider)
    cmeta_provides(vxml_data_resource_provider));

static const char voice_document[] =
    "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1'>"
    "<form id='main'><block><exit/></block></form></vxml>";

typedef struct voice_resource_state {
    int anchor;
    const char *uri;
    size_t uri_size;
    const char *body;
    size_t body_size;
    size_t open_count;
    size_t close_count;
    size_t outstanding;
    size_t data_calls[3];
    uint64_t timeout_us;
    uint64_t max_age;
    uint64_t max_stale;
    bool has_timeout;
    bool has_max_age;
    bool has_max_stale;
    vxml_cmeta_data_fetch_hint fetch_hint;
    vxml_submit_method method;
    vxml_submit_enctype enctype;
    size_t field_count;
    char names[2][16];
    char values[2][16];
    bool ignore_data_limit;
    vxml_status data_status;
    cmeta_object_interface_provider interfaces;
    salts_configurator_provider_binding binding;
    salts_configurator_deployment deployment;
} voice_resource_state;

typedef struct voice_generation {
    salts_service_host_generation generation;
    salts_configurator_deployment deployments[1];
    salts_configurator_instance instances[1];
    salts_configurator_dependency dependencies[1];
    size_t activation_order[1];
    salts_service_host_module modules[1];
} voice_generation;

typedef struct voice_resource_borrow {
    scxml_component_scope *scope; /* borrowed, address-stable */
    uint64_t generation_id;
    scxml_text_resource_provider provider;
    scxml_text_resource text;
    bool active;
} voice_resource_borrow;

typedef struct voice_events {
    char names[6][48];
    char dialog_ids[6][48];
    size_t count;
    bool full;
    size_t accepted_before_full;
} voice_events;

typedef struct voice_telephony {
    size_t close_count;
    bool quiescent;
} voice_telephony;

static scxml_resource_status voice_resource_open(
    void *user, const char *uri, size_t uri_size, size_t max_bytes,
    scxml_text_resource *out) {
    voice_resource_state *state = (voice_resource_state *)user;
    if (state == NULL || uri == NULL || out == NULL ||
        uri_size != state->uri_size ||
        memcmp(uri, state->uri, uri_size) != 0 ||
        state->outstanding != 0u)
        return SCXML_RESOURCE_FAILED;
    if (state->body_size > max_bytes)
        return SCXML_RESOURCE_LIMIT_EXCEEDED;
    ++state->open_count;
    ++state->outstanding;
    *out = (scxml_text_resource){
        .data = state->body,
        .size = state->body_size,
        .lease = state
    };
    return SCXML_RESOURCE_OK;
}

static void voice_resource_close(void *user, scxml_text_resource *text) {
    voice_resource_state *state = (voice_resource_state *)user;
    if (state == NULL || text == NULL ||
        text->lease != state || state->outstanding == 0u)
        return;
    --state->outstanding;
    ++state->close_count;
    *text = (scxml_text_resource){0};
}

static const scxml_text_resource_provider_vtable resource_vtable = {
    .implementation = "voice-component-document",
    .capabilities = 0u,
    .open = voice_resource_open,
    .close = voice_resource_close
};

/* A native policy-aware fixture. Only the provider owns URI admission and
 * observes the request's transport semantics; the binding never rewrites it. */
static vxml_status voice_data_result(
    voice_resource_state *state, const char *uri, size_t uri_size,
    size_t max_bytes, vxml_cmeta_data_resource_v1 *out) {
    if (uri == NULL || uri_size != state->uri_size ||
        memcmp(uri, state->uri, uri_size) != 0 || state->outstanding != 0u)
        return VXML_INVALID_ARGUMENT;
    if (!state->ignore_data_limit && state->body_size > max_bytes)
        return VXML_LIMIT_EXCEEDED;
    ++state->open_count;
    ++state->outstanding;
    *out = (vxml_cmeta_data_resource_v1){
        .data = state->body, .size = state->body_size,
        .format = VXML_CMETA_DATA_JSON, .lease = state
    };
    return state->data_status;
}

static vxml_status voice_data_open(
    void *user, const char *uri, size_t uri_size, size_t max_bytes,
    vxml_cmeta_data_resource_v1 *out) {
    voice_resource_state *state = (voice_resource_state *)user;
    ++state->data_calls[0];
    return voice_data_result(state, uri, uri_size, max_bytes, out);
}

static vxml_status voice_data_open_v2(
    void *user, const vxml_cmeta_data_request_v2 *request,
    vxml_cmeta_data_resource_v1 *out) {
    voice_resource_state *state = (voice_resource_state *)user;
    ++state->data_calls[1];
    state->has_timeout = request->has_timeout;
    state->timeout_us = request->timeout_us;
    state->fetch_hint = request->fetch_hint;
    state->has_max_age = request->has_max_age;
    state->max_age = request->max_age_seconds;
    state->has_max_stale = request->has_max_stale;
    state->max_stale = request->max_stale_seconds;
    return voice_data_result(
        state, request->uri, request->uri_size, request->max_bytes, out);
}

static vxml_status voice_data_open_v3(
    void *user, const vxml_cmeta_data_request_v3 *request,
    vxml_cmeta_data_resource_v1 *out) {
    voice_resource_state *state = (voice_resource_state *)user;
    ++state->data_calls[2];
    state->has_timeout = request->has_timeout;
    state->timeout_us = request->timeout_us;
    state->fetch_hint = request->fetch_hint;
    state->has_max_age = request->has_max_age;
    state->max_age = request->max_age_seconds;
    state->has_max_stale = request->has_max_stale;
    state->max_stale = request->max_stale_seconds;
    state->method = request->method;
    state->enctype = request->enctype;
    state->field_count = request->field_count;
    if (request->field_count > 2u)
        return VXML_LIMIT_EXCEEDED;
    for (size_t i = 0u; i < request->field_count; ++i) {
        const vxml_cmeta_data_field_v1 *field = &request->fields[i];
        if (field->name == NULL || field->name_size >= sizeof(state->names[i]) ||
            field->value == NULL || field->value_size >= sizeof(state->values[i]))
            return VXML_INVALID_ARGUMENT;
        memcpy(state->names[i], field->name, field->name_size);
        state->names[i][field->name_size] = '\0';
        memcpy(state->values[i], field->value, field->value_size);
        state->values[i][field->value_size] = '\0';
    }
    return voice_data_result(
        state, request->uri, request->uri_size, request->max_bytes, out);
}

static void voice_data_close(void *user, vxml_cmeta_data_resource_v1 *resource) {
    voice_resource_state *state = (voice_resource_state *)user;
    if (state->outstanding != 0u && resource->lease == state) {
        --state->outstanding;
        ++state->close_count;
    }
    *resource = (vxml_cmeta_data_resource_v1){0};
}

static const vxml_data_resource_provider_vtable voice_data_vtable = {
    .implementation = "voice-component-data",
    .capabilities = 0u,
    .open = voice_data_open,
    .close = voice_data_close,
    .open_v2 = voice_data_open_v2,
    .open_v3 = voice_data_open_v3
};

#ifdef VXML_COMPONENT_TEST_QUICKJS
typedef struct voice_component_data_state {
    int value;
} voice_component_data_state;

cmeta_reflect_value(voice_component_data_state,
    "test.voicexml.component.request-state",
    cmeta_field(int, value)
);
#endif

#ifdef VXML_COMPONENT_TEST_CMETA
typedef struct voice_dso_data_state { int value; } voice_dso_data_state;
static const cmeta_type_identity dso_data_identity =
    CMETA_TYPE_ID_ATOM_INIT("test.voicexml.component.dso.data.state");
static const cmeta_type_traits dso_data_traits = {
    .flags = CMETA_TRAIT_TRIVIAL_COPY | CMETA_TRAIT_TRIVIAL_DESTROY
};
static const cmeta_type_desc dso_data_type = {
    .name = "voice_dso_data_state",
    .size = sizeof(voice_dso_data_state), .align = _Alignof(voice_dso_data_state),
    .kind = CMETA_T_OBJECT, .traits = &dso_data_traits, .identity = &dso_data_identity
};
static const cmeta_field_desc dso_data_layout_fields[] = {
    {"value", "int", offsetof(voice_dso_data_state, value),
     sizeof(int), _Alignof(int), &cmeta_type_int, NULL}
};
static const cmeta_struct_desc dso_data_layout = {
    .name = "voice_dso_data_state",
    .size = sizeof(voice_dso_data_state), .align = _Alignof(voice_dso_data_state),
    .fields = dso_data_layout_fields, .field_count = 1u
};
static const cmeta_data_field_desc dso_data_fields[] = {
    {"test.voicexml.component.dso.data.value", "value",
     offsetof(voice_dso_data_state, value), &cmeta_data_int}
};
static const cmeta_data_struct_shape dso_data_shape = {
    .layout = &dso_data_layout, .fields = dso_data_fields, .field_count = 1u
};
static const cmeta_data_desc dso_data_desc = {
    .struct_size = sizeof(cmeta_data_desc), .abi_version = CMETA_DATA_DESC_ABI_VERSION,
    .stable_id = "test.voicexml.component.dso.data",
    .display_name = "VoiceXML DSO data state", .kind = CMETA_DATA_STRUCT,
    .storage_type = &dso_data_type, .shape = &dso_data_shape
};

static vxml_cmeta_compile_options_v1 voice_dso_data_compile_options(void) {
    return (vxml_cmeta_compile_options_v1){
        .abi_version = VXML_CMETA_COMPILE_OPTIONS_ABI_V1,
        .struct_size = sizeof(vxml_cmeta_compile_options_v1),
        .root = &dso_data_desc,
        .max_expression_bytes = 1024u,
        .max_expression_instructions = 256u,
        .max_expression_operands = 32u,
        .max_expression_depth = 16u,
        .max_path_depth = 8u,
        .max_literal_bytes = 1024u,
        .max_string_bytes = 1024u,
        .max_scope_slots = 32u,
        .max_scope_storage_bytes = 4096u,
        .max_conditional_depth = 8u,
        .max_external_data_resources = 4u,
        .max_data_uri_bytes = 128u,
        .max_data_bind_depth = 16u,
        .max_data_bind_items = 128u,
        .max_data_namelist_fields = 8u,
        .max_data_request_value_bytes = 512u
    };
}

static vxml_cmeta_session_options_v1 voice_dso_data_session_options(
    const voice_dso_data_state *initial,
    vxml_component_data_resource_provider *binding) {
    return (vxml_cmeta_session_options_v1){
        .abi_version = VXML_CMETA_SESSION_OPTIONS_ABI_V1,
        .struct_size = sizeof(vxml_cmeta_session_options_v1),
        .initial_root = initial,
        .max_transaction_bytes = 4096u,
        .max_execution_steps = 32u,
        .data_resources = vxml_component_data_resource_provider_adapter(binding),
        .data_resource_user = vxml_component_data_resource_provider_user(binding),
        .max_data_bytes = 1024u,
        .max_data_owned_bytes = 1024u
    };
}
#endif

static cmeta_status voice_component_project(
    void *context, const cmeta_object_ref *object,
    const cmeta_interface_desc *expected,
    cmeta_interface_projection *out) {
    voice_resource_state *state = (voice_resource_state *)context;
    if (state == NULL || object == NULL || out == NULL)
        return CMETA_INVALID_ARGUMENT;
    if (cmeta_interface_desc_equal(
            expected, vxml_data_resource_provider_interface())) {
        *out = (cmeta_interface_projection){
            sizeof(*out), vxml_data_resource_provider_interface(),
            state, &voice_data_vtable
        };
        return CMETA_OK;
    }
    if (!cmeta_interface_desc_equal(
            expected, scxml_text_resource_provider_interface()))
        return CMETA_TRAIT_MISSING;
    *out = (cmeta_interface_projection){
        sizeof(*out), scxml_text_resource_provider_interface(),
        state, &resource_vtable
    };
    return CMETA_OK;
}

static cmeta_status SALTS_CONFIGURATOR_CALL voice_component_create(
    void *context, const cmeta_data_desc *config_desc,
    const void *config_value, const salts_configurator_dependency *dependencies,
    size_t dependency_count, cmeta_object_ref *out) {
    voice_resource_state *state = (voice_resource_state *)context;
    (void)dependencies;
    if (state == NULL || config_desc != NULL || config_value != NULL ||
        dependency_count != 0u || out == NULL)
        return CMETA_INVALID_ARGUMENT;
    return cmeta_object_borrow(
        out, &state->anchor, &cmeta_data_int, NULL);
}

static void voice_resource_init(
    voice_resource_state *state, int anchor, const char *uri) {
    memset(state, 0, sizeof(*state));
    state->anchor = anchor;
    state->uri = uri;
    state->uri_size = strlen(uri);
    state->body = voice_document;
    state->body_size = sizeof(voice_document) - 1u;
    state->interfaces = (cmeta_object_interface_provider){
        sizeof(cmeta_object_interface_provider),
        state, voice_component_project
    };
    state->binding = (salts_configurator_provider_binding){
        sizeof(salts_configurator_provider_binding),
        SALTS_CONFIGURATOR_PROVIDER_BINDING_ABI_VERSION,
        cmeta_component_meta(VoiceComponentResourceFixture),
        state, &state->interfaces, voice_component_create,
        NULL, NULL
    };
    state->deployment = (salts_configurator_deployment){
        &state->binding, NULL, NULL
    };
}

static salts_service_host_status voice_generation_build(
    voice_generation *g, voice_resource_state *state, uint64_t generation_id) {
    const salts_service_host_generation_storage storage = {
        g->deployments, 1u, g->instances, 1u, g->dependencies, 1u,
        g->activation_order, 1u, g->modules, 1u
    };
    memset(g, 0, sizeof(*g));
    g->deployments[0] = state->deployment;
    return salts_service_host_generation_build(
        &g->generation, generation_id, NULL, &storage,
        g->deployments, 1u, NULL, 0u, NULL, 0u);
}

/* This is one borrowed canonical CMeta ObjectRef/Interface projection. The
 * outer Component Scope remains live until the DialogManager is destroyed. */
static bool voice_resource_bind(
    voice_resource_borrow *borrow, scxml_component_scope *scope,
    const char *component_id) {
    salts_configurator_service service = {0};
    cmeta_status projection;
    if (borrow == NULL || scope == NULL || !scope->live ||
        component_id == NULL || component_id[0] == '\0') return false;
    memset(borrow, 0, sizeof(*borrow));
    if (salts_service_host_scope_find_service_from(
            &scope->service_scope, component_id,
            scxml_text_resource_provider_interface(), &service) !=
        SALTS_SERVICE_HOST_OK)
        return false;
    projection = scxml_text_resource_provider_borrow_from_object(
        service.object, service.interfaces, &borrow->provider);
    if (projection != CMETA_OK ||
        !scxml_text_resource_provider_valid(&borrow->provider))
        return false;
    borrow->scope = scope;
    borrow->generation_id = scxml_component_scope_generation_id(scope);
    return borrow->generation_id != UINT64_C(0);
}

static vxml_dialog_manager_status voice_document_open(
    void *user, const char *source, size_t source_size,
    const char *media, size_t media_size, size_t max_bytes,
    vxml_dialog_document *out) {
    static const char expected_media[] = "application/voicexml+xml";
    voice_resource_borrow *borrow = (voice_resource_borrow *)user;
    if (borrow == NULL || out == NULL || source == NULL ||
        media == NULL || media_size != sizeof(expected_media) - 1u ||
        memcmp(media, expected_media, media_size) != 0 ||
        borrow->scope == NULL || !borrow->scope->live ||
        borrow->active ||
        scxml_component_scope_generation_id(borrow->scope) !=
            borrow->generation_id)
        return VXML_DIALOG_MANAGER_DOCUMENT_ERROR;
    if (scxml_text_resource_provider_open(
            &borrow->provider, source, source_size, max_bytes,
            &borrow->text) != SCXML_RESOURCE_OK)
        return VXML_DIALOG_MANAGER_DOCUMENT_ERROR;
    borrow->active = true;
    *out = (vxml_dialog_document){
        .data = borrow->text.data,
        .size = borrow->text.size,
        .lease = borrow
    };
    return VXML_DIALOG_MANAGER_OK;
}

static void voice_document_close(
    void *user, vxml_dialog_document *document) {
    voice_resource_borrow *borrow = (voice_resource_borrow *)user;
    if (borrow == NULL || document == NULL ||
        document->lease != borrow || !borrow->active)
        return;
    scxml_text_resource_provider_close(&borrow->provider, &borrow->text);
    borrow->active = false;
    *document = (vxml_dialog_document){0};
}

static const vxml_dialog_document_adapter_v1 voice_documents = {
    .abi_version = VXML_DIALOG_DOCUMENT_ADAPTER_ABI_V1,
    .struct_size = sizeof(vxml_dialog_document_adapter_v1),
    .open = voice_document_open,
    .close = voice_document_close
};

static vxml_dialog_event_sink_status voice_publish(
    void *user, const vxml_dialog_event_v1 *event) {
    voice_events *sink = (voice_events *)user;
    size_t n;
    if (sink == NULL || event == NULL ||
        sink->count >= 6u || event->name == NULL ||
        event->dialog_id == NULL ||
        event->name_size >= sizeof(sink->names[0]) ||
        event->dialog_id_size >= sizeof(sink->dialog_ids[0]))
        return VXML_DIALOG_EVENT_INVALID_ARGUMENT;
    if (sink->full && sink->count >= sink->accepted_before_full)
        return VXML_DIALOG_EVENT_FULL;
    n = sink->count++;
    memcpy(sink->names[n], event->name, event->name_size);
    sink->names[n][event->name_size] = '\0';
    memcpy(sink->dialog_ids[n], event->dialog_id, event->dialog_id_size);
    sink->dialog_ids[n][event->dialog_id_size] = '\0';
    return VXML_DIALOG_EVENT_ACCEPTED;
}

static const vxml_dialog_event_sink_v1 voice_sink = {
    .abi_version = VXML_DIALOG_EVENT_SINK_ABI_V1,
    .struct_size = sizeof(vxml_dialog_event_sink_v1),
    .try_publish = voice_publish
};

static scxml_adapter_status voice_accept_refused(
    void *user, const ccxml_accept_request *request,
    cflow_statechart_effect_ticket *ticket, const char **error) {
    (void)user;
    (void)request;
    if (ticket != NULL) *ticket = (cflow_statechart_effect_ticket){0};
    if (error != NULL) *error = "test telephony: no accept";
    return SCXML_ADAPTER_ERROR_EXECUTION;
}

static void voice_telephony_close(void *user) {
    voice_telephony *upstream = (voice_telephony *)user;
    if (upstream != NULL) ++upstream->close_count;
}

static bool voice_telephony_quiescent(void *user) {
    voice_telephony *upstream = (voice_telephony *)user;
    return upstream != NULL && upstream->quiescent;
}

static const ccxml_telephony_adapter_v1 voice_upstream = {
    .abi_version = CCXML_TELEPHONY_ADAPTER_ABI_V1,
    .struct_size = sizeof(ccxml_telephony_adapter_v1),
    .prepare_accept = voice_accept_refused,
    .close = voice_telephony_close,
    .is_quiescent = voice_telephony_quiescent
};

static vxml_dialog_manager_status voice_manager_init(
    vxml_dialog_manager *manager,
    voice_resource_borrow *document,
    voice_telephony *upstream,
    voice_events *events) {
    vxml_dialog_manager_config_v1 config =
        vxml_dialog_manager_default_config_v1();
    config.capacity = 1u;
    config.documents = &voice_documents;
    config.document_user = document;
    config.upstream = &voice_upstream;
    config.upstream_user = upstream;
    config.events = &voice_sink;
    config.event_user = events;
    return vxml_dialog_manager_init(manager, &config);
}

static void voice_manager_close_destroy(
    vxml_dialog_manager *manager, voice_telephony *upstream) {
    vxml_dialog_manager_close(manager);
    upstream->quiescent = true;
    check_true(vxml_dialog_manager_is_quiescent(manager));
    check_equal(vxml_dialog_manager_destroy(manager),
                VXML_DIALOG_MANAGER_OK);
}

/* One bounded test datamodel location. Prepare owns a private copy; commit
 * publishes it without allocation, and reads only borrow the committed ID. */
typedef struct voice_controller {
    ccxml_program program;
    ccxml_session session;
    tstr dialog_id;
    tstr staged_id;
    size_t commits;
    size_t discards;
} voice_controller;

static scxml_adapter_status voice_id_validate(
    void *user, const char *location, size_t size, const char **error) {
    if (error != NULL) *error = NULL;
    return user != NULL && location != NULL && size == sizeof("dialog.id") - 1u &&
        memcmp(location, "dialog.id", size) == 0
        ? SCXML_ADAPTER_ACCEPTED : SCXML_ADAPTER_INVALID_CONTRACT;
}

static void voice_id_commit(void *user) {
    voice_controller *controller = (voice_controller *)user;
    tstr_free(controller->dialog_id);
    controller->dialog_id = controller->staged_id;
    controller->staged_id = NULL;
    ++controller->commits;
}

static void voice_id_discard(void *user) {
    voice_controller *controller = (voice_controller *)user;
    tstr_freep(&controller->staged_id);
    ++controller->discards;
}

static scxml_adapter_status voice_id_prepare(
    void *user, const char *location, size_t location_size,
    const char *value, size_t value_size,
    cflow_statechart_effect_ticket *ticket, const char **error) {
    voice_controller *controller = (voice_controller *)user;
    if (voice_id_validate(user, location, location_size, error) !=
            SCXML_ADAPTER_ACCEPTED || ticket == NULL || value == NULL ||
        value_size == 0u || value_size >= sizeof(((voice_events *)0)->dialog_ids[0]) ||
        controller->staged_id != NULL)
        return SCXML_ADAPTER_INVALID_CONTRACT;
    controller->staged_id = tstr_dup_len(value, value_size);
    if (controller->staged_id == NULL) return SCXML_ADAPTER_ERROR_EXECUTION;
    *ticket = (cflow_statechart_effect_ticket){
        voice_id_commit, voice_id_discard, controller};
    return SCXML_ADAPTER_ACCEPTED;
}

static scxml_adapter_status voice_id_read(
    void *user, const char *location, size_t size,
    ccxml_string_view *value, const char **error) {
    voice_controller *controller = (voice_controller *)user;
    if (voice_id_validate(user, location, size, error) != SCXML_ADAPTER_ACCEPTED ||
        value == NULL || controller->dialog_id == NULL)
        return SCXML_ADAPTER_INVALID_CONTRACT;
    *value = (ccxml_string_view){
        controller->dialog_id, tstr_len(controller->dialog_id)};
    return SCXML_ADAPTER_ACCEPTED;
}

static const ccxml_datamodel_adapter_v1 voice_id_model = {
    .abi_version = CCXML_DATAMODEL_ADAPTER_ABI_V1,
    .struct_size = sizeof(ccxml_datamodel_adapter_v1),
    .validate_string_location = voice_id_validate,
    .prepare_assign_string = voice_id_prepare,
    .validate_readable_string_location = voice_id_validate,
    .read_string = voice_id_read
};

static ccxml_status voice_controller_init(
    voice_controller *controller, vxml_dialog_manager *manager) {
    static const char source[] =
        "<ccxml xmlns='http://www.w3.org/2002/09/ccxml' version='1.0'>"
        "<eventprocessor><transition event='prepare'>"
        "<dialogprepare dialogid='dialog.id' src=\"'mem:voice-dso'\"/>"
        "</transition><transition event='start'>"
        "<dialogstart prepareddialogid='dialog.id' connectionid='event$.connectionid'/>"
        "</transition><transition event='terminate'>"
        "<dialogterminate dialogid='dialog.id'/>"
        "</transition><transition event='start-fail'>"
        "<dialogstart prepareddialogid='dialog.id' connectionid='event$.connectionid'/>"
        "<accept/>"
        "</transition><transition event='terminate-fail'>"
        "<dialogterminate dialogid='dialog.id'/><accept/>"
        "</transition><transition event='prepare-fail'>"
        "<dialogprepare dialogid='dialog.id' src=\"'mem:voice-dso'\"/><accept/>"
        "</transition><transition event='direct'>"
        "<dialogstart dialogid='dialog.id' src=\"'mem:voice-dso'\" "
        "connectionid='event$.connectionid'/>"
        "</transition></eventprocessor></ccxml>";
    ccxml_diagnostic diagnostic = {0};
    const ccxml_session_config config = {
        .program = &controller->program,
        .telephony = vxml_dialog_manager_ccxml_adapter(),
        .telephony_user = vxml_dialog_manager_ccxml_user(manager),
        .datamodel = &voice_id_model,
        .datamodel_user = controller
    };
    ccxml_status status = ccxml_compile(
        &controller->program, source, sizeof(source) - 1u, NULL, &diagnostic);
    return status == CCXML_OK
        ? ccxml_session_init(&controller->session, &config) : status;
}

static ccxml_status voice_controller_dispatch(
    voice_controller *controller, const char *name) {
    const ccxml_event event = {
        .name = name, .name_size = strlen(name),
        .connection_id = "call", .connection_id_size = sizeof("call") - 1u};
    return ccxml_session_dispatch(&controller->session, &event);
}

/* The identical resource Interface is also published by an independently
 * loaded Plugin DSO; only the Salts Plugin runtime owns module unload. */
#define VOICE_DSO_COMPONENT "VoiceComponentDsoFixture"

static salts_service_host_status voice_dso_generation_build(
    voice_generation *g, cmeta_plugin_registry *registry,
    cmeta_plugin_ref plugin, uint64_t generation_id) {
    const salts_service_host_generation_storage storage = {
        g->deployments, 1u, g->instances, 1u, g->dependencies, 1u,
        g->activation_order, 1u, g->modules, 1u
    };
    const salts_service_host_source source = {
        plugin, "component-provider", NULL, NULL
    };
    memset(g, 0, sizeof(*g));
    return salts_service_host_generation_build(
        &g->generation, generation_id, registry, &storage,
        NULL, 0u, &source, 1u, NULL, 0u);
}

static int voice_dso_marker(const scxml_component_scope *scope) {
    salts_configurator_service service = {0};
    if (scope == NULL || !scope->live ||
        salts_service_host_scope_find_service_from(
            &scope->service_scope, VOICE_DSO_COMPONENT,
            scxml_text_resource_provider_interface(), &service) !=
            SALTS_SERVICE_HOST_OK ||
        service.object == NULL ||
        !cmeta_data_desc_equal(service.object->data, &cmeta_data_int))
        return -1;
    return *(const int *)service.object->object;
}

/* This CFlow Machine is an INDEPENDENT Host control Actor, never a wrapper
 * around the VoiceXML Session/Program or an additional Statechart instance.
 * It sends only small native int control messages; DialogManager's one
 * serialized run_ready() progresses on the Actor owner executor lane. */
typedef struct voice_actor_probe {
    vxml_dialog_manager *manager;
    /* The bound Component Scope and generation are borrowed through the
       Actor's explicit stop/join/destroy boundary, never copied into data. */
    const scxml_component_scope *scope;
    uint64_t generation_id;
    bool check_generation;
    int expected_control;
    const void *owner_thread;
    const void *forbidden_thread;
    bool gate_before_ready;
    atomic_bool gate_entered;
    atomic_bool gate_release;
    atomic_bool wrong_owner;
    atomic_int actions;
    atomic_int values;
    atomic_int failures;
    atomic_int dones;
    atomic_int last_message;
} voice_actor_probe;

static void voice_actor_check_owner(voice_actor_probe *probe) {
    if ((probe->owner_thread != NULL &&
         probe->owner_thread != sync_thread_current_token()) ||
        (probe->forbidden_thread != NULL &&
         probe->forbidden_thread == sync_thread_current_token()))
        atomic_store(&probe->wrong_owner, true);
}

static bool voice_actor_progress(
    void *user, const void *state, const void *event,
    void *next_state, void *observation, const char **out_error) {
    voice_actor_probe *probe = (voice_actor_probe *)user;
    size_t advanced = 0u;
    vxml_dialog_manager_status status;
    if (probe == NULL || state == NULL || event == NULL ||
        next_state == NULL || observation == NULL || out_error == NULL)
        return false;
    voice_actor_check_owner(probe);
    if (probe->check_generation &&
        (probe->scope == NULL ||
         scxml_component_scope_generation_id(probe->scope) !=
             probe->generation_id ||
         *(const int *)event != probe->expected_control)) {
        *out_error = "stale or foreign VoiceXML Actor generation";
        return false;
    }
    if (probe->gate_before_ready) {
        const uint64_t deadline =
            monotonic_ms() + UINT64_C(5000);
        atomic_store_explicit(
            &probe->gate_entered, true, memory_order_release);
        while (!atomic_load_explicit(
                   &probe->gate_release, memory_order_acquire) &&
               monotonic_ms() < deadline)
            sleep_ms(1u);
        if (!atomic_load_explicit(
                &probe->gate_release, memory_order_acquire)) {
            *out_error = "VoiceXML DSO Host Actor gate timed out";
            return false;
        }
    }
    status = vxml_dialog_manager_run_ready(probe->manager, 1u, &advanced);
    if (status != VXML_DIALOG_MANAGER_OK || advanced != 1u) {
        *out_error = "VoiceXML host Actor cannot advance bounded dialog row";
        return false;
    }
    *(int *)next_state = *(const int *)state + 1;
    *(int *)observation = *(const int *)event;
    atomic_fetch_add(&probe->actions, 1);
    *out_error = NULL;
    return true;
}

static bool voice_actor_on_value(
    void *user, const cmeta_type_desc *type, const void *value) {
    voice_actor_probe *probe = (voice_actor_probe *)user;
    if (probe == NULL || value == NULL ||
        !cmeta_type_equal(type, &cmeta_type_int))
        return false;
    voice_actor_check_owner(probe);
    atomic_store(&probe->last_message, *(const int *)value);
    atomic_fetch_add(&probe->values, 1);
    return true;
}

static void voice_actor_on_error(void *user, const char *message) {
    voice_actor_probe *probe = (voice_actor_probe *)user;
    if (probe != NULL && message != NULL) {
        voice_actor_check_owner(probe);
        atomic_fetch_add(&probe->failures, 1);
    }
}

static void voice_actor_on_done(void *user) {
    voice_actor_probe *probe = (voice_actor_probe *)user;
    if (probe != NULL) {
        voice_actor_check_owner(probe);
        atomic_fetch_add(&probe->dones, 1);
    }
}

/* Address-stable owner-side fixture for terminal paths. Control messages are
 * copied ints in a capacity-two mailbox; the Actor borrows the manager and
 * Component Scope until destruction. Closing the Actor cancels controls, not
 * the independent DialogManager's committed CCXML start ticket. */
typedef struct voice_actor_owner_fixture {
    voice_resource_state resource;
    voice_generation generation;
    salts_service_host_runtime runtime;
    scxml_component_scope scope;
    voice_resource_borrow document;
    vxml_dialog_manager manager;
    voice_telephony upstream;
    voice_events events;
    cflow_machine machine;
    cflow_executor executor;
    cflow_scheduler scheduler;
    cflow_actor actor;
    cflow_actor_ref producer;
    cflow_actor_ref retained;
    voice_actor_probe probe;
    bool executor_live;
    bool scheduler_live;
    bool manager_live;
} voice_actor_owner_fixture;

static bool voice_actor_owner_init(voice_actor_owner_fixture *f) {
    static const char source[] = "mem:voice-actor-terminal";
    static const char media[] = "application/voicexml+xml";
    static const char connection[] = "terminal-call";
    static const cflow_machine_state states[] = {
        {10u, &cmeta_type_int, CFLOW_MACHINE_STATE_ACTIVE}
    };
    static const cflow_event_type types[] = {{100u, &cmeta_type_int}};
    static const cflow_machine_action actions[] = {
        {300u, &cmeta_type_int, 100u, &cmeta_type_int,
         &cmeta_type_int, CMETA_EFFECT_STATEFUL | CMETA_EFFECT_MAY_FAIL,
         CMETA_PROP_DETERMINISTIC | CMETA_PROP_NO_ALIAS,
         CFLOW_MACHINE_ACTION_VALUE, &cmeta_type_int, 0u}
    };
    static const cflow_machine_transition transitions[] = {
        {10u, 100u, 0u, 300u, 10u, 1u}
    };
    const cflow_machine_definition definition = {
        states, 1u, 10u, types, 1u, NULL, 0u,
        actions, 1u, transitions, 1u
    };
    const cflow_machine_action_binding binding = {
        300u, voice_actor_progress, &f->probe
    };
    const ccxml_dialog_start_request request = {
        .source = source, .source_size = sizeof(source) - 1u,
        .media_type = media, .media_type_size = sizeof(media) - 1u,
        .connection_id = connection,
        .connection_id_size = sizeof(connection) - 1u
    };
    salts_service_host_generation *previous = NULL;
    ccxml_string_view dialog = {0};
    cflow_statechart_effect_ticket ticket = {0};
    cflow_actor_config config = {0};
    const char *error = NULL;
    int initial_state = 0;

    voice_resource_init(&f->resource, 100, source);
    if (voice_generation_build(&f->generation, &f->resource, UINT64_C(41)) !=
        SALTS_SERVICE_HOST_OK) return false;
    if (salts_service_host_runtime_init(&f->runtime) !=
        SALTS_SERVICE_HOST_OK) return false;
    if (salts_service_host_runtime_publish(
            &f->runtime, &f->generation.generation, &previous) !=
        SALTS_SERVICE_HOST_OK) return false;
    if (scxml_component_scope_acquire(&f->scope, &f->runtime) !=
        SCXML_COMPONENT_OK) return false;
    if (!voice_resource_bind(&f->document, &f->scope, VOICE_STATIC_COMPONENT))
        return false;
    if (voice_manager_init(&f->manager, &f->document, &f->upstream, &f->events) !=
        VXML_DIALOG_MANAGER_OK) return false;
    f->manager_live = true;
    if (vxml_dialog_manager_ccxml_adapter()->prepare_dialog_start(
            vxml_dialog_manager_ccxml_user(&f->manager), &request,
            &dialog, &ticket, &error) != SCXML_ADAPTER_ACCEPTED)
        return false;
    if (ticket.commit == NULL || ticket.discard == NULL) {
        if (ticket.discard != NULL) ticket.discard(ticket.user);
        return false;
    }
    ticket.commit(ticket.user);

    atomic_init(&f->probe.gate_entered, false);
    atomic_init(&f->probe.gate_release, false);
    atomic_init(&f->probe.wrong_owner, false);
    atomic_init(&f->probe.actions, 0);
    atomic_init(&f->probe.values, 0);
    atomic_init(&f->probe.failures, 0);
    atomic_init(&f->probe.dones, 0);
    atomic_init(&f->probe.last_message, -1);
    f->probe.manager = &f->manager;
    f->probe.scope = &f->scope;
    f->probe.generation_id = UINT64_C(41);
    f->probe.expected_control = 41;
    f->probe.check_generation = true;
    f->probe.owner_thread = sync_thread_current_token();
    if (cflow_machine_build(&f->machine, &definition) != CFLOW_MACHINE_OK)
        return false;
    if (!cflow_executor_owner_init_with_capacity(&f->executor, 8u, NULL, NULL))
        return false;
    f->executor_live = true;
    if (!cflow_scheduler_owner_bind(&f->scheduler, &f->executor, 4u))
        return false;
    f->scheduler_live = true;
    config.machine = (cflow_machine_instance_config){
        &f->machine, &initial_state, &cmeta_type_int,
        NULL, 0u, &binding, 1u, 2u, &f->executor
    };
    config.scheduler = &f->scheduler;
    config.callbacks = (cflow_subscriber_callbacks){
        voice_actor_on_value, voice_actor_on_error, voice_actor_on_done, &f->probe
    };
    if (cflow_actor_init(&f->actor, &config).status != CFLOW_ACTOR_OK)
        return false;
    return cflow_actor_ref_acquire(&f->actor, &f->producer) &&
           cflow_actor_ref_retain(&f->producer, &f->retained);
}

static bool voice_actor_owner_cleanup(voice_actor_owner_fixture *f) {
    bool ok = true;
    salts_service_host_generation *previous = NULL;
    /* Destruction runs on the owner and settles queued executor work before
       any callback context, DialogManager or Component borrow is released. */
    cflow_actor_destroy(&f->actor);
    cflow_actor_ref_release(&f->producer);
    cflow_actor_ref_release(&f->retained);
    if (f->scheduler_live) cflow_scheduler_destroy(&f->scheduler);
    if (f->executor_live) cflow_executor_destroy(&f->executor);
    cflow_machine_destroy(&f->machine);
    if (f->manager_live) {
        vxml_dialog_manager_close(&f->manager);
        f->upstream.quiescent = true;
        ok = vxml_dialog_manager_destroy(&f->manager) ==
             VXML_DIALOG_MANAGER_OK && ok;
    }
    if (f->scope.live)
        ok = scxml_component_scope_release(&f->scope) == SCXML_COMPONENT_OK && ok;
    if (f->runtime.initialized && f->runtime.current != NULL)
        ok = salts_service_host_runtime_close(&f->runtime, &previous) ==
             SALTS_SERVICE_HOST_OK && ok;
    if (f->generation.generation.state == SALTS_SERVICE_HOST_GENERATION_DRAINING)
        ok = salts_service_host_generation_drain(
            &f->runtime, &f->generation.generation) == SALTS_SERVICE_HOST_OK && ok;
    else if (f->generation.generation.state == SALTS_SERVICE_HOST_GENERATION_BUILT)
        ok = salts_service_host_generation_discard(&f->generation.generation) ==
             SALTS_SERVICE_HOST_OK && ok;
    if (f->runtime.initialized)
        ok = salts_service_host_runtime_destroy(&f->runtime) ==
             SALTS_SERVICE_HOST_OK && ok;
    return ok;
}

static bool voice_actor_owner_settle(voice_actor_owner_fixture *f) {
    const uint64_t deadline = monotonic_ms() + UINT64_C(5000);
    while (monotonic_ms() < deadline) {
        cflow_actor_state state = cflow_actor_current_state(&f->actor);
        if ((state == CFLOW_ACTOR_STATE_STOPPED || state == CFLOW_ACTOR_STATE_FAILED) &&
            cflow_executor_pending(&f->executor) == 0u)
            return true;
        if (!cflow_executor_run_one(&f->executor)) sleep_ms(1u);
    }
    return false;
}

/* Cross-thread test publisher for one owner-affine Host Actor. The Actor
 * action executes on its CFlow owner lane; only publication of a DISTINCT
 * new generation/dialog is performed by this test's helper thread.
 *
 * This deliberately does not put the worker Scheduler's concurrent callback
 * state under a foreign request_stop() on the consumer side: full upstream
 * TSan exposed an independent Salts/CFlow subscription.c race (#1105) for
 * that configuration. This test must not suppress or claim to fix it. */
typedef struct voice_actor_generation_publish {
    voice_actor_probe *gate;
    salts_service_host_runtime *runtime;
    voice_generation *generations;
    salts_service_host_generation **previous;
    cmeta_plugin_registry *registry;
    cmeta_plugin_ref old_plugin;
    scxml_component_scope *new_scope;
    voice_resource_borrow *new_document;
    vxml_dialog_manager *new_manager;
    voice_telephony *new_upstream;
    voice_events *new_events;
    const ccxml_dialog_start_request *new_request;
    atomic_int outcome;
} voice_actor_generation_publish;

static void voice_publish_while_host_actor_paused(void *user) {
    voice_actor_generation_publish *ctx =
        (voice_actor_generation_publish *)user;
    const ccxml_telephony_adapter_v1 *adapter =
        vxml_dialog_manager_ccxml_adapter();
    ccxml_string_view dialog = {0};
    cflow_statechart_effect_ticket ticket = {0};
    const char *error = NULL;
    size_t progressed = 0u;
    int outcome = 1;
    uint64_t deadline;

    if (ctx == NULL || ctx->gate == NULL) return;
    deadline = monotonic_ms() + UINT64_C(5000);
    while (!atomic_load_explicit(
               &ctx->gate->gate_entered, memory_order_acquire) &&
           monotonic_ms() < deadline)
        sleep_ms(1u);
    if (!atomic_load_explicit(
            &ctx->gate->gate_entered, memory_order_acquire)) {
        outcome = -1;
        goto finished;
    }
    if (salts_service_host_runtime_publish(
            ctx->runtime, &ctx->generations[1].generation,
            ctx->previous) != SALTS_SERVICE_HOST_OK ||
        *ctx->previous != &ctx->generations[0].generation) {
        outcome = -2;
        goto finished;
    }
    if (salts_service_host_generation_drain(
            ctx->runtime, &ctx->generations[0].generation) !=
            SALTS_SERVICE_HOST_BUSY ||
        cmeta_plugin_registry_unload(
            ctx->registry, ctx->old_plugin) != CMETA_PLUGIN_BUSY) {
        outcome = -3;
        goto finished;
    }
    if (scxml_component_scope_acquire(
            ctx->new_scope, ctx->runtime) != SCXML_COMPONENT_OK ||
        !voice_resource_bind(
            ctx->new_document, ctx->new_scope, VOICE_DSO_COMPONENT)) {
        outcome = -4;
        goto finished;
    }
    if (voice_manager_init(
            ctx->new_manager, ctx->new_document, ctx->new_upstream,
            ctx->new_events) != VXML_DIALOG_MANAGER_OK) {
        outcome = -5;
        goto finished;
    }
    if (adapter->prepare_dialog_start(
            vxml_dialog_manager_ccxml_user(ctx->new_manager),
            ctx->new_request, &dialog, &ticket, &error) !=
            SCXML_ADAPTER_ACCEPTED ||
        ticket.commit == NULL || ticket.discard == NULL) {
        outcome = -6;
        goto finished;
    }
    ticket.commit(ticket.user);
    if (vxml_dialog_manager_run_ready(
            ctx->new_manager, 1u, &progressed) !=
            VXML_DIALOG_MANAGER_OK ||
        progressed != 1u || ctx->new_events->count != 2u) {
        outcome = -7;
        goto finished;
    }
finished:
    atomic_store_explicit(
        &ctx->outcome, outcome, memory_order_release);
    /* Always release the waiting Host owner; even a failed test admission
       must not leave its CFlow callback blocked or leak the test thread. */
    atomic_store_explicit(
        &ctx->gate->gate_release, true, memory_order_release);
}

spec("VoiceXML Host Active Object terminal ownership") {
    static voice_actor_owner_fixture fixture;

    before_each() {
        memset(&fixture, 0, sizeof(fixture));
        check_true(voice_actor_owner_init(&fixture));
    }
    after_each() {
        check_true(voice_actor_owner_cleanup(&fixture));
        check_equal(fixture.upstream.close_count, (size_t)1u);
        check_equal(fixture.resource.open_count, (size_t)0u);
        check_equal(fixture.resource.close_count, (size_t)0u);
        check_equal(fixture.resource.outstanding, (size_t)0u);
    }

    it("cancels queued controls on stop without opening the committed dialog") {
        int payload = 41;
        const cflow_event_view control = {100u, &cmeta_type_int, &payload};
        cflow_actor_stats stats = {0};
        check_equal(cflow_actor_start(&fixture.actor), CFLOW_ACTOR_OK);
        check_equal(cflow_actor_ref_try_send(&fixture.producer, &control),
                    CFLOW_ACTOR_SEND_ACCEPTED);
        check_equal(cflow_actor_ref_try_send(&fixture.retained, &control),
                    CFLOW_ACTOR_SEND_ACCEPTED);
        check_equal(cflow_actor_ref_try_send(&fixture.producer, &control),
                    CFLOW_ACTOR_SEND_FULL);
        check_true(cflow_actor_get_stats(&fixture.actor, &stats));
        check_equal(stats.machine.pending, (size_t)2u);

        /* No owner progress has run, so neither accepted control has entered
           the DialogManager. Stop cancels both instead of draining them. */
        check_equal(cflow_actor_request_stop(&fixture.actor), CFLOW_ACTOR_OK);
        check_true(voice_actor_owner_settle(&fixture));
        check_equal(cflow_actor_wait(&fixture.actor), CFLOW_ACTOR_STATE_STOPPED);
        check_equal(cflow_actor_request_stop(&fixture.actor), CFLOW_ACTOR_STOPPED);
        check_equal(cflow_actor_ref_try_send(&fixture.retained, &control),
                    CFLOW_ACTOR_SEND_STOPPED);
        check_true(cflow_actor_get_stats(&fixture.actor, &stats));
        check_equal(stats.machine.accepted, UINT64_C(2));
        check_equal(stats.machine.completed, UINT64_C(0));
        check_equal(stats.machine.failed, UINT64_C(0));
        check_equal(stats.machine.cancelled_events, UINT64_C(2));
        check_equal(stats.machine.pending, (size_t)0u);
        check_equal(stats.machine.in_flight, (size_t)0u);
        check_equal(atomic_load(&fixture.probe.actions), 0);
        check_equal(atomic_load(&fixture.probe.values), 0);
        check_equal(atomic_load(&fixture.probe.failures), 0);
        check_equal(atomic_load(&fixture.probe.dones), 1);
        check_equal(fixture.resource.open_count, (size_t)0u);
        check_equal(fixture.resource.close_count, (size_t)0u);
        check_equal(fixture.events.count, (size_t)0u);
        check_equal(fixture.upstream.close_count, (size_t)0u);

        cflow_actor_destroy(&fixture.actor);
        check_equal(cflow_actor_ref_try_send(&fixture.producer, &control),
                    CFLOW_ACTOR_SEND_STALE);
        check_equal(cflow_actor_ref_try_send(&fixture.retained, &control),
                    CFLOW_ACTOR_SEND_STALE);
        check_equal(atomic_load(&fixture.probe.dones), 1);
        check_false(atomic_load(&fixture.probe.wrong_owner));
        /* Actor teardown does not own the manager's CCXML ticket or Scope;
           after_each closes them in dependency order without document I/O. */
        check_equal(fixture.upstream.close_count, (size_t)0u);
        check_true(fixture.scope.live);
    }

    it("fails a foreign generation before document admission and cancels the queued control") {
        int payload = 42;
        const cflow_event_view control = {100u, &cmeta_type_int, &payload};
        cflow_actor_stats stats = {0};
        check_equal(cflow_actor_start(&fixture.actor), CFLOW_ACTOR_OK);
        /* Mailbox admission checks the type. The Host action checks the
           copied generation before any DialogManager or resource call. */
        check_equal(cflow_actor_ref_try_send(&fixture.producer, &control),
                    CFLOW_ACTOR_SEND_ACCEPTED);
        payload = 41;
        check_equal(cflow_actor_ref_try_send(&fixture.retained, &control),
                    CFLOW_ACTOR_SEND_ACCEPTED);
        payload = 999;
        check_true(voice_actor_owner_settle(&fixture));
        check_equal(cflow_actor_wait(&fixture.actor), CFLOW_ACTOR_STATE_FAILED);
        check_equal(cflow_actor_error(&fixture.actor),
                    "stale or foreign VoiceXML Actor generation");
        check_equal(cflow_actor_ref_try_send(&fixture.retained, &control),
                    CFLOW_ACTOR_SEND_FAILED);
        check_equal(cflow_actor_request_stop(&fixture.actor), CFLOW_ACTOR_FAILED);
        check_equal(cflow_actor_error(&fixture.actor),
                    "stale or foreign VoiceXML Actor generation");
        check_true(cflow_actor_get_stats(&fixture.actor, &stats));
        check_equal(stats.machine.accepted, UINT64_C(2));
        check_equal(stats.machine.failed, UINT64_C(1));
        check_equal(stats.machine.cancelled_events, UINT64_C(1));
        check_equal(stats.machine.completed, UINT64_C(0));
        check_equal(stats.machine.pending, (size_t)0u);
        check_equal(stats.machine.in_flight, (size_t)0u);
        check_equal(atomic_load(&fixture.probe.failures), 1);
        check_equal(atomic_load(&fixture.probe.dones), 0);
        check_equal(atomic_load(&fixture.probe.actions), 0);
        check_equal(atomic_load(&fixture.probe.values), 0);
        check_false(atomic_load(&fixture.probe.wrong_owner));
        check_equal(fixture.resource.open_count, (size_t)0u);
        check_equal(fixture.resource.close_count, (size_t)0u);
        check_equal(fixture.events.count, (size_t)0u);

        cflow_actor_destroy(&fixture.actor);
        check_equal(cflow_actor_ref_try_send(&fixture.producer, &control),
                    CFLOW_ACTOR_SEND_STALE);
        check_equal(cflow_actor_ref_try_send(&fixture.retained, &control),
                    CFLOW_ACTOR_SEND_STALE);
        check_equal(atomic_load(&fixture.probe.failures), 1);
        check_false(atomic_load(&fixture.probe.wrong_owner));
        check_equal(fixture.upstream.close_count, (size_t)0u);
        check_true(fixture.scope.live);
    }
}

spec("VoiceXML/CCXML Component resource generation") {
    it("pins a public text resource binding through DialogManager progress and refuses active destruction") {
        static const char source[] = "https://voice.example/public.vxml";
        static const char media[] = "application/voicexml+xml";
        static const char connection[] = "call";
        voice_resource_state state = {0};
        voice_generation generation = {0};
        salts_service_host_runtime runtime = {0};
        salts_service_host_generation *previous = NULL;
        scxml_component_scope scope = {0};
        scxml_component_text_resource_provider binding = {0};
        vxml_dialog_manager manager = {0};
        voice_telephony upstream = {0};
        voice_events events = {0};
        vxml_dialog_manager_config_v1 config =
            vxml_dialog_manager_default_config_v1();
        const ccxml_telephony_adapter_v1 *adapter =
            vxml_dialog_manager_ccxml_adapter();
        const ccxml_dialog_start_request request = {
            .source = source, .source_size = sizeof(source) - 1u,
            .media_type = media, .media_type_size = sizeof(media) - 1u,
            .connection_id = connection,
            .connection_id_size = sizeof(connection) - 1u
        };
        ccxml_string_view dialog = {0};
        cflow_statechart_effect_ticket ticket = {0};
        const char *error = NULL;
        const char *data = NULL;
        const char *second_data = NULL;
        size_t size = 0u, second_size = 0u, progressed = 0u;

        voice_resource_init(&state, 100, source);
        check_equal(voice_generation_build(&generation, &state, UINT64_C(71)),
                    SALTS_SERVICE_HOST_OK);
        check_equal(salts_service_host_runtime_init(&runtime), SALTS_SERVICE_HOST_OK);
        check_equal(salts_service_host_runtime_publish(
            &runtime, &generation.generation, &previous), SALTS_SERVICE_HOST_OK);
        check_equal(scxml_component_scope_acquire(&scope, &runtime), SCXML_COMPONENT_OK);
        check_equal(scxml_component_text_resource_provider_bind(
            &binding, &scope, VOICE_STATIC_COMPONENT, UINT64_C(1)),
            SCXML_COMPONENT_CAPABILITY_MISMATCH);
        check_false(binding.live);
        check_equal(scope.binding_count, (size_t)0u);
        check_equal(scxml_component_text_resource_provider_bind(
            &binding, &scope, VOICE_STATIC_COMPONENT, UINT64_C(0)),
            SCXML_COMPONENT_OK);
        check_equal(scope.binding_count, (size_t)1u);
        check_equal(scxml_component_scope_release(&scope), SCXML_COMPONENT_BUSY);

        check_equal(scxml_component_text_resource_provider_open(
            &binding, source, sizeof(source) - 1u, sizeof(voice_document) - 2u,
            &data, &size), SCXML_RESOURCE_LIMIT_EXCEEDED);
        check_null(data);
        check_equal(size, (size_t)0u);
        check_equal(state.open_count, (size_t)0u);
        check_equal(scxml_component_text_resource_provider_open(
            &binding, source, sizeof(source) - 1u, sizeof(voice_document) - 1u,
            &data, &size), SCXML_RESOURCE_OK);
        check_not_null(data);
        check_equal(size, sizeof(voice_document) - 1u);
        check_true(memcmp(data, voice_document, size) == 0);
        check_equal(scxml_component_text_resource_provider_open(
            &binding, source, sizeof(source) - 1u, sizeof(voice_document) - 1u,
            &second_data, &second_size), SCXML_RESOURCE_FAILED);
        check_null(second_data);
        check_equal(second_size, (size_t)0u);
        check_equal(state.open_count, (size_t)1u);
        check_equal(scxml_component_text_resource_provider_destroy(&binding),
                    SCXML_COMPONENT_BUSY);
        check_equal(scxml_component_text_resource_provider_close(&binding),
                    SCXML_COMPONENT_OK);
        check_equal(scxml_component_text_resource_provider_close(&binding),
                    SCXML_COMPONENT_INVALID_ARGUMENT);
        check_equal(state.close_count, (size_t)1u);
        check_equal(state.outstanding, (size_t)0u);

        /* The installed adapter rejects incompatible media before provider
           admission, and keeps a live lease exclusive until close. */
        const vxml_dialog_document_adapter_v1 *documents =
            vxml_component_document_adapter();
        vxml_dialog_document document = {0}, rejected = {0};
        check_equal(documents->open(&binding, source, sizeof(source) - 1u,
            "text/plain", sizeof("text/plain") - 1u, sizeof(voice_document), &rejected),
            VXML_DIALOG_MANAGER_INVALID_ARGUMENT);
        check_null(rejected.lease);
        check_equal(state.open_count, (size_t)1u);
        check_equal(documents->open(&binding, source, sizeof(source) - 1u,
            media, sizeof(media) - 1u, sizeof(voice_document), &document),
            VXML_DIALOG_MANAGER_OK);
        check_equal(documents->open(&binding, source, sizeof(source) - 1u,
            media, sizeof(media) - 1u, sizeof(voice_document), &rejected),
            VXML_DIALOG_MANAGER_BUSY);
        check_null(rejected.lease);
        check_equal(state.open_count, (size_t)2u);
        check_equal(scxml_component_text_resource_provider_destroy(&binding),
                    SCXML_COMPONENT_BUSY);
        documents->close(&binding, &document);
        check_null(document.lease);
        check_equal(state.close_count, (size_t)2u);

        config.capacity = 1u;
        config.documents = vxml_component_document_adapter();
        config.document_user = &binding;
        config.upstream = &voice_upstream;
        config.upstream_user = &upstream;
        config.events = &voice_sink;
        config.event_user = &events;
        check_equal(vxml_dialog_manager_init(&manager, &config), VXML_DIALOG_MANAGER_OK);
        check_equal(adapter->prepare_dialog_start(
            vxml_dialog_manager_ccxml_user(&manager), &request, &dialog, &ticket, &error),
            SCXML_ADAPTER_ACCEPTED);
        check_not_null(ticket.commit);
        ticket.commit(ticket.user);
        check_equal(state.open_count, (size_t)2u);
        check_equal(vxml_dialog_manager_run_ready(&manager, 1u, &progressed),
                    VXML_DIALOG_MANAGER_OK);
        check_equal(progressed, (size_t)1u);
        check_equal(events.count, (size_t)2u);
        check_equal(events.names[0], "dialog.started");
        check_equal(events.names[1], "dialog.exit");
        check_equal(state.open_count, (size_t)3u);
        check_equal(state.close_count, (size_t)3u);
        check_equal(state.outstanding, (size_t)0u);
        check_false(binding.active);
        voice_manager_close_destroy(&manager, &upstream);

        /* A Store uses the same public adapter and owns its compiled bytes.
           The canonical text Interface cannot accept a per-fetch timeout. */
        vxml_document_store store = {0};
        vxml_document_store_error store_error = {0};
        vxml_document_ref first = {0}, second = {0};
        vxml_document_view view = {0};
        vxml_document_fetch_policy_v1 policy = VXML_DOCUMENT_FETCH_POLICY_V1_INIT;
        const vxml_document_store_config_v1 store_config = {
            .abi_version = VXML_DOCUMENT_STORE_CONFIG_ABI_V1,
            .struct_size = sizeof(vxml_document_store_config_v1),
            .application_uri = source,
            .application_uri_size = sizeof(source) - 1u,
            .capacity = 2u,
            .max_uri_bytes = 255u,
            .max_document_bytes = 1024u,
            .max_cache_bytes = 4096u,
            .voice_limits = vxml_default_limits(),
            .documents = documents,
            .document_user = &binding
        };
        check_equal(vxml_document_store_init(&store, &store_config), VXML_DOCUMENT_STORE_OK);
        policy.has_timeout = true;
        policy.timeout_us = UINT64_C(1000);
        check_equal(vxml_document_store_acquire_with_policy(
            &store, source, sizeof(source) - 1u, &policy, &first, &store_error),
            VXML_DOCUMENT_STORE_RESOURCE_ERROR);
        check_equal(first.slot, (uint32_t)0u);
        check_equal(state.open_count, (size_t)3u);
        check_equal(vxml_document_store_acquire(
            &store, source, sizeof(source) - 1u, &first, &store_error),
            VXML_DOCUMENT_STORE_OK);
        check_equal(state.open_count, (size_t)4u);
        check_equal(state.close_count, (size_t)4u);
        check_equal(vxml_document_store_view(&store, first, &view), VXML_DOCUMENT_STORE_OK);
        check_not_null(view.program);
        check_true(view.source != voice_document);
        check_equal(view.source_size, sizeof(voice_document) - 1u);
        check_true(memcmp(view.source, voice_document, view.source_size) == 0);
        check_equal(vxml_document_store_acquire_with_policy(
            &store, source, sizeof(source) - 1u, &policy, &second, &store_error),
            VXML_DOCUMENT_STORE_OK);
        check_equal(state.open_count, (size_t)4u);
        check_equal(vxml_document_store_destroy(&store), VXML_DOCUMENT_STORE_BUSY);
        check_equal(vxml_document_store_release(&store, &second), VXML_DOCUMENT_STORE_OK);
        check_equal(vxml_document_store_release(&store, &first), VXML_DOCUMENT_STORE_OK);
        check_equal(vxml_document_store_destroy(&store), VXML_DOCUMENT_STORE_OK);
        check_equal(state.outstanding, (size_t)0u);
        check_equal(scxml_component_scope_release(&scope), SCXML_COMPONENT_BUSY);
        check_equal(scxml_component_text_resource_provider_destroy(&binding),
                    SCXML_COMPONENT_OK);
        check_equal(scope.binding_count, (size_t)0u);
        check_equal(scxml_component_scope_release(&scope), SCXML_COMPONENT_OK);
        check_equal(salts_service_host_runtime_close(&runtime, &previous),
                    SALTS_SERVICE_HOST_OK);
        check_equal(salts_service_host_generation_drain(&runtime, &generation.generation),
                    SALTS_SERVICE_HOST_OK);
        check_equal(salts_service_host_runtime_destroy(&runtime), SALTS_SERVICE_HOST_OK);
    }

    it("resolves and leases Component script text without caching or executing it") {
        static const char base[] = "https://voice.example/app/root.vxml";
        static const char uri[] = "https://voice.example/app/scripts/dialog.js";
        static const char relative[] = "scripts/dialog.js";
        static const char body[] = "var result = 42;";
        voice_resource_state state = {0};
        voice_generation generation = {0};
        salts_service_host_runtime runtime = {0};
        salts_service_host_generation *previous = NULL;
        scxml_component_scope scope = {0};
        scxml_component_text_resource_provider document_binding = {0};
        scxml_component_text_resource_provider script_binding = {0};
        vxml_document_store resolver = {0};
        vxml_script_request_v1 request = VXML_SCRIPT_REQUEST_V1_INIT;
        vxml_script_source first = {0}, rejected = {0}, second = {0};
        const vxml_script_resource_adapter_v1 *scripts =
            vxml_component_script_adapter();
        const vxml_document_store_config_v1 store_config = {
            .abi_version = VXML_DOCUMENT_STORE_CONFIG_ABI_V1,
            .struct_size = sizeof(vxml_document_store_config_v1),
            .application_uri = base,
            .application_uri_size = sizeof(base) - 1u,
            .capacity = 1u,
            .max_uri_bytes = 255u,
            .max_document_bytes = 1024u,
            .max_cache_bytes = 4096u,
            .voice_limits = vxml_default_limits(),
            .documents = vxml_component_document_adapter(),
            .document_user = &document_binding
        };

        voice_resource_init(&state, 100, uri);
        state.body = body;
        state.body_size = sizeof(body) - 1u;
        check_equal(voice_generation_build(&generation, &state, UINT64_C(72)),
                    SALTS_SERVICE_HOST_OK);
        check_equal(salts_service_host_runtime_init(&runtime), SALTS_SERVICE_HOST_OK);
        check_equal(salts_service_host_runtime_publish(
            &runtime, &generation.generation, &previous), SALTS_SERVICE_HOST_OK);
        check_equal(scxml_component_scope_acquire(&scope, &runtime), SCXML_COMPONENT_OK);
        check_equal(scxml_component_text_resource_provider_bind(
            &document_binding, &scope, VOICE_STATIC_COMPONENT, UINT64_C(0)),
            SCXML_COMPONENT_OK);
        check_equal(scxml_component_text_resource_provider_bind(
            &script_binding, &scope, VOICE_STATIC_COMPONENT, UINT64_C(0)),
            SCXML_COMPONENT_OK);
        check_equal(scope.binding_count, (size_t)2u);
        check_equal(vxml_document_store_init(&resolver, &store_config), VXML_DOCUMENT_STORE_OK);

        request.base_document_uri = base;
        request.base_document_uri_size = sizeof(base) - 1u;
        request.reference = relative;
        request.reference_size = sizeof(relative) - 1u;
        request.max_uri_bytes = 255u;
        request.max_source_bytes = sizeof(body) - 1u;
        request.charset = "latin1";
        request.charset_size = sizeof("latin1") - 1u;
        check_equal(vxml_script_resource_acquire(
            &resolver, scripts, &script_binding, &request, &rejected),
            VXML_SCRIPT_RESOURCE_UNSUPPORTED_CHARSET);
        check_null(rejected.lease);
        check_equal(scripts->open(
            &script_binding, uri, sizeof(uri) - 1u,
            "latin1", sizeof("latin1") - 1u, sizeof(body), &rejected),
            VXML_SCRIPT_RESOURCE_UNSUPPORTED_CHARSET);
        check_null(rejected.lease);
        request.charset = "utf-8";
        request.charset_size = sizeof("utf-8") - 1u;
        request.max_source_bytes = sizeof(body) - 2u;
        check_equal(vxml_script_resource_acquire(
            &resolver, scripts, &script_binding, &request, &rejected),
            VXML_SCRIPT_RESOURCE_LIMIT_EXCEEDED);
        check_null(rejected.lease);
        check_equal(state.open_count, (size_t)0u);

        request.max_source_bytes = sizeof(body) - 1u;
        check_equal(vxml_script_resource_acquire(
            &resolver, scripts, &script_binding, &request, &first),
            VXML_SCRIPT_RESOURCE_OK);
        check_not_null(first.lease);
        check_equal(first.size, sizeof(body) - 1u);
        check_true(memcmp(first.data, body, first.size) == 0);
        check_equal(state.open_count, (size_t)1u);
        check_equal(state.close_count, (size_t)0u);
        check_equal(vxml_script_resource_acquire(
            &resolver, scripts, &script_binding, &request, &rejected),
            VXML_SCRIPT_RESOURCE_PROVIDER_ERROR);
        check_null(rejected.lease);
        check_equal(scxml_component_text_resource_provider_destroy(&script_binding),
                    SCXML_COMPONENT_BUSY);
        check_equal(scxml_component_scope_release(&scope), SCXML_COMPONENT_BUSY);
        check_equal(vxml_script_resource_close(scripts, &script_binding, &first),
                    VXML_SCRIPT_RESOURCE_OK);
        check_null(first.lease);
        check_equal(vxml_script_resource_close(scripts, &script_binding, &first),
                    VXML_SCRIPT_RESOURCE_OK);
        check_equal(state.close_count, (size_t)1u);

        /* The same URI is acquired again, not returned by a second cache. */
        request.charset = NULL;
        request.charset_size = 0u;
        check_equal(vxml_script_resource_acquire(
            &resolver, scripts, &script_binding, &request, &second),
            VXML_SCRIPT_RESOURCE_OK);
        check_equal(state.open_count, (size_t)2u);
        check_equal(salts_service_host_runtime_close(&runtime, &previous),
                    SALTS_SERVICE_HOST_OK);
        check_equal(salts_service_host_generation_drain(&runtime, &generation.generation),
                    SALTS_SERVICE_HOST_BUSY);
        check_true(memcmp(second.data, body, second.size) == 0);
        check_equal(vxml_script_resource_close(scripts, &script_binding, &second),
                    VXML_SCRIPT_RESOURCE_OK);
        check_equal(state.close_count, (size_t)2u);
        check_equal(state.outstanding, (size_t)0u);
        check_equal(vxml_document_store_destroy(&resolver), VXML_DOCUMENT_STORE_OK);
        check_equal(scxml_component_text_resource_provider_destroy(&document_binding),
                    SCXML_COMPONENT_OK);
        check_equal(scxml_component_text_resource_provider_destroy(&script_binding),
                    SCXML_COMPONENT_OK);
        check_equal(scope.binding_count, (size_t)0u);
        check_equal(scxml_component_scope_release(&scope), SCXML_COMPONENT_OK);
        check_equal(salts_service_host_generation_drain(&runtime, &generation.generation),
                    SALTS_SERVICE_HOST_OK);
        check_equal(salts_service_host_runtime_destroy(&runtime), SALTS_SERVICE_HOST_OK);
    }

    it("preserves exact VoiceXML V1 V2 V3 data requests and scoped lease settlement") {
        static const char uri[] = "dynamic/7.json";
        static const char body[] = "{}";
        voice_resource_state state = {0};
        voice_generation generation = {0};
        salts_service_host_runtime runtime = {0};
        salts_service_host_generation *previous = NULL;
        scxml_component_scope scope = {0};
        vxml_component_data_resource_provider binding = {0};
        const vxml_cmeta_data_resource_adapter_v1 *adapter;
        vxml_cmeta_data_resource_v1 lease = {0}, rejected = {0};
        vxml_cmeta_data_request_v2 v2 = VXML_CMETA_DATA_REQUEST_V2_INIT;
        vxml_cmeta_data_request_v3 v3 = VXML_CMETA_DATA_REQUEST_V3_INIT;
        const vxml_cmeta_data_field_v1 fields[] = {
            {"alpha", 5u, "first", 5u}, {"beta", 4u, "second", 6u}
        };

        voice_resource_init(&state, 100, uri);
        state.body = body;
        state.body_size = sizeof(body) - 1u;
        check_true(cmeta_interface_borrowed_service_abi_valid(
            vxml_data_resource_provider_interface()));
        check_equal(voice_generation_build(&generation, &state, UINT64_C(74)),
                    SALTS_SERVICE_HOST_OK);
        check_equal(salts_service_host_runtime_init(&runtime), SALTS_SERVICE_HOST_OK);
        check_equal(salts_service_host_runtime_publish(
            &runtime, &generation.generation, &previous), SALTS_SERVICE_HOST_OK);
        check_equal(scxml_component_scope_acquire(&scope, &runtime), SCXML_COMPONENT_OK);
        check_equal(vxml_component_data_resource_provider_bind(
            &binding, &scope, VOICE_STATIC_COMPONENT, UINT64_C(1)),
            SCXML_COMPONENT_CAPABILITY_MISMATCH);
        check_equal(scope.binding_count, (size_t)0u);
        check_equal(vxml_component_data_resource_provider_bind(
            &binding, &scope, VOICE_STATIC_COMPONENT, UINT64_C(0)),
            SCXML_COMPONENT_OK);
        adapter = vxml_component_data_resource_provider_adapter(&binding);
        check_not_null(adapter);
        check_true(vxml_component_data_resource_provider_user(&binding) == &binding);
        check_equal(scxml_component_scope_release(&scope), SCXML_COMPONENT_BUSY);

        check_equal(adapter->open(&binding, uri, sizeof(uri) - 1u, 2u, &lease), VXML_OK);
        check_equal(state.data_calls[0], (size_t)1u);
        check_equal(lease.format, VXML_CMETA_DATA_JSON);
        check_true(lease.lease == &binding);
        check_equal(lease.size, (size_t)2u);
        check_true(memcmp(lease.data, body, lease.size) == 0);
        check_equal(vxml_component_data_resource_provider_destroy(&binding),
                    SCXML_COMPONENT_BUSY);
        adapter->close(&binding, &lease);
        adapter->close(&binding, &lease);
        check_equal(state.close_count, (size_t)1u);

        v2.uri = uri;
        v2.uri_size = sizeof(uri) - 1u;
        v2.max_bytes = 2u;
        v2.has_timeout = true; /* explicit zero, not an absent deadline */
        v2.timeout_us = UINT64_C(0);
        v2.fetch_hint = VXML_CMETA_DATA_FETCH_HINT_SAFE;
        v2.has_max_age = true;
        v2.max_age_seconds = UINT64_C(3);
        v2.has_max_stale = true;
        v2.max_stale_seconds = UINT64_C(9);
        check_equal(adapter->open_v2(&binding, &v2, &lease), VXML_OK);
        check_equal(state.data_calls[1], (size_t)1u);
        check_true(state.has_timeout);
        check_equal(state.timeout_us, UINT64_C(0));
        check_equal(state.fetch_hint, VXML_CMETA_DATA_FETCH_HINT_SAFE);
        check_true(state.has_max_age);
        check_equal(state.max_age, UINT64_C(3));
        check_true(state.has_max_stale);
        check_equal(state.max_stale, UINT64_C(9));
        adapter->close(&binding, &lease);

        v3.uri = uri;
        v3.uri_size = sizeof(uri) - 1u;
        v3.max_bytes = 2u;
        v3.has_timeout = true;
        v3.timeout_us = UINT64_C(1500000);
        v3.fetch_hint = VXML_CMETA_DATA_FETCH_HINT_PREFETCH;
        v3.has_max_age = true;
        v3.max_age_seconds = UINT64_C(5);
        v3.has_max_stale = true;
        v3.max_stale_seconds = UINT64_C(8);
        v3.method = VXML_SUBMIT_METHOD_POST;
        v3.enctype = VXML_SUBMIT_ENCTYPE_URLENCODED;
        v3.fields = fields;
        v3.field_count = 2u;
        v3.struct_size = sizeof(v3) - 1u;
        check_equal(adapter->open_v3(&binding, &v3, &rejected), VXML_INVALID_ARGUMENT);
        check_equal(state.data_calls[2], (size_t)0u);
        v3.struct_size = sizeof(v3);
        check_equal(adapter->open_v3(&binding, &v3, &lease), VXML_OK);
        check_equal(state.data_calls[2], (size_t)1u);
        check_equal(state.method, VXML_SUBMIT_METHOD_POST);
        check_equal(state.enctype, VXML_SUBMIT_ENCTYPE_URLENCODED);
        check_equal(state.timeout_us, UINT64_C(1500000));
        check_equal(state.fetch_hint, VXML_CMETA_DATA_FETCH_HINT_PREFETCH);
        check_equal(state.max_age, UINT64_C(5));
        check_equal(state.max_stale, UINT64_C(8));
        check_equal(state.field_count, (size_t)2u);
        check_equal(state.names[0], "alpha");
        check_equal(state.values[0], "first");
        check_equal(state.names[1], "beta");
        check_equal(state.values[1], "second");
        check_equal(adapter->open_v3(&binding, &v3, &rejected), VXML_INVALID_STATE);
        check_null(rejected.lease);
        check_equal(state.data_calls[2], (size_t)1u);
        adapter->close(&binding, &lease);

        /* An unsupported exact method never falls back to another version.
           Also settle an incorrectly published lease on provider error. */
        state.data_status = VXML_UNSUPPORTED_FEATURE;
        check_equal(adapter->open_v3(&binding, &v3, &rejected), VXML_UNSUPPORTED_FEATURE);
        check_null(rejected.lease);
        check_equal(state.data_calls[0], (size_t)1u);
        check_equal(state.data_calls[1], (size_t)1u);
        check_equal(state.close_count, (size_t)4u);
        check_equal(state.outstanding, (size_t)0u);
        state.data_status = VXML_OK;
        state.ignore_data_limit = true;
        v3.max_bytes = 1u;
        check_equal(adapter->open_v3(&binding, &v3, &rejected), VXML_LIMIT_EXCEEDED);
        check_null(rejected.lease);
        check_equal(state.close_count, (size_t)5u);
        check_equal(state.outstanding, (size_t)0u);
        state.ignore_data_limit = false;

#ifdef VXML_COMPONENT_TEST_QUICKJS
        /* The real language runtime must use the same exact Component
           interface for a dynamic POST and ordered namelist. */
        {
            static const char document[] =
                "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1'>"
                "<property name='datafetchhint' value='safe'/>"
                "<property name='datamaxstale' value='9'/>"
                "<form><block>"
                "<data srcexpr=\"'dynamic/' + value + '.json'\" method='post' "
                "enctype='application/x-www-form-urlencoded' namelist='value' "
                "fetchtimeout='1.5s' maxage='3'/>"
                "</block><block><exit/></block></form></vxml>";
            const voice_component_data_state initial = {7};
            vxml_quickjs_compile_options_v1 compile = vxml_quickjs_default_compile_options();
            vxml_quickjs_session_options_v1 options = vxml_quickjs_default_session_options();
            vxml_program program = {0};
            vxml_session session = {0};

            compile.root = cmeta_reflected_data(voice_component_data_state);
            options.initial_state = &initial;
            options.data_resources = adapter;
            options.data_resource_user = &binding;
            check_equal(vxml_compile_quickjs_script_profile(
                document, sizeof(document) - 1u, NULL, &compile, &program, NULL), VXML_OK);
            check_equal(vxml_session_init_quickjs(&session, &program, &options), VXML_OK);
            check_equal(vxml_session_start(&session), VXML_OK);
            check_equal(vxml_session_get_state(&session), VXML_SESSION_EXITED);
            check_equal(state.data_calls[2], (size_t)4u);
            check_equal(state.method, VXML_SUBMIT_METHOD_POST);
            check_equal(state.field_count, (size_t)1u);
            check_equal(state.names[0], "value");
            check_equal(state.values[0], "7");
            check_true(state.has_timeout);
            check_equal(state.timeout_us, UINT64_C(1500000));
            check_equal(state.fetch_hint, VXML_CMETA_DATA_FETCH_HINT_SAFE);
            check_true(state.has_max_age);
            check_equal(state.max_age, UINT64_C(3));
            check_true(state.has_max_stale);
            check_equal(state.max_stale, UINT64_C(9));
            check_equal(state.close_count, (size_t)6u);
            check_equal(state.outstanding, (size_t)0u);
            vxml_session_destroy(&session);
            vxml_program_destroy(&program);
        }
#endif

        check_equal(salts_service_host_runtime_close(&runtime, &previous),
                    SALTS_SERVICE_HOST_OK);
        check_equal(salts_service_host_generation_drain(&runtime, &generation.generation),
                    SALTS_SERVICE_HOST_BUSY);
        check_equal(vxml_component_data_resource_provider_destroy(&binding),
                    SCXML_COMPONENT_OK);
        check_null(vxml_component_data_resource_provider_adapter(&binding));
        check_equal(scope.binding_count, (size_t)0u);
        check_equal(scxml_component_scope_release(&scope), SCXML_COMPONENT_OK);
        check_equal(salts_service_host_generation_drain(&runtime, &generation.generation),
                    SALTS_SERVICE_HOST_OK);
        check_equal(salts_service_host_runtime_destroy(&runtime), SALTS_SERVICE_HOST_OK);
    }

#ifdef VXML_COMPONENT_TEST_CMETA
    it("retains a real CMeta data Session and resource lease across DSO generation replacement") {
        static const char post_document[] =
            "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1' datamodel='cmeta'>"
            "<data name='value' src='component.json' method='post' namelist='value' "
            "enctype='application/x-www-form-urlencoded' fetchtimeout='1s' "
            "fetchhint='safe' maxage='3' maxstale='9'/>"
            "<form><block><exit expr='value'/></block></form></vxml>";
        static const char policy_document[] =
            "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1' datamodel='cmeta'>"
            "<data name='value' src='component.json' fetchtimeout='1s' "
            "fetchhint='safe' maxage='3' maxstale='9'/>"
            "<form><block><exit expr='value'/></block></form></vxml>";
        static const char uri[] = "component.json";
        const char *paths[] = {VOICE_RESOURCE_DSO_ONE, VOICE_RESOURCE_DSO_TWO};
        const cmeta_plugin_registry_config registry_conf = {.capacity = 2u};
        cmeta_plugin_registry registry = {0};
        cmeta_plugin_ref plugins[2] = {{0}, {0}};
        voice_generation generations[2] = {{0}, {0}};
        salts_service_host_runtime runtime = {0};
        salts_service_host_generation *previous = NULL;
        scxml_component_scope scopes[2] = {{0}, {0}};
        vxml_component_data_resource_provider bindings[2] = {{0}, {0}};
        vxml_program program = {0}, policy_program = {0};
        vxml_session old_session = {0}, new_session = {0}, policy_session = {0};
        vxml_cmeta_value_view value = {0};
        vxml_cmeta_data_resource_v1 held = {0};
        vxml_cmeta_data_request_v2 request = VXML_CMETA_DATA_REQUEST_V2_INIT;
        const voice_dso_data_state initial = {7};
        const vxml_cmeta_compile_options_v1 compile = voice_dso_data_compile_options();
        const vxml_cmeta_data_resource_adapter_v1 *old_adapter;
        vxml_cmeta_session_options_v1 options;
        bool quiescent = false;

        check_equal(cmeta_plugin_registry_init(&registry, &registry_conf), CMETA_PLUGIN_OK);
        for (size_t i = 0u; i < 2u; ++i) {
            check_equal(cmeta_plugin_registry_load(&registry, paths[i], &plugins[i]), CMETA_PLUGIN_OK);
            check_equal(cmeta_plugin_registry_start(&registry, plugins[i]), CMETA_PLUGIN_OK);
            check_equal(voice_dso_generation_build(
                &generations[i], &registry, plugins[i], UINT64_C(81) + (uint64_t)i),
                SALTS_SERVICE_HOST_OK);
        }
        check_equal(salts_service_host_runtime_init(&runtime), SALTS_SERVICE_HOST_OK);
        check_equal(salts_service_host_runtime_publish(
            &runtime, &generations[0].generation, &previous), SALTS_SERVICE_HOST_OK);
        check_equal(scxml_component_scope_acquire(&scopes[0], &runtime), SCXML_COMPONENT_OK);
        check_equal(vxml_component_data_resource_provider_bind(
            &bindings[0], &scopes[0], VOICE_DSO_COMPONENT, UINT64_C(0)), SCXML_COMPONENT_OK);
        check_equal(voice_dso_marker(&scopes[0]), 100);

        /* The V3 data declaration is evaluated at activation, not init.
           The old real Session therefore borrows the binding before cutover. */
        check_equal(vxml_compile_cmeta(post_document, sizeof(post_document) - 1u,
            NULL, &compile, &program, NULL), VXML_OK);
        options = voice_dso_data_session_options(&initial, &bindings[0]);
        check_equal(vxml_session_init_cmeta(&old_session, &program, &options), VXML_OK);
        check_equal(voice_dso_marker(&scopes[0]), 100);

        request.uri = uri;
        request.uri_size = sizeof(uri) - 1u;
        request.max_bytes = 3u;
        request.has_timeout = true;
        request.timeout_us = UINT64_C(1000000);
        request.fetch_hint = VXML_CMETA_DATA_FETCH_HINT_SAFE;
        request.has_max_age = true;
        request.max_age_seconds = UINT64_C(3);
        request.has_max_stale = true;
        request.max_stale_seconds = UINT64_C(9);
        old_adapter = vxml_component_data_resource_provider_adapter(&bindings[0]);
        check_equal(old_adapter->open_v2(&bindings[0], &request, &held), VXML_OK);
        check_equal(held.size, (size_t)3u);
        check_equal(held.format, VXML_CMETA_DATA_JSON);
        check_true(memcmp(held.data, "100", 3u) == 0);
        check_equal(voice_dso_marker(&scopes[0]), 101);

        check_equal(salts_service_host_runtime_publish(
            &runtime, &generations[1].generation, &previous), SALTS_SERVICE_HOST_OK);
        check_true(previous == &generations[0].generation);
        check_equal(salts_service_host_generation_drain(&runtime, &generations[0].generation),
                    SALTS_SERVICE_HOST_BUSY);
        check_equal(cmeta_plugin_registry_unload(&registry, plugins[0]), CMETA_PLUGIN_BUSY);
        check_equal(vxml_component_data_resource_provider_destroy(&bindings[0]),
                    SCXML_COMPONENT_BUSY);
        check_equal(scxml_component_scope_release(&scopes[0]), SCXML_COMPONENT_BUSY);
        check_equal(scxml_component_scope_acquire(&scopes[1], &runtime), SCXML_COMPONENT_OK);
        check_equal(vxml_component_data_resource_provider_bind(
            &bindings[1], &scopes[1], VOICE_DSO_COMPONENT, UINT64_C(0)), SCXML_COMPONENT_OK);
        check_equal(voice_dso_marker(&scopes[1]), 200);

        options = voice_dso_data_session_options(&initial, &bindings[1]);
        check_equal(vxml_session_init_cmeta(&new_session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&new_session), VXML_OK);
        check_equal(vxml_session_cmeta_read(&new_session, "value", 5u, &value), VXML_OK);
        check_equal(value.kind, VXML_CMETA_VALUE_SINT);
        check_equal(value.data.sint, INT64_C(200));
        check_equal(voice_dso_marker(&scopes[1]), 211);
        check_equal(voice_dso_marker(&scopes[0]), 101);
        check_true(memcmp(held.data, "100", 3u) == 0);

        old_adapter->close(&bindings[0], &held);
        check_null(held.lease);
        check_equal(voice_dso_marker(&scopes[0]), 111);
        check_equal(vxml_session_start(&old_session), VXML_OK);
        check_equal(vxml_session_cmeta_read(&old_session, "value", 5u, &value), VXML_OK);
        check_equal(value.kind, VXML_CMETA_VALUE_SINT);
        check_equal(value.data.sint, INT64_C(100));
        check_equal(voice_dso_marker(&scopes[0]), 122);
        check_equal(voice_dso_marker(&scopes[1]), 211);
        vxml_session_destroy(&old_session);
        check_equal(vxml_component_data_resource_provider_destroy(&bindings[0]), SCXML_COMPONENT_OK);
        check_equal(scxml_component_scope_release(&scopes[0]), SCXML_COMPONENT_OK);
        check_equal(salts_service_host_generation_drain(&runtime, &generations[0].generation),
                    SALTS_SERVICE_HOST_OK);
        check_equal(cmeta_plugin_registry_request_stop(&registry, plugins[0]), CMETA_PLUGIN_OK);
        check_equal(cmeta_plugin_registry_poll_quiescent(&registry, plugins[0], &quiescent),
                    CMETA_PLUGIN_OK);
        check_true(quiescent);
        check_equal(cmeta_plugin_registry_unload(&registry, plugins[0]), CMETA_PLUGIN_OK);
        plugins[0] = (cmeta_plugin_ref){0};

        /* After genuine old DSO unload, the new provider still serves a real
           V2 CMeta preloaded resource; no URI-only downgrade is permitted. */
        vxml_session_destroy(&new_session);
        check_equal(vxml_compile_cmeta(policy_document, sizeof(policy_document) - 1u,
            NULL, &compile, &policy_program, NULL), VXML_OK);
        options = voice_dso_data_session_options(&initial, &bindings[1]);
        check_equal(vxml_session_init_cmeta(&policy_session, &policy_program, &options), VXML_OK);
        check_equal(voice_dso_marker(&scopes[1]), 222);
        check_equal(vxml_session_start(&policy_session), VXML_OK);
        check_equal(vxml_session_cmeta_read(&policy_session, "value", 5u, &value), VXML_OK);
        check_equal(value.kind, VXML_CMETA_VALUE_SINT);
        check_equal(value.data.sint, INT64_C(200));
        check_equal(voice_dso_marker(&scopes[1]), 222);
        vxml_session_destroy(&policy_session);
        vxml_program_destroy(&policy_program);
        vxml_program_destroy(&program);

        check_equal(vxml_component_data_resource_provider_destroy(&bindings[1]), SCXML_COMPONENT_OK);
        check_equal(scxml_component_scope_release(&scopes[1]), SCXML_COMPONENT_OK);
        check_equal(salts_service_host_runtime_close(&runtime, &previous), SALTS_SERVICE_HOST_OK);
        check_equal(salts_service_host_generation_drain(&runtime, &generations[1].generation),
                    SALTS_SERVICE_HOST_OK);
        check_equal(runtime.attached_generations, (size_t)0u);
        check_equal(runtime.active_scopes, (size_t)0u);
        check_equal(salts_service_host_runtime_destroy(&runtime), SALTS_SERVICE_HOST_OK);
        check_equal(cmeta_plugin_registry_request_stop(&registry, plugins[1]), CMETA_PLUGIN_OK);
        quiescent = false;
        check_equal(cmeta_plugin_registry_poll_quiescent(&registry, plugins[1], &quiescent),
                    CMETA_PLUGIN_OK);
        check_true(quiescent);
        check_equal(cmeta_plugin_registry_unload(&registry, plugins[1]), CMETA_PLUGIN_OK);
        check_equal(cmeta_plugin_registry_destroy(&registry), CMETA_PLUGIN_OK);
    }
#endif

    it("uses one independent bounded Host Actor for owner-affine DialogManager progress") {
        static const char source[] = "mem:voice-actor";
        static const char media[] = "application/voicexml+xml";
        static const char connection[] = "actor-call";
        voice_resource_state resource = {0};
        voice_generation generation = {0};
        salts_service_host_runtime runtime = {0};
        salts_service_host_generation *previous = NULL;
        scxml_component_scope scope = {0};
        voice_resource_borrow document = {0};
        vxml_dialog_manager manager = {0};
        voice_telephony upstream = {0};
        voice_events events = {0};
        cflow_machine machine = {0};
        cflow_executor actor_executor = {0};
        cflow_scheduler actor_scheduler = {0};
        cflow_actor actor = {0};
        cflow_actor_ref producer = {0};
        cflow_actor_stats actor_stats = {0};
        voice_actor_probe probe = {0};
        const ccxml_telephony_adapter_v1 *adapter =
            vxml_dialog_manager_ccxml_adapter();
        const ccxml_dialog_start_request request = {
            .source = source, .source_size = sizeof(source) - 1u,
            .media_type = media, .media_type_size = sizeof(media) - 1u,
            .connection_id = connection,
            .connection_id_size = sizeof(connection) - 1u
        };
        ccxml_string_view dialog = {0};
        cflow_statechart_effect_ticket ticket = {0};
        cflow_machine_action_binding action_binding = {
            300u, voice_actor_progress, &probe
        };
        const cflow_machine_state states[1] = {
            {10u, &cmeta_type_int, CFLOW_MACHINE_STATE_ACTIVE}
        };
        const cflow_event_type control_events[1] = {
            {100u, &cmeta_type_int}
        };
        const cflow_machine_action actions[1] = {
            {300u, &cmeta_type_int, 100u, &cmeta_type_int,
             &cmeta_type_int, CMETA_EFFECT_STATEFUL | CMETA_EFFECT_MAY_FAIL,
             CMETA_PROP_DETERMINISTIC | CMETA_PROP_NO_ALIAS,
             CFLOW_MACHINE_ACTION_VALUE,
             &cmeta_type_int, 0u}
        };
        const cflow_machine_transition transitions[1] = {
            {10u, 100u, 0u, 300u, 10u, 1u}
        };
        const cflow_machine_definition definition = {
            states, 1u, 10u,
            control_events, 1u,
            NULL, 0u,
            actions, 1u,
            transitions, 1u
        };
        int state_value = 0;
        int mutable_control = 1;
        const cflow_event_view control = {
            100u, &cmeta_type_int, &mutable_control
        };
        const char *error = NULL;
        uint64_t deadline;

        voice_resource_init(&resource, 100, source);
        check_equal(voice_generation_build(
            &generation, &resource, UINT64_C(41)),
            SALTS_SERVICE_HOST_OK);
        check_equal(salts_service_host_runtime_init(&runtime),
                    SALTS_SERVICE_HOST_OK);
        check_equal(salts_service_host_runtime_publish(
            &runtime, &generation.generation, &previous),
            SALTS_SERVICE_HOST_OK);
        check_null(previous);
        check_equal(scxml_component_scope_acquire(
            &scope, &runtime), SCXML_COMPONENT_OK);
        check_true(voice_resource_bind(
            &document, &scope, VOICE_STATIC_COMPONENT));
        check_equal(voice_manager_init(
            &manager, &document, &upstream, &events),
            VXML_DIALOG_MANAGER_OK);

        /* Prepare/commit is CCXML-owned and must NOT open the document.
           Only an admitted independent Host Actor control message may
           call the manager's explicitly serialized progress point. */
        check_equal(adapter->prepare_dialog_start(
            vxml_dialog_manager_ccxml_user(&manager),
            &request, &dialog, &ticket, &error), SCXML_ADAPTER_ACCEPTED);
        check_not_null(ticket.commit);
        ticket.commit(ticket.user);
        check_equal(resource.open_count, (size_t)0u);
        check_equal(events.count, (size_t)0u);

        atomic_init(&probe.wrong_owner, false);
        atomic_init(&probe.actions, 0);
        atomic_init(&probe.values, 0);
        atomic_init(&probe.failures, 0);
        atomic_init(&probe.dones, 0);
        atomic_init(&probe.last_message, -1);
        probe.manager = &manager;
        probe.owner_thread = sync_thread_current_token();

        check_equal(cflow_machine_build(
            &machine, &definition), CFLOW_MACHINE_OK);
        check_true(cflow_executor_owner_init_with_capacity(
            &actor_executor, 8u, NULL, NULL));
        /* Bind the scheduler to the SAME owner executor. Both Machine
           action and Subscription callbacks then run on the Host lane;
           there is no second worker or Session/Statechart instance. */
        check_true(cflow_scheduler_owner_bind(
            &actor_scheduler, &actor_executor, 4u));
        {
            cflow_actor_config config = {0};
            config.machine = (cflow_machine_instance_config){
                &machine, &state_value, &cmeta_type_int,
                NULL, 0u, &action_binding, 1u, 1u, &actor_executor
            };
            config.scheduler = &actor_scheduler;
            config.callbacks = (cflow_subscriber_callbacks){
                voice_actor_on_value, voice_actor_on_error,
                voice_actor_on_done, &probe
            };
            check_equal(cflow_actor_init(
                &actor, &config).status, CFLOW_ACTOR_OK);
        }
        check_true(cflow_actor_ref_acquire(&actor, &producer));
        check_equal(cflow_actor_ref_try_send(
            &producer, &control), CFLOW_ACTOR_SEND_NOT_STARTED);

        /* Deterministic FULL: do not run the owner executor after start
           until one typed control message fills capacity-one Actor Mailbox.
           A concurrent worker scheduler is not required for this gate. */
        check_equal(cflow_actor_start(&actor), CFLOW_ACTOR_OK);
        check_equal(cflow_actor_ref_try_send(
            &producer, &control), CFLOW_ACTOR_SEND_ACCEPTED);
        mutable_control = 77; /* accepted trivial payload is a copied int */
        check_equal(cflow_actor_ref_try_send(
            &producer, &control), CFLOW_ACTOR_SEND_FULL);
        check_equal(resource.open_count, (size_t)0u);

        deadline = monotonic_ms() + UINT64_C(5000);
        while ((atomic_load(&probe.values) < 1 ||
                atomic_load(&probe.actions) < 1) &&
               monotonic_ms() < deadline) {
            if (!cflow_executor_run_one(&actor_executor))
                sleep_ms(1u);
        }
        check_equal(atomic_load(&probe.actions), 1);
        check_equal(atomic_load(&probe.values), 1);
        check_equal(atomic_load(&probe.last_message), 1);
        check_false(atomic_load(&probe.wrong_owner));
        check_equal(atomic_load(&probe.failures), 0);
        check_equal(resource.open_count, (size_t)1u);
        check_equal(resource.close_count, (size_t)1u);
        check_equal(events.count, (size_t)2u);
        check_equal(events.names[0], "dialog.started");
        check_equal(events.names[1], "dialog.exit");
        check_true(cflow_actor_get_stats(&actor, &actor_stats));
        check_equal(actor_stats.machine.accepted, UINT64_C(1));
        check_equal(actor_stats.machine.completed, UINT64_C(1));
        check_equal(actor_stats.machine.pending, (size_t)0u);

        check_equal(cflow_actor_request_stop(&actor), CFLOW_ACTOR_OK);
        deadline = monotonic_ms() + UINT64_C(5000);
        while (cflow_actor_current_state(&actor) !=
                   CFLOW_ACTOR_STATE_STOPPED &&
               monotonic_ms() < deadline) {
            if (!cflow_executor_run_one(&actor_executor))
                sleep_ms(1u);
        }
        check_equal(cflow_actor_current_state(
            &actor), CFLOW_ACTOR_STATE_STOPPED);
        check_equal(cflow_actor_wait(&actor), CFLOW_ACTOR_STATE_STOPPED);
        check_equal(cflow_actor_ref_try_send(
            &producer, &control), CFLOW_ACTOR_SEND_STOPPED);
        cflow_actor_destroy(&actor);
        check_equal(cflow_actor_ref_try_send(
            &producer, &control), CFLOW_ACTOR_SEND_STALE);
        cflow_actor_ref_release(&producer);
        check_null(producer.impl);
        cflow_scheduler_destroy(&actor_scheduler);
        cflow_executor_destroy(&actor_executor);
        cflow_machine_destroy(&machine);

        voice_manager_close_destroy(&manager, &upstream);
        check_equal(upstream.close_count, (size_t)1u);
        check_equal(scxml_component_scope_release(&scope),
                    SCXML_COMPONENT_OK);
        check_equal(salts_service_host_runtime_close(
            &runtime, &previous), SALTS_SERVICE_HOST_OK);
        check_true(previous == &generation.generation);
        check_equal(salts_service_host_generation_drain(
            &runtime, &generation.generation), SALTS_SERVICE_HOST_OK);
        check_equal(salts_service_host_runtime_destroy(
            &runtime), SALTS_SERVICE_HOST_OK);
    }

    it("retains old DSO resource through an in-flight Host Actor while a new dialog generation starts") {
        static const char source[] = "mem:voice-dso";
        static const char media[] = "application/voicexml+xml";
        static const char old_call[] = "actor-old";
        static const char next_call[] = "actor-new";
        const char *paths[2] = {
            VOICE_RESOURCE_DSO_ONE, VOICE_RESOURCE_DSO_TWO
        };
        const cmeta_plugin_registry_config registry_conf = {.capacity = 2u};
        cmeta_plugin_registry registry = {0};
        cmeta_plugin_ref plugins[2] = {{0}, {0}};
        voice_generation generations[2] = {{0}, {0}};
        salts_service_host_runtime runtime = {0};
        salts_service_host_generation *previous = NULL;
        scxml_component_scope scopes[2] = {{0}, {0}};
        voice_resource_borrow documents[2] = {{0}, {0}};
        vxml_dialog_manager managers[2] = {{0}, {0}};
        voice_telephony upstream[2] = {{0}, {0}};
        voice_events events[2] = {{0}, {0}};
        cflow_machine machine = {0};
        cflow_executor executor = {0};
        cflow_scheduler scheduler = {0};
        cflow_actor actor = {0};
        cflow_actor_ref old_ref = {0};
        voice_actor_probe probe = {0};
        voice_actor_generation_publish handoff = {0};
        sync_thread_t publish_thread = {0};
        cflow_machine_action_binding binding = {
            300u, voice_actor_progress, &probe
        };
        const cflow_machine_state states[1] = {
            {10u, &cmeta_type_int, CFLOW_MACHINE_STATE_ACTIVE}
        };
        const cflow_event_type types[1] = {
            {100u, &cmeta_type_int}
        };
        const cflow_machine_action actions[1] = {
            {300u, &cmeta_type_int, 100u, &cmeta_type_int,
             &cmeta_type_int, CMETA_EFFECT_STATEFUL | CMETA_EFFECT_MAY_FAIL,
             CMETA_PROP_DETERMINISTIC | CMETA_PROP_NO_ALIAS,
             CFLOW_MACHINE_ACTION_VALUE, &cmeta_type_int, 0u}
        };
        const cflow_machine_transition transitions[1] = {
            {10u, 100u, 0u, 300u, 10u, 1u}
        };
        const cflow_machine_definition definition = {
            states, 1u, 10u, types, 1u, NULL, 0u,
            actions, 1u, transitions, 1u
        };
        const ccxml_telephony_adapter_v1 *adapter =
            vxml_dialog_manager_ccxml_adapter();
        const ccxml_dialog_start_request old_request = {
            .source = source, .source_size = sizeof(source) - 1u,
            .media_type = media, .media_type_size = sizeof(media) - 1u,
            .connection_id = old_call,
            .connection_id_size = sizeof(old_call) - 1u
        };
        const ccxml_dialog_start_request next_request = {
            .source = source, .source_size = sizeof(source) - 1u,
            .media_type = media, .media_type_size = sizeof(media) - 1u,
            .connection_id = next_call,
            .connection_id_size = sizeof(next_call) - 1u
        };
        ccxml_string_view dialog_id = {0};
        cflow_statechart_effect_ticket ticket = {0};
        const char *error = NULL;
        cflow_actor_stats stats = {0};
        int state_value = 0;
        int generation_control = 51;
        const cflow_event_view control = {
            100u, &cmeta_type_int, &generation_control
        };
        uint64_t deadline;
        bool quiescent = false;

        check_equal(cmeta_plugin_registry_init(
            &registry, &registry_conf), CMETA_PLUGIN_OK);
        for (size_t i = 0u; i < 2u; ++i) {
            check_equal(cmeta_plugin_registry_load(
                &registry, paths[i], &plugins[i]), CMETA_PLUGIN_OK);
            check_equal(cmeta_plugin_registry_start(
                &registry, plugins[i]), CMETA_PLUGIN_OK);
            check_equal(voice_dso_generation_build(
                &generations[i], &registry, plugins[i],
                UINT64_C(51) + (uint64_t)i),
                SALTS_SERVICE_HOST_OK);
        }
        check_equal(salts_service_host_runtime_init(&runtime),
                    SALTS_SERVICE_HOST_OK);
        check_equal(salts_service_host_runtime_publish(
            &runtime, &generations[0].generation, &previous),
            SALTS_SERVICE_HOST_OK);
        check_null(previous);
        check_equal(scxml_component_scope_acquire(
            &scopes[0], &runtime), SCXML_COMPONENT_OK);
        check_true(voice_resource_bind(
            &documents[0], &scopes[0], VOICE_DSO_COMPONENT));
        check_equal(voice_manager_init(
            &managers[0], &documents[0], &upstream[0], &events[0]),
            VXML_DIALOG_MANAGER_OK);
        check_equal(adapter->prepare_dialog_start(
            vxml_dialog_manager_ccxml_user(&managers[0]),
            &old_request, &dialog_id, &ticket, &error),
            SCXML_ADAPTER_ACCEPTED);
        ticket.commit(ticket.user);
        check_equal(voice_dso_marker(&scopes[0]), 100);

        /* An independent CFlow Machine Actor, NOT a second VoiceXML or
           SCXML language Session. The owner-affine Executor/Scheduler
           serializes every callback and its stop/control-plane operations.
           A test-only publisher thread performs the concurrent generation
           cutover while this Host owner is inside its actual Actor action. */
        atomic_init(&probe.gate_entered, false);
        atomic_init(&probe.gate_release, false);
        atomic_init(&probe.wrong_owner, false);
        atomic_init(&probe.actions, 0);
        atomic_init(&probe.values, 0);
        atomic_init(&probe.failures, 0);
        atomic_init(&probe.dones, 0);
        atomic_init(&probe.last_message, -1);
        probe.manager = &managers[0];
        probe.scope = &scopes[0];
        probe.generation_id = UINT64_C(51);
        probe.expected_control = 51;
        probe.check_generation = true;
        probe.gate_before_ready = true;
        probe.owner_thread = sync_thread_current_token();

        check_equal(cflow_machine_build(
            &machine, &definition), CFLOW_MACHINE_OK);
        check_true(cflow_executor_owner_init_with_capacity(
            &executor, 32u, NULL, NULL));
        check_true(cflow_scheduler_owner_bind(
            &scheduler, &executor, 16u));
        {
            cflow_actor_config config = {0};
            config.machine = (cflow_machine_instance_config){
                &machine, &state_value, &cmeta_type_int,
                NULL, 0u, &binding, 1u, 1u, &executor
            };
            config.scheduler = &scheduler;
            config.callbacks = (cflow_subscriber_callbacks){
                voice_actor_on_value, voice_actor_on_error,
                voice_actor_on_done, &probe
            };
            check_equal(cflow_actor_init(
                &actor, &config).status, CFLOW_ACTOR_OK);
        }
        check_true(cflow_actor_ref_acquire(&actor, &old_ref));
        check_equal(cflow_actor_start(&actor), CFLOW_ACTOR_OK);
        check_equal(cflow_actor_ref_try_send(
            &old_ref, &control), CFLOW_ACTOR_SEND_ACCEPTED);
        generation_control = 999; /* accepted payload is copied by CFlow */
        handoff = (voice_actor_generation_publish){
            .gate = &probe,
            .runtime = &runtime,
            .generations = generations,
            .previous = &previous,
            .registry = &registry,
            .old_plugin = plugins[0],
            .new_scope = &scopes[1],
            .new_document = &documents[1],
            .new_manager = &managers[1],
            .new_upstream = &upstream[1],
            .new_events = &events[1],
            .new_request = &next_request
        };
        atomic_init(&handoff.outcome, 0);
        check_equal(sync_thread_create(
            &publish_thread, voice_publish_while_host_actor_paused,
            &handoff), 0);

        /* Drive only the single existing owner Executor. Its scheduled Actor
           callback enters an atomic gate while the publisher thread performs
           gN->gN+1 and runs the NEW manager. That thread then releases the
           old control callback, which returns to its ORIGINAL DSO Scope.
           A bounded gate and the publisher's unconditional gate release
           guarantee that either path fails visibly rather than hanging. */
        deadline = monotonic_ms() + UINT64_C(7000);
        while ((atomic_load(&probe.actions) != 1 ||
                atomic_load(&probe.values) != 1) &&
               monotonic_ms() < deadline) {
            if (!cflow_executor_run_one(&executor))
                sleep_ms(1u);
        }
        check_equal(sync_thread_join(&publish_thread), 0);
        check_equal(atomic_load_explicit(
            &handoff.outcome, memory_order_acquire), 1);
        check_true(atomic_load_explicit(
            &probe.gate_entered, memory_order_acquire));
        check_true(atomic_load_explicit(
            &probe.gate_release, memory_order_acquire));
        check_equal(scxml_component_scope_generation_id(
            &scopes[0]), UINT64_C(51));
        check_equal(scxml_component_scope_generation_id(
            &scopes[1]), UINT64_C(52));
        check_equal(events[1].count, (size_t)2u);
        check_equal(events[1].names[0], "dialog.started");
        check_equal(events[1].names[1], "dialog.exit");

        check_equal(atomic_load(&probe.actions), 1);
        check_equal(atomic_load(&probe.values), 1);
        check_equal(atomic_load(&probe.last_message), 51);
        check_false(atomic_load(&probe.wrong_owner));
        check_equal(atomic_load(&probe.failures), 0);
        check_equal(events[0].count, (size_t)2u);
        check_equal(events[0].names[0], "dialog.started");
        check_equal(events[0].names[1], "dialog.exit");
        check_equal(voice_dso_marker(&scopes[0]), 111);
        check_equal(voice_dso_marker(&scopes[1]), 211);
        check_true(cflow_actor_get_stats(&actor, &stats));
        check_equal(stats.machine.completed, UINT64_C(1));

        check_equal(cflow_actor_request_stop(&actor), CFLOW_ACTOR_OK);
        deadline = monotonic_ms() + UINT64_C(5000);
        while (cflow_actor_current_state(&actor) !=
                   CFLOW_ACTOR_STATE_STOPPED &&
               monotonic_ms() < deadline) {
            if (!cflow_executor_run_one(&executor))
                sleep_ms(1u);
        }
        check_equal(cflow_actor_current_state(
            &actor), CFLOW_ACTOR_STATE_STOPPED);
        check_equal(cflow_actor_wait(&actor), CFLOW_ACTOR_STATE_STOPPED);
        check_equal(cflow_actor_ref_try_send(
            &old_ref, &control), CFLOW_ACTOR_SEND_STOPPED);
        cflow_actor_destroy(&actor);
        check_equal(cflow_actor_ref_try_send(
            &old_ref, &control), CFLOW_ACTOR_SEND_STALE);
        cflow_actor_ref_release(&old_ref);
        check_null(old_ref.impl);
        cflow_scheduler_destroy(&scheduler);
        cflow_executor_destroy(&executor);
        cflow_machine_destroy(&machine);

        /* Retire the old Actor AND its actual DialogManager before releasing
           its borrowed Component Scope and Plugin. New generation stays
           callable after genuine old DSO module unload. */
        check_equal(cmeta_plugin_registry_unload(
            &registry, plugins[0]), CMETA_PLUGIN_BUSY);
        voice_manager_close_destroy(&managers[0], &upstream[0]);
        check_equal(scxml_component_scope_release(&scopes[0]),
                    SCXML_COMPONENT_OK);
        check_equal(salts_service_host_generation_drain(
            &runtime, &generations[0].generation),
            SALTS_SERVICE_HOST_OK);
        check_equal(cmeta_plugin_registry_request_stop(
            &registry, plugins[0]), CMETA_PLUGIN_OK);
        check_equal(cmeta_plugin_registry_poll_quiescent(
            &registry, plugins[0], &quiescent), CMETA_PLUGIN_OK);
        check_true(quiescent);
        check_equal(cmeta_plugin_registry_unload(
            &registry, plugins[0]), CMETA_PLUGIN_OK);
        plugins[0] = (cmeta_plugin_ref){0};

        check_equal(voice_dso_marker(&scopes[1]), 211);
        voice_manager_close_destroy(&managers[1], &upstream[1]);
        check_equal(scxml_component_scope_release(&scopes[1]),
                    SCXML_COMPONENT_OK);
        check_equal(salts_service_host_runtime_close(
            &runtime, &previous), SALTS_SERVICE_HOST_OK);
        check_true(previous == &generations[1].generation);
        check_equal(salts_service_host_generation_drain(
            &runtime, &generations[1].generation),
            SALTS_SERVICE_HOST_OK);
        check_equal(runtime.attached_generations, (size_t)0u);
        check_equal(runtime.active_scopes, (size_t)0u);
        check_equal(salts_service_host_runtime_destroy(
            &runtime), SALTS_SERVICE_HOST_OK);
        check_equal(cmeta_plugin_registry_request_stop(
            &registry, plugins[1]), CMETA_PLUGIN_OK);
        quiescent = false;
        check_equal(cmeta_plugin_registry_poll_quiescent(
            &registry, plugins[1], &quiescent), CMETA_PLUGIN_OK);
        check_true(quiescent);
        check_equal(cmeta_plugin_registry_unload(
            &registry, plugins[1]), CMETA_PLUGIN_OK);
        check_equal(cmeta_plugin_registry_destroy(
            &registry), CMETA_PLUGIN_OK);
    }

    it("pins the prepared dialog to gN while gN+1 starts independently") {
        static const char source_old[] = "mem:voice-gN";
        static const char source_next[] = "mem:voice-gN1";
        static const char media[] = "application/voicexml+xml";
        static const char call_old[] = "call-old";
        static const char call_next[] = "call-next";
        voice_resource_state states[2] = {{0}, {0}};
        voice_generation generations[2] = {{0}, {0}};
        salts_service_host_runtime runtime = {0};
        salts_service_host_generation *previous = NULL;
        scxml_component_scope scopes[2] = {{0}, {0}};
        voice_resource_borrow documents[2] = {{0}, {0}};
        vxml_dialog_manager managers[2] = {{0}, {0}};
        voice_telephony upstream[2] = {{0}, {0}};
        voice_events events[2] = {{0}, {0}};
        const ccxml_telephony_adapter_v1 *adapter =
            vxml_dialog_manager_ccxml_adapter();
        ccxml_string_view dialog = {0};
        ccxml_dialog_prepare_request prepare = {
            .source = source_old,
            .source_size = sizeof(source_old) - 1u,
            .media_type = media,
            .media_type_size = sizeof(media) - 1u
        };
        ccxml_prepared_dialog_start_request start = {0};
        ccxml_dialog_start_request new_start = {
            .source = source_next,
            .source_size = sizeof(source_next) - 1u,
            .media_type = media,
            .media_type_size = sizeof(media) - 1u,
            .connection_id = call_next,
            .connection_id_size = sizeof(call_next) - 1u
        };
        cflow_statechart_effect_ticket ticket = {0};
        const char *error = NULL;
        size_t processed = 0u;
        vxml_dialog_manager_stats stats = {0};

        voice_resource_init(&states[0], 100, source_old);
        voice_resource_init(&states[1], 200, source_next);
        check_equal(voice_generation_build(
            &generations[0], &states[0], UINT64_C(11)),
            SALTS_SERVICE_HOST_OK);
        check_equal(voice_generation_build(
            &generations[1], &states[1], UINT64_C(12)),
            SALTS_SERVICE_HOST_OK);
        check_equal(salts_service_host_runtime_init(&runtime),
                    SALTS_SERVICE_HOST_OK);
        check_equal(salts_service_host_runtime_publish(
            &runtime, &generations[0].generation, &previous),
            SALTS_SERVICE_HOST_OK);
        check_null(previous);
        check_equal(scxml_component_scope_acquire(
            &scopes[0], &runtime), SCXML_COMPONENT_OK);
        check_true(voice_resource_bind(&documents[0], &scopes[0],
            VOICE_STATIC_COMPONENT));
        check_equal(documents[0].generation_id, UINT64_C(11));
        check_equal(voice_manager_init(
            &managers[0], &documents[0], &upstream[0], &events[0]),
            VXML_DIALOG_MANAGER_OK);

        /* Old CCXML dialogprepare transfers one bounded row but does not
           acquire a document, compile or execute inside ticket.commit(). */
        check_equal(adapter->prepare_dialog_prepare(
            vxml_dialog_manager_ccxml_user(&managers[0]),
            &prepare, &dialog, &ticket, &error),
            SCXML_ADAPTER_ACCEPTED);
        check_not_null(ticket.commit);
        check_not_null(ticket.discard);
        check_equal(states[0].open_count, (size_t)0u);
        ticket.commit(ticket.user);
        check_equal(states[0].open_count, (size_t)0u);
        check_equal(vxml_dialog_manager_run_ready(
            &managers[0], 1u, &processed), VXML_DIALOG_MANAGER_OK);
        check_equal(processed, (size_t)1u);
        check_equal(states[0].open_count, (size_t)1u);
        check_equal(states[0].close_count, (size_t)1u);
        check_equal(states[0].outstanding, (size_t)0u);
        check_equal(events[0].count, (size_t)1u);
        check_equal(events[0].names[0], "dialog.prepared");
        check_true(vxml_dialog_manager_get_stats(&managers[0], &stats));
        check_equal(stats.prepared, (size_t)1u);

        /* Replacement publication moves only Component selection. The
           old DialogManager's prepared Program and original gN Scope remain
           intact; a pending old dialog is not migrated to the new provider. */
        check_equal(salts_service_host_runtime_publish(
            &runtime, &generations[1].generation, &previous),
            SALTS_SERVICE_HOST_OK);
        check_true(previous == &generations[0].generation);
        check_equal(salts_service_host_generation_drain(
            &runtime, &generations[0].generation),
            SALTS_SERVICE_HOST_BUSY);
        check_equal(scxml_component_scope_acquire(
            &scopes[1], &runtime), SCXML_COMPONENT_OK);
        check_true(voice_resource_bind(&documents[1], &scopes[1],
            VOICE_STATIC_COMPONENT));
        check_equal(documents[1].generation_id, UINT64_C(12));
        check_equal(voice_manager_init(
            &managers[1], &documents[1], &upstream[1], &events[1]),
            VXML_DIALOG_MANAGER_OK);
        check_equal(states[1].open_count, (size_t)0u);

        start.dialog_id = dialog.data;
        start.dialog_id_size = dialog.size;
        start.connection_id = call_old;
        start.connection_id_size = sizeof(call_old) - 1u;
        ticket = (cflow_statechart_effect_ticket){0};
        check_equal(adapter->prepare_prepared_dialog_start(
            vxml_dialog_manager_ccxml_user(&managers[0]),
            &start, &ticket, &error),
            SCXML_ADAPTER_ACCEPTED);
        ticket.commit(ticket.user);
        check_equal(vxml_dialog_manager_run_ready(
            &managers[0], 1u, &processed), VXML_DIALOG_MANAGER_OK);
        check_equal(events[0].count, (size_t)3u);
        check_equal(events[0].names[1], "dialog.started");
        check_equal(events[0].names[2], "dialog.exit");
        check_equal(states[0].open_count, (size_t)1u);
        check_equal(states[1].open_count, (size_t)0u);
        check_equal(salts_service_host_generation_drain(
            &runtime, &generations[0].generation),
            SALTS_SERVICE_HOST_BUSY);

        voice_manager_close_destroy(&managers[0], &upstream[0]);
        check_equal(upstream[0].close_count, (size_t)1u);
        check_equal(scxml_component_scope_release(&scopes[0]),
                    SCXML_COMPONENT_OK);
        check_equal(salts_service_host_generation_drain(
            &runtime, &generations[0].generation),
            SALTS_SERVICE_HOST_OK);

        /* Fresh dialog binds gN+1 after gN has fully drained. Native
           VoiceXML/CCXML execution is unchanged and remains manager-owned. */
        ticket = (cflow_statechart_effect_ticket){0};
        check_equal(adapter->prepare_dialog_start(
            vxml_dialog_manager_ccxml_user(&managers[1]),
            &new_start, &dialog, &ticket, &error),
            SCXML_ADAPTER_ACCEPTED);
        ticket.commit(ticket.user);
        check_equal(vxml_dialog_manager_run_ready(
            &managers[1], 1u, &processed), VXML_DIALOG_MANAGER_OK);
        check_equal(events[1].count, (size_t)2u);
        check_equal(events[1].names[0], "dialog.started");
        check_equal(events[1].names[1], "dialog.exit");
        check_equal(states[1].open_count, (size_t)1u);
        check_equal(states[1].close_count, (size_t)1u);
        check_equal(states[1].outstanding, (size_t)0u);
        check_equal(states[0].open_count, (size_t)1u);

        voice_manager_close_destroy(&managers[1], &upstream[1]);
        check_equal(upstream[1].close_count, (size_t)1u);
        check_equal(scxml_component_scope_release(&scopes[1]),
                    SCXML_COMPONENT_OK);
        check_equal(salts_service_host_runtime_close(
            &runtime, &previous), SALTS_SERVICE_HOST_OK);
        check_true(previous == &generations[1].generation);
        check_equal(salts_service_host_generation_drain(
            &runtime, &generations[1].generation),
            SALTS_SERVICE_HOST_OK);
        check_equal(runtime.attached_generations, (size_t)0u);
        check_equal(runtime.active_scopes, (size_t)0u);
        check_equal(salts_service_host_runtime_destroy(
            &runtime), SALTS_SERVICE_HOST_OK);
    }

    group("CCXML controllers across Component publication") {
        static cmeta_plugin_registry registry;
        static cmeta_plugin_ref plugins[2];
        static voice_generation generations[2];
        static salts_service_host_runtime runtime;
        static scxml_component_scope scopes[2];
        static voice_resource_borrow documents[2];
        static vxml_dialog_manager managers[2];
        static voice_telephony upstream[2];
        static voice_events events[2];
        static voice_controller controllers[2];

        before_each() {
            const char *paths[] = {VOICE_RESOURCE_DSO_ONE, VOICE_RESOURCE_DSO_TWO};
            const cmeta_plugin_registry_config registry_conf = {.capacity = 2u};
            salts_service_host_generation *previous = NULL;
            size_t i;

            memset(&registry, 0, sizeof(registry));
            memset(plugins, 0, sizeof(plugins));
            memset(generations, 0, sizeof(generations));
            memset(&runtime, 0, sizeof(runtime));
            memset(scopes, 0, sizeof(scopes));
            memset(documents, 0, sizeof(documents));
            memset(managers, 0, sizeof(managers));
            memset(upstream, 0, sizeof(upstream));
            memset(events, 0, sizeof(events));
            memset(controllers, 0, sizeof(controllers));

            check_equal(cmeta_plugin_registry_init(
                &registry, &registry_conf), CMETA_PLUGIN_OK);
            for (i = 0u; i < 2u; ++i) {
                check_equal(cmeta_plugin_registry_load(
                    &registry, paths[i], &plugins[i]), CMETA_PLUGIN_OK);
                check_equal(cmeta_plugin_registry_start(
                    &registry, plugins[i]), CMETA_PLUGIN_OK);
                check_equal(voice_dso_generation_build(
                    &generations[i], &registry, plugins[i],
                    UINT64_C(21) + (uint64_t)i),
                    SALTS_SERVICE_HOST_OK);
            }
            check_equal(salts_service_host_runtime_init(&runtime),
                        SALTS_SERVICE_HOST_OK);
            check_equal(salts_service_host_runtime_publish(
                &runtime, &generations[0].generation, &previous),
                SALTS_SERVICE_HOST_OK);
            check_null(previous);
            check_equal(scxml_component_scope_acquire(
                &scopes[0], &runtime), SCXML_COMPONENT_OK);
            check_true(voice_resource_bind(
                &documents[0], &scopes[0], VOICE_DSO_COMPONENT));
            check_equal(voice_dso_marker(&scopes[0]), 100);
            check_equal(voice_manager_init(
                &managers[0], &documents[0], &upstream[0], &events[0]),
                VXML_DIALOG_MANAGER_OK);
            check_equal(voice_controller_init(&controllers[0], &managers[0]), CCXML_OK);

        }

        after_each() {
            salts_service_host_generation *previous = NULL;
            size_t i;
            for (i = 0u; i < 2u; ++i) {
                upstream[i].quiescent = true;
                if (controllers[i].session.impl != NULL)
                    check_equal(ccxml_session_destroy(&controllers[i].session), CCXML_OK);
                ccxml_program_destroy(&controllers[i].program);
                tstr_freep(&controllers[i].dialog_id);
                tstr_freep(&controllers[i].staged_id);
                if (managers[i].impl != NULL)
                    voice_manager_close_destroy(&managers[i], &upstream[i]);
                if (scopes[i].live)
                    check_equal(scxml_component_scope_release(&scopes[i]), SCXML_COMPONENT_OK);
            }
            if (runtime.initialized && runtime.current != NULL)
                check_equal(salts_service_host_runtime_close(&runtime, &previous),
                            SALTS_SERVICE_HOST_OK);
            for (i = 0u; i < 2u; ++i) {
                if (generations[i].generation.state == SALTS_SERVICE_HOST_GENERATION_DRAINING)
                    check_equal(salts_service_host_generation_drain(
                        &runtime, &generations[i].generation), SALTS_SERVICE_HOST_OK);
                else if (generations[i].generation.state == SALTS_SERVICE_HOST_GENERATION_BUILT)
                    check_equal(salts_service_host_generation_discard(
                        &generations[i].generation), SALTS_SERVICE_HOST_OK);
            }
            if (runtime.initialized)
                check_equal(salts_service_host_runtime_destroy(&runtime),
                            SALTS_SERVICE_HOST_OK);
            if (registry.impl != NULL) {
                for (i = 0u; i < 2u; ++i) {
                    bool quiescent = false;
                    if (!cmeta_plugin_ref_valid(plugins[i])) continue;
                    check_equal(cmeta_plugin_registry_request_stop(&registry, plugins[i]), CMETA_PLUGIN_OK);
                    check_equal(cmeta_plugin_registry_poll_quiescent(
                        &registry, plugins[i], &quiescent), CMETA_PLUGIN_OK);
                    check_true(quiescent);
                    check_equal(cmeta_plugin_registry_unload(&registry, plugins[i]), CMETA_PLUGIN_OK);
                }
                check_equal(cmeta_plugin_registry_destroy(&registry), CMETA_PLUGIN_OK);
            }
        }

        it("retries only the old terminal Event while a new generation starts independently") {
            salts_service_host_generation *previous = NULL;
            vxml_dialog_manager_stats stats = {0};
            size_t progressed = 0u;
            events[0].full = true;
            events[0].accepted_before_full = 1u;

            check_equal(voice_controller_dispatch(&controllers[0], "direct"), CCXML_OK);
            check_equal(vxml_dialog_manager_run_ready(
                &managers[0], 1u, &progressed), VXML_DIALOG_MANAGER_EVENT_FULL);
            check_equal(events[0].count, (size_t)1u);
            check_equal(events[0].names[0], "dialog.started");
            check_equal(events[0].dialog_ids[0], controllers[0].dialog_id);
            check_equal(voice_dso_marker(&scopes[0]), 111);
            check_false(documents[0].active);

            check_equal(salts_service_host_runtime_publish(
                &runtime, &generations[1].generation, &previous),
                SALTS_SERVICE_HOST_OK);
            check_true(previous == &generations[0].generation);
            check_equal(scxml_component_scope_acquire(
                &scopes[1], &runtime), SCXML_COMPONENT_OK);
            check_true(voice_resource_bind(
                &documents[1], &scopes[1], VOICE_DSO_COMPONENT));
            check_equal(voice_manager_init(
                &managers[1], &documents[1], &upstream[1], &events[1]),
                VXML_DIALOG_MANAGER_OK);
            check_equal(voice_controller_init(&controllers[1], &managers[1]), CCXML_OK);
            check_equal(voice_controller_dispatch(&controllers[1], "direct"), CCXML_OK);
            check_equal(vxml_dialog_manager_run_ready(
                &managers[1], 1u, &progressed), VXML_DIALOG_MANAGER_OK);
            check_equal(events[1].count, (size_t)2u);
            check_equal(events[1].names[0], "dialog.started");
            check_equal(events[1].names[1], "dialog.exit");
            check_equal(voice_dso_marker(&scopes[1]), 211);

            check_equal(vxml_dialog_manager_run_ready(
                &managers[0], 1u, &progressed), VXML_DIALOG_MANAGER_EVENT_FULL);
            check_equal(events[0].count, (size_t)1u);
            check_true(vxml_dialog_manager_get_stats(&managers[0], &stats));
            check_equal(stats.active, (size_t)1u);
            check_equal(stats.event_pending, (size_t)1u);
            check_equal(voice_dso_marker(&scopes[0]), 111);
            check_equal(salts_service_host_generation_drain(
                &runtime, &generations[0].generation), SALTS_SERVICE_HOST_BUSY);

            events[0].full = false;
            check_equal(vxml_dialog_manager_run_ready(
                &managers[0], 1u, &progressed), VXML_DIALOG_MANAGER_OK);
            check_equal(events[0].count, (size_t)2u);
            check_equal(events[0].names[1], "dialog.exit");
            check_equal(events[0].dialog_ids[1], controllers[0].dialog_id);
            check_equal(controllers[0].commits, (size_t)1u);
            check_equal(voice_dso_marker(&scopes[0]), 111);
            check_true(vxml_dialog_manager_get_stats(&managers[0], &stats));
            check_equal(stats.active, (size_t)0u);
            check_equal(stats.event_pending, (size_t)0u);
            check_equal(vxml_dialog_manager_run_ready(
                &managers[0], 1u, &progressed), VXML_DIALOG_MANAGER_OK);
            check_equal(progressed, (size_t)0u);
            check_equal(events[0].count, (size_t)2u);
            check_equal(events[1].count, (size_t)2u);
        }

        it("cleans the old dialog on controller close while its terminal Event remains blocked") {
            salts_service_host_generation *previous = NULL;
            vxml_dialog_manager_stats stats = {0};
            size_t progressed = 0u;
            events[0].full = true;
            events[0].accepted_before_full = 1u;

            check_equal(voice_controller_dispatch(&controllers[0], "direct"), CCXML_OK);
            check_equal(vxml_dialog_manager_run_ready(
                &managers[0], 1u, &progressed), VXML_DIALOG_MANAGER_EVENT_FULL);
            check_equal(events[0].count, (size_t)1u);
            check_equal(events[0].names[0], "dialog.started");
            check_equal(salts_service_host_runtime_publish(
                &runtime, &generations[1].generation, &previous),
                SALTS_SERVICE_HOST_OK);
            check_true(previous == &generations[0].generation);

            check_equal(ccxml_session_destroy(&controllers[0].session), CCXML_BUSY);
            check_not_null(controllers[0].session.impl);
            check_equal(upstream[0].close_count, (size_t)1u);
            check_true(vxml_dialog_manager_get_stats(&managers[0], &stats));
            check_true(stats.closed);
            check_equal(stats.active, (size_t)0u);
            check_equal(stats.event_pending, (size_t)0u);
            check_false(documents[0].active);
            check_equal(voice_dso_marker(&scopes[0]), 111);
            check_equal(ccxml_session_destroy(&controllers[0].session), CCXML_BUSY);
            check_equal(upstream[0].close_count, (size_t)1u);
            events[0].full = false;
            check_equal(vxml_dialog_manager_run_ready(
                &managers[0], 1u, &progressed), VXML_DIALOG_MANAGER_CLOSED);
            check_equal(progressed, (size_t)0u);
            check_equal(events[0].count, (size_t)1u);
            check_equal(voice_controller_dispatch(&controllers[0], "direct"), CCXML_CLOSED);

            upstream[0].quiescent = true;
            check_equal(ccxml_session_destroy(&controllers[0].session), CCXML_OK);
            voice_manager_close_destroy(&managers[0], &upstream[0]);
            check_equal(upstream[0].close_count, (size_t)1u);
            check_equal(salts_service_host_generation_drain(
                &runtime, &generations[0].generation), SALTS_SERVICE_HOST_BUSY);
            check_equal(scxml_component_scope_release(&scopes[0]), SCXML_COMPONENT_OK);
            check_equal(salts_service_host_generation_drain(
                &runtime, &generations[0].generation), SALTS_SERVICE_HOST_OK);
        }

        it("restores the old prepared Program when a later action rejects start or terminate") {
            static const char *const rejected_events[] = {
                "start-fail", "terminate-fail"};
            salts_service_host_generation *previous = NULL;
            vxml_dialog_manager_stats stats = {0};
            size_t progressed = 0u;
            size_t i;

            check_equal(voice_controller_dispatch(&controllers[0], "prepare"), CCXML_OK);
            check_equal(vxml_dialog_manager_run_ready(
                &managers[0], 1u, &progressed), VXML_DIALOG_MANAGER_OK);
            check_equal(events[0].count, (size_t)1u);
            check_equal(events[0].names[0], "dialog.prepared");
            check_equal(voice_dso_marker(&scopes[0]), 111);
            check_equal(salts_service_host_runtime_publish(
                &runtime, &generations[1].generation, &previous),
                SALTS_SERVICE_HOST_OK);
            check_true(previous == &generations[0].generation);

            for (i = 0u; i < sizeof(rejected_events) / sizeof(rejected_events[0]); ++i) {
                check_equal(voice_controller_dispatch(
                    &controllers[0], rejected_events[i]), CCXML_ADAPTER_ERROR);
                check_true(vxml_dialog_manager_get_stats(&managers[0], &stats));
                check_equal(stats.active, (size_t)1u);
                check_equal(stats.prepared, (size_t)1u);
                check_equal(stats.reserved, (size_t)0u);
                check_equal(stats.pending, (size_t)0u);
                check_equal(stats.discarded_operations, (uint64_t)i + UINT64_C(1));
                check_equal(vxml_dialog_manager_run_ready(
                    &managers[0], 1u, &progressed), VXML_DIALOG_MANAGER_OK);
                check_equal(progressed, (size_t)0u);
                check_equal(events[0].count, (size_t)1u);
                check_equal(controllers[0].dialog_id, events[0].dialog_ids[0]);
                check_equal(voice_dso_marker(&scopes[0]), 111);
                check_equal(salts_service_host_generation_drain(
                    &runtime, &generations[0].generation), SALTS_SERVICE_HOST_BUSY);
            }

            check_equal(voice_controller_dispatch(&controllers[0], "start"), CCXML_OK);
            check_equal(vxml_dialog_manager_run_ready(
                &managers[0], 1u, &progressed), VXML_DIALOG_MANAGER_OK);
            check_equal(events[0].count, (size_t)3u);
            check_equal(events[0].names[1], "dialog.started");
            check_equal(events[0].names[2], "dialog.exit");
            check_equal(events[0].dialog_ids[1], controllers[0].dialog_id);
            check_equal(events[0].dialog_ids[2], controllers[0].dialog_id);
            check_equal(controllers[0].commits, (size_t)1u);
            check_equal(controllers[0].discards, (size_t)0u);
            check_equal(voice_dso_marker(&scopes[0]), 111);
            check_true(vxml_dialog_manager_get_stats(&managers[0], &stats));
            check_equal(stats.active, (size_t)0u);
        }

        it("preserves the committed dialog ID when a later action discards its replacement") {
            salts_service_host_generation *previous = NULL;
            vxml_dialog_manager_stats stats = {0};
            size_t progressed = 0u;

            check_equal(voice_controller_dispatch(&controllers[0], "direct"), CCXML_OK);
            check_equal(vxml_dialog_manager_run_ready(
                &managers[0], 1u, &progressed), VXML_DIALOG_MANAGER_OK);
            check_equal(events[0].count, (size_t)2u);
            check_equal(controllers[0].dialog_id, events[0].dialog_ids[0]);
            check_equal(voice_dso_marker(&scopes[0]), 111);
            check_equal(salts_service_host_runtime_publish(
                &runtime, &generations[1].generation, &previous),
                SALTS_SERVICE_HOST_OK);
            check_true(previous == &generations[0].generation);

            check_equal(voice_controller_dispatch(&controllers[0], "prepare-fail"),
                        CCXML_ADAPTER_ERROR);
            check_equal(controllers[0].commits, (size_t)1u);
            check_equal(controllers[0].discards, (size_t)1u);
            check_null(controllers[0].staged_id);
            check_equal(controllers[0].dialog_id, events[0].dialog_ids[0]);
            check_true(vxml_dialog_manager_get_stats(&managers[0], &stats));
            check_equal(stats.active, (size_t)0u);
            check_equal(stats.reserved, (size_t)0u);
            check_equal(stats.pending, (size_t)0u);
            check_equal(stats.discarded_operations, UINT64_C(1));
            check_equal(vxml_dialog_manager_run_ready(
                &managers[0], 1u, &progressed), VXML_DIALOG_MANAGER_OK);
            check_equal(progressed, (size_t)0u);
            check_equal(events[0].count, (size_t)2u);
            check_equal(voice_dso_marker(&scopes[0]), 111);

            /* Capacity and the original generation remain usable after rollback. */
            check_equal(voice_controller_dispatch(&controllers[0], "prepare"), CCXML_OK);
            check_equal(controllers[0].commits, (size_t)2u);
            check_not_equal(controllers[0].dialog_id, events[0].dialog_ids[0]);
            check_equal(vxml_dialog_manager_run_ready(
                &managers[0], 1u, &progressed), VXML_DIALOG_MANAGER_OK);
            check_equal(events[0].count, (size_t)3u);
            check_equal(events[0].names[2], "dialog.prepared");
            check_equal(events[0].dialog_ids[2], controllers[0].dialog_id);
            check_equal(voice_dso_marker(&scopes[0]), 122);
            check_equal(salts_service_host_generation_drain(
                &runtime, &generations[0].generation), SALTS_SERVICE_HOST_BUSY);
        }

        it("dispatches real CCXML prepare start and terminate while retaining the original DSO generation") {
            salts_service_host_generation *previous = NULL;
            size_t progressed = 0u;
            bool quiescent = false;

            /* CCXML commits the returned ID before gN+1 publication, but the
               actual DSO open/close callbacks execute AFTER publication. */
            check_equal(voice_controller_dispatch(&controllers[0], "prepare"), CCXML_OK);
            check_equal(controllers[0].commits, (size_t)1u);
            check_not_null(controllers[0].dialog_id);
            check_null(controllers[0].staged_id);
            check_equal(voice_dso_marker(&scopes[0]), 100);
            check_equal(events[0].count, (size_t)0u);

            check_equal(salts_service_host_runtime_publish(
                &runtime, &generations[1].generation, &previous),
                SALTS_SERVICE_HOST_OK);
            check_true(previous == &generations[0].generation);
            check_equal(salts_service_host_generation_drain(
                &runtime, &generations[0].generation),
                SALTS_SERVICE_HOST_BUSY);
            check_equal(cmeta_plugin_registry_unload(
                &registry, plugins[0]), CMETA_PLUGIN_BUSY);
            check_equal(scxml_component_scope_acquire(
                &scopes[1], &runtime), SCXML_COMPONENT_OK);
            check_true(voice_resource_bind(
                &documents[1], &scopes[1], VOICE_DSO_COMPONENT));
            check_equal(scxml_component_scope_generation_id(
                &scopes[1]), UINT64_C(22));
            check_equal(voice_dso_marker(&scopes[1]), 200);
            check_equal(voice_manager_init(
                &managers[1], &documents[1], &upstream[1], &events[1]),
                VXML_DIALOG_MANAGER_OK);
            check_equal(voice_controller_init(&controllers[1], &managers[1]), CCXML_OK);

            check_equal(vxml_dialog_manager_run_ready(
                &managers[0], 1u, &progressed), VXML_DIALOG_MANAGER_OK);
            check_equal(progressed, (size_t)1u);
            check_equal(events[0].count, (size_t)1u);
            check_equal(events[0].names[0], "dialog.prepared");
            check_equal(events[0].dialog_ids[0], controllers[0].dialog_id);
            check_equal(voice_dso_marker(&scopes[0]), 111);
            check_equal(voice_dso_marker(&scopes[1]), 200);
            check_false(documents[0].active);

            /* Prepared start reads the committed ID and reuses the old Program. */
            check_equal(voice_controller_dispatch(&controllers[0], "start"), CCXML_OK);
            check_equal(vxml_dialog_manager_run_ready(
                &managers[0], 1u, &progressed), VXML_DIALOG_MANAGER_OK);
            check_equal(events[0].count, (size_t)3u);
            check_equal(events[0].names[1], "dialog.started");
            check_equal(events[0].names[2], "dialog.exit");
            check_equal(events[0].dialog_ids[1], controllers[0].dialog_id);
            check_equal(events[0].dialog_ids[2], controllers[0].dialog_id);
            check_equal(voice_dso_marker(&scopes[0]), 111);

            /* A second prepared dialog is terminated through the same controller,
               using a fresh ID; terminate must not reopen its source. */
            check_equal(voice_controller_dispatch(&controllers[0], "prepare"), CCXML_OK);
            check_equal(controllers[0].commits, (size_t)2u);
            check_not_equal(events[0].dialog_ids[0], controllers[0].dialog_id);
            check_equal(vxml_dialog_manager_run_ready(
                &managers[0], 1u, &progressed), VXML_DIALOG_MANAGER_OK);
            check_equal(events[0].names[3], "dialog.prepared");
            check_equal(voice_dso_marker(&scopes[0]), 122);
            check_equal(voice_controller_dispatch(&controllers[0], "terminate"), CCXML_OK);
            check_equal(vxml_dialog_manager_run_ready(
                &managers[0], 1u, &progressed), VXML_DIALOG_MANAGER_OK);
            check_equal(events[0].count, (size_t)5u);
            check_equal(events[0].names[4], "dialog.exit");
            check_equal(events[0].dialog_ids[3], controllers[0].dialog_id);
            check_equal(events[0].dialog_ids[4], controllers[0].dialog_id);
            check_equal(controllers[0].discards, (size_t)0u);
            check_equal(voice_dso_marker(&scopes[0]), 122);
            check_equal(voice_dso_marker(&scopes[1]), 200);

            /* A borrowed provider dispatch inside the DialogManager requires
               its caller-retained Scope. Retire manager before that Scope and
               unload only after its original generation is fully draining. */
            check_equal(cmeta_plugin_registry_unload(
                &registry, plugins[0]), CMETA_PLUGIN_BUSY);
            check_equal(ccxml_session_destroy(&controllers[0].session), CCXML_BUSY);
            check_not_null(controllers[0].session.impl);
            check_equal(upstream[0].close_count, (size_t)1u);
            check_equal(voice_controller_dispatch(&controllers[0], "prepare"), CCXML_CLOSED);
            check_equal(voice_dso_marker(&scopes[0]), 122);
            upstream[0].quiescent = true;
            check_equal(ccxml_session_destroy(&controllers[0].session), CCXML_OK);
            voice_manager_close_destroy(&managers[0], &upstream[0]);
            check_equal(upstream[0].close_count, (size_t)1u);
            check_equal(salts_service_host_generation_drain(
                &runtime, &generations[0].generation), SALTS_SERVICE_HOST_BUSY);
            check_equal(scxml_component_scope_release(&scopes[0]),
                        SCXML_COMPONENT_OK);
            check_equal(salts_service_host_generation_drain(
                &runtime, &generations[0].generation),
                SALTS_SERVICE_HOST_OK);
            check_equal(cmeta_plugin_registry_request_stop(
                &registry, plugins[0]), CMETA_PLUGIN_OK);
            quiescent = false;
            check_equal(cmeta_plugin_registry_poll_quiescent(
                &registry, plugins[0], &quiescent), CMETA_PLUGIN_OK);
            check_true(quiescent);
            check_equal(cmeta_plugin_registry_unload(
                &registry, plugins[0]), CMETA_PLUGIN_OK);
            plugins[0] = (cmeta_plugin_ref){0};

            /* This authentic second DSO stays callable AFTER gN code unloaded;
               it owns a distinct source marker and document lease. */
            check_equal(voice_controller_dispatch(&controllers[1], "direct"), CCXML_OK);
            check_equal(controllers[1].commits, (size_t)1u);
            check_equal(events[1].count, (size_t)0u);
            check_equal(vxml_dialog_manager_run_ready(
                &managers[1], 1u, &progressed), VXML_DIALOG_MANAGER_OK);
            check_equal(events[1].count, (size_t)2u);
            check_equal(events[1].names[0], "dialog.started");
            check_equal(events[1].names[1], "dialog.exit");
            check_equal(events[1].dialog_ids[0], controllers[1].dialog_id);
            check_equal(events[1].dialog_ids[1], controllers[1].dialog_id);
            check_equal(voice_dso_marker(&scopes[1]), 211);
            check_false(documents[1].active);
            upstream[1].quiescent = true;
            check_equal(ccxml_session_destroy(&controllers[1].session), CCXML_OK);
            voice_manager_close_destroy(&managers[1], &upstream[1]);
            check_equal(upstream[1].close_count, (size_t)1u);
            check_equal(scxml_component_scope_release(&scopes[1]),
                        SCXML_COMPONENT_OK);
            check_equal(salts_service_host_runtime_close(
                &runtime, &previous), SALTS_SERVICE_HOST_OK);
            check_true(previous == &generations[1].generation);
            check_equal(salts_service_host_generation_drain(
                &runtime, &generations[1].generation),
                SALTS_SERVICE_HOST_OK);
            check_equal(runtime.attached_generations, (size_t)0u);
            check_equal(runtime.active_scopes, (size_t)0u);
            check_equal(salts_service_host_runtime_destroy(
                &runtime), SALTS_SERVICE_HOST_OK);
            check_equal(cmeta_plugin_registry_request_stop(
                &registry, plugins[1]), CMETA_PLUGIN_OK);
            quiescent = false;
            check_equal(cmeta_plugin_registry_poll_quiescent(
                &registry, plugins[1], &quiescent), CMETA_PLUGIN_OK);
            check_true(quiescent);
            check_equal(cmeta_plugin_registry_unload(
                &registry, plugins[1]), CMETA_PLUGIN_OK);
            plugins[1] = (cmeta_plugin_ref){0};
            check_equal(cmeta_plugin_registry_destroy(
                &registry), CMETA_PLUGIN_OK);
        }
    }
}
