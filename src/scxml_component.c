#include <scxml/component.h>

#include <string.h>

static scxml_component_status component_status(
    salts_service_host_status status) {
    switch (status) {
    case SALTS_SERVICE_HOST_OK:
        return SCXML_COMPONENT_OK;
    case SALTS_SERVICE_HOST_INVALID_ARGUMENT:
        return SCXML_COMPONENT_INVALID_ARGUMENT;
    case SALTS_SERVICE_HOST_BUSY:
        return SCXML_COMPONENT_BUSY;
    case SALTS_SERVICE_HOST_RESOURCE_ERROR:
    case SALTS_SERVICE_HOST_CAPACITY_EXCEEDED:
    case SALTS_SERVICE_HOST_PLUGIN_ERROR:
    case SALTS_SERVICE_HOST_PROVIDER_ERROR:
    case SALTS_SERVICE_HOST_CONFIGURATOR_ERROR:
    case SALTS_SERVICE_HOST_INVALID_STATE:
        return SCXML_COMPONENT_ERROR;
    }
    return SCXML_COMPONENT_ERROR;
}

static bool scope_live(const scxml_component_scope *scope) {
    return scope != NULL &&
           scope->live &&
           scope->generation_id != UINT64_C(0) &&
           salts_service_host_scope_generation_id(
               &scope->service_scope) == scope->generation_id;
}

const char *scxml_component_status_string(
    scxml_component_status status) {
    switch (status) {
    case SCXML_COMPONENT_OK:
        return "ok";
    case SCXML_COMPONENT_INVALID_ARGUMENT:
        return "invalid argument";
    case SCXML_COMPONENT_UNAVAILABLE:
        return "component provider unavailable";
    case SCXML_COMPONENT_CAPABILITY_MISMATCH:
        return "provider capability mismatch";
    case SCXML_COMPONENT_BUSY:
        return "busy";
    case SCXML_COMPONENT_ERROR:
        return "component runtime error";
    }
    return "unknown component status";
}

scxml_component_status scxml_component_scope_acquire(
    scxml_component_scope *scope,
    salts_service_host_runtime *runtime) {
    salts_service_host_status status;
    uint64_t generation_id;

    if (scope == NULL || runtime == NULL || scope->live)
        return SCXML_COMPONENT_INVALID_ARGUMENT;

    memset(scope, 0, sizeof(*scope));
    status = salts_service_host_scope_acquire(
        runtime, &scope->service_scope);
    if (status != SALTS_SERVICE_HOST_OK)
        return component_status(status);

    generation_id = salts_service_host_scope_generation_id(
        &scope->service_scope);
    if (generation_id == UINT64_C(0)) {
        (void)salts_service_host_scope_release(
            &scope->service_scope);
        memset(scope, 0, sizeof(*scope));
        return SCXML_COMPONENT_ERROR;
    }

    scope->generation_id = generation_id;
    scope->live = true;
    return SCXML_COMPONENT_OK;
}

scxml_component_status scxml_component_scope_release(
    scxml_component_scope *scope) {
    salts_service_host_status status;

    if (!scope_live(scope))
        return SCXML_COMPONENT_INVALID_ARGUMENT;
    if (scope->binding_count != 0u)
        return SCXML_COMPONENT_BUSY;

    status = salts_service_host_scope_release(
        &scope->service_scope);
    if (status != SALTS_SERVICE_HOST_OK)
        return component_status(status);

    memset(scope, 0, sizeof(*scope));
    return SCXML_COMPONENT_OK;
}

uint64_t scxml_component_scope_generation_id(
    const scxml_component_scope *scope) {
    return scope_live(scope) ? scope->generation_id : UINT64_C(0);
}

scxml_component_status scxml_component_event_io_provider_bind(
    scxml_component_event_io_provider *provider,
    scxml_component_scope *scope,
    const char *component_id,
    uint64_t required_capabilities) {
    salts_configurator_service service;
    scxml_event_io_provider interface_value =
        scxml_event_io_provider_bind(NULL, NULL);
    salts_service_host_status status;
    cmeta_status projection_status;

    if (provider == NULL || provider->live ||
        !scope_live(scope) ||
        component_id == NULL || component_id[0] == '\0' ||
        scope->binding_count == SIZE_MAX)
        return SCXML_COMPONENT_INVALID_ARGUMENT;

    memset(&service, 0, sizeof(service));
    status = salts_service_host_scope_find_service_from(
        &scope->service_scope,
        component_id,
        scxml_event_io_provider_interface(),
        &service);
    if (status != SALTS_SERVICE_HOST_OK)
        return status == SALTS_SERVICE_HOST_CONFIGURATOR_ERROR
            ? SCXML_COMPONENT_UNAVAILABLE
            : component_status(status);

    projection_status = scxml_event_io_provider_borrow_from_object(
        service.object, service.interfaces, &interface_value);
    if (projection_status != CMETA_OK ||
        !scxml_event_io_provider_valid(&interface_value))
        return SCXML_COMPONENT_UNAVAILABLE;
    if (!scxml_event_io_provider_has(
            &interface_value, required_capabilities))
        return SCXML_COMPONENT_CAPABILITY_MISMATCH;

    memset(provider, 0, sizeof(*provider));
    if (!scxml_event_io_adapter_bridge_init(
            &provider->bridge, &interface_value))
        return SCXML_COMPONENT_UNAVAILABLE;

    provider->scope = scope;
    provider->generation_id = scope->generation_id;
    provider->live = true;
    ++scope->binding_count;
    return SCXML_COMPONENT_OK;
}

const scxml_event_io_adapter *scxml_component_event_io_provider_adapter(
    const scxml_component_event_io_provider *provider) {
    return provider != NULL && provider->live
        ? scxml_event_io_adapter_bridge_get(&provider->bridge)
        : NULL;
}

void *scxml_component_event_io_provider_user(
    scxml_component_event_io_provider *provider) {
    return provider != NULL && provider->live
        ? scxml_event_io_adapter_bridge_user(&provider->bridge)
        : NULL;
}

scxml_component_status scxml_component_event_io_provider_destroy(
    scxml_component_event_io_provider *provider) {
    const scxml_event_io_adapter *adapter;

    if (provider == NULL || !provider->live ||
        provider->scope == NULL ||
        !scope_live(provider->scope) ||
        provider->scope->generation_id != provider->generation_id ||
        provider->scope->binding_count == 0u)
        return SCXML_COMPONENT_INVALID_ARGUMENT;

    adapter = scxml_event_io_adapter_bridge_get(&provider->bridge);
    if (adapter == NULL || adapter->is_quiescent == NULL)
        return SCXML_COMPONENT_ERROR;
    if (!adapter->is_quiescent(
            scxml_event_io_adapter_bridge_user(&provider->bridge)))
        return SCXML_COMPONENT_BUSY;

    --provider->scope->binding_count;
    memset(provider, 0, sizeof(*provider));
    return SCXML_COMPONENT_OK;
}

scxml_component_status scxml_component_invoke_provider_bind(
    scxml_component_invoke_provider *provider,
    scxml_component_scope *scope,
    const char *component_id,
    uint64_t required_capabilities) {
    salts_configurator_service service;
    scxml_invoke_provider interface_value =
        scxml_invoke_provider_bind(NULL, NULL);
    salts_service_host_status status;
    cmeta_status projection_status;

    if (provider == NULL || provider->live ||
        !scope_live(scope) ||
        component_id == NULL || component_id[0] == '\0' ||
        scope->binding_count == SIZE_MAX)
        return SCXML_COMPONENT_INVALID_ARGUMENT;

    memset(&service, 0, sizeof(service));
    status = salts_service_host_scope_find_service_from(
        &scope->service_scope,
        component_id,
        scxml_invoke_provider_interface(),
        &service);
    if (status != SALTS_SERVICE_HOST_OK)
        return status == SALTS_SERVICE_HOST_CONFIGURATOR_ERROR
            ? SCXML_COMPONENT_UNAVAILABLE
            : component_status(status);

    projection_status = scxml_invoke_provider_borrow_from_object(
        service.object, service.interfaces, &interface_value);
    if (projection_status != CMETA_OK ||
        !scxml_invoke_provider_valid(&interface_value))
        return SCXML_COMPONENT_UNAVAILABLE;
    if (!scxml_invoke_provider_has(
            &interface_value, required_capabilities))
        return SCXML_COMPONENT_CAPABILITY_MISMATCH;

    memset(provider, 0, sizeof(*provider));
    if (!scxml_invoke_adapter_bridge_init(
            &provider->bridge, &interface_value))
        return SCXML_COMPONENT_UNAVAILABLE;

    provider->scope = scope;
    provider->generation_id = scope->generation_id;
    provider->live = true;
    ++scope->binding_count;
    return SCXML_COMPONENT_OK;
}

const scxml_invoke_adapter *scxml_component_invoke_provider_adapter(
    const scxml_component_invoke_provider *provider) {
    return provider != NULL && provider->live
        ? scxml_invoke_adapter_bridge_get(&provider->bridge)
        : NULL;
}

void *scxml_component_invoke_provider_user(
    scxml_component_invoke_provider *provider) {
    return provider != NULL && provider->live
        ? scxml_invoke_adapter_bridge_user(&provider->bridge)
        : NULL;
}

scxml_component_status scxml_component_invoke_provider_destroy(
    scxml_component_invoke_provider *provider) {
    const scxml_invoke_adapter *adapter;

    if (provider == NULL || !provider->live ||
        provider->scope == NULL ||
        !scope_live(provider->scope) ||
        provider->scope->generation_id != provider->generation_id ||
        provider->scope->binding_count == 0u)
        return SCXML_COMPONENT_INVALID_ARGUMENT;

    adapter = scxml_invoke_adapter_bridge_get(&provider->bridge);
    if (adapter == NULL || adapter->is_quiescent == NULL)
        return SCXML_COMPONENT_ERROR;
    if (!adapter->is_quiescent(
            scxml_invoke_adapter_bridge_user(&provider->bridge)))
        return SCXML_COMPONENT_BUSY;

    --provider->scope->binding_count;
    memset(provider, 0, sizeof(*provider));
    return SCXML_COMPONENT_OK;
}

scxml_component_status scxml_component_text_resource_provider_bind(
    scxml_component_text_resource_provider *provider,
    scxml_component_scope *scope,
    const char *component_id,
    uint64_t required_capabilities) {
    salts_configurator_service service = {0};
    scxml_text_resource_provider interface_value =
        scxml_text_resource_provider_bind(NULL, NULL);
    salts_service_host_status status;
    cmeta_status projection_status;

    if (provider == NULL || provider->live ||
        !scope_live(scope) ||
        component_id == NULL || component_id[0] == '\0' ||
        scope->binding_count == SIZE_MAX)
        return SCXML_COMPONENT_INVALID_ARGUMENT;

    status = salts_service_host_scope_find_service_from(
        &scope->service_scope, component_id,
        scxml_text_resource_provider_interface(), &service);
    if (status != SALTS_SERVICE_HOST_OK)
        return status == SALTS_SERVICE_HOST_CONFIGURATOR_ERROR
            ? SCXML_COMPONENT_UNAVAILABLE
            : component_status(status);

    projection_status = scxml_text_resource_provider_borrow_from_object(
        service.object, service.interfaces, &interface_value);
    if (projection_status != CMETA_OK ||
        !scxml_text_resource_provider_valid(&interface_value))
        return SCXML_COMPONENT_UNAVAILABLE;
    if (!scxml_text_resource_provider_has(
            &interface_value, required_capabilities))
        return SCXML_COMPONENT_CAPABILITY_MISMATCH;

    memset(provider, 0, sizeof(*provider));
    provider->provider = interface_value;
    provider->scope = scope;
    provider->generation_id = scope->generation_id;
    provider->live = true;
    ++scope->binding_count;
    return SCXML_COMPONENT_OK;
}

static bool text_resource_binding_live(
    const scxml_component_text_resource_provider *provider) {
    return provider != NULL && provider->live &&
           scope_live(provider->scope) &&
           provider->scope->generation_id == provider->generation_id;
}

scxml_resource_status scxml_component_text_resource_provider_open(
    scxml_component_text_resource_provider *provider,
    const char *uri, size_t uri_size, size_t max_bytes,
    const char **out_data, size_t *out_size) {
    scxml_resource_status status;

    if (out_data != NULL) *out_data = NULL;
    if (out_size != NULL) *out_size = 0u;
    if (!text_resource_binding_live(provider) || provider->active ||
        uri == NULL || uri_size == 0u || out_data == NULL || out_size == NULL)
        return SCXML_RESOURCE_FAILED;

    status = scxml_text_resource_provider_open(
        &provider->provider, uri, uri_size, max_bytes, &provider->resource);
    if (status != SCXML_RESOURCE_OK) {
        provider->resource = (scxml_text_resource){0};
        return status;
    }

    /* An accepted lease must be closed even if the result is inadmissible. */
    if (provider->resource.size > max_bytes ||
        (provider->resource.size != 0u && provider->resource.data == NULL)) {
        status = provider->resource.size > max_bytes
            ? SCXML_RESOURCE_LIMIT_EXCEEDED : SCXML_RESOURCE_INVALID_DATA;
        scxml_text_resource_provider_close(
            &provider->provider, &provider->resource);
        provider->resource = (scxml_text_resource){0};
        return status;
    }

    provider->active = true;
    *out_data = provider->resource.data;
    *out_size = provider->resource.size;
    return SCXML_RESOURCE_OK;
}

scxml_component_status scxml_component_text_resource_provider_close(
    scxml_component_text_resource_provider *provider) {
    if (!text_resource_binding_live(provider) || !provider->active)
        return SCXML_COMPONENT_INVALID_ARGUMENT;
    scxml_text_resource_provider_close(
        &provider->provider, &provider->resource);
    provider->resource = (scxml_text_resource){0};
    provider->active = false;
    return SCXML_COMPONENT_OK;
}

scxml_component_status scxml_component_text_resource_provider_destroy(
    scxml_component_text_resource_provider *provider) {
    if (!text_resource_binding_live(provider) ||
        provider->scope->binding_count == 0u)
        return SCXML_COMPONENT_INVALID_ARGUMENT;
    if (provider->active)
        return SCXML_COMPONENT_BUSY;
    --provider->scope->binding_count;
    memset(provider, 0, sizeof(*provider));
    return SCXML_COMPONENT_OK;
}

static bool data_resource_binding_live(
    const scxml_component_data_resource_provider *provider) {
    return provider != NULL && provider->live &&
           scope_live(provider->scope) &&
           provider->scope->generation_id == provider->generation_id;
}

scxml_component_status scxml_component_data_resource_provider_bind(
    scxml_component_data_resource_provider *provider,
    scxml_component_scope *scope,
    const char *component_id,
    uint64_t required_capabilities) {
    salts_configurator_service service = {0};
    scxml_data_resource_provider interface_value =
        scxml_data_resource_provider_bind(NULL, NULL);
    salts_service_host_status status;
    cmeta_status projection_status;

    if (provider == NULL || provider->live ||
        !scope_live(scope) ||
        component_id == NULL || component_id[0] == '\0' ||
        scope->binding_count == SIZE_MAX)
        return SCXML_COMPONENT_INVALID_ARGUMENT;

    status = salts_service_host_scope_find_service_from(
        &scope->service_scope, component_id,
        scxml_data_resource_provider_interface(), &service);
    if (status != SALTS_SERVICE_HOST_OK)
        return status == SALTS_SERVICE_HOST_CONFIGURATOR_ERROR
            ? SCXML_COMPONENT_UNAVAILABLE
            : component_status(status);

    projection_status = scxml_data_resource_provider_borrow_from_object(
        service.object, service.interfaces, &interface_value);
    if (projection_status != CMETA_OK ||
        !scxml_data_resource_provider_valid(&interface_value))
        return SCXML_COMPONENT_UNAVAILABLE;
    if (!scxml_data_resource_provider_has(
            &interface_value, required_capabilities))
        return SCXML_COMPONENT_CAPABILITY_MISMATCH;

    memset(provider, 0, sizeof(*provider));
    provider->provider = interface_value;
    provider->scope = scope;
    provider->generation_id = scope->generation_id;
    provider->live = true;
    ++scope->binding_count;
    return SCXML_COMPONENT_OK;
}

static scxml_resource_status component_data_open(
    void *user, const char *uri, size_t uri_size, size_t max_bytes,
    scxml_data_resource_v2 *out) {
    scxml_component_data_resource_provider *provider =
        (scxml_component_data_resource_provider *)user;
    scxml_resource_status status;

    if (out != NULL) *out = (scxml_data_resource_v2){0};
    if (!data_resource_binding_live(provider) || provider->active ||
        uri == NULL || uri_size == 0u || out == NULL)
        return SCXML_RESOURCE_FAILED;

    status = scxml_data_resource_provider_open(
        &provider->provider, uri, uri_size, max_bytes, &provider->resource);
    if (status != SCXML_RESOURCE_OK) {
        provider->resource = (scxml_data_resource_v2){0};
        return status;
    }

    /* An accepted upstream lease must be settled even on invalid output.
       The explicit format is preserved for the existing DataBind runtime. */
    if (provider->resource.size > max_bytes ||
        (provider->resource.size != 0u && provider->resource.data == NULL)) {
        status = provider->resource.size > max_bytes
            ? SCXML_RESOURCE_LIMIT_EXCEEDED : SCXML_RESOURCE_INVALID_DATA;
        scxml_data_resource_provider_close(
            &provider->provider, &provider->resource);
        provider->resource = (scxml_data_resource_v2){0};
        return status;
    }

    provider->active = true;
    *out = (scxml_data_resource_v2){
        .data = provider->resource.data,
        .size = provider->resource.size,
        .format = provider->resource.format,
        .lease = provider
    };
    return SCXML_RESOURCE_OK;
}

static void component_data_close(void *user, scxml_data_resource_v2 *resource) {
    scxml_component_data_resource_provider *provider =
        (scxml_component_data_resource_provider *)user;
    if (!data_resource_binding_live(provider) || !provider->active ||
        resource == NULL || resource->lease != provider)
        return;
    scxml_data_resource_provider_close(
        &provider->provider, &provider->resource);
    provider->resource = (scxml_data_resource_v2){0};
    provider->active = false;
    *resource = (scxml_data_resource_v2){0};
}

static const scxml_data_resource_adapter_v2 COMPONENT_DATA_ADAPTER = {
    .abi_version = SCXML_DATA_RESOURCE_ADAPTER_ABI_V2,
    .struct_size = sizeof(scxml_data_resource_adapter_v2),
    .open = component_data_open,
    .close = component_data_close
};

const scxml_data_resource_adapter_v2 *scxml_component_data_resource_provider_adapter(
    const scxml_component_data_resource_provider *provider) {
    return data_resource_binding_live(provider) ? &COMPONENT_DATA_ADAPTER : NULL;
}

void *scxml_component_data_resource_provider_user(
    scxml_component_data_resource_provider *provider) {
    return data_resource_binding_live(provider) ? provider : NULL;
}

scxml_component_status scxml_component_data_resource_provider_destroy(
    scxml_component_data_resource_provider *provider) {
    if (!data_resource_binding_live(provider) ||
        provider->scope->binding_count == 0u)
        return SCXML_COMPONENT_INVALID_ARGUMENT;
    if (provider->active)
        return SCXML_COMPONENT_BUSY;
    --provider->scope->binding_count;
    memset(provider, 0, sizeof(*provider));
    return SCXML_COMPONENT_OK;
}
