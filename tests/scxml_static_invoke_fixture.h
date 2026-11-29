#ifndef SCXML_STATIC_INVOKE_FIXTURE_H
#define SCXML_STATIC_INVOKE_FIXTURE_H

#include <scxml/component.h>
#include <cmeta/cmeta.h>
#include <cflow/executor.h>
#include <stdatomic.h>
#include <core/clock.h>
#include <threads/threads.h>

#define FENCE_COMPONENT_ID "FenceInvokeComponent"
cmeta_component(FenceInvokeComponent, cmeta_provides(scxml_invoke_provider));

/* The fixture owns no transport or executor besides the existing Session and
 * native owner. Language tokens and native request identities are distinct. */
/* Test-only bounded rendezvous in the cancellation prepare callback.
 * The owner never waits for this gate in production. */
typedef struct fence_cancel_gate {
    atomic_bool entered;
    atomic_bool release;
    atomic_bool exited;
} fence_cancel_gate;

typedef struct fence_invoke {
    scxml_session session;
    cflow_executor executor;
    uint64_t token;
    size_t starts;
    size_t cancels;
    size_t unexpected_forwards;
    size_t discards;
    size_t closes;
    atomic_bool native_pending;
    atomic_bool closed;
    fence_cancel_gate *cancel_gate;
    int anchor;
    cmeta_object_interface_provider interfaces;
    salts_configurator_provider_binding binding;
    salts_configurator_deployment deployment;
} fence_invoke;

typedef struct fence_component {
    fence_invoke invoke;
    salts_service_host_generation generation;
    salts_configurator_deployment deployments[1];
    salts_configurator_instance instances[1];
    salts_configurator_dependency dependencies[1];
    size_t activation_order[1];
    salts_service_host_module modules[1];
    scxml_component_scope scope;
    scxml_component_invoke_provider provider;
} fence_component;

static void fence_invoke_start_commit(void *user) {
    ++((fence_invoke *)user)->starts;
}

static void fence_invoke_cancel_commit(void *user) {
    ++((fence_invoke *)user)->cancels;
}

static void fence_invoke_discard(void *user) {
    ++((fence_invoke *)user)->discards;
}

static scxml_adapter_status fence_invoke_start(
    void *user, const scxml_invoke_start_request *request,
    cflow_statechart_effect_ticket *ticket, const char **error) {
    fence_invoke *invoke = (fence_invoke *)user;
    if (request->token == 0u || request->id_size != 3u ||
        memcmp(request->id, "job", 3u) != 0)
        return SCXML_ADAPTER_INVALID_CONTRACT;
    invoke->token = request->token;
    *ticket = (cflow_statechart_effect_ticket){
        fence_invoke_start_commit, fence_invoke_discard, invoke};
    *error = NULL;
    return SCXML_ADAPTER_ACCEPTED;
}

static scxml_adapter_status fence_invoke_cancel(
    void *user, const scxml_invoke_cancel_request *request,
    cflow_statechart_effect_ticket *ticket, const char **error) {
    fence_invoke *invoke = (fence_invoke *)user;
    if (request->token != invoke->token || request->id_size != 3u ||
        memcmp(request->id, "job", 3u) != 0)
        return SCXML_ADAPTER_INVALID_CONTRACT;
    if (invoke->cancel_gate != NULL) {
        fence_cancel_gate *gate = invoke->cancel_gate;
        const uint64_t deadline = monotonic_ms() + UINT64_C(10000);
        atomic_store_explicit(&gate->entered, true, memory_order_release);
        while (!atomic_load_explicit(&gate->release, memory_order_acquire) &&
               monotonic_ms() < deadline)
            sync_thread_yield();
        atomic_store_explicit(&gate->exited, true, memory_order_release);
        if (!atomic_load_explicit(&gate->release, memory_order_acquire)) {
            *error = "test cancel rendezvous timeout";
            return SCXML_ADAPTER_ERROR_EXECUTION;
        }
    }
    *ticket = (cflow_statechart_effect_ticket){
        fence_invoke_cancel_commit, fence_invoke_discard, invoke};
    *error = NULL;
    return SCXML_ADAPTER_ACCEPTED;
}

/* CMeta's exact reflected interface requires every declared method slot.
 * FORWARD is not advertised by this provider; calling it is a contract error,
 * never a successful no-op. */
static scxml_adapter_status fence_invoke_forward(
    void *user, const scxml_invoke_forward_request *request,
    cflow_statechart_effect_ticket *ticket, const char **error) {
    fence_invoke *invoke = (fence_invoke *)user;
    (void)request;
    ++invoke->unexpected_forwards;
    *ticket = (cflow_statechart_effect_ticket){0};
    *error = "forward capability is not admitted";
    return SCXML_ADAPTER_INVALID_CONTRACT;
}

static void fence_invoke_close(void *user) {
    fence_invoke *invoke = (fence_invoke *)user;
    ++invoke->closes;
    atomic_store_explicit(&invoke->closed, true, memory_order_release);
}

static bool fence_invoke_quiescent(void *user) {
    const fence_invoke *invoke = (const fence_invoke *)user;
    return atomic_load_explicit(&invoke->closed, memory_order_acquire) &&
        !atomic_load_explicit(&invoke->native_pending, memory_order_acquire);
}

static const scxml_invoke_provider_vtable fence_invoke_vtable = {
    .implementation = "static-fence-invoke",
    .capabilities = SCXML_INVOKE_CAP_START | SCXML_INVOKE_CAP_CANCEL,
    .prepare_start = fence_invoke_start,
    .prepare_cancel = fence_invoke_cancel,
    .prepare_forward = fence_invoke_forward,
    .close = fence_invoke_close,
    .is_quiescent = fence_invoke_quiescent
};

static cmeta_status fence_invoke_project(
    void *context, const cmeta_object_ref *object,
    const cmeta_interface_desc *expected, cmeta_interface_projection *out) {
    if (!cmeta_interface_desc_equal(expected, scxml_invoke_provider_interface()))
        return CMETA_TRAIT_MISSING;
    (void)object;
    *out = (cmeta_interface_projection){
        sizeof(*out), scxml_invoke_provider_interface(),
        context, &fence_invoke_vtable};
    return CMETA_OK;
}

static cmeta_status SALTS_CONFIGURATOR_CALL fence_invoke_create(
    void *context, const cmeta_data_desc *config_desc,
    const void *config_value, const salts_configurator_dependency *dependencies,
    size_t dependency_count, cmeta_object_ref *out) {
    fence_invoke *invoke = (fence_invoke *)context;
    (void)dependencies;
    if (config_desc != NULL || config_value != NULL || dependency_count != 0u)
        return CMETA_INVALID_ARGUMENT;
    return cmeta_object_borrow(out, &invoke->anchor, &cmeta_data_int, NULL);
}

static salts_service_host_status fence_component_build(
    fence_component *component, uint64_t generation_id) {
    fence_invoke *invoke = &component->invoke;
    const salts_service_host_generation_storage storage = {
        component->deployments, 1u, component->instances, 1u,
        component->dependencies, 1u, component->activation_order, 1u,
        component->modules, 1u};
    atomic_init(&invoke->native_pending, false);
    atomic_init(&invoke->closed, false);
    invoke->interfaces = (cmeta_object_interface_provider){
        sizeof(invoke->interfaces), invoke, fence_invoke_project};
    invoke->binding = (salts_configurator_provider_binding){
        sizeof(invoke->binding), SALTS_CONFIGURATOR_PROVIDER_BINDING_ABI_VERSION,
        cmeta_component_meta(FenceInvokeComponent), invoke, &invoke->interfaces,
        fence_invoke_create, NULL, NULL};
    invoke->deployment = (salts_configurator_deployment){
        &invoke->binding, NULL, NULL};
    component->deployments[0] = invoke->deployment;
    return salts_service_host_generation_build(
        &component->generation, generation_id, NULL, &storage,
        component->deployments, 1u, NULL, 0u, NULL, 0u);
}

static scxml_session_config fence_session_config(
    const scxml_program *program, fence_component *component) {
    return (scxml_session_config){
        .program = program, .executor = &component->invoke.executor,
        .external_event_capacity = 4u, .internal_event_capacity = 4u,
        .completion_capacity = 4u, .microstep_limit = 32u,
        .effect_capacity = 4u, .adapter_internal_event_capacity = 4u,
        .invocation_capacity = 1u,
        .invoke = scxml_component_invoke_provider_adapter(&component->provider),
        .invoke_user = scxml_component_invoke_provider_user(&component->provider)};
}

#endif /* SCXML_STATIC_INVOKE_FIXTURE_H */
