#ifndef TURBO_SCXML_COMPONENT_H
#define TURBO_SCXML_COMPONENT_H

#include <scxml/provider.h>
#include <cmeta/service_host.h>

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum scxml_component_status {
    SCXML_COMPONENT_OK = 0,
    SCXML_COMPONENT_INVALID_ARGUMENT,
    SCXML_COMPONENT_UNAVAILABLE,
    SCXML_COMPONENT_CAPABILITY_MISMATCH,
    SCXML_COMPONENT_BUSY,
    SCXML_COMPONENT_ERROR
} scxml_component_status;

typedef struct scxml_component_scope {
    salts_service_host_scope service_scope;
    uint64_t generation_id;
    size_t binding_count;
    bool live;
} scxml_component_scope;

typedef struct scxml_component_event_io_provider {
    scxml_component_scope *scope;
    uint64_t generation_id;
    scxml_event_io_adapter_bridge bridge;
    bool live;
} scxml_component_event_io_provider;

typedef struct scxml_component_invoke_provider {
    scxml_component_scope *scope;
    uint64_t generation_id;
    scxml_invoke_adapter_bridge bridge;
    bool live;
} scxml_component_invoke_provider;

/**
 * Address-stable, single-owner binding of a canonical text Resource Interface.
 * A live binding pins its Scope even while no document is open. Exactly one
 * resource may be outstanding; close it before destroying the binding.
 * Zero-initialize before bind; do not copy, move or access concurrently.
 */
typedef struct scxml_component_text_resource_provider {
    scxml_component_scope *scope;
    uint64_t generation_id;
    scxml_text_resource_provider provider;
    scxml_text_resource resource;
    bool live;
    bool active;
} scxml_component_text_resource_provider;

/**
 * Address-stable binding of the canonical raw DataBind Resource Interface.
 * One successful adapter open owns one upstream lease until adapter close.
 * No parser, format inference or data model is owned by this binding.
 * Zero-initialize before bind. Do not copy, move or use concurrently.
 */
typedef struct scxml_component_data_resource_provider {
    scxml_component_scope *scope;
    uint64_t generation_id;
    scxml_data_resource_provider provider;
    scxml_data_resource_v2 resource;
    bool live;
    bool active;
} scxml_component_data_resource_provider;

const char *scxml_component_status_string(scxml_component_status status);

scxml_component_status scxml_component_scope_acquire(
    scxml_component_scope *scope,
    salts_service_host_runtime *runtime);

scxml_component_status scxml_component_scope_release(
    scxml_component_scope *scope);

uint64_t scxml_component_scope_generation_id(
    const scxml_component_scope *scope);

scxml_component_status scxml_component_event_io_provider_bind(
    scxml_component_event_io_provider *provider,
    scxml_component_scope *scope,
    const char *component_id,
    uint64_t required_capabilities);

const scxml_event_io_adapter *scxml_component_event_io_provider_adapter(
    const scxml_component_event_io_provider *provider);

void *scxml_component_event_io_provider_user(
    scxml_component_event_io_provider *provider);

scxml_component_status scxml_component_event_io_provider_destroy(
    scxml_component_event_io_provider *provider);

scxml_component_status scxml_component_invoke_provider_bind(
    scxml_component_invoke_provider *provider,
    scxml_component_scope *scope,
    const char *component_id,
    uint64_t required_capabilities);

const scxml_invoke_adapter *scxml_component_invoke_provider_adapter(
    const scxml_component_invoke_provider *provider);

void *scxml_component_invoke_provider_user(
    scxml_component_invoke_provider *provider);

scxml_component_status scxml_component_invoke_provider_destroy(
    scxml_component_invoke_provider *provider);

scxml_component_status scxml_component_text_resource_provider_bind(
    scxml_component_text_resource_provider *provider,
    scxml_component_scope *scope,
    const char *component_id,
    uint64_t required_capabilities);

/**
 * Open one synchronous bounded resource. On success the borrowed bytes
 * remain valid until close; the upstream lease stays inside the binding.
 * Failure publishes no bytes. An already-active binding refuses another open
 * without calling the provider. No transport or media policy is inferred.
 */
scxml_resource_status scxml_component_text_resource_provider_open(
    scxml_component_text_resource_provider *provider,
    const char *uri, size_t uri_size, size_t max_bytes,
    const char **out_data, size_t *out_size);

scxml_component_status scxml_component_text_resource_provider_close(
    scxml_component_text_resource_provider *provider);

/** BUSY while a resource is open. The caller first retires every borrower. */
scxml_component_status scxml_component_text_resource_provider_destroy(
    scxml_component_text_resource_provider *provider);

scxml_component_status scxml_component_data_resource_provider_bind(
    scxml_component_data_resource_provider *provider,
    scxml_component_scope *scope,
    const char *component_id,
    uint64_t required_capabilities);

/**
 * Use the returned V2 adapter and binding user in CMeta Session options.
 * A successful open returns a move-only lease; close it exactly once.
 * Retire all borrowing Sessions before destroying the binding.
 */
const scxml_data_resource_adapter_v2 *scxml_component_data_resource_provider_adapter(
    const scxml_component_data_resource_provider *provider);

void *scxml_component_data_resource_provider_user(
    scxml_component_data_resource_provider *provider);

/** BUSY while a resource lease remains active. */
scxml_component_status scxml_component_data_resource_provider_destroy(
    scxml_component_data_resource_provider *provider);

#ifdef __cplusplus
}
#endif

#endif /* TURBO_SCXML_COMPONENT_H */
