#include <voicexml/component_resource.h>

#include <string.h>

static vxml_dialog_manager_status document_open(
    void *user, const char *source, size_t source_size,
    const char *media_type, size_t media_type_size, size_t max_bytes,
    const vxml_document_fetch_policy_v1 *policy,
    vxml_dialog_document *out_document) {
    static const char expected_media[] = "application/voicexml+xml";
    scxml_component_text_resource_provider *binding =
        (scxml_component_text_resource_provider *)user;
    const char *data = NULL;
    size_t size = 0u;
    scxml_resource_status status;

    if (out_document != NULL)
        *out_document = (vxml_dialog_document){0};
    if (binding == NULL || out_document == NULL ||
        source == NULL || source_size == 0u || max_bytes == 0u ||
        media_type == NULL ||
        media_type_size != sizeof(expected_media) - 1u ||
        memcmp(media_type, expected_media, media_type_size) != 0)
        return VXML_DIALOG_MANAGER_INVALID_ARGUMENT;
    if (policy != NULL) {
        if (policy->abi_version != VXML_DOCUMENT_FETCH_POLICY_ABI_V1 ||
            policy->struct_size != sizeof(*policy))
            return VXML_DIALOG_MANAGER_INVALID_ARGUMENT;
        if (policy->has_timeout)
            return VXML_DIALOG_MANAGER_DOCUMENT_ERROR;
    }
    if (!binding->live)
        return VXML_DIALOG_MANAGER_INVALID_STATE;
    if (binding->active)
        return VXML_DIALOG_MANAGER_BUSY;

    status = scxml_component_text_resource_provider_open(
        binding, source, source_size, max_bytes, &data, &size);
    if (status != SCXML_RESOURCE_OK)
        return VXML_DIALOG_MANAGER_DOCUMENT_ERROR;

    *out_document = (vxml_dialog_document){
        .data = data, .size = size, .lease = binding};
    return VXML_DIALOG_MANAGER_OK;
}

static void document_close(void *user, vxml_dialog_document *document) {
    scxml_component_text_resource_provider *binding =
        (scxml_component_text_resource_provider *)user;
    if (binding == NULL || document == NULL || document->lease != binding)
        return;
    if (scxml_component_text_resource_provider_close(binding) ==
        SCXML_COMPONENT_OK)
        *document = (vxml_dialog_document){0};
}

static const vxml_dialog_document_adapter_v1 DOCUMENT_ADAPTER = {
    .abi_version = VXML_DIALOG_DOCUMENT_ADAPTER_ABI_V1,
    .struct_size = sizeof(vxml_dialog_document_adapter_v1),
    .open = document_open,
    .close = document_close,
    .supports_timeout = false
};

const vxml_dialog_document_adapter_v1 *vxml_component_document_adapter(void) {
    return &DOCUMENT_ADAPTER;
}

static bool script_utf8(const char *charset, size_t size) {
    static const char expected[] = "utf-8";
    if (charset == NULL || size != sizeof(expected) - 1u)
        return false;
    for (size_t i = 0u; i < size; ++i) {
        unsigned char value = (unsigned char)charset[i];
        if (value >= 'A' && value <= 'Z')
            value = (unsigned char)(value + 32u);
        if (value != (unsigned char)expected[i])
            return false;
    }
    return true;
}

static vxml_script_resource_status script_open(
    void *user, const char *uri, size_t uri_size,
    const char *charset, size_t charset_size, size_t max_bytes,
    vxml_script_source *out_source) {
    scxml_component_text_resource_provider *binding =
        (scxml_component_text_resource_provider *)user;
    const char *data = NULL;
    size_t size = 0u;
    scxml_resource_status status;

    if (out_source != NULL)
        *out_source = (vxml_script_source){0};
    if (binding == NULL || out_source == NULL ||
        uri == NULL || uri_size == 0u || max_bytes == 0u)
        return VXML_SCRIPT_RESOURCE_INVALID_ARGUMENT;
    if (!script_utf8(charset, charset_size))
        return VXML_SCRIPT_RESOURCE_UNSUPPORTED_CHARSET;
    if (!binding->live || binding->active)
        return VXML_SCRIPT_RESOURCE_PROVIDER_ERROR;

    status = scxml_component_text_resource_provider_open(
        binding, uri, uri_size, max_bytes, &data, &size);
    switch (status) {
    case SCXML_RESOURCE_OK:
        *out_source = (vxml_script_source){
            .data = data, .size = size, .lease = binding};
        return VXML_SCRIPT_RESOURCE_OK;
    case SCXML_RESOURCE_LIMIT_EXCEEDED:
        return VXML_SCRIPT_RESOURCE_LIMIT_EXCEEDED;
    case SCXML_RESOURCE_INVALID_DATA:
        return VXML_SCRIPT_RESOURCE_INVALID_DATA;
    default:
        return VXML_SCRIPT_RESOURCE_PROVIDER_ERROR;
    }
}

static void script_close(void *user, vxml_script_source *source) {
    scxml_component_text_resource_provider *binding =
        (scxml_component_text_resource_provider *)user;
    if (binding == NULL || source == NULL || source->lease != binding)
        return;
    if (scxml_component_text_resource_provider_close(binding) ==
        SCXML_COMPONENT_OK)
        *source = (vxml_script_source){0};
}

static const vxml_script_resource_adapter_v1 SCRIPT_ADAPTER = {
    .abi_version = VXML_SCRIPT_RESOURCE_ADAPTER_ABI_V1,
    .struct_size = sizeof(vxml_script_resource_adapter_v1),
    .open = script_open,
    .close = script_close
};

const vxml_script_resource_adapter_v1 *vxml_component_script_adapter(void) {
    return &SCRIPT_ADAPTER;
}

static bool data_binding_live(
    const vxml_component_data_resource_provider *provider) {
    return provider != NULL && provider->live &&
           provider->generation_id != UINT64_C(0) &&
           scxml_component_scope_generation_id(provider->scope) ==
               provider->generation_id;
}

scxml_component_status vxml_component_data_resource_provider_bind(
    vxml_component_data_resource_provider *provider,
    scxml_component_scope *scope,
    const char *component_id,
    uint64_t required_capabilities) {
    salts_configurator_service service = {0};
    vxml_data_resource_provider interface_value =
        vxml_data_resource_provider_bind(NULL, NULL);
    const uint64_t generation_id = scxml_component_scope_generation_id(scope);
    salts_service_host_status status;

    if (provider == NULL || provider->live || generation_id == UINT64_C(0) ||
        component_id == NULL || component_id[0] == '\0' ||
        scope->binding_count == SIZE_MAX)
        return SCXML_COMPONENT_INVALID_ARGUMENT;

    status = salts_service_host_scope_find_service_from(
        &scope->service_scope, component_id,
        vxml_data_resource_provider_interface(), &service);
    if (status != SALTS_SERVICE_HOST_OK) {
        if (status == SALTS_SERVICE_HOST_CONFIGURATOR_ERROR)
            return SCXML_COMPONENT_UNAVAILABLE;
        if (status == SALTS_SERVICE_HOST_BUSY)
            return SCXML_COMPONENT_BUSY;
        if (status == SALTS_SERVICE_HOST_INVALID_ARGUMENT)
            return SCXML_COMPONENT_INVALID_ARGUMENT;
        return SCXML_COMPONENT_ERROR;
    }
    if (vxml_data_resource_provider_borrow_from_object(
            service.object, service.interfaces, &interface_value) != CMETA_OK ||
        !vxml_data_resource_provider_valid(&interface_value))
        return SCXML_COMPONENT_UNAVAILABLE;
    if (!vxml_data_resource_provider_has(
            &interface_value, required_capabilities))
        return SCXML_COMPONENT_CAPABILITY_MISMATCH;

    memset(provider, 0, sizeof(*provider));
    provider->scope = scope;
    provider->generation_id = generation_id;
    provider->provider = interface_value;
    provider->live = true;
    ++scope->binding_count;
    return SCXML_COMPONENT_OK;
}

static vxml_status data_begin(
    vxml_component_data_resource_provider *provider,
    const char *uri, size_t uri_size, size_t max_bytes,
    vxml_cmeta_data_resource_v1 *out) {
    if (out != NULL) *out = (vxml_cmeta_data_resource_v1){0};
    if (out == NULL || uri == NULL || uri_size == 0u || max_bytes == 0u)
        return VXML_INVALID_ARGUMENT;
    if (!data_binding_live(provider) || provider->active)
        return VXML_INVALID_STATE;
    return VXML_OK;
}

static vxml_status data_finish(
    vxml_component_data_resource_provider *provider,
    vxml_status status, size_t max_bytes,
    vxml_cmeta_data_resource_v1 *out) {
    if (status != VXML_OK) {
        /* Never publish a failed acquisition. If a faulty provider supplied
         * a lease on failure, settle it here rather than leaking it. */
        if (provider->resource.lease != NULL)
            vxml_data_resource_provider_close(
                &provider->provider, &provider->resource);
        provider->resource = (vxml_cmeta_data_resource_v1){0};
        return status;
    }
    if (provider->resource.size > max_bytes ||
        provider->resource.lease == NULL ||
        (provider->resource.size != 0u && provider->resource.data == NULL)) {
        status = provider->resource.size > max_bytes
            ? VXML_LIMIT_EXCEEDED : VXML_INVALID_CONTRACT;
        /* An accepted acquisition is settled even on invalid output. */
        vxml_data_resource_provider_close(
            &provider->provider, &provider->resource);
        provider->resource = (vxml_cmeta_data_resource_v1){0};
        return status;
    }
    provider->active = true;
    *out = provider->resource;
    out->lease = provider;
    return VXML_OK;
}

static vxml_status component_data_open(
    void *user, const char *uri, size_t uri_size, size_t max_bytes,
    vxml_cmeta_data_resource_v1 *out) {
    vxml_component_data_resource_provider *provider =
        (vxml_component_data_resource_provider *)user;
    vxml_status status = data_begin(provider, uri, uri_size, max_bytes, out);
    if (status != VXML_OK) return status;
    status = vxml_data_resource_provider_open(
        &provider->provider, uri, uri_size, max_bytes, &provider->resource);
    return data_finish(provider, status, max_bytes, out);
}

static vxml_status component_data_open_v2(
    void *user, const vxml_cmeta_data_request_v2 *request,
    vxml_cmeta_data_resource_v1 *out) {
    vxml_component_data_resource_provider *provider =
        (vxml_component_data_resource_provider *)user;
    vxml_status status;
    if (out != NULL) *out = (vxml_cmeta_data_resource_v1){0};
    if (request == NULL ||
        request->abi_version != VXML_CMETA_DATA_REQUEST_ABI_V2 ||
        request->struct_size < sizeof(*request))
        return VXML_INVALID_ARGUMENT;
    status = data_begin(
        provider, request->uri, request->uri_size, request->max_bytes, out);
    if (status != VXML_OK) return status;
    status = vxml_data_resource_provider_open_v2(
        &provider->provider, request, &provider->resource);
    return data_finish(provider, status, request->max_bytes, out);
}

static vxml_status component_data_open_v3(
    void *user, const vxml_cmeta_data_request_v3 *request,
    vxml_cmeta_data_resource_v1 *out) {
    vxml_component_data_resource_provider *provider =
        (vxml_component_data_resource_provider *)user;
    vxml_status status;
    if (out != NULL) *out = (vxml_cmeta_data_resource_v1){0};
    if (request == NULL ||
        request->abi_version != VXML_CMETA_DATA_REQUEST_ABI_V3 ||
        request->struct_size < sizeof(*request) ||
        (request->field_count != 0u && request->fields == NULL))
        return VXML_INVALID_ARGUMENT;
    status = data_begin(
        provider, request->uri, request->uri_size, request->max_bytes, out);
    if (status != VXML_OK) return status;
    status = vxml_data_resource_provider_open_v3(
        &provider->provider, request, &provider->resource);
    return data_finish(provider, status, request->max_bytes, out);
}

static void component_data_close(void *user, vxml_cmeta_data_resource_v1 *resource) {
    vxml_component_data_resource_provider *provider =
        (vxml_component_data_resource_provider *)user;
    if (!data_binding_live(provider) || !provider->active ||
        resource == NULL || resource->lease != provider)
        return;
    vxml_data_resource_provider_close(
        &provider->provider, &provider->resource);
    provider->resource = (vxml_cmeta_data_resource_v1){0};
    provider->active = false;
    *resource = (vxml_cmeta_data_resource_v1){0};
}

static const vxml_cmeta_data_resource_adapter_v1 COMPONENT_DATA_ADAPTER = {
    .abi_version = VXML_CMETA_DATA_RESOURCE_ADAPTER_ABI_V1,
    .struct_size = sizeof(vxml_cmeta_data_resource_adapter_v1),
    .open = component_data_open,
    .close = component_data_close,
    .open_v2 = component_data_open_v2,
    .open_v3 = component_data_open_v3
};

const vxml_cmeta_data_resource_adapter_v1 *vxml_component_data_resource_provider_adapter(
    const vxml_component_data_resource_provider *provider) {
    return data_binding_live(provider) ? &COMPONENT_DATA_ADAPTER : NULL;
}

void *vxml_component_data_resource_provider_user(
    vxml_component_data_resource_provider *provider) {
    return data_binding_live(provider) ? provider : NULL;
}

scxml_component_status vxml_component_data_resource_provider_destroy(
    vxml_component_data_resource_provider *provider) {
    if (!data_binding_live(provider) || provider->scope->binding_count == 0u)
        return SCXML_COMPONENT_INVALID_ARGUMENT;
    if (provider->active)
        return SCXML_COMPONENT_BUSY;
    --provider->scope->binding_count;
    memset(provider, 0, sizeof(*provider));
    return SCXML_COMPONENT_OK;
}
