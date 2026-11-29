#ifndef TURBO_VOICEXML_PROVIDER_H
#define TURBO_VOICEXML_PROVIDER_H

#include <voicexml/data_resource.h>
#include <scxml/provider.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Exact native reflection for the existing VoiceXML resource request ABI.
 * Reuse SCXML's canonical borrowed URI pointer descriptor. The request
 * structs and resource format remain VoiceXML-specific. */
#define VXML_PROVIDER_TYPE(name_, type_, kind_, id_) \
    static const cmeta_type_identity name_##_identity = CMETA_TYPE_ID_ATOM_INIT(id_); \
    static const cmeta_type_desc name_ = {#type_, sizeof(type_), CMETA_ALIGNOF(type_), \
        kind_, NULL, NULL, &name_##_identity}
#define VXML_PROVIDER_CONST(name_, type_, base_) \
    static const cmeta_type_identity name_##_identity = CMETA_TYPE_ID_CONST_INIT(&base_##_identity); \
    static const cmeta_type_desc name_ = {#type_, sizeof(type_), CMETA_ALIGNOF(type_), \
        CMETA_T_OBJECT, NULL, NULL, &name_##_identity}
#define VXML_PROVIDER_PTR(name_, type_, base_) \
    static const cmeta_type_identity name_##_identity = CMETA_TYPE_ID_POINTER_INIT(&base_##_identity); \
    static const cmeta_type_desc name_ = {#type_, sizeof(type_), CMETA_ALIGNOF(type_), \
        CMETA_T_POINTER, &base_, NULL, &name_##_identity}

VXML_PROVIDER_TYPE(vxml_abi_status, vxml_status, CMETA_T_INTEGER, "turboscxml.voicexml.status.v1");
VXML_PROVIDER_TYPE(vxml_abi_data_resource, vxml_cmeta_data_resource_v1, CMETA_T_OBJECT, "turboscxml.voicexml.data_resource.v1");
VXML_PROVIDER_PTR(vxml_abi_data_resource_ptr, vxml_cmeta_data_resource_v1 *, vxml_abi_data_resource);
VXML_PROVIDER_TYPE(vxml_abi_data_request_v2, vxml_cmeta_data_request_v2, CMETA_T_OBJECT, "turboscxml.voicexml.data_request.v2");
VXML_PROVIDER_CONST(vxml_abi_data_request_v2_const, const vxml_cmeta_data_request_v2, vxml_abi_data_request_v2);
VXML_PROVIDER_PTR(vxml_abi_data_request_v2_ptr, const vxml_cmeta_data_request_v2 *, vxml_abi_data_request_v2_const);
VXML_PROVIDER_TYPE(vxml_abi_data_request_v3, vxml_cmeta_data_request_v3, CMETA_T_OBJECT, "turboscxml.voicexml.data_request.v3");
VXML_PROVIDER_CONST(vxml_abi_data_request_v3_const, const vxml_cmeta_data_request_v3, vxml_abi_data_request_v3);
VXML_PROVIDER_PTR(vxml_abi_data_request_v3_ptr, const vxml_cmeta_data_request_v3 *, vxml_abi_data_request_v3_const);
#undef VXML_PROVIDER_PTR
#undef VXML_PROVIDER_CONST
#undef VXML_PROVIDER_TYPE

/* All three opens are explicit: a provider must implement the exact method
 * or return VXML_UNSUPPORTED_FEATURE. Never downgrade V3/V2 to V1.
 * A successful open owns one lease until close; failures publish no lease.
 * Transport policy and actual byte/format selection belong to the provider. */
#define VXML_DATA_RESOURCE_PROVIDER_METHODS(X, I) \
    X(I, FR4, vxml_status, open, io, &vxml_abi_status, CMETA_ABI_ENUM, CMETA_RESULT_VALUE, \
      (const char *, uri, CMETA_PARAM_IN | CMETA_PARAM_BORROWED, &scxml_abi_uri_ptr, CMETA_ABI_OBJECT_POINTER), \
      (size_t, uri_size, CMETA_PARAM_IN, &cmeta_type_size, CMETA_ABI_SCALAR), \
      (size_t, max_bytes, CMETA_PARAM_IN, &cmeta_type_size, CMETA_ABI_SCALAR), \
      (vxml_cmeta_data_resource_v1 *, out, CMETA_PARAM_OUT | CMETA_PARAM_BORROWED, &vxml_abi_data_resource_ptr, CMETA_ABI_OBJECT_POINTER)) \
    X(I, FV1, void, close, io, &cmeta_type_void, CMETA_ABI_VOID, \
      (vxml_cmeta_data_resource_v1 *, resource, CMETA_PARAM_INOUT | CMETA_PARAM_BORROWED, &vxml_abi_data_resource_ptr, CMETA_ABI_OBJECT_POINTER)) \
    X(I, FR2, vxml_status, open_v2, io, &vxml_abi_status, CMETA_ABI_ENUM, CMETA_RESULT_VALUE, \
      (const vxml_cmeta_data_request_v2 *, request, CMETA_PARAM_IN | CMETA_PARAM_BORROWED, &vxml_abi_data_request_v2_ptr, CMETA_ABI_OBJECT_POINTER), \
      (vxml_cmeta_data_resource_v1 *, out, CMETA_PARAM_OUT | CMETA_PARAM_BORROWED, &vxml_abi_data_resource_ptr, CMETA_ABI_OBJECT_POINTER)) \
    X(I, FR2, vxml_status, open_v3, io, &vxml_abi_status, CMETA_ABI_ENUM, CMETA_RESULT_VALUE, \
      (const vxml_cmeta_data_request_v3 *, request, CMETA_PARAM_IN | CMETA_PARAM_BORROWED, &vxml_abi_data_request_v3_ptr, CMETA_ABI_OBJECT_POINTER), \
      (vxml_cmeta_data_resource_v1 *, out, CMETA_PARAM_OUT | CMETA_PARAM_BORROWED, &vxml_abi_data_resource_ptr, CMETA_ABI_OBJECT_POINTER))

CMETA_INTERFACE(vxml_data_resource_provider, VXML_DATA_RESOURCE_PROVIDER_METHODS);
CMETA_OBJECT_INTERFACE_ADAPTER(vxml_data_resource_provider);

#ifdef __cplusplus
}
#endif

#endif /* TURBO_VOICEXML_PROVIDER_H */
