#include "tinytest.h"
#include "scxml_component_interceptor_probe.h"

#include <scxml/component.h>
#include <cmeta/cmeta.h>
#include <stddef.h>

#include <string.h>

#define SCXML_COMPONENT_FIXTURE_ID "ScxmlComponentFixture"

cmeta_component(ScxmlComponentFixture,
    cmeta_provides(scxml_event_io_provider)
    cmeta_provides(scxml_invoke_provider)
    cmeta_provides(scxml_data_resource_provider));

typedef struct fixture_state {
    size_t event_close_count;
    size_t event_prepare_count;
    size_t event_commit_count;
    size_t event_discard_count;
    size_t event_invalid_settlement_count;
    bool accept_send;
    bool event_reserved;
    size_t invoke_close_count;
    size_t data_open_count;
    size_t data_close_count;
    bool data_active;
    bool data_ignore_limit;
    const char *data;
    size_t data_size;
    DataBindFormat data_format;
    int anchor;
    cmeta_object_interface_provider interfaces;
    salts_configurator_provider_binding binding;
    salts_configurator_deployment deployment;
} fixture_state;

typedef struct generation_fixture {
    salts_service_host_generation generation;
    salts_configurator_deployment deployments[1];
    salts_configurator_instance instances[1];
    salts_configurator_dependency dependencies[1];
    size_t activation_order[1];
    salts_service_host_module modules[1];
} generation_fixture;

static void event_commit(void *user) {
    fixture_state *state = (fixture_state *)user;
    if (!state->event_reserved) {
        ++state->event_invalid_settlement_count;
        return;
    }
    state->event_reserved = false;
    ++state->event_commit_count;
}

static void event_discard(void *user) {
    fixture_state *state = (fixture_state *)user;
    if (!state->event_reserved) {
        ++state->event_invalid_settlement_count;
        return;
    }
    state->event_reserved = false;
    ++state->event_discard_count;
}

static scxml_adapter_status event_send(
    void *self,
    const scxml_send_request *request,
    cflow_statechart_effect_ticket *ticket,
    const char **error) {
    fixture_state *state = (fixture_state *)self;
    if (!state->accept_send) {
        if (error != NULL) *error = "component-event";
        return SCXML_ADAPTER_ERROR_EXECUTION;
    }
    if (request == NULL || ticket == NULL || error == NULL ||
        request->event == NULL || request->event_size != 4u ||
        memcmp(request->event, "ping", 4u) != 0 ||
        request->target == NULL || request->target_size != 4u ||
        memcmp(request->target, "peer", 4u) != 0 ||
        request->delay_ms != 0u)
        return SCXML_ADAPTER_INVALID_CONTRACT;
    if (state->event_reserved) return SCXML_ADAPTER_FULL;
    ++state->event_prepare_count;
    state->event_reserved = true;
    *ticket = (cflow_statechart_effect_ticket){
        event_commit, event_discard, state};
    *error = NULL;
    return SCXML_ADAPTER_ACCEPTED;
}

static scxml_adapter_status event_cancel(
    void *self,
    const scxml_cancel_request *request,
    cflow_statechart_effect_ticket *ticket,
    const char **error) {
    (void)self;
    (void)request;
    (void)ticket;
    if (error != NULL) *error = "component-event";
    return SCXML_ADAPTER_ERROR_EXECUTION;
}

static void event_close(void *self) {
    fixture_state *state = (fixture_state *)self;
    if (state != NULL) ++state->event_close_count;
}

static bool event_quiescent(void *self) {
    const fixture_state *state = (const fixture_state *)self;
    return state != NULL && !state->event_reserved;
}

static scxml_adapter_status invoke_start(
    void *self,
    const scxml_invoke_start_request *request,
    cflow_statechart_effect_ticket *ticket,
    const char **error) {
    (void)self;
    (void)request;
    (void)ticket;
    if (error != NULL) *error = "component-invoke";
    return SCXML_ADAPTER_ERROR_EXECUTION;
}

static scxml_adapter_status invoke_cancel(
    void *self,
    const scxml_invoke_cancel_request *request,
    cflow_statechart_effect_ticket *ticket,
    const char **error) {
    (void)self;
    (void)request;
    (void)ticket;
    if (error != NULL) *error = "component-invoke";
    return SCXML_ADAPTER_ERROR_EXECUTION;
}

static scxml_adapter_status invoke_forward(
    void *self,
    const scxml_invoke_forward_request *request,
    cflow_statechart_effect_ticket *ticket,
    const char **error) {
    (void)self;
    (void)request;
    (void)ticket;
    if (error != NULL) *error = "component-invoke";
    return SCXML_ADAPTER_ERROR_EXECUTION;
}

static void invoke_close(void *self) {
    fixture_state *state = (fixture_state *)self;
    if (state != NULL) ++state->invoke_close_count;
}

static bool invoke_quiescent(void *self) {
    return self != NULL;
}

static const scxml_event_io_provider_vtable event_vtable = {
    .implementation = "component_event",
    .capabilities = SCXML_EVENT_IO_CAP_SEND |
                    SCXML_EVENT_IO_CAP_DELAYED_SEND |
                    SCXML_EVENT_IO_CAP_CANCEL,
    .prepare_send = event_send,
    .prepare_cancel = event_cancel,
    .close = event_close,
    .is_quiescent = event_quiescent
};

static const scxml_invoke_provider_vtable invoke_vtable = {
    .implementation = "component_invoke",
    .capabilities = SCXML_INVOKE_CAP_START |
                    SCXML_INVOKE_CAP_CANCEL |
                    SCXML_INVOKE_CAP_FORWARD,
    .prepare_start = invoke_start,
    .prepare_cancel = invoke_cancel,
    .prepare_forward = invoke_forward,
    .close = invoke_close,
    .is_quiescent = invoke_quiescent
};

static scxml_resource_status data_open(
    void *self, const char *uri, size_t uri_size, size_t max_bytes,
    scxml_data_resource_v2 *out) {
    fixture_state *state = (fixture_state *)self;
    if (uri_size != sizeof("mem:count") - 1u ||
        memcmp(uri, "mem:count", uri_size) != 0 || state->data_active)
        return SCXML_RESOURCE_FAILED;
    if (!state->data_ignore_limit && state->data_size > max_bytes)
        return SCXML_RESOURCE_LIMIT_EXCEEDED;
    ++state->data_open_count;
    state->data_active = true;
    *out = (scxml_data_resource_v2){
        .data = state->data, .size = state->data_size,
        .format = state->data_format, .lease = state
    };
    return SCXML_RESOURCE_OK;
}

static void data_close(void *self, scxml_data_resource_v2 *resource) {
    fixture_state *state = (fixture_state *)self;
    if (resource->lease == state && state->data_active) {
        state->data_active = false;
        ++state->data_close_count;
    }
    *resource = (scxml_data_resource_v2){0};
}

static const scxml_data_resource_provider_vtable data_vtable = {
    .implementation = "component_data",
    .capabilities = 0u,
    .open = data_open,
    .close = data_close
};

Struct(component_data_state, (int, count));

static const cmeta_type_traits component_data_traits = {
    .flags = CMETA_TRAIT_TRIVIAL_COPY | CMETA_TRAIT_TRIVIAL_DESTROY
};

static const cmeta_type_desc component_data_type = {
    .name = "component_data_state",
    .size = sizeof(component_data_state),
    .align = _Alignof(component_data_state),
    .kind = CMETA_T_OBJECT,
    .traits = &component_data_traits
};

static const cmeta_data_field_desc component_data_fields[] = {
    {"test.scxml.component.data.count", "count",
     offsetof(component_data_state, count), &cmeta_data_int}
};

static const cmeta_data_struct_shape component_data_shape = {
    .layout = StructMeta(component_data_state),
    .fields = component_data_fields,
    .field_count = 1u
};

static const cmeta_data_desc component_data_desc = {
    .struct_size = sizeof(cmeta_data_desc),
    .abi_version = CMETA_DATA_DESC_ABI_VERSION,
    .stable_id = "test.scxml.component.data.schema",
    .display_name = "Component data resource state",
    .kind = CMETA_DATA_STRUCT,
    .storage_type = &component_data_type,
    .shape = &component_data_shape
};

static cmeta_status fixture_project(
    void *context,
    const cmeta_object_ref *object,
    const cmeta_interface_desc *expected,
    cmeta_interface_projection *out) {
    fixture_state *state = (fixture_state *)context;
    if (state == NULL || object == NULL || out == NULL)
        return CMETA_INVALID_ARGUMENT;

    if (cmeta_interface_desc_equal(
            expected, scxml_event_io_provider_interface())) {
        out->size = sizeof(*out);
        out->interface = scxml_event_io_provider_interface();
        out->self = state;
        out->dispatch = &event_vtable;
        return CMETA_OK;
    }

    if (cmeta_interface_desc_equal(
            expected, scxml_invoke_provider_interface())) {
        out->size = sizeof(*out);
        out->interface = scxml_invoke_provider_interface();
        out->self = state;
        out->dispatch = &invoke_vtable;
        return CMETA_OK;
    }

    if (cmeta_interface_desc_equal(
            expected, scxml_data_resource_provider_interface())) {
        out->size = sizeof(*out);
        out->interface = scxml_data_resource_provider_interface();
        out->self = state;
        out->dispatch = &data_vtable;
        return CMETA_OK;
    }

    return CMETA_TRAIT_MISSING;
}

static cmeta_status SALTS_CONFIGURATOR_CALL fixture_create(
    void *provider_context,
    const cmeta_data_desc *config_data,
    const void *config_value,
    const salts_configurator_dependency *dependencies,
    size_t dependency_count,
    cmeta_object_ref *out_instance) {
    fixture_state *state = (fixture_state *)provider_context;
    (void)dependencies;
    if (state == NULL || config_data != NULL || config_value != NULL ||
        dependency_count != 0u || out_instance == NULL)
        return CMETA_INVALID_ARGUMENT;
    return cmeta_object_borrow(
        out_instance, &state->anchor, &cmeta_data_int, NULL);
}

static void fixture_init(fixture_state *state, int anchor) {
    memset(state, 0, sizeof(*state));
    state->anchor = anchor;
    state->data = "7";
    state->data_size = 1u;
    state->data_format = DATA_BIND_FORMAT_JSON;
    state->interfaces =
        (cmeta_object_interface_provider){
            sizeof(cmeta_object_interface_provider),
            state,
            fixture_project};
    state->binding =
        (salts_configurator_provider_binding){
            sizeof(salts_configurator_provider_binding),
            SALTS_CONFIGURATOR_PROVIDER_BINDING_ABI_VERSION,
            cmeta_component_meta(ScxmlComponentFixture),
            state,
            &state->interfaces,
            fixture_create,
            NULL,
            NULL};
    state->deployment =
        (salts_configurator_deployment){
            &state->binding,
            NULL,
            NULL};
}

static int generation_build(
    generation_fixture *fixture,
    fixture_state *state,
    uint64_t generation_id) {
    const salts_service_host_generation_storage storage = {
        fixture->deployments, 1u,
        fixture->instances, 1u,
        fixture->dependencies, 1u,
        fixture->activation_order, 1u,
        fixture->modules, 1u};

    memset(fixture, 0, sizeof(*fixture));
    fixture->deployments[0] = state->deployment;

    return salts_service_host_generation_build(
        &fixture->generation,
        generation_id,
        NULL,
        &storage,
        fixture->deployments, 1u,
        NULL, 0u,
        NULL, 0u);
}

spec("TurboSCXML Component provider scope") {
    it("publishes fully reflected borrowed native Provider contracts") {
        check_true(cmeta_interface_borrowed_service_abi_valid(scxml_event_io_provider_interface()));
        check_true(cmeta_interface_borrowed_service_abi_valid(scxml_invoke_provider_interface()));
        check_true(cmeta_interface_borrowed_service_abi_valid(scxml_data_resource_provider_interface()));
        check_true(cmeta_interface_borrowed_service_abi_valid(scxml_text_resource_provider_interface()));
    }

    it("pins canonical DataBind resource leases and loads a real CMeta Session") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0' "
            "datamodel='cmeta' binding='early' initial='active'>"
            "<datamodel><data id='count' src='mem:count'/></datamodel>"
            "<state id='active'><transition cond='count == 7' target='done'/>"
            "<transition target='failed'/></state>"
            "<final id='done'/><state id='failed'/></scxml>";
        fixture_state state;
        generation_fixture generation = {0};
        salts_service_host_runtime runtime = {0};
        salts_service_host_generation *previous = NULL;
        scxml_component_scope scope = {0};
        scxml_component_data_resource_provider binding = {0};
        const scxml_data_resource_adapter_v2 *adapter;
        void *user;
        scxml_data_resource_v2 lease = {0}, rejected = {0};
        scxml_program program = {0};
        scxml_diagnostic diagnostic = {0};
        scxml_session session = {0};
        cflow_executor executor = {0};
        cflow_statechart_instance_stats stats = {0};
        const component_data_state initial = {0};
        scxml_cmeta_compile_options_v4 compile_options =
            scxml_cmeta_default_compile_options_v4(&component_data_desc);
        const scxml_session_config config = {
            .program = &program, .executor = &executor,
            .external_event_capacity = 1u, .internal_event_capacity = 1u,
            .completion_capacity = 1u, .microstep_limit = 16u
        };
        scxml_cmeta_session_options_v5 options = {
            .abi_version = SCXML_CMETA_SESSION_OPTIONS_ABI_V5,
            .struct_size = sizeof(options),
            .initial_state = &initial,
            .data_bind_workspace_bytes = 16384u,
            .max_data_depth = 8u, .max_data_items = 64u,
            .max_data_owned_bytes = 4096u,
            .max_data_buffer_bytes = 1024u,
            .max_data_resource_bytes = 1024u
        };

        fixture_init(&state, 7);
        check_equal(generation_build(&generation, &state, UINT64_C(73)),
                    SALTS_SERVICE_HOST_OK);
        check_equal(salts_service_host_runtime_init(&runtime), SALTS_SERVICE_HOST_OK);
        check_equal(salts_service_host_runtime_publish(
            &runtime, &generation.generation, &previous), SALTS_SERVICE_HOST_OK);
        check_equal(scxml_component_scope_acquire(&scope, &runtime), SCXML_COMPONENT_OK);
        check_equal(scxml_component_data_resource_provider_bind(
            &binding, &scope, SCXML_COMPONENT_FIXTURE_ID, UINT64_C(1)),
            SCXML_COMPONENT_CAPABILITY_MISMATCH);
        check_equal(scope.binding_count, (size_t)0u);
        check_equal(scxml_component_data_resource_provider_bind(
            &binding, &scope, SCXML_COMPONENT_FIXTURE_ID, UINT64_C(0)),
            SCXML_COMPONENT_OK);
        check_equal(scope.binding_count, (size_t)1u);
        adapter = scxml_component_data_resource_provider_adapter(&binding);
        user = scxml_component_data_resource_provider_user(&binding);
        check_not_null(adapter);
        check_true(user == &binding);
        check_equal(scxml_component_scope_release(&scope), SCXML_COMPONENT_BUSY);

        /* Even a misbehaving provider's accepted oversized lease is settled. */
        state.data_ignore_limit = true;
        check_equal(adapter->open(user, "mem:count", 9u, 0u, &rejected),
                    SCXML_RESOURCE_LIMIT_EXCEEDED);
        check_null(rejected.lease);
        check_equal(state.data_open_count, (size_t)1u);
        check_equal(state.data_close_count, (size_t)1u);
        check_false(binding.active);
        state.data_ignore_limit = false;
        state.data = NULL;
        check_equal(adapter->open(user, "mem:count", 9u, 1u, &rejected),
                    SCXML_RESOURCE_INVALID_DATA);
        check_null(rejected.lease);
        check_equal(state.data_close_count, (size_t)2u);
        state.data = "7";

        check_equal(adapter->open(user, "mem:count", 9u, 1u, &lease),
                    SCXML_RESOURCE_OK);
        check_true(lease.lease == &binding);
        check_equal(lease.format, DATA_BIND_FORMAT_JSON);
        check_equal(lease.size, (size_t)1u);
        check_equal(adapter->open(user, "mem:count", 9u, 1u, &rejected),
                    SCXML_RESOURCE_FAILED);
        check_null(rejected.lease);
        check_equal(state.data_open_count, (size_t)3u);
        check_equal(scxml_component_data_resource_provider_destroy(&binding),
                    SCXML_COMPONENT_BUSY);
        adapter->close(user, &lease);
        adapter->close(user, &lease);
        check_equal(state.data_close_count, (size_t)3u);
        check_false(binding.active);

        compile_options.max_data_depth = 8u;
        compile_options.max_data_items = 64u;
        check_equal(scxml_compile_cmeta_v4(
            &program, source, sizeof(source) - 1u, NULL,
            &compile_options, &diagnostic), SCXML_OK);
        check_true(cflow_executor_serial_init(&executor));
        options.data_resources = adapter;
        options.data_resource_user = user;
        check_equal(scxml_session_init_cmeta_v5(&session, &config, &options),
                    CFLOW_STATECHART_INSTANCE_OK);
        check_true(cflow_executor_wait_idle(&executor));
        check_true(scxml_session_get_stats(&session, &stats));
        check_true(stats.done);
        check_false(stats.errored);
        check_equal(state.data_open_count, (size_t)4u);
        check_equal(state.data_close_count, (size_t)4u);
        check_false(state.data_active);
        check_equal(scxml_session_destroy(&session), CFLOW_STATECHART_INSTANCE_OK);
        cflow_executor_destroy(&executor);
        scxml_program_destroy(&program);

        check_equal(salts_service_host_runtime_close(&runtime, &previous),
                    SALTS_SERVICE_HOST_OK);
        check_equal(salts_service_host_generation_drain(&runtime, &generation.generation),
                    SALTS_SERVICE_HOST_BUSY);
        check_equal(scxml_component_data_resource_provider_destroy(&binding),
                    SCXML_COMPONENT_OK);
        check_null(scxml_component_data_resource_provider_adapter(&binding));
        check_equal(scope.binding_count, (size_t)0u);
        check_equal(scxml_component_scope_release(&scope), SCXML_COMPONENT_OK);
        check_equal(salts_service_host_generation_drain(&runtime, &generation.generation),
                    SALTS_SERVICE_HOST_OK);
        check_equal(salts_service_host_runtime_destroy(&runtime), SALTS_SERVICE_HOST_OK);
    }

    it("pins Event I/O and Invoke providers to one Component generation") {
        fixture_state state1;
        fixture_state state2;
        generation_fixture g1 = {0};
        generation_fixture g2 = {0};
        salts_service_host_runtime runtime = {0};
        salts_service_host_generation *previous = NULL;
        scxml_component_scope scope1 = {0};
        scxml_component_scope scope2 = {0};
        scxml_component_event_io_provider event1 = {0};
        scxml_component_invoke_provider invoke1 = {0};
        scxml_component_event_io_provider event2 = {0};
        const scxml_event_io_adapter *event_adapter;
        const scxml_invoke_adapter *invoke_adapter;
        scxml_send_request send = {0};
        scxml_invoke_start_request start = {0};
        cflow_statechart_effect_ticket ticket = {0};
        const char *error = NULL;

        fixture_init(&state1, 1);
        fixture_init(&state2, 2);

        check_equal(generation_build(&g1, &state1, UINT64_C(11)),
                    SALTS_SERVICE_HOST_OK);
        check_equal(generation_build(&g2, &state2, UINT64_C(12)),
                    SALTS_SERVICE_HOST_OK);
        check_equal(salts_service_host_runtime_init(&runtime),
                    SALTS_SERVICE_HOST_OK);

        check_equal(salts_service_host_runtime_publish(
                        &runtime, &g1.generation, &previous),
                    SALTS_SERVICE_HOST_OK);
        check_null(previous);

        check_equal(scxml_component_scope_acquire(&scope1, &runtime),
                    SCXML_COMPONENT_OK);
        check_equal(scxml_component_scope_generation_id(&scope1),
                    UINT64_C(11));

        check_equal(scxml_component_event_io_provider_bind(
                        &event1, &scope1, SCXML_COMPONENT_FIXTURE_ID,
                        SCXML_EVENT_IO_CAP_SEND),
                    SCXML_COMPONENT_OK);
        check_equal(scxml_component_invoke_provider_bind(
                        &invoke1, &scope1, SCXML_COMPONENT_FIXTURE_ID,
                        SCXML_INVOKE_CAP_START | SCXML_INVOKE_CAP_CANCEL),
                    SCXML_COMPONENT_OK);

        check_equal(scxml_component_scope_release(&scope1),
                    SCXML_COMPONENT_BUSY);

        event_adapter =
            scxml_component_event_io_provider_adapter(&event1);
        invoke_adapter =
            scxml_component_invoke_provider_adapter(&invoke1);
        check_not_null(event_adapter);
        check_not_null(invoke_adapter);
        check_equal(event_adapter->prepare_send(
                        scxml_component_event_io_provider_user(&event1),
                        &send, &ticket, &error),
                    SCXML_ADAPTER_ERROR_EXECUTION);
        check_equal(invoke_adapter->prepare_start(
                        scxml_component_invoke_provider_user(&invoke1),
                        &start, &ticket, &error),
                    SCXML_ADAPTER_ERROR_EXECUTION);

        check_equal(salts_service_host_runtime_publish(
                        &runtime, &g2.generation, &previous),
                    SALTS_SERVICE_HOST_OK);
        check_true(previous == &g1.generation);

        check_equal(scxml_component_scope_acquire(&scope2, &runtime),
                    SCXML_COMPONENT_OK);
        check_equal(scxml_component_scope_generation_id(&scope2),
                    UINT64_C(12));
        check_equal(scxml_component_event_io_provider_bind(
                        &event2, &scope2, SCXML_COMPONENT_FIXTURE_ID,
                        SCXML_EVENT_IO_CAP_SEND),
                    SCXML_COMPONENT_OK);

        /* Existing provider/session-facing handles remain pinned to g1. */
        check_equal(scxml_component_scope_generation_id(&scope1),
                    UINT64_C(11));
        check_equal(salts_service_host_generation_drain(
                        &runtime, &g1.generation),
                    SALTS_SERVICE_HOST_BUSY);

        event_adapter->close(
            scxml_component_event_io_provider_user(&event1));
        invoke_adapter->close(
            scxml_component_invoke_provider_user(&invoke1));
        check_equal(state1.event_close_count, (size_t)1u);
        check_equal(state1.invoke_close_count, (size_t)1u);

        check_equal(scxml_component_invoke_provider_destroy(&invoke1),
                    SCXML_COMPONENT_OK);
        check_equal(scxml_component_event_io_provider_destroy(&event1),
                    SCXML_COMPONENT_OK);
        check_equal(scxml_component_scope_release(&scope1),
                    SCXML_COMPONENT_OK);
        check_equal(salts_service_host_generation_drain(
                        &runtime, &g1.generation),
                    SALTS_SERVICE_HOST_OK);

        event_adapter =
            scxml_component_event_io_provider_adapter(&event2);
        check_not_null(event_adapter);
        event_adapter->close(
            scxml_component_event_io_provider_user(&event2));
        check_equal(scxml_component_event_io_provider_destroy(&event2),
                    SCXML_COMPONENT_OK);
        check_equal(scxml_component_scope_release(&scope2),
                    SCXML_COMPONENT_OK);

        check_equal(salts_service_host_runtime_close(
                        &runtime, &previous),
                    SALTS_SERVICE_HOST_OK);
        check_true(previous == &g2.generation);
        check_equal(salts_service_host_generation_drain(
                        &runtime, &g2.generation),
                    SALTS_SERVICE_HOST_OK);
        check_equal(salts_service_host_runtime_destroy(&runtime),
                    SALTS_SERVICE_HOST_OK);
    }

    it("admits a static Component through exact native FunctionAbi before invoking a provider") {
        fixture_state state;
        generation_fixture generation = {0};
        salts_service_host_runtime runtime = {0};
        salts_service_host_generation *previous = NULL;
        scxml_component_scope scope = {0};
        scxml_component_event_io_provider provider = {0}, denied = {0};
        const scxml_event_io_adapter *adapter;
        scxml_intercept_probe intercept = {0};
        scxml_send_request request = {.event = "probe", .event_size = 5u};
        cflow_statechart_effect_ticket ticket = {0};
        const char *error = NULL;
        const cmeta_function_abi_desc *abi =
            &scxml_intercept_target_contract__function_abi_meta;
        cmeta_function_abi_desc wrong = *abi;
        cmeta_abi_carrier carriers[3] = {
            CMETA_ABI_OBJECT_POINTER, CMETA_ABI_OBJECT_POINTER,
            CMETA_ABI_UNSPECIFIED
        };

        fixture_init(&state, 10);
        check_equal(generation_build(&generation, &state, UINT64_C(51)),
                    SALTS_SERVICE_HOST_OK);
        check_equal(salts_service_host_runtime_init(&runtime),
                    SALTS_SERVICE_HOST_OK);
        check_equal(salts_service_host_runtime_publish(
            &runtime, &generation.generation, &previous),
            SALTS_SERVICE_HOST_OK);
        check_equal(scxml_component_scope_acquire(
            &scope, &runtime), SCXML_COMPONENT_OK);

        /* Wrong interface ID and impossible capabilities are rejected before
           binding or Session publication; no hidden Plugin lease is taken. */
        check_equal(scxml_component_event_io_provider_bind(
            &denied, &scope, "NoSuchComponent", SCXML_EVENT_IO_CAP_SEND),
            SCXML_COMPONENT_UNAVAILABLE);
        check_equal(scxml_component_event_io_provider_bind(
            &denied, &scope, SCXML_COMPONENT_FIXTURE_ID, UINT64_C(1) << 60),
            SCXML_COMPONENT_CAPABILITY_MISMATCH);
        check_equal(scope.binding_count, (size_t)0u);
        check_false(denied.live);

        check_equal(scxml_component_event_io_provider_bind(
            &provider, &scope, SCXML_COMPONENT_FIXTURE_ID,
            SCXML_EVENT_IO_CAP_SEND), SCXML_COMPONENT_OK);
        adapter = scxml_component_event_io_provider_adapter(&provider);
        check_not_null(adapter);
        check_equal(scxml_intercept_probe_init(
            &intercept, adapter,
            scxml_component_event_io_provider_user(&provider)), CMETA_OK);
        check_true(cmeta_function_abi_desc_valid(abi));
        wrong.param_carriers = carriers;
        check_equal(scxml_test_send_intercept_admit(
            &intercept.chain, &intercept, scxml_intercept_target,
            intercept.hooks, 2u, abi, &wrong), CMETA_TYPE_MISMATCH);
        check_true(intercept.chain.target == scxml_intercept_target);

        /* Before -> before -> target error -> reverse on_error;
           this static provider deliberately returns ERROR_EXECUTION. */
        check_equal(scxml_intercept_prepare_send(
            &intercept, &request, &ticket, &error),
            SCXML_ADAPTER_ERROR_EXECUTION);
        check_equal(error, "component-event");
        check_null(ticket.commit);
        check_null(ticket.discard);
        check_equal(intercept.target_calls, 1u);
        check_equal(intercept.trace_count, (size_t)5u);
        check_equal(intercept.trace[0], 11u);
        check_equal(intercept.trace[1], 12u);
        check_equal(intercept.trace[2], 9u);
        check_equal(intercept.trace[3], 32u);
        check_equal(intercept.trace[4], 31u);

        /* Short circuit and failing before cannot call provider or invent
           ACCEPTED/ticket; Interceptor hooks have only borrowed contexts. */
        scxml_intercept_probe_reset_trace(&intercept);
        intercept.reject_stage = 2u;
        check_equal(scxml_intercept_prepare_send(
            &intercept, &request, &ticket, &error),
            SCXML_ADAPTER_ERROR_EXECUTION);
        check_null(ticket.commit);
        check_equal(intercept.target_calls, 1u);
        check_equal(intercept.trace_count, (size_t)4u);
        check_equal(intercept.trace[2], 32u);
        check_equal(intercept.trace[3], 31u);
        intercept.reject_stage = 0u;
        intercept.error_stage = 1u;
        scxml_intercept_probe_reset_trace(&intercept);
        check_equal(scxml_intercept_prepare_send(
            &intercept, &request, &ticket, &error),
            SCXML_ADAPTER_ERROR_EXECUTION);
        check_null(ticket.commit);
        check_equal(intercept.target_calls, 1u);
        check_equal(intercept.trace_count, (size_t)2u);
        check_equal(intercept.trace[0], 11u);
        check_equal(intercept.trace[1], 31u);
        check_equal(state.anchor, 10);

        adapter->close(scxml_component_event_io_provider_user(&provider));
        check_equal(scxml_component_event_io_provider_destroy(&provider),
                    SCXML_COMPONENT_OK);
        check_equal(scxml_component_scope_release(&scope),
                    SCXML_COMPONENT_OK);
        check_equal(salts_service_host_runtime_close(
            &runtime, &previous), SALTS_SERVICE_HOST_OK);
        check_equal(salts_service_host_generation_drain(
            &runtime, &generation.generation), SALTS_SERVICE_HOST_OK);
        check_equal(salts_service_host_runtime_destroy(&runtime),
                    SALTS_SERVICE_HOST_OK);
    }

    it("settles typed intercepted Session sends on their own static generations") {
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0'>"
            "<state id='active'><transition event='go'>"
            "<send event='ping' target='peer'/></transition>"
            "<transition event='error.execution' target='done'/></state>"
            "<final id='done'/></scxml>";
        const unsigned success_trace[] = {11u, 12u, 9u, 22u, 21u};
        const unsigned error_trace[] = {11u, 12u, 9u, 32u, 31u};
        fixture_state states[2];
        generation_fixture generations[2] = {{0}, {0}};
        salts_service_host_runtime runtime = {0};
        salts_service_host_generation *previous = NULL;
        scxml_component_scope scopes[2] = {{0}, {0}};
        scxml_component_event_io_provider providers[2] = {{0}, {0}};
        scxml_intercept_probe intercepts[2] = {{0}, {0}};
        scxml_program program = {0};
        scxml_diagnostic diagnostic = {0};
        scxml_session sessions[2] = {{0}, {0}};
        cflow_executor executors[2] = {{0}, {0}};
        cflow_event_view go = {0};
        cflow_statechart_instance_stats stats = {0};
        const scxml_event_io_adapter adapter = {
            .abi_version = SCXML_ADAPTER_ABI,
            .struct_size = sizeof(scxml_event_io_adapter),
            .capabilities = SCXML_EVENT_IO_CAP_SEND,
            .prepare_send = scxml_intercept_session_send,
            .close = scxml_intercept_session_close,
            .is_quiescent = scxml_intercept_session_quiescent
        };

        check_equal(scxml_compile(&program, source, sizeof(source) - 1u,
            NULL, &diagnostic), SCXML_OK);
        check_true(scxml_program_event(&program, "go", 2u, &go));
        for (size_t i = 0u; i < 2u; ++i) {
            fixture_init(&states[i], (int)i);
            states[i].accept_send = true;
            check_equal(generation_build(
                &generations[i], &states[i], UINT64_C(91) + (uint64_t)i),
                SALTS_SERVICE_HOST_OK);
        }
        check_equal(salts_service_host_runtime_init(&runtime), SALTS_SERVICE_HOST_OK);
        for (size_t i = 0u; i < 2u; ++i) {
            const scxml_session_config config = {
                .program = &program,
                .executor = &executors[i],
                .external_event_capacity = 2u,
                .internal_event_capacity = 2u,
                .completion_capacity = 2u,
                .microstep_limit = 16u,
                .effect_capacity = 2u,
                .adapter_internal_event_capacity = 2u,
                .event_io = &adapter,
                .adapter_user = &intercepts[i]
            };
            check_equal(salts_service_host_runtime_publish(
                &runtime, &generations[i].generation, &previous),
                SALTS_SERVICE_HOST_OK);
            if (i == 1u) {
                check_true(previous == &generations[0].generation);
                check_equal(salts_service_host_generation_drain(
                    &runtime, &generations[0].generation), SALTS_SERVICE_HOST_BUSY);
                check_equal(scxml_component_scope_release(&scopes[0]),
                    SCXML_COMPONENT_BUSY);
            }
            check_equal(scxml_component_scope_acquire(&scopes[i], &runtime),
                SCXML_COMPONENT_OK);
            check_equal(scxml_component_event_io_provider_bind(
                &providers[i], &scopes[i], SCXML_COMPONENT_FIXTURE_ID,
                SCXML_EVENT_IO_CAP_SEND), SCXML_COMPONENT_OK);
            check_equal(scxml_intercept_probe_init(&intercepts[i],
                scxml_component_event_io_provider_adapter(&providers[i]),
                scxml_component_event_io_provider_user(&providers[i])), CMETA_OK);
            check_true(cflow_executor_serial_init(&executors[i]));
            check_equal(scxml_session_init(&sessions[i], &config),
                CFLOW_STATECHART_INSTANCE_OK);
            check_true(cflow_executor_wait_idle(&executors[i]));
            check_equal(scxml_session_try_send(&sessions[i], &go), CFLOW_MAILBOX_OK);
            check_true(cflow_executor_wait_idle(&executors[i]));
            check_equal(intercepts[i].target_calls, 1u);
            check_equal(intercepts[i].trace_count, (size_t)5u);
            check_equal(memcmp(intercepts[i].trace, success_trace,
                sizeof(success_trace)), 0);
            check_equal(states[i].event_prepare_count, (size_t)1u);
            check_equal(states[i].event_commit_count, (size_t)1u);
            check_equal(states[i].event_discard_count, (size_t)0u);
            check_false(states[i].event_reserved);
        }

        /* Fail after the old provider genuinely reserves a ticket.
           Its Session consumes error.execution; no effect is published. */
        scxml_intercept_probe_reset_trace(&intercepts[0]);
        intercepts[0].fail_after_provider = true;
        check_equal(scxml_session_try_send(&sessions[0], &go), CFLOW_MAILBOX_OK);
        check_true(cflow_executor_wait_idle(&executors[0]));
        check_true(scxml_session_get_stats(&sessions[0], &stats));
        check_true(stats.done);
        check_false(stats.errored);
        check_equal(intercepts[0].target_calls, 2u);
        check_equal(intercepts[0].discarded_on_failure, 1u);
        check_equal(intercepts[0].trace_count, (size_t)5u);
        check_equal(memcmp(intercepts[0].trace, error_trace, sizeof(error_trace)), 0);
        check_equal(states[0].event_prepare_count, (size_t)2u);
        check_equal(states[0].event_commit_count, (size_t)1u);
        check_equal(states[0].event_discard_count, (size_t)1u);
        check_false(states[0].event_reserved);
        check_equal(states[1].event_prepare_count, (size_t)1u);
        check_equal(states[1].event_discard_count, (size_t)0u);

        check_equal(scxml_session_destroy(&sessions[0]), CFLOW_STATECHART_INSTANCE_OK);
        check_equal(states[0].event_close_count, (size_t)1u);
        cflow_executor_destroy(&executors[0]);
        check_equal(scxml_component_event_io_provider_destroy(&providers[0]),
            SCXML_COMPONENT_OK);
        check_equal(scxml_component_scope_release(&scopes[0]), SCXML_COMPONENT_OK);
        check_equal(salts_service_host_generation_drain(
            &runtime, &generations[0].generation), SALTS_SERVICE_HOST_OK);

        /* The new Session still owns its original static provider after drain. */
        scxml_intercept_probe_reset_trace(&intercepts[1]);
        check_equal(scxml_session_try_send(&sessions[1], &go), CFLOW_MAILBOX_OK);
        check_true(cflow_executor_wait_idle(&executors[1]));
        check_true(scxml_session_get_stats(&sessions[1], &stats));
        check_false(stats.done);
        check_false(stats.errored);
        check_equal(intercepts[1].target_calls, 2u);
        check_equal(intercepts[1].trace_count, (size_t)5u);
        check_equal(memcmp(intercepts[1].trace, success_trace,
            sizeof(success_trace)), 0);
        check_equal(states[1].event_prepare_count, (size_t)2u);
        check_equal(states[1].event_commit_count, (size_t)2u);
        check_equal(states[1].event_discard_count, (size_t)0u);
        check_equal(states[0].event_prepare_count, (size_t)2u);
        check_equal(states[0].event_invalid_settlement_count, (size_t)0u);
        check_equal(states[1].event_invalid_settlement_count, (size_t)0u);
        check_false(states[1].event_reserved);

        check_equal(scxml_session_destroy(&sessions[1]), CFLOW_STATECHART_INSTANCE_OK);
        check_equal(states[1].event_close_count, (size_t)1u);
        cflow_executor_destroy(&executors[1]);
        scxml_program_destroy(&program);
        check_equal(scxml_component_event_io_provider_destroy(&providers[1]),
            SCXML_COMPONENT_OK);
        check_equal(scxml_component_scope_release(&scopes[1]), SCXML_COMPONENT_OK);
        check_equal(salts_service_host_runtime_close(&runtime, &previous),
            SALTS_SERVICE_HOST_OK);
        check_equal(salts_service_host_generation_drain(
            &runtime, &generations[1].generation), SALTS_SERVICE_HOST_OK);
        check_equal(runtime.attached_generations, (size_t)0u);
        check_equal(runtime.active_scopes, (size_t)0u);
        check_equal(salts_service_host_runtime_destroy(&runtime), SALTS_SERVICE_HOST_OK);
    }

    it("rejects provider capability mismatch without retaining a binding") {
        fixture_state state;
        generation_fixture generation = {0};
        salts_service_host_runtime runtime = {0};
        salts_service_host_generation *previous = NULL;
        scxml_component_scope scope = {0};
        scxml_component_event_io_provider event = {0};

        fixture_init(&state, 3);
        check_equal(generation_build(
                        &generation, &state, UINT64_C(21)),
                    SALTS_SERVICE_HOST_OK);
        check_equal(salts_service_host_runtime_init(&runtime),
                    SALTS_SERVICE_HOST_OK);
        check_equal(salts_service_host_runtime_publish(
                        &runtime, &generation.generation, &previous),
                    SALTS_SERVICE_HOST_OK);
        check_equal(scxml_component_scope_acquire(&scope, &runtime),
                    SCXML_COMPONENT_OK);

        check_equal(scxml_component_event_io_provider_bind(
                        &event, &scope, SCXML_COMPONENT_FIXTURE_ID,
                        UINT64_C(1) << 60),
                    SCXML_COMPONENT_CAPABILITY_MISMATCH);
        check_null(scxml_component_event_io_provider_adapter(&event));
        check_equal(scope.binding_count, (size_t)0u);

        check_equal(scxml_component_scope_release(&scope),
                    SCXML_COMPONENT_OK);
        check_equal(salts_service_host_runtime_close(
                        &runtime, &previous),
                    SALTS_SERVICE_HOST_OK);
        check_equal(salts_service_host_generation_drain(
                        &runtime, &generation.generation),
                    SALTS_SERVICE_HOST_OK);
        check_equal(salts_service_host_runtime_destroy(&runtime),
                    SALTS_SERVICE_HOST_OK);
    }
}
