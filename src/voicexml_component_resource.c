#include <voicexml/component_resource.h>

#include <string.h>

static vxml_dialog_manager_status document_open(
    void *user, const char *source, size_t source_size,
    const char *media_type, size_t media_type_size, size_t max_bytes,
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
    .open_with_policy = NULL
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
