#include "voicexml_quickjs_dom.h"
#include "voicexml_allocator.h"
#include "quickjs_dom.h"

#include <string.h>

static const quickjs_dom_ops dom_ops = {
    vxml_malloc, vxml_realloc, vxml_free, vxml_decode_entities};

struct vxml_dom_binding {
    const vxml_data_row *row;
    vxml_dom_binding *next;
    quickjs_dom_document document;
};

static void binding_free(vxml_dom_binding *binding) {
    quickjs_dom_destroy(&binding->document, &dom_ops);
    vxml_free(binding);
}

void vxml_dom_clear(vxml_dom_binding **bindings, bool include_document) {
    while (*bindings != NULL) {
        vxml_dom_binding *item = *bindings;
        if (!include_document && item->row->placement == VXML_DATA_DOCUMENT) {
            bindings = &item->next;
            continue;
        }
        *bindings = item->next;
        binding_free(item);
    }
}

vxml_status vxml_dom_bind(
    vxml_dom_binding **bindings, const vxml_data_row *row,
    const vxml_cmeta_data_resource_v1 *resource, const xml_limits *limits,
    size_t byte_budget) {
    if (resource->size == 0u) return VXML_XML_ERROR;
    if (resource->size > limits->max_input_bytes) return VXML_LIMIT_EXCEEDED;
    size_t nodes = limits->max_nodes;
    vxml_dom_binding **slot = NULL;
    for (vxml_dom_binding **it = bindings; *it != NULL; it = &(*it)->next) {
        const vxml_dom_binding *old = *it;
        if (old->row->name_size == row->name_size &&
            memcmp(old->row->name, row->name, row->name_size) == 0) {
            if (old->row->placement != row->placement) return VXML_SEMANTIC_ERROR;
            slot = it;
            continue;
        }
        if (old->document.bytes > byte_budget || old->document.count > nodes) return VXML_LIMIT_EXCEEDED;
        byte_budget -= old->document.bytes;
        nodes -= old->document.count;
    }
    if (resource->size > byte_budget || nodes == 0u) return VXML_LIMIT_EXCEEDED;
    vxml_dom_binding *doc = vxml_calloc(1u, sizeof(*doc));
    if (doc == NULL) return VXML_ALLOCATION_FAILED;
    doc->row = row;
    vxml_status status = vxml_validate_xml_characters(resource->data, resource->size, NULL);
    if (status == VXML_OK)
        status = vxml_map_xml_status(quickjs_dom_parse(
            &doc->document, resource->data, resource->size, limits, nodes, &dom_ops));
    if (status != VXML_OK) {
        binding_free(doc);
        return status;
    }
    if (slot != NULL) {
        doc->next = (*slot)->next;
        binding_free(*slot);
    } else {
        slot = bindings;
        doc->next = *slot;
    }
    *slot = doc;
    return VXML_OK;
}

vxml_status vxml_dom_install(
    quickjs_sandbox_runtime *runtime, const vxml_dom_binding *bindings) {
    if (bindings == NULL) return VXML_OK;
    const bool owned = quickjs_sandbox_deadline_begin(
        runtime, runtime->options.max_eval_milliseconds);
    JSContext *ctx = runtime->context;
    vxml_status status = VXML_OK;
    JSValue factory = quickjs_dom_factory(ctx);
    if (JS_IsException(factory)) {
        status = quickjs_sandbox_exception(runtime, NULL, 0u) == QUICKJS_SANDBOX_LIMIT_EXCEEDED
            ? VXML_LIMIT_EXCEEDED : VXML_SEMANTIC_ERROR;
    } else {
        for (const vxml_dom_binding *doc = bindings; doc != NULL; doc = doc->next) {
            JSValue value = quickjs_dom_build(
                runtime, &doc->document, factory, doc->row->name, doc->row->name_size);
            if (JS_IsException(value)) {
                status = quickjs_sandbox_deadline_expired(runtime) ||
                    quickjs_sandbox_exception(runtime, NULL, 0u) == QUICKJS_SANDBOX_LIMIT_EXCEEDED
                    ? VXML_LIMIT_EXCEEDED : VXML_SEMANTIC_ERROR;
                break;
            }
            JS_FreeValue(ctx, value);
        }
        JS_FreeValue(ctx, factory);
    }
    if (status == VXML_OK && quickjs_sandbox_deadline_expired(runtime))
        status = VXML_LIMIT_EXCEEDED;
    quickjs_sandbox_deadline_end(runtime, owned);
    return status;
}
