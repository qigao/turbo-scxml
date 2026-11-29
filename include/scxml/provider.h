#ifndef TURBO_SCXML_PROVIDER_H
#define TURBO_SCXML_PROVIDER_H

#include <scxml/scxml.h>
#include <cmeta/interface.h>
#include <cmeta/object_interface.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Exact reflected native contracts for static and ServiceHost DSO providers.
 * The metadata describes the existing typed calls; no new vtable slots.
 * All pointer arguments are borrowed for the call. Effect tickets transfer
 * only through the existing accepted-result protocol in scxml.h. */
#define SCXML_PROVIDER_TYPE(name_, type_, kind_, id_) \
    static const cmeta_type_identity name_##_identity = CMETA_TYPE_ID_ATOM_INIT(id_); \
    static const cmeta_type_desc name_ = {#type_, sizeof(type_), CMETA_ALIGNOF(type_), \
        kind_, NULL, NULL, &name_##_identity}
#define SCXML_PROVIDER_PTR(name_, type_, base_) \
    static const cmeta_type_identity name_##_identity = CMETA_TYPE_ID_POINTER_INIT(&base_##_identity); \
    static const cmeta_type_desc name_ = {#type_, sizeof(type_), CMETA_ALIGNOF(type_), \
        CMETA_T_POINTER, &base_, NULL, &name_##_identity}
#define SCXML_PROVIDER_CONST(name_, type_, base_) \
    static const cmeta_type_identity name_##_identity = CMETA_TYPE_ID_CONST_INIT(&base_##_identity); \
    static const cmeta_type_desc name_ = {#type_, sizeof(type_), CMETA_ALIGNOF(type_), \
        CMETA_T_OBJECT, NULL, NULL, &name_##_identity}
SCXML_PROVIDER_TYPE(scxml_abi_send_request, scxml_send_request, CMETA_T_OBJECT, "turboscxml.scxml_send_request.v1");
SCXML_PROVIDER_CONST(scxml_abi_send_request_const, const scxml_send_request, scxml_abi_send_request);
SCXML_PROVIDER_PTR(scxml_abi_send_request_ptr, const scxml_send_request *, scxml_abi_send_request_const);
SCXML_PROVIDER_TYPE(scxml_abi_cancel_request, scxml_cancel_request, CMETA_T_OBJECT, "turboscxml.scxml_cancel_request.v1");
SCXML_PROVIDER_CONST(scxml_abi_cancel_request_const, const scxml_cancel_request, scxml_abi_cancel_request);
SCXML_PROVIDER_PTR(scxml_abi_cancel_request_ptr, const scxml_cancel_request *, scxml_abi_cancel_request_const);
SCXML_PROVIDER_TYPE(scxml_abi_invoke_start, scxml_invoke_start_request, CMETA_T_OBJECT, "turboscxml.scxml_invoke_start_request.v1");
SCXML_PROVIDER_CONST(scxml_abi_invoke_start_const, const scxml_invoke_start_request, scxml_abi_invoke_start);
SCXML_PROVIDER_PTR(scxml_abi_invoke_start_ptr, const scxml_invoke_start_request *, scxml_abi_invoke_start_const);
SCXML_PROVIDER_TYPE(scxml_abi_invoke_cancel, scxml_invoke_cancel_request, CMETA_T_OBJECT, "turboscxml.scxml_invoke_cancel_request.v1");
SCXML_PROVIDER_CONST(scxml_abi_invoke_cancel_const, const scxml_invoke_cancel_request, scxml_abi_invoke_cancel);
SCXML_PROVIDER_PTR(scxml_abi_invoke_cancel_ptr, const scxml_invoke_cancel_request *, scxml_abi_invoke_cancel_const);
SCXML_PROVIDER_TYPE(scxml_abi_invoke_forward, scxml_invoke_forward_request, CMETA_T_OBJECT, "turboscxml.scxml_invoke_forward_request.v1");
SCXML_PROVIDER_CONST(scxml_abi_invoke_forward_const, const scxml_invoke_forward_request, scxml_abi_invoke_forward);
SCXML_PROVIDER_PTR(scxml_abi_invoke_forward_ptr, const scxml_invoke_forward_request *, scxml_abi_invoke_forward_const);
SCXML_PROVIDER_TYPE(scxml_abi_effect_ticket, cflow_statechart_effect_ticket, CMETA_T_OBJECT, "turboscxml.cflow_effect_ticket.v1");
SCXML_PROVIDER_PTR(scxml_abi_effect_ticket_ptr, cflow_statechart_effect_ticket *, scxml_abi_effect_ticket);
SCXML_PROVIDER_TYPE(scxml_abi_data_resource, scxml_data_resource_v2, CMETA_T_OBJECT, "turboscxml.scxml_data_resource.v2");
SCXML_PROVIDER_PTR(scxml_abi_data_resource_ptr, scxml_data_resource_v2 *, scxml_abi_data_resource);
SCXML_PROVIDER_TYPE(scxml_abi_text_resource, scxml_text_resource, CMETA_T_OBJECT, "turboscxml.scxml_text_resource.v1");
SCXML_PROVIDER_PTR(scxml_abi_text_resource_ptr, scxml_text_resource *, scxml_abi_text_resource);
SCXML_PROVIDER_TYPE(scxml_abi_adapter_status, scxml_adapter_status, CMETA_T_INTEGER, "turboscxml.adapter_status.v1");
SCXML_PROVIDER_TYPE(scxml_abi_resource_status, scxml_resource_status, CMETA_T_INTEGER, "turboscxml.resource_status.v1");
SCXML_PROVIDER_TYPE(scxml_abi_bool, bool, CMETA_T_BOOL, "turboscxml.native.bool");
SCXML_PROVIDER_TYPE(scxml_abi_char, char, CMETA_T_INTEGER, "turboscxml.native.char");
static const cmeta_type_identity scxml_abi_const_char_identity = CMETA_TYPE_ID_CONST_INIT(&scxml_abi_char_identity);
static const cmeta_type_desc scxml_abi_const_char = {"const char", sizeof(char), CMETA_ALIGNOF(char),
    CMETA_T_INTEGER, NULL, NULL, &scxml_abi_const_char_identity};
SCXML_PROVIDER_PTR(scxml_abi_uri_ptr, const char *, scxml_abi_const_char);
SCXML_PROVIDER_PTR(scxml_abi_error_ptr, const char **, scxml_abi_uri_ptr);
#undef SCXML_PROVIDER_CONST
#undef SCXML_PROVIDER_PTR
#undef SCXML_PROVIDER_TYPE

#define SCXML_EVENT_IO_PROVIDER_METHODS(X, I) \
    X(I, FR3, scxml_adapter_status, prepare_send, io, &scxml_abi_adapter_status, CMETA_ABI_ENUM, CMETA_RESULT_VALUE, \
      (const scxml_send_request *, request, CMETA_PARAM_IN | CMETA_PARAM_BORROWED, &scxml_abi_send_request_ptr, CMETA_ABI_OBJECT_POINTER), \
      (cflow_statechart_effect_ticket *, out_ticket, CMETA_PARAM_OUT | CMETA_PARAM_BORROWED, &scxml_abi_effect_ticket_ptr, CMETA_ABI_OBJECT_POINTER), \
      (const char **, out_error, CMETA_PARAM_OUT | CMETA_PARAM_BORROWED, &scxml_abi_error_ptr, CMETA_ABI_OBJECT_POINTER)) \
    X(I, FR3, scxml_adapter_status, prepare_cancel, io, &scxml_abi_adapter_status, CMETA_ABI_ENUM, CMETA_RESULT_VALUE, \
      (const scxml_cancel_request *, request, CMETA_PARAM_IN | CMETA_PARAM_BORROWED, &scxml_abi_cancel_request_ptr, CMETA_ABI_OBJECT_POINTER), \
      (cflow_statechart_effect_ticket *, out_ticket, CMETA_PARAM_OUT | CMETA_PARAM_BORROWED, &scxml_abi_effect_ticket_ptr, CMETA_ABI_OBJECT_POINTER), \
      (const char **, out_error, CMETA_PARAM_OUT | CMETA_PARAM_BORROWED, &scxml_abi_error_ptr, CMETA_ABI_OBJECT_POINTER)) \
    X(I, FV0, void, close, io, &cmeta_type_void, CMETA_ABI_VOID) \
    X(I, FR0, bool, is_quiescent, io, &scxml_abi_bool, CMETA_ABI_SCALAR, CMETA_RESULT_VALUE)

CMETA_INTERFACE(scxml_event_io_provider, SCXML_EVENT_IO_PROVIDER_METHODS);

#define SCXML_INVOKE_PROVIDER_METHODS(X, I) \
    X(I, FR3, scxml_adapter_status, prepare_start, io, &scxml_abi_adapter_status, CMETA_ABI_ENUM, CMETA_RESULT_VALUE, \
      (const scxml_invoke_start_request *, request, CMETA_PARAM_IN | CMETA_PARAM_BORROWED, &scxml_abi_invoke_start_ptr, CMETA_ABI_OBJECT_POINTER), \
      (cflow_statechart_effect_ticket *, out_ticket, CMETA_PARAM_OUT | CMETA_PARAM_BORROWED, &scxml_abi_effect_ticket_ptr, CMETA_ABI_OBJECT_POINTER), \
      (const char **, out_error, CMETA_PARAM_OUT | CMETA_PARAM_BORROWED, &scxml_abi_error_ptr, CMETA_ABI_OBJECT_POINTER)) \
    X(I, FR3, scxml_adapter_status, prepare_cancel, io, &scxml_abi_adapter_status, CMETA_ABI_ENUM, CMETA_RESULT_VALUE, \
      (const scxml_invoke_cancel_request *, request, CMETA_PARAM_IN | CMETA_PARAM_BORROWED, &scxml_abi_invoke_cancel_ptr, CMETA_ABI_OBJECT_POINTER), \
      (cflow_statechart_effect_ticket *, out_ticket, CMETA_PARAM_OUT | CMETA_PARAM_BORROWED, &scxml_abi_effect_ticket_ptr, CMETA_ABI_OBJECT_POINTER), \
      (const char **, out_error, CMETA_PARAM_OUT | CMETA_PARAM_BORROWED, &scxml_abi_error_ptr, CMETA_ABI_OBJECT_POINTER)) \
    X(I, FR3, scxml_adapter_status, prepare_forward, io, &scxml_abi_adapter_status, CMETA_ABI_ENUM, CMETA_RESULT_VALUE, \
      (const scxml_invoke_forward_request *, request, CMETA_PARAM_IN | CMETA_PARAM_BORROWED, &scxml_abi_invoke_forward_ptr, CMETA_ABI_OBJECT_POINTER), \
      (cflow_statechart_effect_ticket *, out_ticket, CMETA_PARAM_OUT | CMETA_PARAM_BORROWED, &scxml_abi_effect_ticket_ptr, CMETA_ABI_OBJECT_POINTER), \
      (const char **, out_error, CMETA_PARAM_OUT | CMETA_PARAM_BORROWED, &scxml_abi_error_ptr, CMETA_ABI_OBJECT_POINTER)) \
    X(I, FV0, void, close, io, &cmeta_type_void, CMETA_ABI_VOID) \
    X(I, FR0, bool, is_quiescent, io, &scxml_abi_bool, CMETA_ABI_SCALAR, CMETA_RESULT_VALUE)

CMETA_INTERFACE(scxml_invoke_provider, SCXML_INVOKE_PROVIDER_METHODS);

#define SCXML_DATA_RESOURCE_PROVIDER_METHODS(X, I) \
    X(I, FR4, scxml_resource_status, open, io, &scxml_abi_resource_status, CMETA_ABI_ENUM, CMETA_RESULT_VALUE, \
      (const char *, uri, CMETA_PARAM_IN | CMETA_PARAM_BORROWED, &scxml_abi_uri_ptr, CMETA_ABI_OBJECT_POINTER), \
      (size_t, uri_size, CMETA_PARAM_IN, &cmeta_type_size, CMETA_ABI_SCALAR), \
      (size_t, max_bytes, CMETA_PARAM_IN, &cmeta_type_size, CMETA_ABI_SCALAR), \
      (scxml_data_resource_v2 *, out, CMETA_PARAM_OUT | CMETA_PARAM_BORROWED, &scxml_abi_data_resource_ptr, CMETA_ABI_OBJECT_POINTER)) \
    X(I, FV1, void, close, io, &cmeta_type_void, CMETA_ABI_VOID, \
      (scxml_data_resource_v2 *, resource, CMETA_PARAM_INOUT | CMETA_PARAM_BORROWED, &scxml_abi_data_resource_ptr, CMETA_ABI_OBJECT_POINTER))

CMETA_INTERFACE(scxml_data_resource_provider, SCXML_DATA_RESOURCE_PROVIDER_METHODS);

#define SCXML_TEXT_RESOURCE_PROVIDER_METHODS(X, I) \
    X(I, FR4, scxml_resource_status, open, io, &scxml_abi_resource_status, CMETA_ABI_ENUM, CMETA_RESULT_VALUE, \
      (const char *, uri, CMETA_PARAM_IN | CMETA_PARAM_BORROWED, &scxml_abi_uri_ptr, CMETA_ABI_OBJECT_POINTER), \
      (size_t, uri_size, CMETA_PARAM_IN, &cmeta_type_size, CMETA_ABI_SCALAR), \
      (size_t, max_bytes, CMETA_PARAM_IN, &cmeta_type_size, CMETA_ABI_SCALAR), \
      (scxml_text_resource *, out, CMETA_PARAM_OUT | CMETA_PARAM_BORROWED, &scxml_abi_text_resource_ptr, CMETA_ABI_OBJECT_POINTER)) \
    X(I, FV1, void, close, io, &cmeta_type_void, CMETA_ABI_VOID, \
      (scxml_text_resource *, resource, CMETA_PARAM_INOUT | CMETA_PARAM_BORROWED, &scxml_abi_text_resource_ptr, CMETA_ABI_OBJECT_POINTER))

CMETA_INTERFACE(scxml_text_resource_provider, SCXML_TEXT_RESOURCE_PROVIDER_METHODS);

/* Canonical ObjectRef projections used by Salts Component generations. */
CMETA_OBJECT_INTERFACE_ADAPTER(scxml_event_io_provider);
CMETA_OBJECT_INTERFACE_ADAPTER(scxml_invoke_provider);
CMETA_OBJECT_INTERFACE_ADAPTER(scxml_data_resource_provider);
CMETA_OBJECT_INTERFACE_ADAPTER(scxml_text_resource_provider);

/*
 * Static adapter -> canonical CMeta Interface bridge.
 *
 * The adapter ops are copied. adapter_user remains borrowed through every
 * interface call. The bridge object must therefore outlive all borrowers.
 */
typedef struct scxml_event_io_provider_bridge {
    scxml_event_io_adapter adapter;
    void *adapter_user;
    scxml_event_io_provider_vtable vtable;
    scxml_event_io_provider provider;
} scxml_event_io_provider_bridge;

bool scxml_event_io_provider_bridge_init(
    scxml_event_io_provider_bridge *bridge,
    const scxml_event_io_adapter *adapter,
    void *adapter_user);

scxml_event_io_provider *scxml_event_io_provider_bridge_get(
    scxml_event_io_provider_bridge *bridge);

typedef struct scxml_invoke_provider_bridge {
    scxml_invoke_adapter adapter;
    void *adapter_user;
    scxml_invoke_provider_vtable vtable;
    scxml_invoke_provider provider;
} scxml_invoke_provider_bridge;

bool scxml_invoke_provider_bridge_init(
    scxml_invoke_provider_bridge *bridge,
    const scxml_invoke_adapter *adapter,
    void *adapter_user);

scxml_invoke_provider *scxml_invoke_provider_bridge_get(
    scxml_invoke_provider_bridge *bridge);

/*
 * Canonical CMeta Interface -> existing session-facing adapter bridge.
 *
 * The provider handle is copied but its self/vtable remain borrowed. The
 * bridge must outlive the SCXML session because session initialization copies
 * adapter ops and retains the returned user pointer through destruction.
 */
typedef struct scxml_event_io_adapter_bridge {
    scxml_event_io_provider provider;
    scxml_event_io_adapter adapter;
} scxml_event_io_adapter_bridge;

bool scxml_event_io_adapter_bridge_init(
    scxml_event_io_adapter_bridge *bridge,
    const scxml_event_io_provider *provider);

const scxml_event_io_adapter *scxml_event_io_adapter_bridge_get(
    const scxml_event_io_adapter_bridge *bridge);

void *scxml_event_io_adapter_bridge_user(
    scxml_event_io_adapter_bridge *bridge);

typedef struct scxml_invoke_adapter_bridge {
    scxml_invoke_provider provider;
    scxml_invoke_adapter adapter;
} scxml_invoke_adapter_bridge;

bool scxml_invoke_adapter_bridge_init(
    scxml_invoke_adapter_bridge *bridge,
    const scxml_invoke_provider *provider);

const scxml_invoke_adapter *scxml_invoke_adapter_bridge_get(
    const scxml_invoke_adapter_bridge *bridge);

void *scxml_invoke_adapter_bridge_user(
    scxml_invoke_adapter_bridge *bridge);

typedef struct scxml_data_resource_provider_bridge {
    scxml_data_resource_adapter_v2 adapter;
    void *adapter_user;
    scxml_data_resource_provider_vtable vtable;
    scxml_data_resource_provider provider;
} scxml_data_resource_provider_bridge;

bool scxml_data_resource_provider_bridge_init(
    scxml_data_resource_provider_bridge *bridge,
    const scxml_data_resource_adapter_v2 *adapter,
    void *adapter_user);

scxml_data_resource_provider *scxml_data_resource_provider_bridge_get(
    scxml_data_resource_provider_bridge *bridge);

typedef struct scxml_data_resource_adapter_bridge {
    scxml_data_resource_provider provider;
    scxml_data_resource_adapter_v2 adapter;
} scxml_data_resource_adapter_bridge;

bool scxml_data_resource_adapter_bridge_init(
    scxml_data_resource_adapter_bridge *bridge,
    const scxml_data_resource_provider *provider);

const scxml_data_resource_adapter_v2 *scxml_data_resource_adapter_bridge_get(
    const scxml_data_resource_adapter_bridge *bridge);

void *scxml_data_resource_adapter_bridge_user(
    scxml_data_resource_adapter_bridge *bridge);

typedef struct scxml_text_resource_provider_bridge {
    scxml_text_resource_adapter_v1 adapter;
    void *adapter_user;
    scxml_text_resource_provider_vtable vtable;
    scxml_text_resource_provider provider;
} scxml_text_resource_provider_bridge;

bool scxml_text_resource_provider_bridge_init(
    scxml_text_resource_provider_bridge *bridge,
    const scxml_text_resource_adapter_v1 *adapter,
    void *adapter_user);

scxml_text_resource_provider *scxml_text_resource_provider_bridge_get(
    scxml_text_resource_provider_bridge *bridge);

typedef struct scxml_text_resource_adapter_bridge {
    scxml_text_resource_provider provider;
    scxml_text_resource_adapter_v1 adapter;
} scxml_text_resource_adapter_bridge;

bool scxml_text_resource_adapter_bridge_init(
    scxml_text_resource_adapter_bridge *bridge,
    const scxml_text_resource_provider *provider);

const scxml_text_resource_adapter_v1 *scxml_text_resource_adapter_bridge_get(
    const scxml_text_resource_adapter_bridge *bridge);

void *scxml_text_resource_adapter_bridge_user(
    scxml_text_resource_adapter_bridge *bridge);

#ifdef __cplusplus
}
#endif

#endif /* TURBO_SCXML_PROVIDER_H */
