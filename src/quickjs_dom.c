#include "quickjs_dom.h"
#include <xml_parser/xml_sax.h>
#include <string.h>

/* DOM Level 2 node codes. Index zero denotes the synthesized Document. */
enum {
    DOM_ELEMENT = 1, DOM_ATTRIBUTE = 2, DOM_TEXT = 3, DOM_CDATA = 4,
    DOM_PI = 7, DOM_COMMENT = 8
};

struct dom_node {
    uint32_t parent;
    int kind;
    xml_string_view name, value;
};

typedef struct dom_builder {
    quickjs_dom_document *binding;
    size_t used, capacity, limit;
    uint32_t parent;
    const quickjs_dom_ops *ops;
    xml_status status;
} dom_builder;

/* Lexical events preserve whitespace-only children, CDATA and namespace
 * declarations which the parser's semantic element iterator omits. Names
 * and decoded values together occupy at most the original input size. */
static int append_node(dom_builder *b, int kind, const char *name, size_t name_size,
                       const char *value, size_t value_size) {
    quickjs_dom_document *doc = b->binding;
    if (doc->count >= b->limit || name_size > doc->bytes - b->used ||
        value_size > doc->bytes - b->used - name_size) {
        b->status = SALTS_XML_LIMIT_EXCEEDED;
        return -1;
    }
    if (doc->count == b->capacity) {
        size_t next = b->capacity == 0u ? 16u : b->capacity * 2u;
        if (next > b->limit) next = b->limit;
        dom_node *nodes = b->ops->resize(doc->nodes, next * sizeof(*nodes));
        if (nodes == NULL) {
            b->status = SALTS_XML_ALLOCATION_FAILED;
            return -1;
        }
        doc->nodes = nodes;
        b->capacity = next;
    }
    dom_node *node = &doc->nodes[doc->count++];
    *node = (dom_node){.kind = kind, .parent = b->parent};
    if (name_size != 0u) {
        memcpy(doc->storage + b->used, name, name_size);
        node->name = (xml_string_view){doc->storage + b->used, name_size};
        b->used += name_size;
    }
    if (kind == DOM_ELEMENT) b->parent = (uint32_t)doc->count;
    if (value_size == 0u) return 0;
    char *dest = doc->storage + b->used;
    size_t size = 0u;
    /* Normalize end-of-lines before expanding character references. */
    for (size_t i = 0u; i < value_size; ++i) {
        char ch = value[i];
        if (ch == '\r') {
            if (i + 1u < value_size && value[i + 1u] == '\n') ++i;
            ch = '\n';
        }
        dest[size++] = kind == DOM_ATTRIBUTE && (ch == '\n' || ch == '\t') ? ' ' : ch;
    }
    if ((kind == DOM_TEXT || kind == DOM_ATTRIBUTE) &&
        !b->ops->decode((xml_string_view){dest, size}, dest, size, &size)) {
        b->status = SALTS_XML_MALFORMED;
        return -1;
    }
    node->value = (xml_string_view){dest, size};
    b->used += size;
    return 0;
}

static int start_element(void *user, const char *name, size_t size) {
    return append_node(user, DOM_ELEMENT, name, size, NULL, 0u);
}

static int end_element(void *user, const char *name, size_t size) {
    dom_builder *b = user;
    (void)name;
    (void)size;
    if (b->parent == 0u) return -1;
    b->parent = b->binding->nodes[b->parent - 1u].parent;
    return 0;
}

static int attribute(void *user, const char *name, size_t n, const char *value, size_t size) {
    return append_node(user, DOM_ATTRIBUTE, name, n, value, size);
}

static int text_node(void *user, const char *value, size_t size) {
    return append_node(user, DOM_TEXT, NULL, 0u, value, size);
}

static int cdata(void *user, const char *value, size_t size) {
    return append_node(user, DOM_CDATA, NULL, 0u, value, size);
}

static int comment(void *user, const char *value, size_t size) {
    return append_node(user, DOM_COMMENT, NULL, 0u, value, size);
}

static int instruction(void *user, const char *name, size_t n, const char *value, size_t size) {
    if (n == 3u && memcmp(name, "xml", 3u) == 0) return 0;
    return append_node(user, DOM_PI, name, n, value, size);
}

static int reject_dtd(void *user, const char *value, size_t size) {
    (void)value;
    (void)size;
    ((dom_builder *)user)->status = SALTS_XML_UNSUPPORTED;
    return -1;
}

void quickjs_dom_destroy(quickjs_dom_document *doc, const quickjs_dom_ops *ops) {
    ops->release(doc->storage);
    ops->release(doc->nodes);
    *doc = (quickjs_dom_document){0};
}

xml_status quickjs_dom_parse(
    quickjs_dom_document *doc, const char *input, size_t size,
    const xml_limits *limits, size_t remaining, const quickjs_dom_ops *ops) {
    static const xml_sax_handler_t handler = {
        .on_element_start = start_element, .on_element_end = end_element,
        .on_attribute = attribute, .on_text = text_node, .on_cdata = cdata,
        .on_comment = comment, .on_processing_instruction = instruction,
        .on_doctype = reject_dtd};
    if (size == 0u) return SALTS_XML_MALFORMED;
    if (size > limits->max_input_bytes || remaining == 0u)
        return SALTS_XML_LIMIT_EXCEEDED;
    xml_status status = SALTS_XML_OK;
    doc->bytes = size;
    doc->storage = ops->allocate(size);
    if (doc->storage == NULL) return SALTS_XML_ALLOCATION_FAILED;
    if (remaining > SIZE_MAX / sizeof(dom_node)) remaining = SIZE_MAX / sizeof(dom_node);
    if (remaining > UINT32_MAX - 1u) remaining = UINT32_MAX - 1u;
    dom_builder builder = {.ops = ops, .binding = doc, .limit = remaining};
    xml_sax_parser_t *parser = xml_sax_parser_create(&handler, &builder, doc->bytes);
    if (parser == NULL) return SALTS_XML_ALLOCATION_FAILED;
    if (xml_sax_parser_feed(parser, input, doc->bytes) != 0 ||
        xml_sax_parser_finish(parser) != 0)
        status = builder.status != SALTS_XML_OK ? builder.status : SALTS_XML_MALFORMED;
    xml_sax_parser_destroy(parser);
    if (status != SALTS_XML_OK) return status;

    /* The lexical stream alone does not establish namespace validity.
     * Require the same bounded XML admission as the language compiler. */
    xml_document parsed = {0};
    status = xml_parse(&parsed, input, doc->bytes, limits, NULL);
    xml_document_destroy(&parsed);
    return status;
}

/* Trusted source only. Untrusted XML is passed as JS strings to the factory,
 * never interpolated into source. All objects die with the working context. */
static const char dom_factory[] =
    "(() => {\n"
    "  'use strict';\n"
    "  const freeze = Object.freeze;\n"
    "  function expose(name, value) {\n"
    "    if (name in globalThis) throw new TypeError('DOM binding name collision');\n"
    "    Object.defineProperty(globalThis, name, {value});\n"
    "  }\n"
    "  class DOMException extends Error {\n"
    "    constructor(code) { super('DOM error ' + code); this.code = code; }\n"
    "  }\n"
    "  Object.assign(DOMException, {INDEX_SIZE_ERR:1, NO_MODIFICATION_ALLOWED_ERR:7, NOT_SUPPORTED_ERR:9});\n"
    "  expose('DOMException', freeze(DOMException));\n"
    "  const deny = () => { throw new DOMException(7); };\n"
    "  function readOnly(obj, key, value) {\n"
    "    Object.defineProperty(obj, key, {get:() => value, set:deny, enumerable:true});\n"
    "  }\n"
    "  function list(items, attrs = false) {\n"
    "    const result = {length:items.length, item(i) { return items[i >>> 0] ?? null; }};\n"
    "    for (let i = 0; i < items.length; ++i) result[i] = items[i];\n"
    "    if (attrs) Object.assign(result, {\n"
    "      getNamedItem(name) { return items.find(a => a.name === name) ?? null; },\n"
    "      getNamedItemNS(ns, name) {\n"
    "        return items.find(a => a.namespaceURI === (ns || null) && a.localName === name) ?? null;\n"
    "      },\n"
    "      setNamedItem:deny, removeNamedItem:deny, setNamedItemNS:deny, removeNamedItemNS:deny\n"
    "    });\n"
    "    return freeze(result);\n"
    "  }\n"
    "  function descendants(root, match) {\n"
    "    const found = [], pending = [root];\n"
    "    while (pending.length) {\n"
    "      const n = pending.pop();\n"
    "      if (n !== root && n.nodeType === 1 && match(n)) found.push(n);\n"
    "      for (let p = n.lastChild; p; p = p.previousSibling) pending.push(p);\n"
    "    }\n"
    "    return list(found);\n"
    "  }\n"
    "  const queries = {\n"
    "    getElementsByTagName(name) {\n"
    "      return descendants(this, n => name === '*' || n.tagName === name);\n"
    "    },\n"
    "    getElementsByTagNameNS(ns, name) {\n"
    "      return descendants(this, n => (ns === '*' || n.namespaceURI === (ns || null)) &&\n"
    "        (name === '*' || n.localName === name));\n"
    "    }\n"
    "  };\n"
    "  const element = {\n"
    "    getAttributeNode(name) { return this.attributes.getNamedItem(name); },\n"
    "    getAttributeNodeNS(ns, name) { return this.attributes.getNamedItemNS(ns, name); },\n"
    "    getAttribute(name) { return this.getAttributeNode(name)?.value ?? ''; },\n"
    "    getAttributeNS(ns, name) { return this.getAttributeNodeNS(ns, name)?.value ?? ''; },\n"
    "    hasAttribute(name) { return this.getAttributeNode(name) !== null; },\n"
    "    hasAttributeNS(ns, name) { return this.getAttributeNodeNS(ns, name) !== null; },\n"
    "    setAttribute:deny, removeAttribute:deny, setAttributeNS:deny, removeAttributeNS:deny,\n"
    "    setAttributeNode:deny, setAttributeNodeNS:deny, removeAttributeNode:deny\n"
    "  };\n"
    "  class Node {\n"
    "    hasChildNodes() { return this.firstChild !== null; }\n"
    "    hasAttributes() { return !!this.attributes?.length; }\n"
    "  }\n"
    "  Object.assign(Node.prototype, {insertBefore:deny, appendChild:deny, removeChild:deny,\n"
    "    replaceChild:deny, normalize:deny});\n"
    "  Object.assign(Node, {ELEMENT_NODE:1, ATTRIBUTE_NODE:2, TEXT_NODE:3, CDATA_SECTION_NODE:4,\n"
    "    ENTITY_REFERENCE_NODE:5, ENTITY_NODE:6, PROCESSING_INSTRUCTION_NODE:7, COMMENT_NODE:8,\n"
    "    DOCUMENT_NODE:9, DOCUMENT_TYPE_NODE:10, DOCUMENT_FRAGMENT_NODE:11, NOTATION_NODE:12});\n"
    "  freeze(Node.prototype);\n"
    "  expose('Node', freeze(Node));\n"
    "  function characterData(node, data) {\n"
    "    readOnly(node, 'data', data);\n"
    "    Object.assign(node, {length:data.length, appendData:deny, insertData:deny,\n"
    "      deleteData:deny, replaceData:deny, substringData(offset, count) {\n"
    "        if (offset < 0 || offset > data.length || count < 0) throw new DOMException(1);\n"
    "        return data.slice(offset, offset + count);\n"
    "      }});\n"
    "  }\n"
    "  return (name, rows) => {\n"
    "    const nodes = [], scopes = [];\n"
    "    for (let i = 0; i < rows.length; ++i) {\n"
    "      const [type, parent, qname, text] = rows[i];\n"
    "      const host = nodes[parent] ?? null;\n"
    "      const attr = type === 2;\n"
    "      const node = Object.assign(new Node(), {\n"
    "        nodeType:type, nodeName:qname || (type === 3 ? '#text' : type === 4 ? '#cdata-section' :\n"
    "          type === 8 ? '#comment' : '#document'), parentNode:attr ? null : host,\n"
    "        firstChild:null, lastChild:null, previousSibling:null, nextSibling:null,\n"
    "        ownerDocument:nodes[0] ?? null, localName:null, childNodes:[],\n"
    "        namespaceURI:null, attributes:type === 1 ? [] : null\n"
    "      });\n"
    "      nodes.push(node);\n"
    "      readOnly(node, 'nodeValue', type === 1 || type === 9 ? null : text);\n"
    "      const colon = qname.indexOf(':');\n"
    "      readOnly(node, 'prefix', colon < 0 ? null : qname.slice(0, colon));\n"
    "      if (type === 1 || attr) node.localName = qname.slice(colon + 1);\n"
    "      if (type === 1 || type === 9) Object.assign(node, queries);\n"
    "      if (type === 9) {\n"
    "        node.doctype = null;\n"
    "        scopes[i] = Object.create(null);\n"
    "        scopes[i].xml = 'http://www.w3.org/XML/1998/namespace';\n"
    "        scopes[i].xmlns = 'http://www.w3.org/2000/xmlns/';\n"
    "        continue;\n"
    "      }\n"
    "      if (attr) {\n"
    "        node.ownerElement = host;\n"
    "        node.name = qname;\n"
    "        node.specified = true;\n"
    "        readOnly(node, 'value', text);\n"
    "        host.attributes.push(node);\n"
    "        if (qname === 'xmlns') scopes[parent][''] = text;\n"
    "        if (node.prefix === 'xmlns') scopes[parent][node.localName] = text;\n"
    "        continue;\n"
    "      }\n"
    "      if (type === 1) {\n"
    "        scopes[i] = Object.create(scopes[parent]);\n"
    "        node.tagName = qname;\n"
    "        Object.assign(node, element);\n"
    "        if (parent === 0) host.documentElement = node;\n"
    "      } else if (type === 7) {\n"
    "        node.target = qname;\n"
    "        readOnly(node, 'data', text);\n"
    "      } else characterData(node, text);\n"
    "      node.previousSibling = host.lastChild;\n"
    "      if (host.lastChild) host.lastChild.nextSibling = node;\n"
    "      else host.firstChild = node;\n"
    "      host.lastChild = node;\n"
    "      host.childNodes.push(node);\n"
    "    }\n"
    "    for (let i = 0; i < nodes.length; ++i) {\n"
    "      const node = nodes[i];\n"
    "      if (node.nodeType === 1) {\n"
    "        const ns = scopes[i];\n"
    "        node.namespaceURI = ns[node.prefix || ''] || null;\n"
    "        for (const a of node.attributes)\n"
    "          a.namespaceURI = a.name === 'xmlns' ? ns.xmlns : a.prefix ? ns[a.prefix] : null;\n"
    "        node.attributes = list(node.attributes, true);\n"
    "      }\n"
    "      node.childNodes = list(node.childNodes);\n"
    "      freeze(node);\n"
    "    }\n"
    "    if (name !== undefined) expose(name, nodes[0]);\n"
    "    return nodes[0];\n"
    "  };\n"
    "})()\n";

static int set_entry(JSContext *ctx, JSValue row, uint32_t index, JSValue value) {
    if (JS_IsException(value)) return -1;
    return JS_SetPropertyUint32(ctx, row, index, value);
}

static JSValue node_entry(JSContext *ctx, const dom_node *node) {
    JSValue row = JS_NewArray(ctx);
    if (JS_IsException(row)) return JS_EXCEPTION;
    if (set_entry(ctx, row, 0u, JS_NewInt32(ctx, node->kind)) < 0 ||
        set_entry(ctx, row, 1u, JS_NewUint32(ctx, node->parent)) < 0 ||
        set_entry(ctx, row, 2u, JS_NewStringLen(ctx,
            node->name.data != NULL ? node->name.data : "", node->name.size)) < 0 ||
        set_entry(ctx, row, 3u, JS_NewStringLen(ctx,
            node->value.data != NULL ? node->value.data : "", node->value.size)) < 0) {
        JS_FreeValue(ctx, row);
        return JS_EXCEPTION;
    }
    return row;
}

JSValue quickjs_dom_factory(JSContext *ctx) {
    return JS_Eval(ctx, dom_factory, sizeof(dom_factory) - 1u,
                   "<quickjs-dom>", JS_EVAL_TYPE_GLOBAL);
}

JSValue quickjs_dom_build(
    quickjs_sandbox_runtime *runtime, const quickjs_dom_document *doc,
    JSValueConst factory, const char *name, size_t name_size) {
    JSContext *ctx = runtime->context;
    const dom_node document = {.kind = 9};
    JSValue args[2] = {JS_UNDEFINED, JS_UNDEFINED};
    JSValue result = JS_EXCEPTION;
    if (name != NULL) {
        args[0] = JS_NewStringLen(ctx, name, name_size);
        if (JS_IsException(args[0])) goto done;
    }
    args[1] = JS_NewArray(ctx);
    if (JS_IsException(args[1]) ||
        set_entry(ctx, args[1], 0u, node_entry(ctx, &document)) < 0) goto done;
    for (size_t i = 0; i < doc->count; ++i) {
        if (quickjs_sandbox_deadline_expired(runtime) ||
            set_entry(ctx, args[1], (uint32_t)i + 1u,
                      node_entry(ctx, &doc->nodes[i])) < 0) goto done;
    }
    result = JS_Call(ctx, factory, JS_UNDEFINED, 2, args);
done:
    JS_FreeValue(ctx, args[1]);
    JS_FreeValue(ctx, args[0]);
    return result;
}
