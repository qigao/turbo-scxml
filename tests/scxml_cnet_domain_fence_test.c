#include <scxml/cnet_domain_fence.h>

#ifdef SCXML_CNET_TEST_COMPONENT
#include <scxml/component.h>
#include <cmeta/cmeta.h>
#include <cflow/executor.h>
#endif
#ifdef SCXML_CNET_TEST_HOST
#include <scxml/host_router.h>
#endif

#include <cnet/cnet.h>
#include <core/clock.h>
#include <threads/threads.h>
#include <tinytest.h>

#include <stdatomic.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

enum { FENCE_TEST_TIMEOUT_MS = 5000 };

typedef struct fence_sender {
    bool connected;
    bool terminal;
    size_t completed;
    size_t accepted_bytes;
} fence_sender;

typedef struct fence_receiver {
    bool connected;
    bool terminal;
    bool failed;
    unsigned char received[16];
    size_t used;
} fence_receiver;

#ifdef SCXML_CNET_TEST_COMPONENT
#define FENCE_COMPONENT_ID "FenceInvokeComponent"
cmeta_component(FenceInvokeComponent, cmeta_provides(scxml_invoke_provider));

/* The fixture owns no transport or executor besides the existing Session and
 * CNet owner. The invocation token and the CNet operation are distinct. */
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
#endif

typedef struct fence_submit {
    scxml_cnet_domain_fence *fence;
    cnet_client *client;
    cnet_connection connection;
    const unsigned char *bytes;
    size_t size;
    bool attempt_reentry;
    int reenter_result;
    cnet_operation operation;
    cnet_send_result completion;
    size_t completion_count;
#ifdef SCXML_CNET_TEST_COMPONENT
    fence_invoke *invoke;
    cflow_mailbox_status invoke_done_status;
    size_t invoke_done_calls;
#endif
#ifdef SCXML_CNET_TEST_HOST
    scxml_host_router *router;
    scxml_host_session_ref host_target;
    int host_enqueue_status;
    size_t host_enqueue_calls;
#endif
} fence_submit;

typedef struct fence_quiescence {
    bool native_done;
    bool component_scope_released;
} fence_quiescence;

static native_io_backend_kind test_backend(void) {
#if defined(_WIN32)
    return NATIVE_IO_BACKEND_IOCP;
#elif defined(__linux__)
    return NATIVE_IO_BACKEND_EPOLL;
#else
    return NATIVE_IO_BACKEND_KQUEUE;
#endif
}

static cnet_client_config client_config(void) {
    cnet_client_config config = {0};
    config.backend = test_backend();
    config.connection_capacity = 2u;
    config.command_capacity = 8u;
    config.request_capacity = 8u;
    config.completion_batch_capacity = 8u;
    config.event_capacity = 8u;
    config.max_send_bytes = 64u;
    config.receive_buffer_bytes = 64u;
    return config;
}

static void outgoing_state(
    void *user, cnet_connection handle, cnet_connection_state state,
    const cnet_error *error) {
    fence_sender *probe = (fence_sender *)user;
    (void)handle;
    (void)error;
    if (state == CNET_CONNECTION_CONNECTED) probe->connected = true;
    if (state == CNET_CONNECTION_CLOSED ||
        state == CNET_CONNECTION_FAILED) probe->terminal = true;
}

static void outgoing_send(
    void *user, cnet_connection handle, size_t bytes) {
    fence_sender *probe = (fence_sender *)user;
    (void)handle;
    ++probe->completed;
    probe->accepted_bytes += bytes;
}

static void incoming_state(
    void *user, cnet_connection handle, cnet_connection_state state,
    const cnet_error *error) {
    fence_receiver *probe = (fence_receiver *)user;
    (void)handle;
    (void)error;
    if (state == CNET_CONNECTION_CONNECTED) probe->connected = true;
    if (state == CNET_CONNECTION_CLOSED ||
        state == CNET_CONNECTION_FAILED) probe->terminal = true;
}

static void incoming_receive(
    void *user, cnet_connection handle, const cnet_receive_view *view) {
    fence_receiver *probe = (fence_receiver *)user;
    (void)handle;
    if (view == NULL || view->kind != CNET_MESSAGE_BYTES ||
        (view->size != 0u && view->data == NULL) ||
        view->size > sizeof(probe->received) - probe->used) {
        probe->failed = true;
        return;
    }
    memcpy(probe->received + probe->used, view->data, view->size);
    probe->used += view->size;
}

static void submit_complete(void *user, const cnet_send_result *result) {
    fence_submit *submit = (fence_submit *)user;
    submit->completion = *result;
    ++submit->completion_count;
#ifdef SCXML_CNET_TEST_COMPONENT
    if (submit->invoke != NULL) {
        /* A callback is tied to this accepted operation, not to a mutable
           generation selector or the order of observer notifications. */
        if (result->status == SALTS_OK &&
            result->operation.id == submit->operation.id &&
            result->connection.slot == submit->connection.slot &&
            result->connection.generation == submit->connection.generation) {
            ++submit->invoke_done_calls;
            submit->invoke_done_status = scxml_session_report_invoke_done(
                &submit->invoke->session, submit->invoke->token);
#ifdef SCXML_CNET_TEST_HOST
            /* A transport notice has its own captured Host endpoint identity.
               Never resolve the current occupant of a recycled slot. */
            if (submit->router != NULL) {
                ++submit->host_enqueue_calls;
                submit->host_enqueue_status = scxml_host_router_enqueue(
                    submit->router, submit->host_target,
                    "native.ready", sizeof("native.ready") - 1u,
                    (const char *)submit->bytes, submit->size);
            }
#endif
        }
        atomic_store_explicit(&submit->invoke->native_pending, false,
                              memory_order_release);
    }
#endif
}

static int submit_bytes(void *user) {
    fence_submit *submit = (fence_submit *)user;
    mem_buffer_t *buffer;
    int status;
    if (submit == NULL || submit->client == NULL ||
        submit->bytes == NULL || submit->size == 0u) return SALTS_EINVAL;
    if (submit->attempt_reentry) {
        /* A publication on the same CNet owner must not interleave between
           generation verification and real CNet command admission. */
        submit->reenter_result = scxml_cnet_domain_fence_activate(
            submit->fence, UINT64_C(12));
    }
    buffer = mem_get_buffer(mem_global(), submit->size);
    if (buffer == NULL) return SALTS_ENOMEM;
    memcpy(mem_buffer_data(buffer), submit->bytes, submit->size);
    mem_set_used(buffer, submit->size);
    mem_slice_t slice = mem_slice(buffer, 0u, submit->size);
    const cnet_send_options options = {
        .segments = &slice, .segment_count = 1u,
        .complete = submit_complete, .user = submit};
    status = cnet_send(submit->client, submit->connection, &options,
                       &submit->operation, NULL);
    mem_slice_release(&slice);
    mem_buffer_release(buffer);
#ifdef SCXML_CNET_TEST_COMPONENT
    if (status == SALTS_OK && submit->invoke != NULL)
        atomic_store_explicit(&submit->invoke->native_pending, true,
                              memory_order_release);
#endif
    return status;
}

static int accept_noop(void *unused) {
    (void)unused;
    return SALTS_OK;
}

static int reject_noop(void *unused) {
    (void)unused;
    return SALTS_ENOBUFS;
}

static bool check_quiescence(void *user) {
    const fence_quiescence *q = (const fence_quiescence *)user;
    return q != NULL && q->native_done && q->component_scope_released;
}

typedef struct foreign_owner_attempt {
    scxml_cnet_domain_fence *fence;
    int status;
} foreign_owner_attempt;

static void foreign_thread(void *arg) {
    foreign_owner_attempt *ctx = (foreign_owner_attempt *)arg;
    ctx->status = scxml_cnet_domain_fence_try_submit(
        ctx->fence, UINT64_C(11), accept_noop, NULL);
}

/* Coordinate two *real* threads without reading test flags concurrently.
 * The domain remains single-owner: foreign publication must fail while an
 * admitted operation is inside the serialized owner lane. */
typedef struct concurrent_publication {
    scxml_cnet_domain_fence *fence;
    atomic_int entered;
    atomic_int finished;
    int foreign_status;
} concurrent_publication;

static int owner_admission_pause(void *user) {
    concurrent_publication *race = (concurrent_publication *)user;
    const uint64_t deadline = monotonic_ms() + FENCE_TEST_TIMEOUT_MS;
    atomic_store_explicit(&race->entered, 1, memory_order_release);
    while (atomic_load_explicit(&race->finished, memory_order_acquire) == 0 &&
           monotonic_ms() < deadline) {
        /* Controlled bounded overlap; no foreign write to fence state. */
    }
    return atomic_load_explicit(&race->finished, memory_order_acquire)
        ? SALTS_OK : SALTS_EBUSY;
}

static void foreign_publication_thread(void *arg) {
    concurrent_publication *race = (concurrent_publication *)arg;
    const uint64_t deadline = monotonic_ms() + FENCE_TEST_TIMEOUT_MS;
    while (atomic_load_explicit(&race->entered, memory_order_acquire) == 0 &&
           monotonic_ms() < deadline) {
    }
    if (atomic_load_explicit(&race->entered, memory_order_acquire))
        race->foreign_status = scxml_cnet_domain_fence_activate(
            race->fence, UINT64_C(12));
    else
        race->foreign_status = SALTS_EBUSY;
    atomic_store_explicit(&race->finished, 1, memory_order_release);
}

spec("ACE CNet domain exclusive owner and Component generation fencing") {
    it("keeps one real TCP listener across N-to-N+1 and fences every new write") {
        const cnet_client_config net_config = client_config();
        const cnet_listener_config listener_config = {
            .backend = test_backend(), .host = "127.0.0.1",
            .port = 0u, .backlog = 2u
        };
        scxml_cnet_domain_fence fence = {0};
        scxml_cnet_domain_fence_stats stats = {0};
        cnet_client sender = {0}, receiver = {0};
        cnet_listener listener = {0};
        cnet_connection outgoing = {0}, incoming = {0};
        fence_sender send_probe = {0};
        fence_receiver recv_probe = {0};
        fence_quiescence g1 = {0}, g2 = {0};
        cnet_observer sender_observer = {
            .on_state = outgoing_state, .on_send = outgoing_send,
            .user = &send_probe
        };
        cnet_observer receiver_observer = {
            .on_state = incoming_state, .on_receive = incoming_receive,
            .user = &recv_probe
        };
        fence_submit send1 = {0}, send2 = {0};
        cnet_connect_options options = {0};
        uint16_t port = 0u;
        char uri[64];
        uint64_t deadline;
        size_t events = 0u;
        int ready = 0;
        const unsigned char a[] = {'A'}, b[] = {'B'};
        const uint64_t gen1 = UINT64_C(11), gen2 = UINT64_C(12),
                       gen3 = UINT64_C(13), gen4 = UINT64_C(14);

#ifdef SCXML_CNET_TEST_COMPONENT
        static const char source[] =
            "<scxml xmlns='http://www.w3.org/2005/07/scxml' version='1.0'>"
            "<state id='worker'><invoke id='job'/>"
            "<transition event='leave' target='idle'/>"
#ifdef SCXML_CNET_TEST_HOST
            "<transition event='done.invoke.job' target='await_host'/></state>"
            "<state id='await_host'><transition event='native.ready' target='done'/></state>"
            "<state id='idle'><transition event='native.ready' target='bad'/>"
            "<transition event='done.invoke.job' target='bad'/></state>"
#else
            "<transition event='done.invoke.job' target='done'/></state>"
            "<state id='idle'><transition event='done.invoke.job' target='bad'/></state>"
#endif
            "<final id='done'/><final id='bad'/></scxml>";
        fence_component components[2] = {{0}, {0}};
        salts_service_host_runtime runtime = {0};
        salts_service_host_generation *previous = NULL;
        scxml_program program = {0};
        scxml_diagnostic diagnostic = {0};
        cflow_event_view leave = {0};
        scxml_invoke_stats invoke_stats = {0};
        cflow_statechart_instance_stats machine = {0};
#ifdef SCXML_CNET_TEST_HOST
        scxml_host_router router = {0};
        scxml_host_session_ref old_ref = {0}, new_ref = {0};
        scxml_host_router_stats host_stats = {0};
        size_t delivered = 0u;
#endif

        check_equal(scxml_compile(&program, source, sizeof(source) - 1u,
                                  NULL, &diagnostic), SCXML_OK);
        check_true(scxml_program_event(&program, "leave", 5u, &leave));
        check_equal(fence_component_build(&components[0], gen1), SALTS_SERVICE_HOST_OK);
        check_equal(fence_component_build(&components[1], gen2), SALTS_SERVICE_HOST_OK);
        check_equal(salts_service_host_runtime_init(&runtime), SALTS_SERVICE_HOST_OK);
        check_equal(salts_service_host_runtime_publish(
            &runtime, &components[0].generation, &previous), SALTS_SERVICE_HOST_OK);
        check_equal(scxml_component_scope_acquire(&components[0].scope, &runtime),
                    SCXML_COMPONENT_OK);
        check_equal(scxml_component_invoke_provider_bind(
            &components[0].provider, &components[0].scope, FENCE_COMPONENT_ID,
            SCXML_INVOKE_CAP_START | SCXML_INVOKE_CAP_CANCEL), SCXML_COMPONENT_OK);
        check_true(cflow_executor_serial_init(&components[0].invoke.executor));
        const scxml_session_config old_config = fence_session_config(&program, &components[0]);
        check_equal(scxml_session_init(&components[0].invoke.session, &old_config),
                    CFLOW_STATECHART_INSTANCE_OK);
        check_true(cflow_executor_wait_idle(&components[0].invoke.executor));
        check_equal(components[0].invoke.starts, (size_t)1u);
        check_true(components[0].invoke.token != UINT64_C(0));
#ifdef SCXML_CNET_TEST_HOST
        check_equal(scxml_host_router_init(&router,
            &(scxml_host_router_config){
                .endpoint_capacity = 1u, .event_capacity = 2u,
                .max_text_bytes = 16u}), SALTS_OK);
        check_equal(scxml_host_router_attach(&router,
            &components[0].invoke.session, &old_ref), SALTS_OK);
#endif
#endif

        check_equal(scxml_cnet_domain_fence_init(&fence), SALTS_OK);
        check_equal(scxml_cnet_domain_fence_attach(&fence, gen1), SALTS_OK);
        check_equal(scxml_cnet_domain_fence_attach(&fence, gen1), SALTS_EALREADY);
        check_true(scxml_cnet_domain_fence_get_stats(&fence, &stats));
        check_equal(stats.current_generation, gen1);
        check_equal(stats.admission_epoch, UINT64_C(1));

        check_equal(cnet_client_init(&sender, &net_config), SALTS_OK);
        check_equal(cnet_client_init(&receiver, &net_config), SALTS_OK);
        check_equal(cnet_listener_init(&listener, &listener_config), SALTS_OK);
        check_equal(cnet_listener_port(&listener, &port), SALTS_OK);
        check_true(port != 0u);
        check_true(snprintf(uri, sizeof(uri), "tcp://127.0.0.1:%u",
                            (unsigned int)port) > 0);
        options.uri = uri;
        options.observer = sender_observer;
        check_equal(cnet_connect(&sender, &options, &outgoing), SALTS_OK);
        deadline = monotonic_ms() + FENCE_TEST_TIMEOUT_MS;
        while (!send_probe.connected && monotonic_ms() < deadline)
            check_equal(cnet_client_poll(&sender, 1u, &events), SALTS_OK);
        check_true(send_probe.connected);
        check_equal(cnet_listener_wait(
            &listener, FENCE_TEST_TIMEOUT_MS, &ready), SALTS_OK);
        check_equal(ready, 1);
        check_equal(cnet_listener_accept(
            &listener, &receiver, &receiver_observer, &incoming), SALTS_OK);
        deadline = monotonic_ms() + FENCE_TEST_TIMEOUT_MS;
        while (!recv_probe.connected && monotonic_ms() < deadline)
            check_equal(cnet_client_poll(&receiver, 1u, &events), SALTS_OK);
        check_true(recv_probe.connected);
        check_equal(cnet_receive(&receiver, incoming, 2u), SALTS_OK);

        send1 = (fence_submit){
            .fence = &fence, .client = &sender, .connection = outgoing,
            .bytes = a, .size = sizeof(a), .attempt_reentry = true
        };
#ifdef SCXML_CNET_TEST_COMPONENT
        send1.invoke = &components[0].invoke;
#ifdef SCXML_CNET_TEST_HOST
        send1.router = &router;
        send1.host_target = old_ref;
#endif
#endif
        check_equal(scxml_cnet_domain_fence_try_submit(
            &fence, gen1, submit_bytes, &send1), SALTS_OK);
        check_true(send1.operation.id != UINT64_C(0));
        check_equal(send1.completion_count, (size_t)0u);
        check_equal(send1.reenter_result, SALTS_EBUSY);
        /* g1's first native write may still be in-flight when g2 publishes.
           The actual CNet terminal is NOT a Component switch callback. */
        check_equal(scxml_cnet_domain_fence_attach(&fence, gen2), SALTS_OK);
        check_equal(scxml_cnet_domain_fence_attach(&fence, gen3), SALTS_EBUSY);
        check_equal(scxml_cnet_domain_fence_activate(&fence, gen2), SALTS_OK);
        check_true(scxml_cnet_domain_fence_get_stats(&fence, &stats));
        check_equal(stats.current_generation, gen2);
        check_equal(stats.draining_generation, gen1);
        check_equal(stats.attached, (size_t)2u);
        check_equal(stats.admission_epoch, UINT64_C(2));
        check_equal(scxml_cnet_domain_fence_try_submit(
            &fence, gen1, submit_bytes, &send1), SALTS_EPERM);
        check_equal(scxml_cnet_domain_fence_attach(&fence, gen3), SALTS_EBUSY);
        check_equal(scxml_cnet_domain_fence_retire(
            &fence, gen1, check_quiescence, &g1), SALTS_EBUSY);

#ifdef SCXML_CNET_TEST_COMPONENT
        check_equal(salts_service_host_runtime_publish(
            &runtime, &components[1].generation, &previous), SALTS_SERVICE_HOST_OK);
        check_true(previous == &components[0].generation);
        check_equal(scxml_component_scope_acquire(&components[1].scope, &runtime),
                    SCXML_COMPONENT_OK);
        check_equal(scxml_component_invoke_provider_bind(
            &components[1].provider, &components[1].scope, FENCE_COMPONENT_ID,
            SCXML_INVOKE_CAP_START | SCXML_INVOKE_CAP_CANCEL), SCXML_COMPONENT_OK);
        check_true(cflow_executor_serial_init(&components[1].invoke.executor));
        const scxml_session_config new_config = fence_session_config(&program, &components[1]);
        check_equal(scxml_session_init(&components[1].invoke.session, &new_config),
                    CFLOW_STATECHART_INSTANCE_OK);
        check_true(cflow_executor_wait_idle(&components[1].invoke.executor));
        check_equal(components[1].invoke.starts, (size_t)1u);

        /* The old Invoke's committed exit cancels its language token while
           the accepted native send still owns its distinct completion. */
#ifdef SCXML_CNET_TEST_HOST
        check_equal(scxml_host_router_enqueue(&router, old_ref,
            "leave", sizeof("leave") - 1u, NULL, 0u), SALTS_OK);
        check_equal(scxml_host_router_detach(&router, old_ref), SALTS_EBUSY);
        check_equal(scxml_host_router_drain(&router, 1u, &delivered), CFLOW_MAILBOX_OK);
        check_equal(delivered, (size_t)1u);
#else
        check_equal(scxml_session_try_send(&components[0].invoke.session, &leave),
                    CFLOW_MAILBOX_OK);
#endif
        check_true(cflow_executor_wait_idle(&components[0].invoke.executor));
        check_equal(components[0].invoke.cancels, (size_t)1u);
        check_true(scxml_session_get_invoke_stats(&components[0].invoke.session, &invoke_stats));
        check_equal(invoke_stats.active, (size_t)0u);
        check_equal(invoke_stats.cancelled, UINT64_C(1));
        check_equal(send1.completion_count, (size_t)0u);
        check_true(atomic_load_explicit(&components[0].invoke.native_pending, memory_order_acquire));
        check_equal(scxml_component_invoke_provider_destroy(&components[0].provider),
                    SCXML_COMPONENT_BUSY);
        check_equal(scxml_component_scope_release(&components[0].scope), SCXML_COMPONENT_BUSY);
        check_equal(salts_service_host_generation_drain(&runtime, &components[0].generation),
                    SALTS_SERVICE_HOST_BUSY);
#ifdef SCXML_CNET_TEST_HOST
        /* The Host queue has no old borrows now. Its slot may be recycled,
           even though the old CNet operation still holds the original
           Session/Component scope independently. */
        check_equal(scxml_host_router_detach(&router, old_ref), SALTS_OK);
        check_equal(scxml_host_router_attach(&router,
            &components[1].invoke.session, &new_ref), SALTS_OK);
        check_equal(new_ref.slot, old_ref.slot);
        check_true(new_ref.generation != old_ref.generation);
        check_equal(send1.completion_count, (size_t)0u);
        check_true(atomic_load_explicit(&components[0].invoke.native_pending,
            memory_order_acquire));
#endif
#endif

        send2 = (fence_submit){
            .fence = &fence, .client = &sender, .connection = outgoing,
            .bytes = b, .size = sizeof(b)
        };
#ifdef SCXML_CNET_TEST_COMPONENT
        send2.invoke = &components[1].invoke;
#ifdef SCXML_CNET_TEST_HOST
        send2.router = &router;
        send2.host_target = new_ref;
#endif
#endif
        check_equal(scxml_cnet_domain_fence_try_submit(
            &fence, gen2, submit_bytes, &send2), SALTS_OK);
        check_true(send2.operation.id != UINT64_C(0));
        check_true(send2.operation.id != send1.operation.id);
        check_equal(send2.completion_count, (size_t)0u);

        /* Old completion remains authoritative under the original CNet
           connection/request identity, even after its generation was fenced. */
        deadline = monotonic_ms() + FENCE_TEST_TIMEOUT_MS;
        while ((send_probe.completed < 2u || recv_probe.used < 2u) &&
               monotonic_ms() < deadline) {
            check_equal(cnet_client_poll(&sender, 1u, &events), SALTS_OK);
            check_equal(cnet_client_poll(&receiver, 1u, &events), SALTS_OK);
        }
        check_equal(send_probe.completed, (size_t)2u);
        check_equal(send_probe.accepted_bytes, (size_t)2u);
        check_equal(recv_probe.used, (size_t)2u);
        check_false(recv_probe.failed);
        check_true(memcmp(recv_probe.received, "AB", 2u) == 0);
        /* Real CNet completion is necessary, but not sufficient: the original
           Component scope / deferred provider borrowers must also quiesce. */
        check_equal(send1.completion_count, (size_t)1u);
        check_equal(send2.completion_count, (size_t)1u);
        check_equal(send1.completion.operation.id, send1.operation.id);
        check_equal(send2.completion.operation.id, send2.operation.id);
        check_equal(send1.completion.status, SALTS_OK);
        check_equal(send2.completion.status, SALTS_OK);
        check_equal(send1.completion.requested_bytes, sizeof(a));
        check_equal(send2.completion.requested_bytes, sizeof(b));
        g1.native_done = send1.completion_count == 1u;
        check_equal(scxml_cnet_domain_fence_retire(
            &fence, gen1, check_quiescence, &g1), SALTS_EBUSY);
#ifdef SCXML_CNET_TEST_COMPONENT
        check_equal(send1.invoke_done_calls, (size_t)1u);
        check_equal(send2.invoke_done_calls, (size_t)1u);
        check_equal(send1.invoke_done_status, CFLOW_MAILBOX_INVALID_ARGUMENT);
        check_equal(send2.invoke_done_status, CFLOW_MAILBOX_OK);
        check_true(cflow_executor_wait_idle(&components[0].invoke.executor));
        check_true(cflow_executor_wait_idle(&components[1].invoke.executor));
        check_true(scxml_session_get_stats(&components[0].invoke.session, &machine));
        check_false(machine.done);
        check_false(machine.errored);
        check_true(scxml_session_get_invoke_stats(&components[0].invoke.session, &invoke_stats));
        check_equal(invoke_stats.returned_rejected, UINT64_C(1));
        check_equal(invoke_stats.completed, UINT64_C(0));
#ifdef SCXML_CNET_TEST_HOST
        check_equal(send1.host_enqueue_calls, (size_t)1u);
        check_equal(send2.host_enqueue_calls, (size_t)1u);
        check_equal(send1.host_enqueue_status, SALTS_ENOENT);
        check_equal(send2.host_enqueue_status, SALTS_OK);
        check_true(scxml_host_router_get_stats(&router, &host_stats));
        check_equal(host_stats.endpoints, (size_t)1u);
        check_equal(host_stats.pending, (size_t)1u);
        check_equal(host_stats.stale_refs, UINT64_C(1));
        check_equal(host_stats.delivered, UINT64_C(1)); /* old leave only */
        check_true(scxml_session_get_stats(&components[1].invoke.session, &machine));
        check_false(machine.done); /* native done is not Host delivery */
        check_false(machine.errored);
        check_equal(scxml_host_router_detach(&router, new_ref), SALTS_EBUSY);
        check_equal(scxml_host_router_drain(&router, 2u, &delivered), CFLOW_MAILBOX_OK);
        check_equal(delivered, (size_t)1u);
        check_true(cflow_executor_wait_idle(&components[1].invoke.executor));
        check_true(scxml_host_router_get_stats(&router, &host_stats));
        check_equal(host_stats.pending, (size_t)0u);
        check_equal(host_stats.delivered, UINT64_C(2));
        check_equal(host_stats.delivery_errors, UINT64_C(0));
        check_equal(host_stats.invariant_failures, UINT64_C(0));
#endif
        check_true(scxml_session_get_stats(&components[1].invoke.session, &machine));
        check_true(machine.done);
        check_false(machine.errored);
        check_true(scxml_session_get_invoke_stats(&components[1].invoke.session, &invoke_stats));
        check_equal(invoke_stats.completed, UINT64_C(1));
        check_equal(invoke_stats.active, (size_t)0u);
        check_equal(components[0].invoke.discards, (size_t)0u);
        check_equal(components[1].invoke.discards, (size_t)0u);
        check_equal(components[0].invoke.unexpected_forwards, (size_t)0u);
        check_equal(components[1].invoke.unexpected_forwards, (size_t)0u);
        check_equal(components[1].invoke.cancels, (size_t)0u);
        check_equal(salts_service_host_generation_drain(&runtime, &components[0].generation),
                    SALTS_SERVICE_HOST_BUSY);

        check_equal(scxml_session_destroy(&components[0].invoke.session), CFLOW_STATECHART_INSTANCE_OK);
        check_equal(components[0].invoke.closes, (size_t)1u);
        cflow_executor_destroy(&components[0].invoke.executor);
        check_equal(scxml_component_invoke_provider_destroy(&components[0].provider), SCXML_COMPONENT_OK);
        check_equal(scxml_component_scope_release(&components[0].scope), SCXML_COMPONENT_OK);
        check_equal(salts_service_host_generation_drain(&runtime, &components[0].generation),
                    SALTS_SERVICE_HOST_OK);
        check_true(components[1].scope.live);
#endif
        g1.component_scope_released = true;
        check_equal(scxml_cnet_domain_fence_retire(
            &fence, gen1, check_quiescence, &g1), SALTS_OK);
        check_equal(scxml_cnet_domain_fence_attach(&fence, gen3), SALTS_OK);
        check_equal(scxml_cnet_domain_fence_retire(
            &fence, gen3, NULL, NULL), SALTS_OK);
        check_equal(scxml_cnet_domain_fence_attach(&fence, gen3), SALTS_EALREADY);
        check_equal(scxml_cnet_domain_fence_attach(&fence, gen4), SALTS_OK);
        check_equal(scxml_cnet_domain_fence_activate(&fence, gen4), SALTS_OK);
        check_true(scxml_cnet_domain_fence_get_stats(&fence, &stats));
        check_equal(stats.draining_generation, gen2);
        check_equal(stats.current_generation, gen4);
        check_equal(stats.accepted, UINT64_C(2));
        check_equal(stats.rejected, UINT64_C(1));
        check_equal(stats.switches, UINT64_C(2));

        /* Exactly one listener remains bound. Closing the gate does not
           request-close the connection or terminate native callbacks. */
        check_equal(scxml_cnet_domain_fence_close(&fence), SALTS_OK);
        check_equal(scxml_cnet_domain_fence_destroy(&fence), SALTS_EBUSY);
        check_equal(scxml_cnet_domain_fence_try_submit(
            &fence, gen4, submit_bytes, &send2), SALTS_ESHUTDOWN);
#ifdef SCXML_CNET_TEST_COMPONENT
#ifdef SCXML_CNET_TEST_HOST
        check_equal(scxml_host_router_detach(&router, new_ref), SALTS_OK);
        check_equal(scxml_host_router_close(&router), SALTS_OK);
        check_true(scxml_host_router_is_quiescent(&router));
        check_equal(scxml_host_router_destroy(&router), SALTS_OK);
#endif
        check_equal(scxml_session_destroy(&components[1].invoke.session), CFLOW_STATECHART_INSTANCE_OK);
        check_equal(components[1].invoke.closes, (size_t)1u);
        cflow_executor_destroy(&components[1].invoke.executor);
        check_equal(scxml_component_invoke_provider_destroy(&components[1].provider), SCXML_COMPONENT_OK);
        check_equal(scxml_component_scope_release(&components[1].scope), SCXML_COMPONENT_OK);
        check_equal(salts_service_host_runtime_close(&runtime, &previous), SALTS_SERVICE_HOST_OK);
        check_equal(salts_service_host_generation_drain(&runtime, &components[1].generation),
                    SALTS_SERVICE_HOST_OK);
        check_equal(runtime.attached_generations, (size_t)0u);
        check_equal(runtime.active_scopes, (size_t)0u);
        check_equal(salts_service_host_runtime_destroy(&runtime), SALTS_SERVICE_HOST_OK);
        scxml_program_destroy(&program);
#endif
        g2.native_done = send2.completion_count == 1u;
        g2.component_scope_released = true;
        check_equal(scxml_cnet_domain_fence_retire(
            &fence, gen2, check_quiescence, &g2), SALTS_OK);
        check_equal(scxml_cnet_domain_fence_retire(
            &fence, gen4, check_quiescence, &g2), SALTS_OK);
        check_equal(scxml_cnet_domain_fence_destroy(&fence), SALTS_OK);

        check_equal(cnet_close(&sender, outgoing), SALTS_OK);
        check_equal(cnet_close(&receiver, incoming), SALTS_OK);
        deadline = monotonic_ms() + FENCE_TEST_TIMEOUT_MS;
        while ((!send_probe.terminal || !recv_probe.terminal) &&
               monotonic_ms() < deadline) {
            check_equal(cnet_client_poll(&sender, 1u, &events), SALTS_OK);
            check_equal(cnet_client_poll(&receiver, 1u, &events), SALTS_OK);
        }
        check_true(send_probe.terminal);
        check_equal(cnet_client_stop(&receiver, 1000u), SALTS_OK);
        check_equal(cnet_client_destroy(&receiver), SALTS_OK);
        check_equal(cnet_client_stop(&sender, 1000u), SALTS_OK);
        check_equal(cnet_client_destroy(&sender), SALTS_OK);
        check_equal(cnet_listener_close(&listener), SALTS_OK);
        check_equal(cnet_listener_destroy(&listener), SALTS_OK);
    }

    it("rejects simultaneous off-owner activation during serialized admission") {
        scxml_cnet_domain_fence fence = {0};
        scxml_cnet_domain_fence_stats stats = {0};
        concurrent_publication race = {0};
        sync_thread_t thread = NULL;
        atomic_init(&race.entered, 0);
        atomic_init(&race.finished, 0);
        race.fence = &fence;
        check_equal(scxml_cnet_domain_fence_init(&fence), SALTS_OK);
        check_equal(scxml_cnet_domain_fence_attach(
            &fence, UINT64_C(11)), SALTS_OK);
        check_equal(scxml_cnet_domain_fence_attach(
            &fence, UINT64_C(12)), SALTS_OK);
        check_equal(sync_thread_create(
            &thread, foreign_publication_thread, &race), SALTS_OK);
        check_equal(scxml_cnet_domain_fence_try_submit(
            &fence, UINT64_C(11), owner_admission_pause, &race), SALTS_OK);
        check_equal(sync_thread_join(&thread), SALTS_OK);
        sync_thread_destroy(&thread);
        check_equal(race.foreign_status, SALTS_EINVAL);
        check_true(scxml_cnet_domain_fence_get_stats(&fence, &stats));
        check_equal(stats.current_generation, UINT64_C(11));
        check_equal(stats.staged_generation, UINT64_C(12));
        check_equal(stats.accepted, UINT64_C(1));
        /* The owner can switch only after the accepted command returned. */
        check_equal(scxml_cnet_domain_fence_activate(
            &fence, UINT64_C(12)), SALTS_OK);
        check_equal(scxml_cnet_domain_fence_try_submit(
            &fence, UINT64_C(11), accept_noop, NULL), SALTS_EPERM);
        check_equal(scxml_cnet_domain_fence_close(&fence), SALTS_OK);
        {
            fence_quiescence ready = {true, true};
            check_equal(scxml_cnet_domain_fence_retire(
                &fence, UINT64_C(11), check_quiescence, &ready), SALTS_OK);
            check_equal(scxml_cnet_domain_fence_retire(
                &fence, UINT64_C(12), check_quiescence, &ready), SALTS_OK);
        }
        check_equal(scxml_cnet_domain_fence_destroy(&fence), SALTS_OK);
    }

    it("rolls back failed staged activation without disturbing accepted owner work") {
        scxml_cnet_domain_fence fence = {0};
        scxml_cnet_domain_fence_stats before = {0}, after = {0};
        fence_quiescence old_live = {false, false};
        fence_quiescence ready = {true, true};
        const uint64_t old_generation = UINT64_C(11);
        const uint64_t rejected_candidate = UINT64_C(12);
        const uint64_t replacement = UINT64_C(13);

        check_equal(scxml_cnet_domain_fence_init(&fence), SALTS_OK);
        check_equal(scxml_cnet_domain_fence_attach(
            &fence, old_generation), SALTS_OK);
        /* An accepted operation survives failed candidate validation. This
           deliberately exercises admission only: NativeIO terminal and the
           real DSO lifetime are qualified in the joint loopback test. */
        check_equal(scxml_cnet_domain_fence_try_submit(
            &fence, old_generation, accept_noop, NULL), SALTS_OK);
        check_equal(scxml_cnet_domain_fence_attach(
            &fence, rejected_candidate), SALTS_OK);
        check_true(scxml_cnet_domain_fence_get_stats(&fence, &before));
        check_equal(before.current_generation, old_generation);
        check_equal(before.staged_generation, rejected_candidate);
        check_equal(before.admission_epoch, UINT64_C(1));
        /* A failed validation never calls activate. Explicit rollback of
           the staged, unadmitted candidate needs no fabricated terminal. */
        check_equal(scxml_cnet_domain_fence_retire(
            &fence, rejected_candidate, NULL, NULL), SALTS_OK);
        check_true(scxml_cnet_domain_fence_get_stats(&fence, &after));
        check_equal(after.current_generation, old_generation);
        check_equal(after.staged_generation, UINT64_C(0));
        check_equal(after.draining_generation, UINT64_C(0));
        check_equal(after.admission_epoch, before.admission_epoch);
        check_equal(after.switches, UINT64_C(0));
        check_equal(after.accepted, UINT64_C(1));
        check_equal(scxml_cnet_domain_fence_attach(
            &fence, rejected_candidate), SALTS_EALREADY);
        check_equal(scxml_cnet_domain_fence_try_submit(
            &fence, old_generation, accept_noop, NULL), SALTS_OK);
        check_equal(scxml_cnet_domain_fence_attach(
            &fence, replacement), SALTS_OK);
        check_equal(scxml_cnet_domain_fence_activate(
            &fence, rejected_candidate), SALTS_ENOENT);
        check_equal(scxml_cnet_domain_fence_activate(
            &fence, replacement), SALTS_OK);
        check_equal(scxml_cnet_domain_fence_try_submit(
            &fence, old_generation, accept_noop, NULL), SALTS_EPERM);
        check_equal(scxml_cnet_domain_fence_retire(
            &fence, old_generation, check_quiescence, &old_live), SALTS_EBUSY);
        check_equal(scxml_cnet_domain_fence_attach(
            &fence, UINT64_C(14)), SALTS_EBUSY);
        old_live.native_done = true;
        check_equal(scxml_cnet_domain_fence_retire(
            &fence, old_generation, check_quiescence, &old_live), SALTS_EBUSY);
        old_live.component_scope_released = true;
        check_equal(scxml_cnet_domain_fence_retire(
            &fence, old_generation, check_quiescence, &old_live), SALTS_OK);
        check_equal(scxml_cnet_domain_fence_close(&fence), SALTS_OK);
        check_equal(scxml_cnet_domain_fence_retire(
            &fence, replacement, check_quiescence, &ready), SALTS_OK);
        check_equal(scxml_cnet_domain_fence_destroy(&fence), SALTS_OK);
    }

    it("closes and recreates the real CNet domain only after old native terminal") {
        const cnet_client_config net_config = client_config();
        const cnet_listener_config listener_config = {
            .backend = test_backend(), .host = "127.0.0.1",
            .port = 0u, .backlog = 2u
        };
        scxml_cnet_domain_fence fence = {0};
        scxml_cnet_domain_fence_stats stats = {0};
        const uint64_t generations[2] = {UINT64_C(11), UINT64_C(22)};

        /* Exactly one TCP listener and one domain epoch at any instant.
           This tests real native retirement plus a completely new domain
           incarnation, not an implicit transport rebind or Scope migration. */
        for (size_t round = 0u; round < 2u; ++round) {
            cnet_client sender = {0}, receiver = {0};
            cnet_listener listener = {0};
            cnet_connection outbound = {0}, inbound = {0};
            fence_sender send_probe = {0};
            fence_receiver recv_probe = {0};
            fence_quiescence owner_ready = {false, true};
            cnet_observer sender_observer = {
                .on_state = outgoing_state, .on_send = outgoing_send,
                .user = &send_probe
            };
            cnet_observer receiver_observer = {
                .on_state = incoming_state, .on_receive = incoming_receive,
                .user = &recv_probe
            };
            cnet_connect_options options = {0};
            uint16_t port = 0u;
            char uri[64];
            uint64_t deadline;
            size_t events = 0u;
            int ready = 0;
            unsigned char byte = (unsigned char)('A' + (int)round);
            fence_submit write = {0};
            const uint64_t current = generations[round];

            check_equal(scxml_cnet_domain_fence_init(&fence), SALTS_OK);
            check_equal(scxml_cnet_domain_fence_attach(
                &fence, current), SALTS_OK);
            check_true(scxml_cnet_domain_fence_get_stats(&fence, &stats));
            check_equal(stats.current_generation, current);
            check_equal(stats.admission_epoch, UINT64_C(1));
            check_equal(stats.accepted, UINT64_C(0));
            check_equal(stats.retired, UINT64_C(0));
            if (round != 0u) {
                /* The old numeric generation has no standing in the newly
                   created domain and cannot borrow a new native request. */
                check_equal(scxml_cnet_domain_fence_try_submit(
                    &fence, generations[0], accept_noop, NULL), SALTS_EPERM);
                check_equal(stats.current_generation, current);
            }

            check_equal(cnet_client_init(&sender, &net_config), SALTS_OK);
            check_equal(cnet_client_init(&receiver, &net_config), SALTS_OK);
            check_equal(cnet_listener_init(&listener, &listener_config),
                        SALTS_OK);
            check_equal(cnet_listener_port(&listener, &port), SALTS_OK);
            check_true(port != 0u);
            check_true(snprintf(uri, sizeof(uri), "tcp://127.0.0.1:%u",
                                (unsigned int)port) > 0);
            options.uri = uri;
            options.observer = sender_observer;
            check_equal(cnet_connect(&sender, &options, &outbound), SALTS_OK);
            deadline = monotonic_ms() + FENCE_TEST_TIMEOUT_MS;
            while (!send_probe.connected && monotonic_ms() < deadline)
                check_equal(cnet_client_poll(
                    &sender, 1u, &events), SALTS_OK);
            check_true(send_probe.connected);
            check_equal(cnet_listener_wait(
                &listener, FENCE_TEST_TIMEOUT_MS, &ready), SALTS_OK);
            check_equal(ready, 1);
            check_equal(cnet_listener_accept(
                &listener, &receiver, &receiver_observer, &inbound), SALTS_OK);
            deadline = monotonic_ms() + FENCE_TEST_TIMEOUT_MS;
            while (!recv_probe.connected && monotonic_ms() < deadline)
                check_equal(cnet_client_poll(
                    &receiver, 1u, &events), SALTS_OK);
            check_true(recv_probe.connected);
            check_equal(cnet_receive(&receiver, inbound, 1u), SALTS_OK);

            write = (fence_submit){
                .fence = &fence, .client = &sender, .connection = outbound,
                .bytes = &byte, .size = 1u
            };
            check_equal(scxml_cnet_domain_fence_try_submit(
                &fence, current, submit_bytes, &write), SALTS_OK);
            /* Closing exclusive-I/O admission MUST NOT cancel an accepted
               NativeIO command or invent its terminal callback. */
            check_equal(scxml_cnet_domain_fence_close(&fence), SALTS_OK);
            check_equal(scxml_cnet_domain_fence_try_submit(
                &fence, current, submit_bytes, &write), SALTS_ESHUTDOWN);
            check_equal(scxml_cnet_domain_fence_retire(
                &fence, current, check_quiescence, &owner_ready), SALTS_EBUSY);
            check_equal(scxml_cnet_domain_fence_destroy(&fence), SALTS_EBUSY);

            deadline = monotonic_ms() + FENCE_TEST_TIMEOUT_MS;
            while ((send_probe.completed != 1u || recv_probe.used != 1u) &&
                   monotonic_ms() < deadline) {
                check_equal(cnet_client_poll(&sender, 1u, &events), SALTS_OK);
                check_equal(cnet_client_poll(&receiver, 1u, &events), SALTS_OK);
            }
            check_equal(send_probe.completed, (size_t)1u);
            check_equal(send_probe.accepted_bytes, (size_t)1u);
            check_equal(recv_probe.used, (size_t)1u);
            check_equal(recv_probe.received[0], byte);
            check_false(recv_probe.failed);

            check_equal(cnet_close(&sender, outbound), SALTS_OK);
            check_equal(cnet_close(&receiver, inbound), SALTS_OK);
            deadline = monotonic_ms() + FENCE_TEST_TIMEOUT_MS;
            while ((!send_probe.terminal || !recv_probe.terminal) &&
                   monotonic_ms() < deadline) {
                check_equal(cnet_client_poll(&sender, 1u, &events), SALTS_OK);
                check_equal(cnet_client_poll(&receiver, 1u, &events), SALTS_OK);
            }
            check_true(send_probe.terminal);
            check_true(recv_probe.terminal);
            /* No actual Plugin Scope lives in this admission-only fixture:
               component_scope_released is deliberately modeled. The joint
               DSO/Invoke fixture proves real Scope drain separately. */
            owner_ready.native_done = true;
            check_equal(scxml_cnet_domain_fence_retire(
                &fence, current, check_quiescence, &owner_ready), SALTS_OK);
            check_equal(scxml_cnet_domain_fence_destroy(&fence), SALTS_OK);
            check_null(fence.impl);

            check_equal(cnet_client_stop(&receiver, 1000u), SALTS_OK);
            check_equal(cnet_client_destroy(&receiver), SALTS_OK);
            check_equal(cnet_client_stop(&sender, 1000u), SALTS_OK);
            check_equal(cnet_client_destroy(&sender), SALTS_OK);
            check_equal(cnet_listener_close(&listener), SALTS_OK);
            check_equal(cnet_listener_destroy(&listener), SALTS_OK);
        }
    }

    it("rejects cross-owner submit without borrowing the Component generation") {
        scxml_cnet_domain_fence fence = {0};
        scxml_cnet_domain_fence_stats stats = {0};
        foreign_owner_attempt ctx = {0};
        sync_thread_t thread = NULL;
        check_equal(scxml_cnet_domain_fence_init(&fence), SALTS_OK);
        check_equal(scxml_cnet_domain_fence_attach(
            &fence, UINT64_C(11)), SALTS_OK);
        ctx.fence = &fence;
        check_equal(sync_thread_create(&thread, foreign_thread, &ctx), SALTS_OK);
        check_equal(sync_thread_join(&thread), SALTS_OK);
        sync_thread_destroy(&thread);
        check_equal(ctx.status, SALTS_EINVAL);
        /* A rejected CNet command retains no native resource or Component
           generation lease. It cannot be reported as an accepted send. */
        check_equal(scxml_cnet_domain_fence_try_submit(
            &fence, UINT64_C(11), reject_noop, NULL), SALTS_ENOBUFS);
        check_true(scxml_cnet_domain_fence_get_stats(&fence, &stats));
        check_equal(stats.accepted, UINT64_C(0));
        check_equal(stats.failed_submissions, UINT64_C(1));
        check_equal(scxml_cnet_domain_fence_close(&fence), SALTS_OK);
        check_equal(scxml_cnet_domain_fence_retire(
            &fence, UINT64_C(11), NULL, NULL), SALTS_EINVAL);
        {
            fence_quiescence ready = {true, true};
            check_equal(scxml_cnet_domain_fence_retire(
                &fence, UINT64_C(11), check_quiescence, &ready), SALTS_OK);
        }
        check_equal(scxml_cnet_domain_fence_destroy(&fence), SALTS_OK);
    }
}
