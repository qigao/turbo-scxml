#include <scxml/provider.h>
#include <voicexml/provider.h>
#include <cmeta/service_host_provider_abi.h>
#include <cmeta/plugin_decl.h>

#include <string.h>

/* A genuine code-generation-specific DSO, not an executable-owned callback.
 * The caller borrows this provider only through its Component generation
 * Scope, and the dialog manager owns the document lease close ordering. */
cmeta_component(VoiceComponentDsoFixture,
    cmeta_provides(scxml_text_resource_provider)
    cmeta_provides(vxml_data_resource_provider));

static int marker = VOICE_COMPONENT_DSO_MARKER;
static bool document_open = false;
static const char voice_document[] =
    "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1'>"
    "<form id='main'><block><exit/></block></form></vxml>";
static const char voice_uri[] = "mem:voice-dso";

static scxml_resource_status open_document(
    void *self, const char *uri, size_t uri_size, size_t max_bytes,
    scxml_text_resource *out) {
    int *state = (int *)self;
    if (state != &marker || uri == NULL || out == NULL ||
        uri_size != sizeof(voice_uri) - 1u ||
        memcmp(uri, voice_uri, sizeof(voice_uri) - 1u) != 0 ||
        sizeof(voice_document) - 1u > max_bytes || document_open)
        return SCXML_RESOURCE_FAILED;
    document_open = true;
    ++marker;
    *out = (scxml_text_resource){
        .data = voice_document,
        .size = sizeof(voice_document) - 1u,
        .lease = self
    };
    return SCXML_RESOURCE_OK;
}

static void close_document(void *self, scxml_text_resource *resource) {
    if (self != &marker || resource == NULL ||
        resource->lease != &marker || !document_open)
        return;
    document_open = false;
    marker += 10;
    *resource = (scxml_text_resource){0};
}

CMETA_IMPLEMENTS(scxml_text_resource_provider, text_resource_impl, 0u,
    .open = open_document, .close = close_document);

/* The raw JSON bytes reside in this DSO; distinct generations return
 * distinct values. No shared executable-owned provider state is used. */
#define VOICE_STRINGIFY_INNER(x) #x
#define VOICE_STRINGIFY(x) VOICE_STRINGIFY_INNER(x)
static const char data_value[] = VOICE_STRINGIFY(VOICE_COMPONENT_DSO_MARKER);
static const char data_uri[] = "component.json";
static bool data_open = false;

static vxml_status open_data(
    void *self, const char *uri, size_t uri_size, size_t max_bytes,
    vxml_cmeta_data_resource_v1 *out) {
    if (self != &marker || uri == NULL || out == NULL ||
        uri_size != sizeof(data_uri) - 1u ||
        memcmp(uri, data_uri, uri_size) != 0 || data_open)
        return VXML_INVALID_ARGUMENT;
    if (sizeof(data_value) - 1u > max_bytes)
        return VXML_LIMIT_EXCEEDED;
    data_open = true;
    ++marker;
    *out = (vxml_cmeta_data_resource_v1){
        .data = data_value, .size = sizeof(data_value) - 1u,
        .format = VXML_CMETA_DATA_JSON, .lease = self
    };
    return VXML_OK;
}

static void close_data(void *self, vxml_cmeta_data_resource_v1 *resource) {
    if (self != &marker || resource == NULL ||
        resource->lease != self || !data_open)
        return;
    data_open = false;
    marker += 10;
    *resource = (vxml_cmeta_data_resource_v1){0};
}

static vxml_status open_data_v2(
    void *self, const vxml_cmeta_data_request_v2 *request,
    vxml_cmeta_data_resource_v1 *out) {
    if (request == NULL ||
        request->abi_version != VXML_CMETA_DATA_REQUEST_ABI_V2 ||
        request->struct_size < sizeof(*request) ||
        !request->has_timeout || request->timeout_us != UINT64_C(1000000) ||
        request->fetch_hint != VXML_CMETA_DATA_FETCH_HINT_SAFE ||
        !request->has_max_age || request->max_age_seconds != UINT64_C(3) ||
        !request->has_max_stale || request->max_stale_seconds != UINT64_C(9))
        return VXML_UNSUPPORTED_FEATURE;
    return open_data(
        self, request->uri, request->uri_size, request->max_bytes, out);
}

static vxml_status open_data_v3(
    void *self, const vxml_cmeta_data_request_v3 *request,
    vxml_cmeta_data_resource_v1 *out) {
    if (request == NULL ||
        request->abi_version != VXML_CMETA_DATA_REQUEST_ABI_V3 ||
        request->struct_size < sizeof(*request) ||
        request->method != VXML_SUBMIT_METHOD_POST ||
        request->enctype != VXML_SUBMIT_ENCTYPE_URLENCODED ||
        !request->has_timeout || request->timeout_us != UINT64_C(1000000) ||
        request->fetch_hint != VXML_CMETA_DATA_FETCH_HINT_SAFE ||
        !request->has_max_age || request->max_age_seconds != UINT64_C(3) ||
        !request->has_max_stale || request->max_stale_seconds != UINT64_C(9) ||
        request->field_count != 1u || request->fields == NULL ||
        request->fields[0].name_size != 5u ||
        request->fields[0].value_size != 1u ||
        request->fields[0].name == NULL || request->fields[0].value == NULL ||
        memcmp(request->fields[0].name, "value", 5u) != 0 ||
        memcmp(request->fields[0].value, "7", 1u) != 0)
        return VXML_UNSUPPORTED_FEATURE;
    return open_data(
        self, request->uri, request->uri_size, request->max_bytes, out);
}

CMETA_IMPLEMENTS(vxml_data_resource_provider, data_resource_impl, 0u,
    .open = open_data, .close = close_data,
    .open_v2 = open_data_v2, .open_v3 = open_data_v3);

static cmeta_status project(
    void *context, const cmeta_object_ref *object,
    const cmeta_interface_desc *expected,
    cmeta_interface_projection *out) {
    (void)context;
    if (object == NULL || out == NULL)
        return CMETA_INVALID_ARGUMENT;
    if (cmeta_interface_desc_equal(
            expected, vxml_data_resource_provider_interface())) {
        *out = (cmeta_interface_projection){
            sizeof(*out), vxml_data_resource_provider_interface(),
            object->object, &data_resource_impl_vtable
        };
        return CMETA_OK;
    }
    if (!cmeta_interface_desc_equal(
            expected, scxml_text_resource_provider_interface()))
        return CMETA_TRAIT_MISSING;
    *out = (cmeta_interface_projection){
        sizeof(*out), scxml_text_resource_provider_interface(),
        object->object, &text_resource_impl_vtable
    };
    return CMETA_OK;
}

static const cmeta_object_interface_provider interfaces = {
    sizeof(cmeta_object_interface_provider), NULL, project
};

static cmeta_status SALTS_CONFIGURATOR_CALL create(
    void *context, const cmeta_data_desc *config_data,
    const void *config_value,
    const salts_configurator_dependency *dependencies,
    size_t dependency_count, cmeta_object_ref *out) {
    (void)dependencies;
    if (context != &marker || config_data != NULL ||
        config_value != NULL || dependency_count != 0u || out == NULL)
        return CMETA_INVALID_ARGUMENT;
    return cmeta_object_borrow(out, context, &cmeta_data_int, NULL);
}

static const salts_configurator_provider_binding binding = {
    sizeof(salts_configurator_provider_binding),
    SALTS_CONFIGURATOR_PROVIDER_BINDING_ABI_VERSION,
    cmeta_component_meta(VoiceComponentDsoFixture),
    &marker, &interfaces, create, NULL, NULL
};

static const salts_configurator_provider_binding *get_binding(void *self) {
    return (const salts_configurator_provider_binding *)self;
}

CMETA_IMPLEMENTS(salts_service_host_provider, provider_impl, 0u,
    .get_binding = get_binding);

static salts_service_host_provider provider = {
    (void *)&binding, &provider_impl_vtable
};

#define VOICE_DSO_EXPORTS(X) \
    X(interface, (salts_service_host_provider, &provider), "component-provider", \
      SALTS_SERVICE_HOST_PROVIDER_CONTRACT_ID, \
      SALTS_SERVICE_HOST_PROVIDER_CONTRACT_VERSION, 0)

CMETA_PLUGIN_DECLARE(voice_component_resource_fixture,
    VOICE_COMPONENT_DSO_ID, (1,0,0), VOICE_DSO_EXPORTS,
    CMETA_PLUGIN_PASSIVE());
