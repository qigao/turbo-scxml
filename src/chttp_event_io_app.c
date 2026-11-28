#include "chttp_event_io_app.h"
#include <cmeta/data_reflect.h>
#include <stdlib.h>

cmeta_reflect_data(scxml_chttp_app_receiver, "turboscxml.chttp.receiver",
    cmeta_field(int, initialized));
cmeta_component_empty(ScxmlHttpController);

static void receiver_destroy(void *context, void *object) {
    (void)context;
    free(object);
}

static const cmeta_object_lifecycle receiver_lifecycle = {
    sizeof(cmeta_object_lifecycle), NULL, NULL, NULL, receiver_destroy};

static cmeta_status receiver_create(void *context, const cmeta_data_desc *data,
    const void *config, const salts_configurator_dependency *dependencies,
    size_t dependency_count, cmeta_object_ref *out) {
    scxml_chttp_app_receiver *receiver;
    cmeta_status status;
    (void)data;
    (void)config;
    (void)dependencies;
    if (dependency_count != 0u) return CMETA_INVALID_ARGUMENT;
    receiver = calloc(1u, sizeof(*receiver));
    if (receiver == NULL) return CMETA_OUT_OF_MEMORY;
    receiver->initialized = 1;
    receiver->user = context;
    status = cmeta_object_borrow(out, receiver,
        cmeta_reflected_data(scxml_chttp_app_receiver), NULL);
    if (status == CMETA_OK)
        status = cmeta_object_take(out, &receiver_lifecycle);
    if (status != CMETA_OK) {
        (void)cmeta_object_release(out);
        free(receiver);
    }
    return status;
}

int scxml_chttp_app_init(scxml_chttp_app *owner,
    const chttp_server_config *http, const chttp_worker_config *workers,
    void *user, const chttp_action *actions, size_t action_count) {
    chttp_application_config config = chttp_application_config_default();
    if (owner == NULL || http == NULL || workers == NULL ||
        actions == NULL || action_count == 0u) return SALTS_EINVAL;
    if (owner->application.impl != NULL) return SALTS_EALREADY;
    owner->provider = (salts_configurator_provider_binding){
        sizeof(salts_configurator_provider_binding),
        SALTS_CONFIGURATOR_PROVIDER_BINDING_ABI_VERSION,
        cmeta_component_meta(ScxmlHttpController), user, NULL,
        receiver_create, NULL, NULL};
    owner->deployment = (salts_configurator_deployment){&owner->provider, NULL, NULL};
    owner->controller = (chttp_controller){
        .component_id = "ScxmlHttpController",
        .receiver = cmeta_reflected_data(scxml_chttp_app_receiver),
        .actions = actions, .action_count = action_count};
    config.http = *http;
    config.workers = *workers;
    config.components = &owner->deployment;
    config.component_count = 1u;
    config.controllers = &owner->controller;
    config.controller_count = 1u;
    return chttp_application_init(&owner->application, &config);
}
