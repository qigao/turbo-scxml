#ifndef TURBO_VOICEXML_QUICKJS_DOM_H
#define TURBO_VOICEXML_QUICKJS_DOM_H

#include "quickjs_sandbox.h"
#include "voicexml_internal.h"

typedef struct vxml_dom_binding vxml_dom_binding;

/* The Session owns the list and all decoded spans. Names borrow the Program.
 * Local bindings expire on form entry, document bindings on Session close. */
void vxml_dom_clear(vxml_dom_binding **bindings, bool include_document);
vxml_status vxml_dom_bind(
    vxml_dom_binding **bindings, const vxml_data_row *row,
    const vxml_cmeta_data_resource_v1 *resource,
    const xml_limits *limits, size_t byte_budget);
vxml_status vxml_dom_install(
    quickjs_sandbox_runtime *runtime, const vxml_dom_binding *bindings);

#endif
