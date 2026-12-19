#ifndef TURBO_QUICKJS_DOM_H
#define TURBO_QUICKJS_DOM_H

#include "quickjs_sandbox.h"
#include <quickjs.h>
#include <xml_parser/xml_parser.h>

typedef struct dom_node dom_node;
typedef struct quickjs_dom_document {
    dom_node *nodes;
    size_t count, bytes;
    char *storage;
} quickjs_dom_document;

/* The caller uses its own allocator and XML reference policy. A zeroed
 * document owns both allocations even if parsing fails part way through. */
typedef struct quickjs_dom_ops {
    void *(*allocate)(size_t);
    void *(*resize)(void *, size_t);
    void (*release)(void *);
    bool (*decode)(xml_string_view, char *, size_t, size_t *);
} quickjs_dom_ops;

xml_status quickjs_dom_parse(
    quickjs_dom_document *doc, const char *input, size_t size,
    const xml_limits *limits, size_t remaining, const quickjs_dom_ops *ops);
void quickjs_dom_destroy(quickjs_dom_document *doc, const quickjs_dom_ops *ops);

/* One factory per working context. The result owns all JS strings and
 * outlives the native document. A missing name returns an unbound document. */
JSValue quickjs_dom_factory(JSContext *ctx);
JSValue quickjs_dom_build(
    quickjs_sandbox_runtime *runtime, const quickjs_dom_document *doc,
    JSValueConst factory, const char *name, size_t name_size);
#endif
