#ifndef TURBO_VOICEXML_DATA_RESOURCE_H
#define TURBO_VOICEXML_DATA_RESOURCE_H

#include <voicexml/voicexml.h>

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Profile-neutral VoiceXML <data> provider ABI.
 *
 * CMeta and QuickJS share this single exact request/resource contract.
 * The provider boundary does not depend on DataBind or VoiceXMLCMeta.
 */
#define VXML_CMETA_DATA_RESOURCE_ADAPTER_ABI_V1 1u
#define VXML_CMETA_DATA_REQUEST_ABI_V3 3u

typedef enum vxml_cmeta_data_format {
    VXML_CMETA_DATA_JSON = 1,
    VXML_CMETA_DATA_YAML,
    VXML_CMETA_DATA_CSV,
    VXML_CMETA_DATA_XML,
    /* Only return this for UTF-8 XML after verifying that the requesting
     * VoiceXML document may expose the final response to its scripts.
     * The provider owns origin, redirect and access checks. Plain XML
     * grants no script access. */
    VXML_CMETA_DATA_XML_DOM
} vxml_cmeta_data_format;

typedef struct vxml_cmeta_data_resource_v1 {
    const void *data;
    size_t size;
    vxml_cmeta_data_format format;
    void *lease;
} vxml_cmeta_data_resource_v1;

typedef enum vxml_cmeta_data_fetch_hint {
    VXML_CMETA_DATA_FETCH_HINT_UNSPECIFIED = 0,
    VXML_CMETA_DATA_FETCH_HINT_PREFETCH,
    VXML_CMETA_DATA_FETCH_HINT_SAFE
} vxml_cmeta_data_fetch_hint;

typedef struct vxml_cmeta_data_field_v1 {
    const char *name;
    size_t name_size;
    const char *value;
    size_t value_size;
} vxml_cmeta_data_field_v1;

/*
 * One request for literal or evaluated URIs, policy, GET/POST and ordered
 * namelist fields. Enctype is ignored for GET; fields are callback-borrowed.
 * A provider that cannot honor a request returns an error without downgrade.
 */
typedef struct vxml_cmeta_data_request_v3 {
    uint32_t abi_version;
    size_t struct_size;
    const char *uri;
    size_t uri_size;
    size_t max_bytes;

    bool has_timeout;
    uint64_t timeout_us;
    vxml_cmeta_data_fetch_hint fetch_hint;
    bool has_max_age;
    uint64_t max_age_seconds;
    bool has_max_stale;
    uint64_t max_stale_seconds;

    vxml_submit_method method;
    vxml_submit_enctype enctype;
    const vxml_cmeta_data_field_v1 *fields;
    size_t field_count;
} vxml_cmeta_data_request_v3;

#define VXML_CMETA_DATA_REQUEST_V3_INIT \
    {VXML_CMETA_DATA_REQUEST_ABI_V3, \
     sizeof(vxml_cmeta_data_request_v3), \
     NULL, 0u, 0u, false, UINT64_C(0), \
     VXML_CMETA_DATA_FETCH_HINT_UNSPECIFIED, \
     false, UINT64_C(0), false, UINT64_C(0), \
     VXML_SUBMIT_METHOD_GET, VXML_SUBMIT_ENCTYPE_URLENCODED, \
     NULL, 0u}

/** Complete current adapter layout; one acquisition and one lease close. */
typedef struct vxml_cmeta_data_resource_adapter_v1 {
    uint32_t abi_version;
    size_t struct_size;
    vxml_status (*open)(
        void *user,
        const vxml_cmeta_data_request_v3 *request,
        vxml_cmeta_data_resource_v1 *out);
    void (*close)(
        void *user,
        vxml_cmeta_data_resource_v1 *resource);
} vxml_cmeta_data_resource_adapter_v1;

#ifdef __cplusplus
}
#endif

#endif /* TURBO_VOICEXML_DATA_RESOURCE_H */
