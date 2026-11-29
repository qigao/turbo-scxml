#ifndef TURBO_VOICEXML_COMPONENT_RESOURCE_H
#define TURBO_VOICEXML_COMPONENT_RESOURCE_H

#include <scxml/component.h>
#include <voicexml/resource.h>
#include <voicexml/script_resource.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Borrow a live, address-stable scxml_component_text_resource_provider as
 * vxml_dialog_document_adapter_v1 user. Link TurboSCXML::Component.
 *
 * This adapter admits application/voicexml+xml only. The canonical provider
 * owns URI authorization and supplies UTF-8 bytes; the adapter does not add
 * transport, URI resolution or cache state. An explicit timeout cannot be
 * represented by the text Resource Interface, so open_with_policy is absent.
 *
 * Use one dedicated binding per serialized document provider. Keep it live
 * until all borrowing DialogManagers and DocumentStores are destroyed.
 * Each successful open returns one move-only document lease; close it
 * exactly once before another open. Never mix direct binding open/close
 * calls with adapter operations or copy a live lease.
 */
const vxml_dialog_document_adapter_v1 *vxml_component_document_adapter(void);

/**
 * Borrow a dedicated, live text Resource binding as the script adapter user.
 * The canonical provider supplies decoded UTF-8 text. Only UTF-8 (ASCII
 * case-insensitive) is admitted; the ScriptResource resolver owns URI
 * normalization. No script cache, transcoding or execution is introduced.
 *
 * Keep the binding and scope live until all script leases are closed and
 * borrowing sessions/adapters are retired. Do not share one active binding
 * between document acquisition and script acquisition.
 */
const vxml_script_resource_adapter_v1 *vxml_component_script_adapter(void);

#ifdef __cplusplus
}
#endif

#endif /* TURBO_VOICEXML_COMPONENT_RESOURCE_H */
