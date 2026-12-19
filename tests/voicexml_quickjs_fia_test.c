#include "voicexml_quickjs_fia.h"
#include "voicexml_cmeta_internal.h"
#include <cmeta/data_reflect.h>
#include <cmeta/core_data.h>
#include <tinytest.h>
#include <string.h>

typedef struct fia_root { int value, other; } fia_root;
static const cmeta_type_identity root_identity = CMETA_TYPE_ID_ATOM_INIT("test.voicexml.quickjs.fia");
static const cmeta_type_traits root_traits = {
    .flags = CMETA_TRAIT_TRIVIAL_COPY | CMETA_TRAIT_TRIVIAL_DESTROY};
static const cmeta_type_desc root_type = {
    .name = "fia_root", .size = sizeof(fia_root), .align = _Alignof(fia_root),
    .kind = CMETA_T_OBJECT, .traits = &root_traits, .identity = &root_identity};
static const cmeta_field_desc layout_fields[] = {
    {"value", "int", offsetof(fia_root, value), sizeof(int), _Alignof(int), &cmeta_type_int, NULL},
    {"other", "int", offsetof(fia_root, other), sizeof(int), _Alignof(int), &cmeta_type_int, NULL}};
static const cmeta_struct_desc layout = {
    .name = "fia_root", .size = sizeof(fia_root), .align = _Alignof(fia_root),
    .fields = layout_fields, .field_count = 2u};
static const cmeta_data_field_desc fields[] = {
    {"test.fia.value", "value", offsetof(fia_root, value), &cmeta_data_int},
    {"test.fia.other", "other", offsetof(fia_root, other), &cmeta_data_int}};
static const cmeta_data_reflection_shape shape = {
    .structure = {.layout = &layout, .fields = fields, .field_count = 2u},
    .struct_size = sizeof(cmeta_data_reflection_shape),
    .mode = CMETA_DATA_REFLECTION_VALUE};
static const cmeta_data_desc root_data = {
    .struct_size = sizeof(cmeta_data_desc), .abi_version = CMETA_DATA_DESC_REFLECTION_ABI_VERSION,
    .stable_id = "test.voicexml.quickjs.fia", .display_name = "fia_root",
    .kind = CMETA_DATA_STRUCT, .storage_type = &root_type, .shape = &shape};

typedef struct fia_child_root { fia_root child; int other; } fia_child_root;
cmeta_reflect_value(fia_child_root, "test.voicexml.quickjs.fia.child",
    cmeta_data_field(fia_root, child, &root_data, &root_type)
    cmeta_field(int, other)
);
static const cmeta_type_identity child_identity = CMETA_TYPE_ID_ATOM_INIT("test.fia.child.native");
static const cmeta_type_desc child_type = {
    .name = "fia_child_root", .size = sizeof(fia_child_root), .align = _Alignof(fia_child_root),
    .kind = CMETA_T_OBJECT, .traits = &root_traits, .identity = &child_identity};
static const cmeta_data_desc *child_descriptor(void) {
    static cmeta_data_desc data;
    data = *cmeta_reflected_data(fia_child_root);
    data.storage_type = &child_type;
    return &data;
}

typedef struct fia_owned_root { int value; tstr text; } fia_owned_root;
cmeta_reflect_value(fia_owned_root, "test.voicexml.quickjs.fia.owned",
    cmeta_field(int, value)
    cmeta_data_field(tstr, text, CMETA_TSTR_DATA_REF, CMETA_TSTR_TYPE_REF)
);

typedef struct fia_alias_root { int value, application, document, dialog; } fia_alias_root;
cmeta_reflect_value(fia_alias_root, "test.voicexml.quickjs.fia.alias",
    cmeta_field(int, value)
    cmeta_field(int, application)
    cmeta_field(int, document)
    cmeta_field(int, dialog)
);
static const cmeta_type_identity alias_identity = CMETA_TYPE_ID_ATOM_INIT("test.fia.alias.native");
static const cmeta_type_desc alias_type = {
    .name = "fia_alias_root", .size = sizeof(fia_alias_root), .align = _Alignof(fia_alias_root),
    .kind = CMETA_T_OBJECT, .traits = &root_traits, .identity = &alias_identity};
static const cmeta_data_desc *alias_descriptor(void) {
    static cmeta_data_desc data;
    data = *cmeta_reflected_data(fia_alias_root);
    data.storage_type = &alias_type;
    return &data;
}

typedef struct fia_location_root { int value, other; fia_root document; } fia_location_root;
cmeta_reflect_value(fia_location_root, "test.voicexml.quickjs.fia.location",
    cmeta_field(int, value)
    cmeta_field(int, other)
    cmeta_data_field(fia_root, document, &root_data, &root_type)
);
static const cmeta_type_identity location_identity = CMETA_TYPE_ID_ATOM_INIT("test.fia.location.native");
static const cmeta_type_desc location_type = {
    .name = "fia_location_root", .size = sizeof(fia_location_root), .align = _Alignof(fia_location_root),
    .kind = CMETA_T_OBJECT, .traits = &root_traits, .identity = &location_identity};
static const cmeta_data_desc *location_descriptor(void) {
    static cmeta_data_desc data;
    data = *cmeta_reflected_data(fia_location_root);
    data.storage_type = &location_type;
    return &data;
}

/* The current CMeta FIA root contract requires native storage traits. Keep
 * reflection as the field/lifecycle fact source and provide those exact native
 * callbacks at its existing admission boundary. */
static bool owned_copy(void *to, const void *from) {
    return cmeta_data_trait_copy_construct(cmeta_reflected_data(fia_owned_root), to, from);
}
static void owned_move(void *to, void *from) {
    cmeta_data_trait_move_construct(cmeta_reflected_data(fia_owned_root), to, from);
}
static void owned_destroy(void *value) {
    cmeta_data_trait_destroy(cmeta_reflected_data(fia_owned_root), value);
}
static const cmeta_type_traits owned_traits = {
    .flags = CMETA_TRAIT_COPY | CMETA_TRAIT_MOVE | CMETA_TRAIT_DESTROY,
    .copy_construct = owned_copy, .move_construct = owned_move, .destroy = owned_destroy};
static const cmeta_type_identity owned_identity = CMETA_TYPE_ID_ATOM_INIT("test.fia.owned.native");
static const cmeta_type_desc owned_type = {
    .name = "fia_owned_root", .size = sizeof(fia_owned_root), .align = _Alignof(fia_owned_root),
    .kind = CMETA_T_OBJECT, .traits = &owned_traits, .identity = &owned_identity};
static cmeta_data_desc owned_data;
static const cmeta_data_desc *owned_descriptor(void) {
    owned_data = *cmeta_reflected_data(fia_owned_root);
    owned_data.storage_type = &owned_type;
    return &owned_data;
}

#define VXML_BEGIN "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.1' datamodel='cmeta'>"
#define VXML_END "</vxml>"

static vxml_cmeta_compile_options_v1 compile_options(void) {
    const vxml_cmeta_compile_options_v1 options = {
        .abi_version = VXML_CMETA_COMPILE_OPTIONS_ABI_V1, .struct_size = sizeof(options),
        .root = &root_data, .max_expression_bytes = 1024u, .max_expression_instructions = 256u,
        .max_expression_operands = 32u, .max_expression_depth = 16u, .max_path_depth = 8u,
        .max_literal_bytes = 1024u, .max_string_bytes = 1024u, .max_scope_slots = 32u,
        .max_scope_storage_bytes = 4096u, .max_conditional_depth = 8u,
        .max_fields = 4u, .max_grammar_bytes = 256u,
        .max_menus = 1u, .max_menu_choices = 2u, .max_menu_choice_bytes = 16u,
        .max_menu_grammar_bytes = 64u,
        .max_event_handlers = 8u, .max_event_name_bytes = 64u,
        .max_prompts = 8u, .max_prompt_bytes = 1024u,
        .max_prompt_segments = 16u, .max_dynamic_mark_name_bytes = 64u};
    return options;
}
static vxml_quickjs_fia_limits engine_limits(void) {
    const vxml_quickjs_fia_limits limits = {
        .engine = {1024u, 1024u, 4u * 1024u * 1024u, 256u * 1024u, 100u},
        .values = {16u, 128u, 128u, 4096u, 1024u}};
    return limits;
}
static vxml_status compile(const char *source, vxml_program *program) {
    vxml_cmeta_compile_options_v1 options = compile_options();
    vxml_quickjs_fia_limits limits = engine_limits();
    vxml_diagnostic diagnostic = {0};
    vxml_status status = vxml_compile_cmeta_backend(source, strlen(source), NULL,
        &options, &vxml_quickjs_fia_backend, &limits, program, &diagnostic);
    check(status == VXML_OK, "compile: %s", diagnostic.message);
    return status;
}
static vxml_cmeta_session_options_v1 session_options(const fia_root *root) {
    const vxml_cmeta_session_options_v1 options = {
        .abi_version = VXML_CMETA_SESSION_OPTIONS_ABI_V1, .struct_size = sizeof(options),
        .initial_root = root, .max_transaction_bytes = 4096u, .max_execution_steps = 128u,
        .max_event_counters = 16u, .max_event_name_bytes = 64u, .max_event_dispatch_depth = 8u};
    return options;
}
static const fia_root *committed(const vxml_session *session) {
    const vxml_session_impl *impl = session->impl;
    const vxml_cmeta_session_data *data = impl->profile_data;
    return (const fia_root *)data->committed_root.storage;
}
static vxml_cmeta_value_view exit_value(const vxml_session *session) {
    vxml_cmeta_name_view name = {0};
    vxml_cmeta_value_view value = {0};
    check_equal(vxml_session_cmeta_exit_count(session), (size_t)1u);
    check_equal(vxml_session_cmeta_exit_at(session, 0u, &name, &value), VXML_OK);
    return value;
}

typedef struct collect_probe {
    uint64_t generation;
    uint64_t menu_timeout_us;
    size_t commits, cancels, prepares, discards, quiesces, releases;
    vxml_status status;
    bool invalid_ticket;
    char uri[128];
} collect_probe;
static void commit_collect(void *user) { ++((collect_probe *)user)->commits; }
static void discard_collect(void *user) { ++((collect_probe *)user)->discards; }
static void cancel_collect(void *user, uint64_t generation) {
    collect_probe *probe = user;
    check_equal(generation, probe->generation);
    ++probe->cancels;
}
static vxml_status prepare_collect(void *user, const vxml_cmeta_collect_request_v2 *request,
    vxml_cmeta_collect_ticket_v1 *ticket, const char **error) {
    collect_probe *probe = user;
    (void)error;
    ++probe->prepares;
    probe->generation = request->generation;
    check_less(request->grammar_src.size, sizeof(probe->uri));
    memcpy(probe->uri, request->grammar_src.data, request->grammar_src.size);
    probe->uri[request->grammar_src.size] = '\0';
    *ticket = (vxml_cmeta_collect_ticket_v1){commit_collect, discard_collect, probe};
    if (probe->invalid_ticket) ticket->commit = NULL;
    return probe->status;
}
static vxml_status prepare_initial_collect(void *user,
    const vxml_cmeta_initial_collect_request_v2 *request,
    vxml_cmeta_collect_ticket_v1 *ticket, const char **error) {
    const vxml_cmeta_collect_request_v2 field = {
        .generation = request->generation, .grammar_src = request->grammar_src};
    return prepare_collect(user, &field, ticket, error);
}
static vxml_status prepare_menu(void *user, const vxml_cmeta_menu_collect_request_v3 *request,
    vxml_cmeta_collect_ticket_v1 *ticket, const char **error) {
    collect_probe *probe = user;
    (void)error;
    ++probe->prepares;
    probe->generation = request->generation;
    probe->menu_timeout_us = request->timeout_us;
    *ticket = (vxml_cmeta_collect_ticket_v1){commit_collect, discard_collect, probe};
    return probe->status;
}
static const vxml_cmeta_collect_adapter_v3 collect_adapter = {
    .abi_version = VXML_CMETA_COLLECT_ADAPTER_ABI_V3, .struct_size = sizeof(collect_adapter),
    .capabilities = VXML_CMETA_COLLECT_CAP_SRGS_XML,
    .prepare = prepare_collect, .cancel = cancel_collect};
static const vxml_cmeta_collect_adapter_v3 menu_adapter = {
    .abi_version = VXML_CMETA_COLLECT_ADAPTER_ABI_V3, .struct_size = sizeof(menu_adapter),
    .capabilities = VXML_CMETA_COLLECT_CAP_MENU_CHOICE | VXML_CMETA_COLLECT_CAP_MENU_TIMEOUT |
        VXML_CMETA_COLLECT_CAP_MENU_GRAMMAR_EXTERNAL,
    .prepare = prepare_collect, .cancel = cancel_collect, .prepare_menu = prepare_menu};

static void quiesce_media(void *user, uint64_t generation) {
    collect_probe *probe = user;
    check_equal(generation, probe->generation);
    ++probe->quiesces;
}
static void release_recording(void *user, void *lease) {
    check_true(user == lease);
    ++((collect_probe *)user)->releases;
}
static vxml_status prepare_record(void *user, const vxml_cmeta_record_request_v1 *request,
    vxml_cmeta_record_ticket_v1 *ticket, const char **error) {
    collect_probe *probe = user;
    (void)error;
    ++probe->prepares;
    probe->generation = request->generation;
    *ticket = (vxml_cmeta_record_ticket_v1){commit_collect, discard_collect, probe};
    return VXML_OK;
}
static const vxml_cmeta_record_adapter_v1 record_adapter = {
    .abi_version = VXML_CMETA_RECORD_ADAPTER_ABI_V1, .struct_size = sizeof(record_adapter),
    .capabilities = VXML_CMETA_RECORD_CAP_DTMF_TERM | VXML_CMETA_RECORD_CAP_EXPLICIT_TYPE,
    .prepare = prepare_record, .cancel = cancel_collect, .quiesce = quiesce_media};
static vxml_status prepare_transfer(void *user, const vxml_cmeta_transfer_request_v1 *request,
    vxml_cmeta_transfer_ticket_v1 *ticket, const char **error) {
    collect_probe *probe = user;
    (void)error;
    ++probe->prepares;
    probe->generation = request->generation;
    *ticket = (vxml_cmeta_transfer_ticket_v1){commit_collect, discard_collect, probe};
    return VXML_OK;
}
static const vxml_cmeta_transfer_adapter_v1 transfer_adapter = {
    .abi_version = VXML_CMETA_TRANSFER_ADAPTER_ABI_V1, .struct_size = sizeof(transfer_adapter),
    .capabilities = VXML_CMETA_TRANSFER_CAP_BRIDGE,
    .prepare = prepare_transfer, .cancel = cancel_collect, .quiesce = quiesce_media};

static vxml_status prepare_subdialog(void *user, const vxml_cmeta_subdialog_request_v1 *request,
    vxml_cmeta_subdialog_ticket_v1 *ticket, const char **error) {
    collect_probe *probe = user;
    (void)error;
    ++probe->prepares;
    probe->generation = request->generation;
    *ticket = (vxml_cmeta_subdialog_ticket_v1){commit_collect, discard_collect, probe};
    return VXML_OK;
}
static const vxml_cmeta_subdialog_adapter_v1 subdialog_adapter = {
    .abi_version = VXML_CMETA_SUBDIALOG_ADAPTER_ABI_V1, .struct_size = sizeof(subdialog_adapter),
    .prepare = prepare_subdialog, .cancel = cancel_collect};

typedef struct prompt_probe {
    vxml_status status;
    uint64_t generation;
    size_t prepares, commits, discards, cancels;
    char payload[64];
} prompt_probe;
static void commit_prompt(void *user) { ++((prompt_probe *)user)->commits; }
static void discard_prompt(void *user) { ++((prompt_probe *)user)->discards; }
static void cancel_prompt(void *user, uint64_t generation) {
    prompt_probe *probe = user;
    check_equal(generation, probe->generation);
    ++probe->cancels;
}
static vxml_status prepare_prompt(void *user, const vxml_cmeta_prompt_media_batch_request_v1 *request,
    vxml_cmeta_prompt_media_ticket_v1 *ticket, const char **error) {
    prompt_probe *probe = user;
    (void)error;
    ++probe->prepares;
    probe->generation = request->generation;
    check_equal(request->segment_count, (size_t)1u);
    check_less(request->segments[0].payload.size, sizeof(probe->payload));
    memcpy(probe->payload, request->segments[0].payload.data, request->segments[0].payload.size);
    probe->payload[request->segments[0].payload.size] = '\0';
    *ticket = (vxml_cmeta_prompt_media_ticket_v1){commit_prompt, discard_prompt, probe};
    return probe->status;
}
static const vxml_cmeta_prompt_media_adapter_v2 prompt_adapter = {
    .abi_version = VXML_CMETA_PROMPT_MEDIA_ADAPTER_ABI_V2, .struct_size = sizeof(prompt_adapter),
    .capabilities = VXML_CMETA_PROMPT_MEDIA_CAP_TEXT | VXML_CMETA_PROMPT_MEDIA_CAP_MARK,
    .prepare = prepare_prompt, .cancel = cancel_prompt};
static void attach_media(vxml_cmeta_session_options_v1 *options,
    prompt_probe *prompt, collect_probe *collect) {
    static const vxml_cmeta_name_view undefined[] = {{"value", 5u}};
    options->initially_undefined = undefined;
    options->initially_undefined_count = 1u;
    options->collect = &collect_adapter;
    options->collect_user = collect;
    options->prompt_media = &prompt_adapter;
    options->prompt_media_user = prompt;
}

typedef struct script_probe {
    const char *source;
    size_t source_size;
    vxml_script_resource_status status;
    bool partial;
    size_t opens, leases, closes, max_bytes;
    char uri[256];
} script_probe;
static vxml_script_resource_status open_script(void *user, const char *uri, size_t size,
    const char *charset, size_t charset_size, size_t max_bytes, vxml_script_source *out) {
    script_probe *probe = user;
    ++probe->opens;
    check_less(size, sizeof(probe->uri));
    memcpy(probe->uri, uri, size);
    probe->uri[size] = '\0';
    check_equal(charset_size, (size_t)5u);
    check_equal(charset, "UTF-8", 5u);
    probe->max_bytes = max_bytes;
    if (probe->status == VXML_SCRIPT_RESOURCE_OK || probe->partial) {
        ++probe->leases;
        *out = (vxml_script_source){probe->source, probe->source_size, probe};
    }
    return probe->status;
}
static void close_script(void *user, vxml_script_source *source) {
    script_probe *probe = user;
    check_true(source->lease == probe);
    ++probe->closes;
    *source = (vxml_script_source){0};
}
static const vxml_script_resource_adapter_v1 script_adapter = {
    .abi_version = VXML_SCRIPT_RESOURCE_ADAPTER_ABI_V1, .struct_size = sizeof(script_adapter),
    .open = open_script, .close = close_script};
static void script_body(script_probe *probe, const char *source) {
    probe->source = source;
    probe->source_size = strlen(source);
}
static vxml_dialog_manager_status unused_document_open(void *user,
    const char *uri, size_t uri_size, const char *media, size_t media_size,
    size_t max_bytes, const vxml_document_fetch_policy_v1 *policy,
    vxml_dialog_document *out) {
    if (policy != NULL && policy->has_timeout)
        return VXML_DIALOG_MANAGER_DOCUMENT_ERROR;
    (void)user; (void)uri; (void)uri_size; (void)media; (void)media_size; (void)max_bytes;
    *out = (vxml_dialog_document){0};
    return VXML_DIALOG_MANAGER_DOCUMENT_ERROR;
}
static void unused_document_close(void *user, vxml_dialog_document *document) {
    (void)user;
    *document = (vxml_dialog_document){0};
}
static void init_script_resolver(vxml_document_store *store) {
    static const vxml_dialog_document_adapter_v1 documents = {
        .abi_version = VXML_DIALOG_DOCUMENT_ADAPTER_ABI_V1, .struct_size = sizeof(documents),
        .open = unused_document_open, .close = unused_document_close};
    vxml_document_store_config_v1 config = {
        .abi_version = VXML_DOCUMENT_STORE_CONFIG_ABI_V1, .struct_size = sizeof(config),
        .application_uri = "https://voice.example/app/root.vxml",
        .capacity = 1u, .max_uri_bytes = 255u, .max_document_bytes = 1024u,
        .max_cache_bytes = 2048u, .documents = &documents};
    config.application_uri_size = strlen(config.application_uri);
    config.voice_limits = vxml_default_limits();
    check_equal(vxml_document_store_init(store, &config), VXML_DOCUMENT_STORE_OK);
}
static void bind_script_document(vxml_session *session, vxml_document_store *store, const char *uri) {
    check_equal(vxml_session_bind_document(session, store, uri, strlen(uri)), VXML_OK);
}

spec("Internal QuickJS and CMeta FIA composition") {
    static vxml_program program;
    static vxml_session session;
    static fia_root root;
    static vxml_cmeta_session_options_v1 options;
    static prompt_probe prompt;
    static collect_probe collect;
    before_each() {
        program = (vxml_program){0};
        session = (vxml_session){0};
        root = (fia_root){3, 5};
        options = session_options(&root);
        prompt = (prompt_probe){0};
        collect = (collect_probe){0};
    }
    after_each() {
        vxml_session_destroy(&session);
        vxml_program_destroy(&program);
    }
    it("executes actual JavaScript expressions and shares staged writes with the next action") {
        check_equal(compile(VXML_BEGIN "<form><block>"
            "<assign name='value' expr='(other += 2, Math.max(value, other) ** 2)'/>"
            "<if cond='value === 49'><assign name='other' expr='value + other'/></if>"
            "<exit expr='other'/></block></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(committed(&session)->value, 49);
        check_equal(committed(&session)->other, 56);
        check_equal(exit_value(&session).data.sint, (int64_t)56);
        check_equal(root.other, 5);
    }
    it("previews grammar expressions and reuses the prepared and committed request") {
        attach_media(&options, &prompt, &collect);
        check_equal(compile(VXML_BEGIN "<form><field name='value'>"
            "<grammar type='application/srgs+xml' srcexpr='`digits${++other}`'/>"
            "</field></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        vxml_cmeta_collect_request_v2 request = {0};
        for (unsigned i = 0u; i < 2u; ++i) {
            check_equal(vxml_session_cmeta_collect_request_v2(&session, &request), VXML_OK);
            check_equal(request.grammar_src.data, "digits6", request.grammar_src.size);
            check_equal(committed(&session)->other, 5);
        }
        check_equal(vxml_session_cmeta_collect_prepare(&session, NULL), VXML_OK);
        check_equal(collect.uri, "digits6");
        check_equal(committed(&session)->other, 5);
        check_equal(vxml_session_cmeta_collect_request_v2(&session, &request), VXML_OK);
        check_equal(request.grammar_src.data, "digits6", request.grammar_src.size);
        check_equal(vxml_session_cmeta_collect_commit(&session), VXML_OK);
        check_equal(committed(&session)->other, 6);
        check_equal(vxml_session_cmeta_collect_request_v2(&session, &request), VXML_OK);
        check_equal(request.grammar_src.data, "digits6", request.grammar_src.size);
        check_equal(committed(&session)->other, 6);
        check_equal(collect.commits, (size_t)1u);
    }
    it("pins dynamic names through matching guards and publishes a dynamic return without local dispatch") {
        check_equal(compile(VXML_BEGIN "<form>"
            "<block><throw eventexpr='&quot;route.&quot; + ++other'/></block>"
            "<catch event='route' cond='&quot;overwrite scratch&quot;.toUpperCase() === &quot;x&quot;'/>"
            "<catch event='route.6'><throw eventexpr='&quot;next.&quot; + other'/></catch>"
            "<catch event='next.6'><return eventexpr='&quot;child.&quot; + other'/></catch>"
            "<catch event='child'><exit expr='99'/></catch></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        vxml_cmeta_name_view event = {0};
        check_equal(vxml_session_cmeta_terminal_event(&session, &event), VXML_OK);
        check_equal(event.size, sizeof("child.6") - 1u);
        check_equal(event.data, "child.6", event.size);
        check_equal(committed(&session)->other, 6);
    }
    it("rolls back writes before handling malformed dynamic event names") {
        check_equal(compile(VXML_BEGIN "<form><block>"
            "<throw eventexpr='(++other, &quot;bad..name&quot;)'/></block>"
            "<catch event='error.semantic'><exit expr='other'/></catch>"
            "<catch><exit expr='99'/></catch></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(exit_value(&session).data.sint, (int64_t)5);
    }
    it("rejects an oversized eventexpr before committing any block writes") {
        options.max_event_name_bytes = 6u;
        check_equal(compile(VXML_BEGIN "<form>"
            "<block><throw eventexpr='&quot;route.&quot; + ++other'/></block>"
            "<catch><exit expr='99'/></catch></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_LIMIT_EXCEEDED);
        check_equal(vxml_session_get_state(&session), VXML_SESSION_FAILED);
        check_equal(committed(&session)->other, 5);
    }
    it("converts catch conditions to boolean once per matching handler") {
        check_equal(compile(VXML_BEGIN "<form><block><throw event='notice.deep'/></block>"
            "<catch event='missing' cond='++other'><exit expr='99'/></catch>"
            "<catch event='notice notice.deep' cond='++other'><exit expr='other'/></catch>"
            "</form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(exit_value(&session).data.sint, (int64_t)6);
    }
    it("rolls back catch guard writes before dispatching the script error") {
        check_equal(compile(VXML_BEGIN "<form><block><throw event='notice'/></block>"
            "<catch event='notice' cond='(++other, false)'/>"
            "<catch event='notice' cond='(() => { throw 1; })()'><exit expr='99'/></catch>"
            "<error cond='other === 5'><exit expr='other'/></error></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(exit_value(&session).data.sint, (int64_t)5);
    }
    it("rolls block selection effects back before recovering an action failure") {
        check_equal(compile(VXML_BEGIN "<form><block cond='++other === 6'>"
            "<script>throw new Error();</script></block>"
            "<catch event='error.semantic'><exit expr='other'/></catch></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(exit_value(&session).data.sint, (int64_t)5);
        check_equal(committed(&session)->other, 5);
    }
    it("rolls back earlier false block conditions when a later condition fails") {
        check_equal(compile(VXML_BEGIN "<form><block cond='(++other, false)'/>"
            "<block cond='(() => { throw new Error(); })()'/>"
            "<catch event='error.semantic'><exit expr='other'/></catch></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(exit_value(&session).data.sint, (int64_t)5);
    }
    it("reselects a failed block condition after a nonterminal form catch") {
        check_equal(compile(VXML_BEGIN "<form><block cond='other === 5 ? (() => { throw 1; })() : true'>"
            "<exit expr='other'/></block><catch event='error.semantic'>"
            "<assign name='other' expr='other+1'/></catch></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(exit_value(&session).data.sint, (int64_t)6);
    }
    it("commits false block condition effects when selection exits without an item") {
        check_equal(compile(VXML_BEGIN "<form><block cond='(++other, false)'/></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(vxml_session_get_state(&session), VXML_SESSION_EXITED);
        check_equal(committed(&session)->other, 6);
    }
    it("rolls back the full directed selection before a form condition catch") {
        static const vxml_cmeta_name_view undefined[] = {{"value", 5u}, {"other", 5u}};
        attach_media(&options, &prompt, &collect);
        options.initially_undefined = undefined;
        options.initially_undefined_count = 2u;
        check_equal(compile(VXML_BEGIN "<var name='other' expr='5'/><form>"
            "<field name='value' cond='(++document.other, false)'>"
            "<grammar type='application/srgs+xml' src='first'/></field>"
            "<field name='other' cond='(() => { throw 1; })()'>"
            "<grammar type='application/srgs+xml' src='second'/>"
            "<catch event='error.semantic'><exit expr='99'/></catch></field>"
            "<catch event='error.semantic'><exit expr='document.other'/></catch></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(exit_value(&session).data.sint, (int64_t)5);
        check_equal(collect.prepares, (size_t)0u);
    }
    it("commits field selection once before independent media prepare discard and retry") {
        attach_media(&options, &prompt, &collect);
        check_equal(compile(VXML_BEGIN "<form><field name='value' cond='++other === 6'>"
            "<grammar type='application/srgs+xml' src='digits'/></field></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(committed(&session)->other, 6);
        vxml_cmeta_collect_request_v2 request = {0};
        for (unsigned i = 0u; i < 2u; ++i) {
            check_equal(vxml_session_cmeta_collect_request_v2(&session, &request), VXML_OK);
            check_equal(vxml_session_cmeta_collect_prepare(&session, NULL), VXML_OK);
            check_equal(vxml_session_cmeta_collect_discard(&session), VXML_OK);
            check_equal(committed(&session)->other, 6);
        }
        check_equal(vxml_session_cmeta_collect_prepare(&session, NULL), VXML_OK);
        check_equal(vxml_session_cmeta_collect_commit(&session), VXML_OK);
        check_equal(committed(&session)->other, 6);
        check_equal(collect.prepares, (size_t)3u);
        check_equal(collect.commits, (size_t)1u);
    }
    it("retries field selection after catch without replaying rolled back writes") {
        attach_media(&options, &prompt, &collect);
        check_equal(compile(VXML_BEGIN "<form><field name='value' "
            "cond='other === 5 ? (++other, (() => { throw 1; })()) : true'>"
            "<grammar type='application/srgs+xml' src='digits'/></field>"
            "<catch event='error.semantic'><assign name='other' expr='other+2'/></catch></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(committed(&session)->other, 7);
        bool progressed = false;
        check_equal(vxml_session_cmeta_run_ready(&session, &progressed), VXML_OK);
        check_true(progressed);
        check_equal(collect.prepares, (size_t)1u);
    }
    it("bounds condition and nonterminal catch retry loops by the execution budget") {
        static const char *sources[] = {
            VXML_BEGIN "<form><block cond='(() => { throw 1; })()'/>"
                "<catch event='error.semantic'/></form>" VXML_END,
            VXML_BEGIN "<form><field name='value' cond='(() => { throw 1; })()'>"
                "<grammar type='application/srgs+xml' src='digits'/></field>"
                "<catch event='error.semantic'/></form>" VXML_END};
        attach_media(&options, &prompt, &collect);
        options.max_execution_steps = 6u;
        for (size_t i = 0u; i < sizeof(sources) / sizeof(sources[0]); ++i) {
            check_equal(compile(sources[i], &program), VXML_OK);
            check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
            check_equal(vxml_session_start(&session), VXML_LIMIT_EXCEEDED);
            check_equal(vxml_session_get_state(&session), VXML_SESSION_FAILED);
            check_equal(committed(&session)->other, 5);
            vxml_session_destroy(&session);
            vxml_program_destroy(&program);
        }
        check_equal(collect.prepares, (size_t)0u);
    }
    it("uses staged condition writes when deciding later field eligibility") {
        static const vxml_cmeta_name_view undefined[] = {{"value", 5u}, {"other", 5u}};
        attach_media(&options, &prompt, &collect);
        options.initially_undefined = undefined;
        options.initially_undefined_count = 2u;
        check_equal(compile(VXML_BEGIN "<form>"
            "<field name='value' cond='(application.other=42, false)'>"
            "<grammar type='application/srgs+xml' src='first'/></field>"
            "<field name='other'><grammar type='application/srgs+xml' src='second'/></field>"
            "</form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(vxml_session_get_state(&session), VXML_SESSION_EXITED);
        check_equal(committed(&session)->other, 42);
        check_equal(collect.prepares, (size_t)0u);
    }
    it("shares earlier false condition writes with the selected field condition") {
        static const vxml_cmeta_name_view undefined[] = {{"value", 5u}, {"other", 5u}};
        attach_media(&options, &prompt, &collect);
        options.initially_undefined = undefined;
        options.initially_undefined_count = 2u;
        check_equal(compile(VXML_BEGIN "<var name='other' expr='5'/><form>"
            "<field name='value' cond='(++document.other, false)'>"
            "<grammar type='application/srgs+xml' src='first'/></field>"
            "<field name='other' cond='document.other === 6'>"
            "<grammar type='application/srgs+xml' src='second'/></field></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        bool progressed = false;
        check_equal(vxml_session_cmeta_run_ready(&session, &progressed), VXML_OK);
        check_true(progressed);
        check_equal(collect.uri, "second");
        check_equal(collect.prepares, (size_t)1u);
    }
    it("restores an owning condition replacement before the form catch snapshots it") {
        const char *source = VXML_BEGIN "<form><block cond='(text += &quot;:pending&quot;, false)'/>"
            "<block cond='(() => { throw 1; })()'/>"
            "<catch event='error.semantic'><exit expr='text'/></catch></form>" VXML_END;
        fia_owned_root initial = {3, tstr_dup("original")};
        check_not_null(initial.text);
        vxml_cmeta_compile_options_v1 config = compile_options();
        config.root = owned_descriptor();
        const vxml_quickjs_fia_limits limits = engine_limits();
        const vxml_status compiled = vxml_compile_cmeta_backend(source, strlen(source), NULL, &config,
            &vxml_quickjs_fia_backend, &limits, &program, NULL);
        options.initial_root = &initial;
        const vxml_status initialized = compiled == VXML_OK
            ? vxml_session_init_cmeta(&session, &program, &options) : compiled;
        tstr_free(initial.text);
        check_equal(initialized, VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        const vxml_cmeta_value_view result = exit_value(&session);
        check_equal(result.kind, VXML_CMETA_VALUE_STRING);
        check_equal(result.data.string.size, (size_t)8u);
        check_equal(result.data.string.data, "original", 8u);
    }
    it("rolls selection back when a condition cannot export its typed writes") {
        check_equal(compile(VXML_BEGIN "<form><block cond='(++other, false)'/>"
            "<block cond='(value = &quot;invalid&quot;, true)'/>"
            "<catch event='error.semantic'><exit expr='other'/></catch></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(exit_value(&session).data.sint, (int64_t)5);
        check_equal(committed(&session)->value, 3);
    }
    it("discards earlier selection effects when a later condition exceeds the engine deadline") {
        check_equal(compile(VXML_BEGIN "<form><block cond='(++other, false)'/>"
            "<block cond='(() => { for (;;) {} })()'/>"
            "<catch event='error.semantic'><exit expr='99'/></catch></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_LIMIT_EXCEEDED);
        check_equal(vxml_session_get_state(&session), VXML_SESSION_FAILED);
        check_equal(committed(&session)->other, 5);
        check_equal(vxml_session_cmeta_exit_count(&session), (size_t)0u);
    }
    it("recovers initial record transfer and subdialog conditions before provider admission") {
        static const char *sources[] = {
            VXML_BEGIN "<form><grammar type='application/srgs+xml' src='form'/>"
                "<initial cond='(++other, (() => { throw 1; })())'/>"
                "<field name='other'><grammar type='application/srgs+xml' src='digits'/></field>"
                "<catch event='error.semantic'><exit expr='other'/></catch></form>" VXML_END,
            VXML_BEGIN "<form><record name='voice' type='audio/wav' cond='(++other, (() => { throw 1; })())'/>"
                "<catch event='error.semantic'><exit expr='other'/></catch></form>" VXML_END,
            VXML_BEGIN "<form><transfer name='call' dest='tel:+15551212' bridge='true' "
                "cond='(++other, (() => { throw 1; })())'/>"
                "<catch event='error.semantic'><exit expr='other'/></catch></form>" VXML_END,
            VXML_BEGIN "<form><subdialog name='child' src='child.vxml' cond='(++other, (() => { throw 1; })())'/>"
                "<catch event='error.semantic'><exit expr='other'/></catch></form>" VXML_END};
        static const vxml_cmeta_name_view undefined[] = {{"child", 5u}};
        const fia_child_root initial = {{0}, 5};
        options.initial_root = &initial;
        options.initially_undefined = undefined;
        options.initially_undefined_count = 1u;
        options.collect = &collect_adapter;
        options.collect_user = &collect;
        options.record = &record_adapter;
        options.record_user = &collect;
        options.max_record_bytes = 1024u;
        options.transfer = &transfer_adapter;
        options.transfer_user = &collect;
        options.subdialog = &subdialog_adapter;
        options.subdialog_user = &collect;
        options.max_subdialog_snapshot_bytes = 512u;
        options.max_subdialog_completion_entries = 2u;
        options.max_subdialog_completion_bytes = 512u;
        vxml_cmeta_compile_options_v1 config = compile_options();
        config.root = child_descriptor();
        config.max_initials = 1u;
        config.max_records = 1u;
        config.max_record_media_type_bytes = 32u;
        config.max_record_duration_us = 10000000u;
        config.max_record_final_silence_us = 2000000u;
        config.max_transfers = 1u;
        config.max_transfer_uri_bytes = 128u;
        config.max_transfer_connect_timeout_us = 5000000u;
        config.max_transfer_duration_us = 10000000u;
        config.max_subdialogs = 1u;
        config.max_subdialog_uri_bytes = 128u;
        const vxml_quickjs_fia_limits limits = engine_limits();
        for (size_t i = 0u; i < sizeof(sources) / sizeof(sources[0]); ++i) {
            check_equal(vxml_compile_cmeta_backend(sources[i], strlen(sources[i]), NULL, &config,
                &vxml_quickjs_fia_backend, &limits, &program, NULL), VXML_OK);
            check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
            check_equal(vxml_session_start(&session), VXML_OK);
            check_equal(exit_value(&session).data.sint, (int64_t)5);
            check_equal(collect.prepares, (size_t)0u);
            vxml_session_destroy(&session);
            vxml_program_destroy(&program);
        }
    }
    it("rolls back grammar and prompt selection together on discard and retry") {
        attach_media(&options, &prompt, &collect);
        check_equal(compile(VXML_BEGIN "<form><field name='value'>"
            "<prompt cond='++application.other === 6'>selected</prompt>"
            "<grammar type='application/srgs+xml' srcexpr='`digits${++application.other}`'/>"
            "</field></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        vxml_cmeta_collect_request_v2 request = {0};
        check_equal(vxml_session_cmeta_collect_request_v2(&session, &request), VXML_OK);
        check_equal(request.grammar_src.data, "digits7", request.grammar_src.size);
        check_equal(committed(&session)->other, 5);
        check_equal(vxml_session_cmeta_collect_prepare(&session, NULL), VXML_OK);
        check_equal(collect.uri, "digits7");
        check_equal(vxml_session_cmeta_prompt_media_prepare(&session, NULL), VXML_INVALID_STATE);
        check_equal(vxml_session_cmeta_raise(&session, "noinput", 7u), VXML_INVALID_STATE);
        check_equal(vxml_session_cmeta_collect_discard(&session), VXML_OK);
        check_equal(committed(&session)->other, 5);
        check_equal(collect.discards, (size_t)1u);
        check_equal(vxml_session_cmeta_collect_prepare(&session, NULL), VXML_OK);
        check_equal(collect.uri, "digits7");
        check_equal(vxml_session_cmeta_collect_commit(&session), VXML_OK);
        check_equal(committed(&session)->other, 7);
    }
    it("rolls back rejected grammar admission and closes its partial ticket once") {
        attach_media(&options, &prompt, &collect);
        collect.status = VXML_ALLOCATION_FAILED;
        check_equal(compile(VXML_BEGIN "<form><field name='value'>"
            "<grammar type='application/srgs+xml' srcexpr='`digits${++other}`'/>"
            "</field></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(vxml_session_cmeta_collect_prepare(&session, NULL), VXML_ALLOCATION_FAILED);
        check_equal(committed(&session)->other, 5);
        check_equal(collect.discards, (size_t)1u);
        collect.status = VXML_OK;
        collect.invalid_ticket = true;
        check_equal(vxml_session_cmeta_collect_prepare(&session, NULL), VXML_INVALID_CONTRACT);
        check_equal(committed(&session)->other, 5);
        check_equal(collect.discards, (size_t)2u);
        collect.invalid_ticket = false;
        check_equal(vxml_session_cmeta_collect_prepare(&session, NULL), VXML_OK);
        check_equal(collect.uri, "digits6");
        check_equal(vxml_session_cmeta_collect_commit(&session), VXML_OK);
        check_equal(committed(&session)->other, 6);
    }
    it("does not overwrite a prepared prompt snapshot while querying grammar") {
        attach_media(&options, &prompt, &collect);
        check_equal(compile(VXML_BEGIN "<form><field name='value'>"
            "<prompt cond='++other === 6'>selected</prompt>"
            "<grammar type='application/srgs+xml' srcexpr='`digits${++other}`'/>"
            "</field></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(vxml_session_cmeta_prompt_media_prepare(&session, NULL), VXML_OK);
        vxml_cmeta_collect_request_v2 request = {0};
        check_equal(vxml_session_cmeta_collect_request_v2(&session, &request), VXML_INVALID_STATE);
        check_equal(vxml_session_cmeta_collect_prepare(&session, NULL), VXML_INVALID_STATE);
        check_equal(vxml_session_cmeta_prompt_media_commit(&session), VXML_OK);
        check_equal(committed(&session)->other, 6);
        check_equal(vxml_session_cmeta_collect_prepare(&session, NULL), VXML_OK);
        check_equal(collect.uri, "digits7");
        check_equal(vxml_session_cmeta_collect_discard(&session), VXML_OK);
        check_equal(vxml_session_cmeta_collect_prepare(&session, NULL), VXML_OK);
        check_equal(collect.uri, "digits7");
        check_equal(vxml_session_cmeta_collect_commit(&session), VXML_OK);
        check_equal(committed(&session)->other, 7);
    }
    it("rolls back invalid grammar writes before entering the semantic catch") {
        attach_media(&options, &prompt, &collect);
        check_equal(compile(VXML_BEGIN "<form><field name='value'>"
            "<grammar type='application/srgs+xml' srcexpr='(++other, 42)'/>"
            "<catch event='error.semantic'><exit expr='other'/></catch>"
            "</field></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        vxml_cmeta_collect_request_v2 request = {0};
        check_equal(vxml_session_cmeta_collect_request_v2(&session, &request), VXML_SEMANTIC_ERROR);
        check_equal(committed(&session)->other, 5);
        check_equal(vxml_session_cmeta_collect_prepare(&session, NULL), VXML_SEMANTIC_ERROR);
        check_equal(exit_value(&session).data.sint, (int64_t)5);
        check_equal(collect.prepares, (size_t)0u);
    }
    it("discards pending grammar effects and provider ownership on close") {
        attach_media(&options, &prompt, &collect);
        check_equal(compile(VXML_BEGIN "<form><field name='value'>"
            "<grammar type='application/srgs+xml' srcexpr='`digits${++other}`'/>"
            "</field></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(vxml_session_cmeta_collect_prepare(&session, NULL), VXML_OK);
        check_equal(committed(&session)->other, 5);
        check_equal(vxml_session_close(&session), VXML_OK);
        check_equal(collect.discards, (size_t)1u);
        check_equal(collect.commits, (size_t)0u);
        check_equal(collect.cancels, (size_t)0u);
        vxml_session_destroy(&session);
        check_equal(collect.discards, (size_t)1u);
    }
    it("stages form-level initial grammar expressions and retains their admitted URI") {
        attach_media(&options, &prompt, &collect);
        /* Session borrows this table through after_each teardown. */
        static vxml_cmeta_collect_adapter_v3 adapter;
        adapter = collect_adapter;
        adapter.capabilities |= VXML_CMETA_COLLECT_CAP_INITIAL_MULTI;
        adapter.prepare_initial = prepare_initial_collect;
        options.collect = &adapter;
        vxml_cmeta_compile_options_v1 config = compile_options();
        config.max_initials = 2u;
        const vxml_quickjs_fia_limits limits = engine_limits();
        const char *source = VXML_BEGIN "<form>"
            "<grammar type='application/srgs+xml' srcexpr='`form${++other}`'/>"
            "<initial/><field name='value'>"
            "<grammar type='application/srgs+xml' src='digits'/></field></form>" VXML_END;
        check_equal(vxml_compile_cmeta_backend(source, strlen(source), NULL, &config,
            &vxml_quickjs_fia_backend, &limits, &program, NULL), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        vxml_cmeta_initial_collect_request_v2 request = {0};
        check_equal(vxml_session_cmeta_initial_collect_request_v2(&session, &request), VXML_OK);
        check_equal(request.grammar_src.data, "form6", request.grammar_src.size);
        check_equal(committed(&session)->other, 5);
        check_equal(vxml_session_cmeta_collect_prepare(&session, NULL), VXML_OK);
        check_equal(collect.uri, "form6");
        check_equal(vxml_session_cmeta_collect_discard(&session), VXML_OK);
        check_equal(committed(&session)->other, 5);
        check_equal(vxml_session_cmeta_collect_prepare(&session, NULL), VXML_OK);
        check_equal(vxml_session_cmeta_initial_collect_request_v2(&session, &request), VXML_OK);
        check_equal(request.grammar_src.data, "form6", request.grammar_src.size);
        check_equal(vxml_session_cmeta_collect_commit(&session), VXML_OK);
        check_equal(committed(&session)->other, 6);
        check_equal(vxml_session_cmeta_initial_collect_request_v2(&session, &request), VXML_OK);
        check_equal(request.grammar_src.data, "form6", request.grammar_src.size);
        check_equal(committed(&session)->other, 6);
    }
    it("rejects invalid grammar results without retaining their writes or source bytes") {
        const char *sources[] = {
            VXML_BEGIN "<form><field name='value'><grammar type='application/srgs+xml' "
                "srcexpr=\"(++other, '')\"/></field></form>" VXML_END,
            VXML_BEGIN "<form><field name='value'><grammar type='application/srgs+xml' "
                "srcexpr=\"(++other, 'a\\0b')\"/></field></form>" VXML_END,
            VXML_BEGIN "<form><field name='value'><grammar type='application/srgs+xml' "
                "srcexpr=\"(++other, 'x'.repeat(257))\"/></field></form>" VXML_END,
            VXML_BEGIN "<form><field name='value'><grammar type='application/srgs+xml' "
                "srcexpr=\"(++other, (() => { throw 1; })())\"/></field></form>" VXML_END
        };
        attach_media(&options, &prompt, &collect);
        for (size_t i = 0u; i < sizeof(sources) / sizeof(sources[0]); ++i) {
            check_equal(compile(sources[i], &program), VXML_OK);
            check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
            check_equal(vxml_session_start(&session), VXML_OK);
            vxml_cmeta_collect_request_v2 request = {0};
            check_equal(vxml_session_cmeta_collect_request_v2(&session, &request), VXML_SEMANTIC_ERROR);
            check_null(request.grammar_src.data);
            check_equal(committed(&session)->other, 5);
            check_equal(collect.prepares, (size_t)0u);
            vxml_session_destroy(&session);
            vxml_program_destroy(&program);
        }
    }
    it("rolls back grammar effects when the provider lacks the required capability") {
        attach_media(&options, &prompt, &collect);
        /* Session borrows this table through after_each teardown. */
        static vxml_cmeta_collect_adapter_v3 adapter;
        adapter = collect_adapter;
        adapter.capabilities = 0u;
        options.collect = &adapter;
        check_equal(compile(VXML_BEGIN "<form><field name='value'>"
            "<grammar type='application/srgs+xml' srcexpr='`digits${++other}`'/>"
            "</field></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(vxml_session_cmeta_collect_prepare(&session, NULL), VXML_UNSUPPORTED_FEATURE);
        check_equal(committed(&session)->other, 5);
        check_equal(collect.prepares, (size_t)0u);
    }
    it("keeps admitted grammar effects once across FULL and reevaluates after explicit clear") {
        attach_media(&options, &prompt, &collect);
        check_equal(compile(VXML_BEGIN "<form><field name='value'>"
            "<grammar type='application/srgs+xml' srcexpr='`digits${++other}`'/>"
            "<filled><if cond='other === 6'><clear namelist='value'/><else/>"
            "<exit expr='other'/></if></filled></field></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        bool progressed = false;
        check_equal(vxml_session_cmeta_run_ready(&session, &progressed), VXML_OK);
        check_true(progressed);
        check_equal(collect.uri, "digits6");
        check_equal(committed(&session)->other, 6);
        const uint64_t first_generation = collect.generation;
        const int value = 8;
        vxml_cmeta_collect_result_slot_v1 result_slot = {
            .name = {"value", sizeof("value") - 1u},
            .data = &cmeta_data_int,
            .value = &value
        };
        vxml_cmeta_collect_completion_v3 result = {
            .abi_version = VXML_CMETA_COLLECT_COMPLETION_ABI_V3, .struct_size = sizeof(result),
            .generation = collect.generation,
            .slots = &result_slot, .slot_count = 1u};
        check_equal(vxml_session_cmeta_collect_try_complete(&session, &result), VXML_CMETA_COLLECT_INGRESS_ACCEPTED);
        check_equal(vxml_session_cmeta_collect_try_complete(&session, &result), VXML_CMETA_COLLECT_INGRESS_FULL);
        check_equal(committed(&session)->other, 6);
        check_equal(vxml_session_cmeta_run_ready(&session, &progressed), VXML_OK);
        check_true(progressed);
        check_equal(vxml_session_cmeta_run_ready(&session, &progressed), VXML_OK);
        check_true(progressed);
        check_not_equal(collect.generation, first_generation);
        check_equal(collect.uri, "digits7");
        check_equal(committed(&session)->other, 7);
        result.generation = collect.generation;
        check_equal(vxml_session_cmeta_collect_try_complete(&session, &result), VXML_CMETA_COLLECT_INGRESS_ACCEPTED);
        check_equal(vxml_session_cmeta_run_ready(&session, &progressed), VXML_OK);
        check_equal(exit_value(&session).data.sint, (int64_t)7);
        check_equal(collect.prepares, (size_t)2u);
        check_equal(collect.commits, (size_t)2u);
    }
    it("owns grammar string updates through preview discard commit and close") {
        const char *source = VXML_BEGIN "<form><field name='value'>"
            "<grammar type='application/srgs+xml' srcexpr='(text += &quot;:grammar&quot;)'/>"
            "</field></form>" VXML_END;
        fia_owned_root owned = {3, tstr_dup("application")};
        vxml_cmeta_compile_options_v1 config = compile_options();
        config.root = owned_descriptor();
        const vxml_quickjs_fia_limits limits = engine_limits();
        const vxml_status compiled = vxml_compile_cmeta_backend(source, strlen(source), NULL,
            &config, &vxml_quickjs_fia_backend, &limits, &program, NULL);
        attach_media(&options, &prompt, &collect);
        options.initial_root = &owned;
        const vxml_status initialized = compiled == VXML_OK
            ? vxml_session_init_cmeta(&session, &program, &options) : compiled;
        tstr_free(owned.text);
        check_equal(initialized, VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        const vxml_cmeta_session_data *runtime = ((vxml_session_impl *)session.impl)->profile_data;
        vxml_cmeta_collect_request_v2 request = {0};
        check_equal(vxml_session_cmeta_collect_request_v2(&session, &request), VXML_OK);
        check_equal(request.grammar_src.data, "application:grammar", request.grammar_src.size);
        check_equal(((const fia_owned_root *)runtime->committed_root.storage)->text, "application");
        check_equal(vxml_session_cmeta_collect_prepare(&session, NULL), VXML_OK);
        check_equal(vxml_session_cmeta_collect_discard(&session), VXML_OK);
        check_equal(((const fia_owned_root *)runtime->committed_root.storage)->text, "application");
        check_equal(vxml_session_cmeta_collect_prepare(&session, NULL), VXML_OK);
        check_equal(collect.uri, "application:grammar");
        check_equal(vxml_session_cmeta_collect_commit(&session), VXML_OK);
        check_equal(((const fia_owned_root *)runtime->committed_root.storage)->text, "application:grammar");
        check_equal(vxml_session_close(&session), VXML_OK);
    }
    it("previews a side-effecting prompt condition without changing committed state") {
        attach_media(&options, &prompt, &collect);
        check_equal(compile(VXML_BEGIN "<form><field name='value'>"
            "<prompt cond='++other === 6'>selected</prompt>"
            "<grammar type='application/srgs+xml' src='digits'/></field></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        vxml_cmeta_prompt_view_v1 view = {0};
        check_equal(vxml_session_cmeta_prompt(&session, &view), VXML_OK);
        check_equal(committed(&session)->other, 5);
        check_equal(vxml_session_cmeta_prompt(&session, &view), VXML_OK);
        check_equal(committed(&session)->other, 5);
        check_equal(vxml_session_cmeta_prompt_media_prepare(&session, NULL), VXML_OK);
        check_equal(prompt.payload, "selected");
        check_equal(committed(&session)->other, 5);
        check_equal(vxml_session_cmeta_prompt_media_commit(&session), VXML_OK);
        check_equal(committed(&session)->other, 6);
        check_equal(prompt.commits, (size_t)1u);
    }
    it("discards prompt selection effects and retries from unchanged state") {
        attach_media(&options, &prompt, &collect);
        check_equal(compile(VXML_BEGIN "<form><field name='value'>"
            "<prompt cond='++other === 6'>selected</prompt>"
            "<grammar type='application/srgs+xml' src='digits'/></field></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(vxml_session_cmeta_prompt_media_prepare(&session, NULL), VXML_OK);
        check_equal(vxml_session_cmeta_prompt_media_discard(&session), VXML_OK);
        check_equal(prompt.discards, (size_t)1u);
        check_equal(committed(&session)->other, 5);
        check_equal(vxml_session_cmeta_prompt_media_prepare(&session, NULL), VXML_OK);
        check_equal(vxml_session_cmeta_prompt_media_commit(&session), VXML_OK);
        check_equal(committed(&session)->other, 6);
    }
    it("rolls back prompt expressions when media admission fails") {
        attach_media(&options, &prompt, &collect);
        prompt.status = VXML_ALLOCATION_FAILED;
        check_equal(compile(VXML_BEGIN "<form><field name='value'>"
            "<prompt cond='++other === 6'>selected</prompt>"
            "<grammar type='application/srgs+xml' src='digits'/></field></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(vxml_session_cmeta_prompt_media_prepare(&session, NULL), VXML_ALLOCATION_FAILED);
        check_equal(prompt.prepares, (size_t)1u);
        check_equal(prompt.discards, (size_t)1u);
        check_equal(committed(&session)->other, 5);
    }
    it("rolls back menu grammar previews and commits one evaluation per admitted choice") {
        attach_media(&options, &prompt, &collect);
        options.collect = &menu_adapter;
        check_equal(compile(VXML_BEGIN "<menu>"
            "<choice event='go'><grammar type='application/srgs+xml' "
            "srcexpr=\"(++other, 'one' + other)\"/></choice>"
            "<choice event='end'><grammar type='application/srgs+xml' "
            "srcexpr=\"(++other, 'two' + other)\"/></choice></menu>" VXML_END,
            &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        vxml_cmeta_menu_collect_request_v3 request;
        check_equal(vxml_session_cmeta_menu_collect_request_v3(&session, &request), VXML_OK);
        check_equal(request.grammar_count, (size_t)2u);
        check_equal(request.grammars[0].src.size, (size_t)4u);
        check_equal(memcmp(request.grammars[0].src.data, "one6", 4u), 0);
        check_equal(request.grammars[1].src.size, (size_t)4u);
        check_equal(memcmp(request.grammars[1].src.data, "two7", 4u), 0);
        check_equal(committed(&session)->other, 5);
        check_equal(vxml_session_cmeta_collect_prepare(&session, NULL), VXML_OK);
        check_equal(vxml_session_cmeta_collect_discard(&session), VXML_OK);
        check_equal(committed(&session)->other, 5);
        check_equal(vxml_session_cmeta_collect_prepare(&session, NULL), VXML_OK);
        check_equal(vxml_session_cmeta_menu_collect_request_v3(&session, &request), VXML_OK);
        check_equal(vxml_session_cmeta_collect_commit(&session), VXML_OK);
        check_equal(vxml_session_cmeta_menu_collect_request_v3(&session, &request), VXML_OK);
        check_equal(memcmp(request.grammars[1].src.data, "two7", 4u), 0);
        check_equal(committed(&session)->other, 7);
    }

    it("discards earlier menu grammar writes when a later source fails") {
        attach_media(&options, &prompt, &collect);
        options.collect = &menu_adapter;
        check_equal(compile(VXML_BEGIN "<menu><error><exit/></error>"
            "<choice event='go'><grammar type='application/srgs+xml' "
            "srcexpr=\"(++other, 'good')\"/></choice>"
            "<choice event='end'><grammar type='application/srgs+xml' "
            "srcexpr=\"(++other, 'x'.repeat(65))\"/></choice></menu>" VXML_END,
            &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(vxml_session_cmeta_collect_prepare(&session, NULL), VXML_SEMANTIC_ERROR);
        check_equal(collect.prepares, (size_t)0u);
        check_equal(committed(&session)->other, 5);
        check_equal(vxml_session_get_state(&session), VXML_SESSION_EXITED);
    }

    it("previews menu timing without side effects and commits the played condition once") {
        attach_media(&options, &prompt, &collect);
        options.collect = &menu_adapter;
        check_equal(compile(VXML_BEGIN "<menu>"
            "<prompt cond='++other === 6' timeout='2s'>selected</prompt>"
            "<choice dtmf='1' event='done'/></menu>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        vxml_cmeta_menu_collect_request_v3 request;
        check_equal(vxml_session_cmeta_menu_collect_request_v3(&session, &request), VXML_OK);
        check_equal(request.timeout_us, UINT64_C(2000000));
        check_equal(committed(&session)->other, 5);
        check_equal(vxml_session_cmeta_collect_prepare(&session, NULL), VXML_OK);
        check_equal(vxml_session_cmeta_collect_discard(&session), VXML_OK);
        check_equal(committed(&session)->other, 5);
        check_equal(vxml_session_cmeta_prompt_media_prepare(&session, NULL), VXML_OK);
        check_equal(vxml_session_cmeta_prompt_media_commit(&session), VXML_OK);
        check_equal(prompt.payload, "selected");
        check_equal(committed(&session)->other, 6);
        check_equal(vxml_session_cmeta_collect_prepare(&session, NULL), VXML_OK);
        check_equal(vxml_session_cmeta_collect_commit(&session), VXML_OK);
        check_equal(collect.generation, prompt.generation);
        check_equal(collect.menu_timeout_us, request.timeout_us);
        check_equal(committed(&session)->other, 6);
    }
    it("keeps the menu timeout after a caught refusal without replaying the rolled back condition") {
        attach_media(&options, &prompt, &collect);
        options.collect = &menu_adapter;
        prompt.status = VXML_LIMIT_EXCEEDED;
        check_equal(compile(VXML_BEGIN
            "<catch event='error.noresource'><assign name='other' expr='9'/></catch>"
            "<menu><prompt cond='++other === 6' timeout='250ms'>selected</prompt>"
            "<choice dtmf='1' event='done'/></menu>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        bool progressed = false;
        check_equal(vxml_session_cmeta_run_ready(&session, &progressed), VXML_OK);
        check_true(progressed);
        check_equal(committed(&session)->other, 9);
        check_equal(prompt.discards, (size_t)1u);
        check_equal(vxml_session_cmeta_run_ready(&session, &progressed), VXML_OK);
        check_true(progressed);
        check_equal(collect.menu_timeout_us, UINT64_C(250000));
        check_equal(committed(&session)->other, 9);
        check_equal(collect.commits, (size_t)1u);
    }
    it("selects once across aggregate prompt progress completion and collect admission") {
        attach_media(&options, &prompt, &collect);
        check_equal(compile(VXML_BEGIN "<form><field name='value'>"
            "<prompt cond='++other === 6'>selected</prompt>"
            "<grammar type='application/srgs+xml' src='digits'/>"
            "<filled><script>other += value;</script><exit expr='other'/></filled>"
            "</field></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        bool progressed = false;
        check_equal(vxml_session_cmeta_run_ready(&session, &progressed), VXML_OK);
        check_true(progressed);
        check_equal(prompt.commits, (size_t)1u);
        check_equal(committed(&session)->other, 6);
        vxml_cmeta_prompt_media_completion_v3 complete = {
            .abi_version = VXML_CMETA_PROMPT_MEDIA_COMPLETION_ABI_V3, .struct_size = sizeof(complete),
            .generation = prompt.generation, .outcome = VXML_CMETA_PROMPT_MEDIA_OUTCOME_COMPLETED};
        check_equal(vxml_session_cmeta_prompt_media_try_complete(&session, &complete), VXML_CMETA_PROMPT_MEDIA_INGRESS_ACCEPTED);
        check_equal(vxml_session_cmeta_run_ready(&session, &progressed), VXML_OK);
        check_equal(vxml_session_cmeta_run_ready(&session, &progressed), VXML_OK);
        check_equal(collect.commits, (size_t)1u);
        check_equal(committed(&session)->other, 6);
        const int recognized = 7;
        vxml_cmeta_collect_result_slot_v1 result_slot = {
            .name = {"value", sizeof("value") - 1u},
            .data = &cmeta_data_int,
            .value = &recognized
        };
        const vxml_cmeta_collect_completion_v3 result = {
            .abi_version = VXML_CMETA_COLLECT_COMPLETION_ABI_V3, .struct_size = sizeof(result),
            .generation = collect.generation,
            .slots = &result_slot, .slot_count = 1u};
        check_equal(vxml_session_cmeta_collect_try_complete(&session, &result), VXML_CMETA_COLLECT_INGRESS_ACCEPTED);
        check_equal(vxml_session_cmeta_run_ready(&session, &progressed), VXML_OK);
        check_equal(exit_value(&session).data.sint, (int64_t)13);
    }
    it("commits a false prompt condition once before proceeding directly to collection") {
        attach_media(&options, &prompt, &collect);
        check_equal(compile(VXML_BEGIN "<form><field name='value'>"
            "<prompt cond='(++other, false)'>unselected</prompt>"
            "<grammar type='application/srgs+xml' src='digits'/></field></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        bool progressed = false;
        check_equal(vxml_session_cmeta_run_ready(&session, &progressed), VXML_OK);
        check_true(progressed);
        check_equal(prompt.prepares, (size_t)0u);
        check_equal(collect.commits, (size_t)1u);
        check_equal(committed(&session)->other, 6);
    }
    it("stages dynamic mark expression effects with prompt selection until commit") {
        attach_media(&options, &prompt, &collect);
        check_equal(compile(VXML_BEGIN "<form><field name='value'>"
            "<prompt cond='++other === 6'><mark nameexpr='`mark${++other}`'/></prompt>"
            "<grammar type='application/srgs+xml' src='digits'/></field></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(vxml_session_cmeta_prompt_media_prepare(&session, NULL), VXML_OK);
        check_equal(prompt.payload, "mark7");
        check_equal(committed(&session)->other, 5);
        check_equal(vxml_session_cmeta_prompt_media_discard(&session), VXML_OK);
        check_equal(committed(&session)->other, 5);
        check_equal(vxml_session_cmeta_prompt_media_prepare(&session, NULL), VXML_OK);
        check_equal(prompt.payload, "mark7");
        check_equal(vxml_session_cmeta_prompt_media_commit(&session), VXML_OK);
        check_equal(committed(&session)->other, 7);
    }
    it("discards a prepared prompt transaction when the Session closes") {
        attach_media(&options, &prompt, &collect);
        check_equal(compile(VXML_BEGIN "<form><field name='value'>"
            "<prompt cond='++other === 6'>selected</prompt>"
            "<grammar type='application/srgs+xml' src='digits'/></field></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(vxml_session_cmeta_prompt_media_prepare(&session, NULL), VXML_OK);
        check_equal(committed(&session)->other, 5);
        check_equal(vxml_session_close(&session), VXML_OK);
        check_equal(vxml_session_close(&session), VXML_OK);
        check_equal(vxml_session_get_state(&session), VXML_SESSION_CLOSED);
        check_equal(prompt.discards, (size_t)1u);
        check_equal(prompt.commits, (size_t)0u);
    }
    it("rolls back earlier prompt conditions when a later condition throws") {
        attach_media(&options, &prompt, &collect);
        check_equal(compile(VXML_BEGIN "<form><field name='value'>"
            "<prompt cond='(++other, false)'>first</prompt>"
            "<prompt cond='(()=>{throw new Error()})()'>second</prompt>"
            "<grammar type='application/srgs+xml' src='digits'/></field></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(vxml_session_cmeta_prompt_media_prepare(&session, NULL), VXML_SEMANTIC_ERROR);
        check_equal(prompt.prepares, (size_t)0u);
        check_equal(committed(&session)->other, 5);
    }
    it("executes inline scripts and expressions in the same FIA turn") {
        check_equal(compile(VXML_BEGIN "<form><block>"
            "<script>const twice = x => x * 2; value = twice(other);</script>"
            "<assign name='other' expr='value + 1'/><exit expr='other'/>"
            "</block></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(exit_value(&session).data.sint, (int64_t)11);
        check_equal(committed(&session)->value, 10);
    }
    it("preserves source order across document and form script initializers") {
        check_equal(compile(VXML_BEGIN "<var name='value' expr='10'/>"
            "<script>value += 2; other = value;</script><var name='other' expr='value + 1'/>"
            "<form><script>value = other * 2;</script><var name='other' expr='value + 1'/>"
            "<script>other += value;</script><block><exit expr='other'/></block>"
            "</form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(exit_value(&session).data.sint, (int64_t)53);
        check_equal(committed(&session)->value, 3);
    }
    it("executes scripts in conditional and catch action ranges") {
        attach_media(&options, &prompt, &collect);
        check_equal(compile(VXML_BEGIN "<form><field name='value'>"
            "<grammar type='application/srgs+xml' src='digits'/></field>"
            "<catch event='custom'><if cond='other === 5'><script>other = 11;</script>"
            "<else/><script>other = 99;</script></if><script>other += 2;</script>"
            "<exit expr='other'/></catch>"
            "</form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(vxml_session_cmeta_raise(&session, "custom", 6u), VXML_OK);
        check_equal(exit_value(&session).data.sint, (int64_t)13);
    }
    it("decodes ordinary XML script text once and preserves CDATA and comment boundaries") {
        check_equal(compile(VXML_BEGIN "<form><block><script>"
            "value = 1 &lt; 2 ? 10 : 20; other = 1<!--join-->2; other += '&amp;lt;'.length;"
            "<![CDATA[other += '&lt;'.length;]]></script>"
            "<exit expr='value + other'/></block></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(exit_value(&session).data.sint, (int64_t)30);
    }
    it("accepts empty scripts and ignores their JavaScript completion value") {
        check_equal(compile(VXML_BEGIN "<script/><form><script> </script><block>"
            "<script/><script>({ignored: true});</script><exit expr='value'/>"
            "</block></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(exit_value(&session).data.sint, (int64_t)3);
    }
    it("retains typed bindings but not script-local helper declarations between evaluations") {
        check_equal(compile(VXML_BEGIN "<form><block>"
            "<script>var helper = 9; value = helper;</script>"
            "<script>other = typeof helper === 'undefined' ? value : 99;</script>"
            "<exit expr='other'/></block></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(exit_value(&session).data.sint, (int64_t)9);
    }
    it("rolls back preceding actions and script writes when an inline script throws") {
        check_equal(compile(VXML_BEGIN "<form><block><assign name='value' expr='10'/>"
            "<script>other = 12; throw new Error('failure');</script><exit/>"
            "</block></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_SEMANTIC_ERROR);
        check_equal(committed(&session)->value, 3);
        check_equal(committed(&session)->other, 5);
    }
    it("rolls back script writes on typed export failure") {
        check_equal(compile(VXML_BEGIN "<form><block>"
            "<script>value = 10; other = 'wrong type';</script><exit/>"
            "</block></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_SEMANTIC_ERROR);
        check_equal(committed(&session)->value, 3);
        check_equal(committed(&session)->other, 5);
    }
    it("interrupts inline script execution without publishing its writes") {
        check_equal(compile(VXML_BEGIN "<form><block>"
            "<script>value = 99; while (true) {}</script><exit/>"
            "</block></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_LIMIT_EXCEEDED);
        check_equal(committed(&session)->value, 3);
    }
    it("rolls back document script initialization when a form initializer fails") {
        check_equal(compile(VXML_BEGIN "<script>other = 12;</script><form>"
            "<script>value = 99; throw new Error();</script><block><exit/></block>"
            "</form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_SEMANTIC_ERROR);
        check_equal(committed(&session)->value, 3);
        check_equal(committed(&session)->other, 5);
    }
    it("charges document and form scripts to the FIA execution-step budget") {
        options.max_execution_steps = 1u;
        check_equal(compile(VXML_BEGIN "<script>other = 12;</script><form>"
            "<script>other = 99;</script><block><exit/></block></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_LIMIT_EXCEEDED);
        check_equal(committed(&session)->other, 5);
    }
    it("counts script initializers against the compiled action limit") {
        const char *source = VXML_BEGIN "<script>value = 12;</script><form><block><exit/></block></form>" VXML_END;
        vxml_limits bounds = vxml_default_limits();
        const vxml_cmeta_compile_options_v1 config = compile_options();
        const vxml_quickjs_fia_limits limits = engine_limits();
        bounds.max_actions = 2u;
        check_equal(vxml_compile_cmeta_backend(source, strlen(source), &bounds,
            &config, &vxml_quickjs_fia_backend, &limits, &program, NULL), VXML_OK);
        vxml_program_destroy(&program);
        bounds.max_actions = 1u;
        check_equal(vxml_compile_cmeta_backend(source, strlen(source), &bounds,
            &config, &vxml_quickjs_fia_backend, &limits, &program, NULL), VXML_LIMIT_EXCEEDED);
        check_null(program.impl);
    }
    it("rejects unsupported script shapes and invalid source before publication") {
        static const char *sources[] = {
            VXML_BEGIN "<form><block><script src='external.js' srcexpr='value'/></block></form>" VXML_END,
            VXML_BEGIN "<form><block><script src='external.js'>value = 1;</script></block></form>" VXML_END,
            VXML_BEGIN "<form><block><script src='external.js' charset='ASCII'/></block></form>" VXML_END,
            VXML_BEGIN "<form><block><script charset='UTF-8'>value = 1;</script></block></form>" VXML_END,
            VXML_BEGIN "<form><block><script src=''/></block></form>" VXML_END,
            VXML_BEGIN "<form><block><script src='external.js#part'/></block></form>" VXML_END,
            "<vxml xmlns='http://www.w3.org/2001/vxml' version='2.0' datamodel='cmeta'>"
                "<form><block><script srcexpr=\"'step.js'\"/></block></form>" VXML_END,
            VXML_BEGIN "<form><block><script><assign name='value' expr='1'/></script></block></form>" VXML_END,
            VXML_BEGIN "<form><block><script>const = ;</script></block></form>" VXML_END};
        vxml_cmeta_compile_options_v1 config = compile_options();
        vxml_quickjs_fia_limits limits = engine_limits();
        for (size_t i = 0u; i < sizeof(sources) / sizeof(sources[0]); ++i) {
            check_not_equal(vxml_compile_cmeta_backend(sources[i], strlen(sources[i]), NULL,
                &config, &vxml_quickjs_fia_backend, &limits, &program, NULL), VXML_OK);
            check_null(program.impl);
        }
        const char *source = VXML_BEGIN "<form><block><script>value = 12;</script><exit/></block></form>" VXML_END;
        config.max_expression_bytes = 4u;
        check_equal(vxml_compile_cmeta_backend(source, strlen(source), NULL,
            &config, &vxml_quickjs_fia_backend, &limits, &program, NULL), VXML_LIMIT_EXCEEDED);
        check_null(program.impl);
        config = compile_options();
        check_equal(vxml_compile_cmeta(source, strlen(source), NULL, &config, &program, NULL), VXML_UNSUPPORTED_FEATURE);
        check_null(program.impl);
    }
    it("commits a filled throw at its declaring scope and skips later filled actions") {
        static const vxml_cmeta_name_view undefined = {"value", 5u};
        static const char *const documents[] = {
            VXML_BEGIN "<form><field name='value'><grammar type='application/srgs+xml' src='digits'/>"
            "<filled><if cond='value === 7'><throw eventexpr='&quot;ok.&quot; + ++other'/></if>"
            "<exit expr='91'/></filled><catch event='ok.6'><script>other += value;</script></catch>"
            "</field><block><exit expr='other'/></block>"
            "<filled><exit expr='92'/></filled><catch event='ok'><exit expr='93'/></catch></form>" VXML_END,
            VXML_BEGIN "<form><field name='value'><grammar type='application/srgs+xml' src='digits'/>"
            "<filled><script>other += 1;</script></filled>"
            "<catch event='ok'><exit expr='94'/></catch></field>"
            "<filled><throw event='ok'/></filled><filled><exit expr='95'/></filled>"
            "<catch event='ok'><exit expr='value + other'/></catch></form>" VXML_END};
        options.initially_undefined = &undefined;
        options.initially_undefined_count = 1u;
        options.collect = &collect_adapter;
        options.collect_user = &collect;
        for (size_t i = 0u; i < sizeof(documents) / sizeof(documents[0]); ++i) {
            check_equal(compile(documents[i], &program), VXML_OK);
            check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
            check_equal(vxml_session_start(&session), VXML_OK);
            bool progressed = false;
            check_equal(vxml_session_cmeta_run_ready(&session, &progressed), VXML_OK);
            const int recognized = 7;
            const vxml_cmeta_collect_result_slot_v1 slot = {{"value", 5u}, &cmeta_data_int, &recognized};
            const vxml_cmeta_collect_completion_v3 result = {
                .abi_version = VXML_CMETA_COLLECT_COMPLETION_ABI_V3, .struct_size = sizeof(result),
                .generation = collect.generation, .slots = &slot, .slot_count = 1u};
            check_equal(vxml_session_cmeta_collect_try_complete(&session, &result),
                        VXML_CMETA_COLLECT_INGRESS_ACCEPTED);
            check_equal(vxml_session_cmeta_run_ready(&session, &progressed), VXML_OK);
            check_true(progressed);
            check_equal(exit_value(&session).data.sint, (int64_t)13);
            check_equal(committed(&session)->value, 7);
            vxml_session_destroy(&session);
            vxml_program_destroy(&program);
        }
    }
    it("evaluates filled against an asynchronously recognized value in the same FIA") {
        collect_probe probe = {0};
        static const vxml_cmeta_name_view undefined[] = {{"value", 5u}};
        options.initially_undefined = undefined;
        options.initially_undefined_count = 1u;
        options.collect = &collect_adapter;
        options.collect_user = &probe;
        check_equal(compile(VXML_BEGIN "<form>"
            "<field name='value' cond='other === 5'><grammar type='application/srgs+xml' src='digits'/>"
            "<filled><assign name='other' expr='value ** 2'/><exit expr='`recognized:${other}`'/></filled>"
            "</field></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        bool progressed = false;
        check_equal(vxml_session_cmeta_run_ready(&session, &progressed), VXML_OK);
        check_true(progressed);
        check_equal(probe.commits, (size_t)1u);
        check_equal(vxml_session_cmeta_run_ready(&session, &progressed), VXML_OK);
        check_false(progressed);
        const int recognized = 7;
        vxml_cmeta_collect_result_slot_v1 completion_slot = {
            .name = {"value", sizeof("value") - 1u},
            .data = &cmeta_data_int,
            .value = &recognized
        };
        const vxml_cmeta_collect_completion_v3 completion = {
            .abi_version = VXML_CMETA_COLLECT_COMPLETION_ABI_V3, .struct_size = sizeof(completion),
            .generation = probe.generation,
            .slots = &completion_slot, .slot_count = 1u};
        check_equal(vxml_session_cmeta_collect_try_complete(&session, &completion), VXML_CMETA_COLLECT_INGRESS_ACCEPTED);
        check_equal(vxml_session_cmeta_run_ready(&session, &progressed), VXML_OK);
        check_true(progressed);
        check_equal(vxml_session_get_state(&session), VXML_SESSION_EXITED);
        check_equal(committed(&session)->other, 49);
        const vxml_cmeta_value_view value = exit_value(&session);
        check_equal(value.kind, VXML_CMETA_VALUE_STRING);
        check_equal(value.data.string.size, (size_t)13u);
        check_equal(memcmp(value.data.string.data, "recognized:49", 13u), 0);
        vxml_session_destroy(&session);
        check_equal(probe.cancels, (size_t)0u);
    }
    it("exports only the nearest declared scope and preserves the application root") {
        check_equal(compile(VXML_BEGIN "<var name='value' expr='10'/><form><block>"
            "<var name='value' expr='20'/><assign name='other' expr='(++value, value)'/>"
            "<exit expr='value'/></block></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(committed(&session)->value, 3);
        check_equal(committed(&session)->other, 21);
        check_equal(exit_value(&session).data.sint, (int64_t)21);
    }
    it("writes qualified outer scopes without overwriting a same-named inner variable") {
        check_equal(compile(VXML_BEGIN "<var name='value' expr='10'/><form>"
            "<var name='value' expr='20'/><block><var name='value' expr='30'/>"
            "<script>application.value += 1; document.value += 2; dialog.value += 3; value += 4;"
            "application.other = application.value*1000 + document.value*100 + dialog.value*10 + value;"
            "</script><exit expr='application.other'/></block></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(committed(&session)->value, 4);
        check_equal(committed(&session)->other, 5464);
        check_equal(exit_value(&session).data.sint, (int64_t)5464);
    }
    it("shares one live JS cell between qualified and unqualified names") {
        check_equal(compile(VXML_BEGIN "<form><block><script>"
            "application.value = 7; if (value !== 7) throw new Error();"
            "value++; if (application.value !== 8) throw new Error();"
            "if (application !== application.application || document !== document.document || "
            "dialog !== dialog.dialog) throw new Error();"
            "</script><exit expr='application.value'/></block></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(committed(&session)->value, 8);
        check_equal(exit_value(&session).data.sint, (int64_t)8);
    }
    it("assigns and snapshots qualified XML locations at each lexical level") {
        check_equal(compile(VXML_BEGIN "<var name='value' expr='10'/><form><var name='value' expr='20'/>"
            "<block><var name='value' expr='30'/><assign name='application.value' expr='4'/>"
            "<assign name='document.value' expr='12'/><assign name='dialog.value' expr='23'/>"
            "<assign name='value' expr='34'/><exit namelist='application.value document.value dialog.value value'/>"
            "</block></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        static const char *names[] = {"application.value", "document.value", "dialog.value", "value"};
        static const int64_t values[] = {4, 12, 23, 34};
        check_equal(vxml_session_cmeta_exit_count(&session), (size_t)4u);
        for (size_t i = 0u; i < 4u; ++i) {
            vxml_cmeta_name_view name = {0};
            vxml_cmeta_value_view value = {0};
            check_equal(vxml_session_cmeta_exit_at(&session, i, &name, &value), VXML_OK);
            check_equal(name.size, strlen(names[i]));
            check_equal(name.data, names[i], name.size);
            check_equal(value.kind, VXML_CMETA_VALUE_SINT);
            check_equal(value.data.sint, values[i]);
        }
        check_equal(committed(&session)->value, 4);
    }
    it("resolves an XML namespace name again after a local declaration shadows it") {
        const char *source = VXML_BEGIN "<var name='value' expr='10'/><form><block>"
            "<assign name='document.value' expr='11'/><var name='document'/>"
            "<script>document = {value:20, other:0};</script><assign name='document.value' expr='21'/>"
            "<assign name='application.other' expr='document.value'/></block>"
            "<block><exit expr='application.other*100 + document.value'/></block></form>" VXML_END;
        const fia_location_root initial = {3, 5, {4, 9}};
        vxml_cmeta_compile_options_v1 config = compile_options();
        config.root = location_descriptor();
        const vxml_quickjs_fia_limits limits = engine_limits();
        check_equal(vxml_compile_cmeta_backend(source, strlen(source), NULL, &config,
            &vxml_quickjs_fia_backend, &limits, &program, NULL), VXML_OK);
        options.initial_root = &initial;
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(exit_value(&session).data.sint, (int64_t)2111);
        const vxml_cmeta_session_data *state = ((vxml_session_impl *)session.impl)->profile_data;
        const fia_location_root *value = (const fia_location_root *)state->committed_root.storage;
        check_equal(value->document.value, 4);
        check_equal(value->value, 3);
    }
    it("does not fall through a declared undefined namespace shadow on XML assignment") {
        const char *source = VXML_BEGIN "<var name='value' expr='10'/><form><block>"
            "<var name='document'/><assign name='document.value' expr='99'/></block></form>" VXML_END;
        const fia_location_root initial = {3, 5, {4, 9}};
        vxml_cmeta_compile_options_v1 config = compile_options();
        config.root = location_descriptor();
        const vxml_quickjs_fia_limits limits = engine_limits();
        check_equal(vxml_compile_cmeta_backend(source, strlen(source), NULL, &config,
            &vxml_quickjs_fia_backend, &limits, &program, NULL), VXML_OK);
        options.initial_root = &initial;
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_SEMANTIC_ERROR);
        const vxml_cmeta_session_data *state = ((vxml_session_impl *)session.impl)->profile_data;
        const fia_location_root *value = (const fia_location_root *)state->committed_root.storage;
        check_equal(value->document.value, 4);
        check_equal(value->value, 3);
    }
    it("uses repeated self qualifiers without creating a second location owner") {
        check_equal(compile(VXML_BEGIN "<var name='value' expr='10'/><form><var name='value' expr='20'/>"
            "<block><assign name='application.application.value' expr='4'/>"
            "<assign name='document.document.document.value' expr='12'/>"
            "<assign name='dialog.dialog.value' expr='23'/><exit expr='application.value+document.value+dialog.value'/>"
            "</block></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(exit_value(&session).data.sint, (int64_t)39);
    }
    it("rolls qualified XML writes back with a later failed script in the same FIA turn") {
        check_equal(compile(VXML_BEGIN "<var name='value' expr='10'/><form><block>"
            "<assign name='application.value' expr='99'/><assign name='document.value' expr='88'/>"
            "<script>throw new Error();</script></block>"
            "<catch event='error.semantic'><exit expr='application.value*100+document.value'/></catch>"
            "</form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(exit_value(&session).data.sint, (int64_t)310);
        check_equal(committed(&session)->value, 3);
    }
    it("clears and reconstructs a qualified owning slot once through two aliases") {
        const char *source = VXML_BEGIN "<var name='text' expr='&quot;document&quot;'/><form><block>"
            "<assign name='application.text' expr='&quot;root&quot;'/><clear namelist='document.text document.document.text'/>"
            "<script>if (document.text !== undefined || application.text !== 'root') throw new Error();</script>"
            "<assign name='document.text' expr='&quot;restored&quot;'/><exit expr='application.text + &quot;:&quot; + document.text'/>"
            "</block></form>" VXML_END;
        fia_owned_root initial = {3, tstr_dup("initial")};
        check_not_null(initial.text);
        vxml_cmeta_compile_options_v1 config = compile_options();
        config.root = owned_descriptor();
        const vxml_quickjs_fia_limits limits = engine_limits();
        const vxml_status compiled = vxml_compile_cmeta_backend(source, strlen(source), NULL, &config,
            &vxml_quickjs_fia_backend, &limits, &program, NULL);
        options.initial_root = &initial;
        const vxml_status initialized = compiled == VXML_OK
            ? vxml_session_init_cmeta(&session, &program, &options) : compiled;
        tstr_free(initial.text);
        check_equal(initialized, VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        const vxml_cmeta_value_view value = exit_value(&session);
        check_equal(value.data.string.size, strlen("root:restored"));
        check_equal(value.data.string.data, "root:restored", value.data.string.size);
    }
    it("rearms a named block through its qualified dialog guard") {
        check_equal(compile(VXML_BEGIN "<form><block name='again'>"
            "<assign name='application.other' expr='application.other+1'/>"
            "<if cond='application.other===6'><clear namelist='dialog.again'/><else/>"
            "<exit expr='application.other'/></if></block></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(exit_value(&session).data.sint, (int64_t)7);
    }
    it("rearms qualified field storage with a fresh collect generation and exit snapshot") {
        attach_media(&options, &prompt, &collect);
        check_equal(compile(VXML_BEGIN "<form><field name='value'>"
            "<grammar type='application/srgs+xml' src='digits'/><filled>"
            "<assign name='application.other' expr='application.other+1'/>"
            "<if cond='application.other===6'><clear namelist='dialog.value'/><else/>"
            "<exit namelist='dialog.value application.other'/></if>"
            "</filled></field></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        bool progressed = false;
        check_equal(vxml_session_cmeta_run_ready(&session, &progressed), VXML_OK);
        check_true(progressed);
        const uint64_t first_generation = collect.generation;
        int value = 8;
        vxml_cmeta_collect_result_slot_v1 result_slot = {
            .name = {"value", sizeof("value") - 1u},
            .data = &cmeta_data_int,
            .value = &value
        };
        vxml_cmeta_collect_completion_v3 result = {
            .abi_version = VXML_CMETA_COLLECT_COMPLETION_ABI_V3, .struct_size = sizeof(result),
            .generation = first_generation,
            .slots = &result_slot, .slot_count = 1u};
        check_equal(vxml_session_cmeta_collect_try_complete(&session, &result), VXML_CMETA_COLLECT_INGRESS_ACCEPTED);
        check_equal(vxml_session_cmeta_collect_try_complete(&session, &result), VXML_CMETA_COLLECT_INGRESS_FULL);
        check_equal(vxml_session_cmeta_run_ready(&session, &progressed), VXML_OK);
        check_true(progressed);
        check_equal(committed(&session)->other, 6);
        check_equal(vxml_session_cmeta_run_ready(&session, &progressed), VXML_OK);
        check_true(progressed);
        check_not_equal(collect.generation, first_generation);
        check_equal(vxml_session_cmeta_collect_try_complete(&session, &result), VXML_CMETA_COLLECT_INGRESS_STALE);
        result.generation = collect.generation;
        value = 9;
        check_equal(vxml_session_cmeta_collect_try_complete(&session, &result), VXML_CMETA_COLLECT_INGRESS_ACCEPTED);
        check_equal(vxml_session_cmeta_run_ready(&session, &progressed), VXML_OK);
        check_true(progressed);
        check_equal(collect.prepares, (size_t)2u);
        check_equal(collect.commits, (size_t)2u);
        check_equal(committed(&session)->value, 9);
        check_equal(committed(&session)->other, 7);
        check_equal(vxml_session_cmeta_exit_count(&session), (size_t)2u);
        static const char *names[] = {"dialog.value", "application.other"};
        static const int64_t values[] = {9, 7};
        for (size_t i = 0u; i < 2u; ++i) {
            vxml_cmeta_name_view name = {0};
            vxml_cmeta_value_view output = {0};
            check_equal(vxml_session_cmeta_exit_at(&session, i, &name, &output), VXML_OK);
            check_equal(name.size, strlen(names[i]));
            check_equal(name.data, names[i], name.size);
            check_equal(output.kind, VXML_CMETA_VALUE_SINT);
            check_equal(output.data.sint, values[i]);
        }
    }
    it("reports nested location offsets relative to the original qualified attribute") {
        const char *source = VXML_BEGIN "<form><block>"
            "<assign name='application.document.missing' expr='7'/></block></form>" VXML_END;
        vxml_cmeta_compile_options_v1 config = compile_options();
        config.root = location_descriptor();
        const vxml_quickjs_fia_limits limits = engine_limits();
        vxml_diagnostic diagnostic = {0};
        check_equal(vxml_compile_cmeta_backend(source, strlen(source), NULL, &config,
            &vxml_quickjs_fia_backend, &limits, &program, &diagnostic), VXML_SEMANTIC_ERROR);
        check_null(program.impl);
        check_not_null(strstr(diagnostic.message, "byte offset 21"));
    }
    it("rejects nonexistent qualified properties and readonly namespace locations") {
        static const char *sources[] = {
            VXML_BEGIN "<form><block><assign name='document.missing' expr='7'/></block></form>" VXML_END,
            VXML_BEGIN "<form><block><assign name='dialog.value' expr='7'/></block></form>" VXML_END,
            VXML_BEGIN "<form><block><assign name='application.missing' expr='7'/></block></form>" VXML_END,
            VXML_BEGIN "<form><block><assign name='document' expr='7'/></block></form>" VXML_END,
            VXML_BEGIN "<form><block><assign name='session.value' expr='7'/></block></form>" VXML_END};
        const vxml_cmeta_compile_options_v1 config = compile_options();
        const vxml_quickjs_fia_limits limits = engine_limits();
        for (size_t i = 0u; i < sizeof(sources) / sizeof(sources[0]); ++i) {
            check_equal(vxml_compile_cmeta_backend(sources[i], strlen(sources[i]), NULL, &config,
                &vxml_quickjs_fia_backend, &limits, &program, NULL), VXML_SEMANTIC_ERROR);
            check_null(program.impl);
        }
    }
    it("counts namespace prefixes in the configured XML path depth") {
        const char *source = VXML_BEGIN "<form><block><assign name='application.application.value' expr='7'/>"
            "<exit/></block></form>" VXML_END;
        vxml_cmeta_compile_options_v1 config = compile_options();
        config.max_path_depth = 2u;
        const vxml_quickjs_fia_limits limits = engine_limits();
        check_equal(vxml_compile_cmeta_backend(source, strlen(source), NULL, &config,
            &vxml_quickjs_fia_backend, &limits, &program, NULL), VXML_LIMIT_EXCEEDED);
        check_null(program.impl);
    }
    it("does not enable qualified XML namespaces in the ordinary CMeta profile") {
        const char *source = VXML_BEGIN "<form><block><assign name='application.value' expr='7'/>"
            "<exit/></block></form>" VXML_END;
        const vxml_cmeta_compile_options_v1 config = compile_options();
        check_equal(vxml_compile_cmeta(source, strlen(source), NULL, &config, &program, NULL), VXML_SEMANTIC_ERROR);
        check_null(program.impl);
    }
    it("rolls every qualified write back before a typed-conversion error reaches catch") {
        check_equal(compile(VXML_BEGIN "<var name='value' expr='10'/><form><block>"
            "<script>application.value = 55; document.value = 'invalid';</script></block>"
            "<catch event='error.semantic'><exit expr='application.value*100+document.value'/></catch>"
            "</form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(committed(&session)->value, 3);
        check_equal(exit_value(&session).data.sint, (int64_t)310);
    }
    it("retains qualified undefined and reconstructs the same lexical slot in the next script") {
        check_equal(compile(VXML_BEGIN "<var name='value' expr='10'/><form><block>"
            "<script>document.value = undefined; if (value !== undefined) throw new Error();</script>"
            "<script>if (document.value !== undefined) throw new Error(); value = 11;</script>"
            "<exit expr='document.value'/></block></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(committed(&session)->value, 3);
        check_equal(exit_value(&session).data.sint, (int64_t)11);
    }
    it("does not publish a later dialog declaration into its scope object early") {
        check_equal(compile(VXML_BEGIN "<form><script>"
            "if ('value' in dialog || value !== 3) throw new Error();</script>"
            "<var name='value'/><block><exit expr='"
            "typeof dialog.value === &quot;undefined&quot; &amp;&amp; application.value === 3 ? 1 : 0'/>"
            "</block></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(exit_value(&session).data.sint, (int64_t)1);
    }
    it("keeps typed scope objects closed to undeclared additions and alias replacement") {
        static const char *sources[] = {
            VXML_BEGIN "<form><block><script>application.value = 99; document.missing = 1;"
                "</script></block></form>" VXML_END,
            VXML_BEGIN "<form><block><script>application.value = 99; document = {};"
                "</script></block></form>" VXML_END,
            VXML_BEGIN "<form><block><script>application.value = 99; delete application.value;"
                "</script></block></form>" VXML_END,
            VXML_BEGIN "<form><block><script>application.value = 99; Object.setPrototypeOf(document, {});"
                "</script></block></form>" VXML_END};
        for (size_t i = 0u; i < sizeof(sources) / sizeof(sources[0]); ++i) {
            check_equal(compile(sources[i], &program), VXML_OK);
            check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
            check_equal(vxml_session_start(&session), VXML_SEMANTIC_ERROR);
            check_equal(committed(&session)->value, 3);
            vxml_session_destroy(&session);
            vxml_program_destroy(&program);
        }
    }
    it("allows typed declarations to shadow predefined scope names at the owning level") {
        const char *source = VXML_BEGIN "<form><script>"
            "if (application !== 40 || typeof document !== 'object' || typeof dialog !== 'object') throw new Error();"
            "</script><block><var name='document' expr='11'/><var name='dialog' expr='12'/>"
            "<exit expr='application + document + dialog'/></block></form>" VXML_END;
        fia_alias_root initial = {3, 40, 50, 60};
        vxml_cmeta_compile_options_v1 config = compile_options();
        config.root = alias_descriptor();
        const vxml_quickjs_fia_limits limits = engine_limits();
        check_equal(vxml_compile_cmeta_backend(source, strlen(source), NULL, &config,
            &vxml_quickjs_fia_backend, &limits, &program, NULL), VXML_OK);
        options.initial_root = &initial;
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(exit_value(&session).data.sint, (int64_t)63);
    }
    it("counts hidden but qualified slots against the binding budget") {
        const char *source = VXML_BEGIN "<var name='value' expr='10'/><form><block>"
            "<exit expr='document.value'/></block></form>" VXML_END;
        const vxml_cmeta_compile_options_v1 config = compile_options();
        vxml_quickjs_fia_limits limits = engine_limits();
        limits.values.max_properties = 2u;
        check_equal(vxml_compile_cmeta_backend(source, strlen(source), NULL, &config,
            &vxml_quickjs_fia_backend, &limits, &program, NULL), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_LIMIT_EXCEEDED);
        check_equal(committed(&session)->value, 3);
    }
    it("shares structured values through qualified aliases instead of importing duplicate JS objects") {
        const char *source = VXML_BEGIN "<form><block><script>"
            "if (application.child !== child) throw new Error();"
            "child.value = 9; application.child.other = child.value + 1;"
            "</script><exit expr='child.value*100 + application.child.other'/></block></form>" VXML_END;
        const fia_child_root initial = {{3, 5}, 0};
        vxml_cmeta_compile_options_v1 config = compile_options();
        config.root = child_descriptor();
        const vxml_quickjs_fia_limits limits = engine_limits();
        check_equal(vxml_compile_cmeta_backend(source, strlen(source), NULL, &config,
            &vxml_quickjs_fia_backend, &limits, &program, NULL), VXML_OK);
        options.initial_root = &initial;
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(exit_value(&session).data.sint, (int64_t)910);
    }
    it("keeps qualified managed owners independent across clear and reconstruction") {
        const char *source = VXML_BEGIN "<var name='text' expr='&quot;document&quot;'/><form>"
            "<block><script>application.text = 'root'; document.text = undefined;</script></block>"
            "<block><script>if (text !== undefined || application.text !== 'root') throw new Error();"
            "document.text = 'restored';</script><exit expr='application.text + &quot;:&quot; + text'/>"
            "</block></form>" VXML_END;
        fia_owned_root initial = {3, tstr_dup("initial")};
        check_not_null(initial.text);
        vxml_cmeta_compile_options_v1 config = compile_options();
        config.root = owned_descriptor();
        const vxml_quickjs_fia_limits limits = engine_limits();
        const vxml_status compiled = vxml_compile_cmeta_backend(source, strlen(source), NULL, &config,
            &vxml_quickjs_fia_backend, &limits, &program, NULL);
        options.initial_root = &initial;
        const vxml_status initialized = compiled == VXML_OK
            ? vxml_session_init_cmeta(&session, &program, &options) : compiled;
        tstr_free(initial.text);
        check_equal(initialized, VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        const vxml_cmeta_value_view value = exit_value(&session);
        check_equal(value.kind, VXML_CMETA_VALUE_STRING);
        check_equal(value.data.string.size, strlen("root:restored"));
        check_equal(value.data.string.data, "root:restored", value.data.string.size);
    }
    it("discards a qualified managed replacement together with a later invalid lexical export") {
        const char *source = VXML_BEGIN "<var name='text' expr='&quot;document&quot;'/><form>"
            "<block><script>application.text = 'replacement'; document.text = {};</script></block>"
            "<catch event='error.semantic'><exit expr='application.text + &quot;:&quot; + document.text'/></catch>"
            "</form>" VXML_END;
        fia_owned_root initial = {3, tstr_dup("initial")};
        check_not_null(initial.text);
        vxml_cmeta_compile_options_v1 config = compile_options();
        config.root = owned_descriptor();
        const vxml_quickjs_fia_limits limits = engine_limits();
        const vxml_status compiled = vxml_compile_cmeta_backend(source, strlen(source), NULL, &config,
            &vxml_quickjs_fia_backend, &limits, &program, NULL);
        options.initial_root = &initial;
        const vxml_status initialized = compiled == VXML_OK
            ? vxml_session_init_cmeta(&session, &program, &options) : compiled;
        tstr_free(initial.text);
        check_equal(initialized, VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        const vxml_cmeta_value_view value = exit_value(&session);
        check_equal(value.kind, VXML_CMETA_VALUE_STRING);
        check_equal(value.data.string.size, strlen("initial:document"));
        check_equal(value.data.string.data, "initial:document", value.data.string.size);
    }
    it("does not let an undeclared later slot hide an outer binding") {
        check_equal(compile(VXML_BEGIN "<var name='value' expr='10'/><form><block>"
            "<assign name='other' expr='value'/><var name='value' expr='20'/>"
            "<exit expr='other'/></block></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(exit_value(&session).data.sint, (int64_t)10);
    }
    it("keeps a declared unbound slot visible as undefined") {
        check_equal(compile(VXML_BEGIN "<form><block><var name='value'/>"
            "<assign name='other' expr='typeof value === &quot;undefined&quot; ? 12 : 99'/>"
            "<exit expr='other'/></block></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(exit_value(&session).data.sint, (int64_t)12);
    }
    it("rolls back the FIA turn when a later JavaScript expression throws") {
        check_equal(compile(VXML_BEGIN "<form><block><assign name='value' expr='other += 2'/>"
            "<assign name='other' expr='(()=>{value=99;throw new Error(&quot;private&quot;)})()'/>"
            "<exit/></block></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_SEMANTIC_ERROR);
        check_equal(committed(&session)->value, 3);
        check_equal(committed(&session)->other, 5);
    }
    it("discards all expression effects when a typed export fails") {
        check_equal(compile(VXML_BEGIN "<form><block>"
            "<assign name='value' expr='(value=10,other=1.5,20)'/><exit/>"
            "</block></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_SEMANTIC_ERROR);
        check_equal(committed(&session)->value, 3);
        check_equal(committed(&session)->other, 5);
    }
    it("checks the requested result type before publishing expression effects") {
        check_equal(compile(VXML_BEGIN "<form><block>"
            "<assign name='value' expr='(other=99,&quot;wrong type&quot;)'/><exit/>"
            "</block></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_SEMANTIC_ERROR);
        check_equal(committed(&session)->other, 5);
    }
    it("interrupts a nonterminating expression and leaves committed state intact") {
        check_equal(compile(VXML_BEGIN "<form><block>"
            "<assign name='value' expr='(()=>{other=99;while(true){};return 1;})()'/><exit/>"
            "</block></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_LIMIT_EXCEEDED);
        check_equal(committed(&session)->value, 3);
        check_equal(committed(&session)->other, 5);
    }
    it("leaves the default CMeta language admission unchanged") {
        const char *source = VXML_BEGIN "<form><block><assign name='value' expr='Math.max(1,2)'/>"
            "<exit/></block></form>" VXML_END;
        const vxml_cmeta_compile_options_v1 plain_options = compile_options();
        check_not_equal(vxml_compile_cmeta(source, strlen(source), NULL, &plain_options, &program, NULL), VXML_OK);
        check_null(program.impl);
    }
    it("owns JavaScript source and copies the compile-only engine configuration") {
        char source[] = VXML_BEGIN "<form><block><exit expr='other ** 2'/></block></form>" VXML_END;
        vxml_cmeta_compile_options_v1 compile_config = compile_options();
        vxml_quickjs_fia_limits limits = engine_limits();
        vxml_cmeta_expression_backend backend = vxml_quickjs_fia_backend;
        check_equal(vxml_compile_cmeta_backend(source, strlen(source), NULL, &compile_config,
            &backend, &limits, &program, NULL), VXML_OK);
        memset(source, 'x', sizeof(source));
        memset(&limits, 0, sizeof(limits));
        memset(&backend, 0, sizeof(backend));
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(exit_value(&session).data.sint, (int64_t)25);
    }
    it("uses ECMAScript truthiness only for conditions") {
        check_equal(compile(VXML_BEGIN "<form><block><if cond='other'>"
            "<assign name='value' expr='9'/></if><exit expr='value'/></block></form>" VXML_END,
            &program), VXML_OK);
        check_equal(vxml_session_init_cmeta(&session, &program, &options), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(exit_value(&session).data.sint, (int64_t)9);
    }
    it("fails syntax and independent CMeta source limits before Program publication") {
        const char *source = VXML_BEGIN "<form><block><exit expr='other **'/></block></form>" VXML_END;
        vxml_cmeta_compile_options_v1 compile_config = compile_options();
        const vxml_quickjs_fia_limits limits = engine_limits();
        check_equal(vxml_compile_cmeta_backend(source, strlen(source), NULL, &compile_config,
            &vxml_quickjs_fia_backend, &limits, &program, NULL), VXML_SEMANTIC_ERROR);
        check_null(program.impl);
        source = VXML_BEGIN "<form><block><exit expr='other ** 2'/></block></form>" VXML_END;
        compile_config.max_expression_bytes = 8u;
        check_equal(vxml_compile_cmeta_backend(source, strlen(source), NULL, &compile_config,
            &vxml_quickjs_fia_backend, &limits, &program, NULL), VXML_LIMIT_EXCEEDED);
        check_null(program.impl);
    }
    it("moves an initially unbound managed lexical value without changing the root owner") {
        const char *source = VXML_BEGIN "<form><block><var name='text'/>"
            "<assign name='value' expr='(text=&quot;local&quot;,value+1)'/>"
            "<exit expr='text.toUpperCase()'/></block></form>" VXML_END;
        fia_owned_root owned = {3, tstr_dup("application")};
        check_not_null(owned.text);
        vxml_cmeta_compile_options_v1 compile_config = compile_options();
        compile_config.root = owned_descriptor();
        const vxml_quickjs_fia_limits limits = engine_limits();
        check_equal(vxml_compile_cmeta_backend(source, strlen(source), NULL, &compile_config,
            &vxml_quickjs_fia_backend, &limits, &program, NULL), VXML_OK);
        options.initial_root = &owned;
        const vxml_status init_status = vxml_session_init_cmeta(&session, &program, &options);
        tstr_free(owned.text);
        owned.text = NULL;
        check_equal(init_status, VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        const vxml_cmeta_value_view value = exit_value(&session);
        check_equal(value.kind, VXML_CMETA_VALUE_STRING);
        check_equal(value.data.string.size, (size_t)5u);
        check_equal(memcmp(value.data.string.data, "LOCAL", 5u), 0);
        const vxml_session_impl *impl = session.impl;
        const vxml_cmeta_session_data *runtime = impl->profile_data;
        const fia_owned_root *state = (const fia_owned_root *)runtime->committed_root.storage;
        check_equal(state->text, "application");
        check_equal(state->value, 4);
    }
    it("round trips an owning string through the expression bridge") {
        fia_owned_root owned = {3, tstr_dup("application")};
        unsigned char bound[] = {1u, 1u};
        unsigned char bytes[1024];
        vxml_cmeta_expr_scratch scratch = {bytes, sizeof(bytes), 0u};
        const vxml_cmeta_backend_runtime runtime = {&owned, bound, 2u, NULL, 0u};
        const vxml_quickjs_fia_limits limits = engine_limits();
        vxml_cmeta_expr_diagnostic diagnostic = {0};
        vxml_cmeta_value_view value = {0};
        void *expression = NULL;
        const char *source = "(text='local',value+1)";
        vxml_status status = vxml_quickjs_fia_backend.compile(&limits, source, strlen(source),
            false, owned_descriptor(), &expression, &diagnostic);
        check_equal(status, VXML_OK);
        status = vxml_quickjs_fia_backend.evaluate(expression, VXML_CMETA_VALUE_SINT, &runtime, &scratch, &value);
        vxml_quickjs_fia_backend.destroy(expression);
        expression = NULL;
        check_equal(status, VXML_OK);
        check_equal(owned.text, "local");
        source = "text.toUpperCase()";
        check_equal(vxml_quickjs_fia_backend.compile(&limits, source, strlen(source), false,
            owned_descriptor(), &expression, &diagnostic), VXML_OK);
        status = vxml_quickjs_fia_backend.evaluate(expression, VXML_CMETA_VALUE_STRING, &runtime, &scratch, &value);
        vxml_quickjs_fia_backend.destroy(expression);
        tstr_free(owned.text);
        check_equal(status, VXML_OK);
        check_equal(value.data.string.size, (size_t)5u);
        check_equal(memcmp(value.data.string.data, "LOCAL", 5u), 0);
    }
    it("clears and reconstructs an owning application binding across FIA turns") {
        const char *source = VXML_BEGIN "<form>"
            "<block><assign name='value' expr='(text=undefined,4)'/></block>"
            "<block><assign name='value' expr='(text=&quot;again&quot;,5)'/>"
            "<exit expr='text'/></block></form>" VXML_END;
        fia_owned_root owned = {3, tstr_dup("application")};
        vxml_cmeta_compile_options_v1 compile_config = compile_options();
        compile_config.root = owned_descriptor();
        const vxml_quickjs_fia_limits limits = engine_limits();
        const vxml_status compile_status = vxml_compile_cmeta_backend(source, strlen(source), NULL,
            &compile_config, &vxml_quickjs_fia_backend, &limits, &program, NULL);
        options.initial_root = &owned;
        const vxml_status init_status = compile_status == VXML_OK
            ? vxml_session_init_cmeta(&session, &program, &options) : compile_status;
        tstr_free(owned.text);
        check_equal(init_status, VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        const vxml_cmeta_value_view value = exit_value(&session);
        check_equal(value.kind, VXML_CMETA_VALUE_STRING);
        check_equal(value.data.string.size, (size_t)5u);
        check_equal(memcmp(value.data.string.data, "again", 5u), 0);
    }
    it("discards an owning string replacement when the subsequent FIA action fails") {
        const char *source = VXML_BEGIN "<form><block>"
            "<assign name='value' expr='(text=&quot;replacement&quot;,4)'/>"
            "<assign name='value' expr='(()=>{throw new Error(&quot;private&quot;)})()'/>"
            "<exit/></block></form>" VXML_END;
        fia_owned_root owned = {3, tstr_dup("application")};
        vxml_cmeta_compile_options_v1 compile_config = compile_options();
        compile_config.root = owned_descriptor();
        const vxml_quickjs_fia_limits limits = engine_limits();
        const vxml_status compile_status = vxml_compile_cmeta_backend(source, strlen(source), NULL,
            &compile_config, &vxml_quickjs_fia_backend, &limits, &program, NULL);
        options.initial_root = &owned;
        const vxml_status init_status = compile_status == VXML_OK
            ? vxml_session_init_cmeta(&session, &program, &options) : compile_status;
        tstr_free(owned.text);
        check_equal(init_status, VXML_OK);
        check_equal(vxml_session_start(&session), VXML_SEMANTIC_ERROR);
        const vxml_session_impl *impl = session.impl;
        const vxml_cmeta_session_data *runtime = impl->profile_data;
        const fia_owned_root *state = (const fia_owned_root *)runtime->committed_root.storage;
        check_equal(state->value, 3);
        check_equal(state->text, "application");
    }
    it("owns script string updates and rolls back prompt string replacements on discard") {
        const char *source = VXML_BEGIN "<script>text += ':script';</script><form><field name='value'>"
            "<prompt cond='(text += &quot;:prompt&quot;, true)'>selected</prompt>"
            "<grammar type='application/srgs+xml' src='digits'/></field></form>" VXML_END;
        fia_owned_root owned = {3, tstr_dup("application")};
        vxml_cmeta_compile_options_v1 config = compile_options();
        config.root = owned_descriptor();
        const vxml_quickjs_fia_limits limits = engine_limits();
        const vxml_status compile_status = vxml_compile_cmeta_backend(source, strlen(source), NULL,
            &config, &vxml_quickjs_fia_backend, &limits, &program, NULL);
        attach_media(&options, &prompt, &collect);
        options.initial_root = &owned;
        const vxml_status init_status = compile_status == VXML_OK
            ? vxml_session_init_cmeta(&session, &program, &options) : compile_status;
        tstr_free(owned.text);
        check_equal(init_status, VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        const vxml_cmeta_session_data *runtime = ((vxml_session_impl *)session.impl)->profile_data;
        check_equal(((const fia_owned_root *)runtime->committed_root.storage)->text, "application:script");
        check_equal(vxml_session_cmeta_prompt_media_prepare(&session, NULL), VXML_OK);
        check_equal(((const fia_owned_root *)runtime->committed_root.storage)->text, "application:script");
        check_equal(vxml_session_cmeta_prompt_media_discard(&session), VXML_OK);
        check_equal(((const fia_owned_root *)runtime->committed_root.storage)->text, "application:script");
        check_equal(vxml_session_cmeta_prompt_media_prepare(&session, NULL), VXML_OK);
        check_equal(vxml_session_cmeta_prompt_media_commit(&session), VXML_OK);
        check_equal(((const fia_owned_root *)runtime->committed_root.storage)->text, "application:script:prompt");
    }
}

spec("External scripts inside the QuickJS FIA transaction") {
    static vxml_program program;
    static vxml_session session, peer;
    static vxml_document_store store;
    static fia_root root;
    static vxml_cmeta_session_options_v1 options;
    static vxml_quickjs_fia_scripts scripts;
    static script_probe script, second;
    static collect_probe collect;
    static prompt_probe prompt;
    before_each() {
        program = (vxml_program){0};
        session = peer = (vxml_session){0};
        store = (vxml_document_store){0};
        root = (fia_root){3, 5};
        options = session_options(&root);
        script = second = (script_probe){0};
        collect = (collect_probe){0};
        prompt = (prompt_probe){0};
        scripts = (vxml_quickjs_fia_scripts){&script_adapter, &script, 255u, 1024u};
        init_script_resolver(&store);
        script_body(&script, "other += 1;");
    }
    after_each() {
        vxml_session_destroy(&peer);
        vxml_session_destroy(&session);
        vxml_program_destroy(&program);
        check_equal(vxml_document_store_destroy(&store), VXML_DOCUMENT_STORE_OK);
        check_equal(script.closes, script.leases);
        check_equal(second.closes, second.leases);
    }
    it("dispatches exact resource Events after rolling back the failed block") {
        const vxml_script_resource_status failures[] = {
            VXML_SCRIPT_RESOURCE_INVALID_URI, VXML_SCRIPT_RESOURCE_LIMIT_EXCEEDED,
            VXML_SCRIPT_RESOURCE_PROVIDER_ERROR, VXML_SCRIPT_RESOURCE_INVALID_DATA,
            VXML_SCRIPT_RESOURCE_UNSUPPORTED_CHARSET, VXML_SCRIPT_RESOURCE_ALLOCATION_FAILED};
        const int expected[] = {15, 15, 15, 15, 25, 35};
        for (size_t i = 0u; i < sizeof(failures) / sizeof(failures[0]); ++i) {
            script.status = failures[i];
            script.partial = true;
            check_equal(compile(VXML_BEGIN "<form><block><script>other = 99;</script>"
                "<script src='missing.js'/><exit expr='99'/></block>"
                "<catch event='error.badfetch'><exit expr='other + 10'/></catch>"
                "<catch event='error.unsupported.format'><exit expr='other + 20'/></catch>"
                "<catch event='error.noresource'><exit expr='other + 30'/></catch>"
                "<catch event='error'><exit expr='-1'/></catch>"
                "</form>" VXML_END, &program), VXML_OK);
            check_equal(vxml_session_init_quickjs_fia(&session, &program, &options, &scripts), VXML_OK);
            bind_script_document(&session, &store, "https://voice.example/app/current.vxml");
            check_equal(vxml_session_start(&session), VXML_OK);
            check_equal(exit_value(&session).data.sint, (int64_t)expected[i]);
            check_equal(committed(&session)->other, 5);
            check_equal(script.opens, i + 1u);
            check_equal(script.closes, script.leases);
            vxml_session_destroy(&session);
            vxml_program_destroy(&program);
        }
    }
    it("ends initializer recovery without executing later initializers or the form body") {
        script.status = VXML_SCRIPT_RESOURCE_PROVIDER_ERROR;
        check_equal(compile(VXML_BEGIN "<form><script>other = 90;</script>"
            "<script src='missing.js'/><script>other = 91;</script>"
            "<block><script>other = 92;</script></block>"
            "<catch event='error.badfetch'><script>other += 2;</script></catch>"
            "</form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_quickjs_fia(&session, &program, &options, &scripts), VXML_OK);
        bind_script_document(&session, &store, "https://voice.example/app/current.vxml");
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(vxml_session_get_state(&session), VXML_SESSION_EXITED);
        check_equal(committed(&session)->other, 7);
        check_equal(script.opens, (size_t)1u);
        check_equal(vxml_session_cmeta_exit_count(&session), (size_t)0u);
    }
    it("starts document initializer failure at document scope and permits navigation") {
        script.status = VXML_SCRIPT_RESOURCE_PROVIDER_ERROR;
        check_equal(compile(VXML_BEGIN "<script src='missing.js'/>"
            "<catch event='error.badfetch'><goto next='recovery.vxml'/></catch>"
            "<form><block><exit expr='99'/></block>"
            "<catch event='error.badfetch'><exit expr='98'/></catch>"
            "</form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_quickjs_fia(&session, &program, &options, &scripts), VXML_OK);
        bind_script_document(&session, &store, "https://voice.example/app/current.vxml");
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(vxml_session_get_state(&session), VXML_SESSION_NAVIGATING);
        check_equal(script.opens, (size_t)1u);
        check_equal(committed(&session)->other, 5);
    }
    it("resumes block selection after a nonterminal catch without replaying the failed block") {
        script.status = VXML_SCRIPT_RESOURCE_PROVIDER_ERROR;
        check_equal(compile(VXML_BEGIN "<form><block name='first'>"
            "<script>other = 99;</script><script src='missing.js'/><script>other = 98;</script>"
            "</block><block><exit expr='other'/></block>"
            "<catch event='error.badfetch'><script>other += 2;</script></catch>"
            "</form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_quickjs_fia(&session, &program, &options, &scripts), VXML_OK);
        bind_script_document(&session, &store, "https://voice.example/app/current.vxml");
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(exit_value(&session).data.sint, (int64_t)7);
        check_equal(script.opens, (size_t)1u);
    }
    it("retries a failed block only when its catch explicitly clears the block guard") {
        script.status = VXML_SCRIPT_RESOURCE_PROVIDER_ERROR;
        check_equal(compile(VXML_BEGIN "<form><block name='retry'>"
            "<script src='missing.js'/></block><block><exit expr='other'/></block>"
            "<catch event='error.badfetch'><script>other += 1;</script>"
            "<if cond='other === 6'><clear namelist='retry'/></if></catch>"
            "</form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_quickjs_fia(&session, &program, &options, &scripts), VXML_OK);
        bind_script_document(&session, &store, "https://voice.example/app/current.vxml");
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(exit_value(&session).data.sint, (int64_t)7);
        check_equal(script.opens, (size_t)2u);
    }
    it("bounds recursively failing catch scripts with the existing dispatch depth") {
        script.status = VXML_SCRIPT_RESOURCE_PROVIDER_ERROR;
        options.max_event_dispatch_depth = 3u;
        check_equal(compile(VXML_BEGIN "<form><block><script src='missing.js'/></block>"
            "<catch event='error.badfetch'><script>other += 1;</script>"
            "<script src='missing.js'/></catch></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_quickjs_fia(&session, &program, &options, &scripts), VXML_OK);
        bind_script_document(&session, &store, "https://voice.example/app/current.vxml");
        check_equal(vxml_session_start(&session), VXML_LIMIT_EXCEEDED);
        check_equal(vxml_session_get_state(&session), VXML_SESSION_FAILED);
        check_equal(script.opens, (size_t)4u);
        check_equal(committed(&session)->other, 5);
    }
    it("rolls back a failing catch and admits its next counted recovery handler") {
        script.status = VXML_SCRIPT_RESOURCE_PROVIDER_ERROR;
        check_equal(compile(VXML_BEGIN "<form><block><script src='missing.js'/></block>"
            "<catch event='error.badfetch'><script>other = 99;</script><script src='missing.js'/></catch>"
            "<catch event='error.badfetch' count='2'><exit expr='other'/></catch>"
            "</form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_quickjs_fia(&session, &program, &options, &scripts), VXML_OK);
        bind_script_document(&session, &store, "https://voice.example/app/current.vxml");
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(exit_value(&session).data.sint, (int64_t)5);
        check_equal(script.opens, (size_t)2u);
    }
    it("recovers source script exceptions through error.semantic after resource close") {
        script_body(&script, "other = 99; throw new Error('local');");
        check_equal(compile(VXML_BEGIN "<form><block><script src='step.js'/></block>"
            "<catch event='error.semantic'><exit expr='other'/></catch>"
            "</form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_quickjs_fia(&session, &program, &options, &scripts), VXML_OK);
        bind_script_document(&session, &store, "https://voice.example/app/current.vxml");
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(exit_value(&session).data.sint, (int64_t)5);
        check_equal(script.closes, (size_t)1u);
    }
    it("reselects after a field filled failure and rolls back the recognized value") {
        attach_media(&options, &prompt, &collect);
        script.status = VXML_SCRIPT_RESOURCE_PROVIDER_ERROR;
        check_equal(compile(VXML_BEGIN "<form><field name='value'>"
            "<grammar type='application/srgs+xml' src='digits'/>"
            "<filled><script>other = value;</script><script src='missing.js'/></filled>"
            "<catch event='error.badfetch'><script>other += value === undefined ? 2 : 90; value = 17;</script></catch>"
            "</field><filled><script>other = 99;</script></filled>"
            "<catch event='error.badfetch'><exit expr='98'/></catch>"
            "</form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_quickjs_fia(&session, &program, &options, &scripts), VXML_OK);
        bind_script_document(&session, &store, "https://voice.example/app/current.vxml");
        check_equal(vxml_session_start(&session), VXML_OK);
        bool progressed = false;
        check_equal(vxml_session_cmeta_run_ready(&session, &progressed), VXML_OK);
        const int recognized = 41;
        vxml_cmeta_collect_result_slot_v1 completion_slot = {
            .name = {"value", sizeof("value") - 1u},
            .data = &cmeta_data_int,
            .value = &recognized
        };
        const vxml_cmeta_collect_completion_v3 completion = {
            .abi_version = VXML_CMETA_COLLECT_COMPLETION_ABI_V3, .struct_size = sizeof(completion),
            .generation = collect.generation,
            .slots = &completion_slot, .slot_count = 1u};
        check_equal(vxml_session_cmeta_collect_try_complete(&session, &completion), VXML_CMETA_COLLECT_INGRESS_ACCEPTED);
        check_equal(vxml_session_cmeta_run_ready(&session, &progressed), VXML_OK);
        check_true(progressed);
        check_equal(vxml_session_get_state(&session), VXML_SESSION_EXITED);
        check_equal(committed(&session)->value, 17);
        check_equal(committed(&session)->other, 7);
        check_equal(script.opens, (size_t)1u);
        check_equal(collect.prepares, (size_t)1u);
    }
    it("starts form filled recovery at the form and discards earlier field filled writes") {
        attach_media(&options, &prompt, &collect);
        script.status = VXML_SCRIPT_RESOURCE_PROVIDER_ERROR;
        check_equal(compile(VXML_BEGIN "<form><field name='value'>"
            "<grammar type='application/srgs+xml' src='digits'/>"
            "<filled><script>other = 99;</script></filled>"
            "<catch event='error.badfetch'><exit expr='98'/></catch></field>"
            "<filled><script src='missing.js'/><script>other = 97;</script></filled>"
            "<catch event='error.badfetch'><script>other += value === undefined ? 3 : 90; value = 18;</script></catch>"
            "</form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_quickjs_fia(&session, &program, &options, &scripts), VXML_OK);
        bind_script_document(&session, &store, "https://voice.example/app/current.vxml");
        check_equal(vxml_session_start(&session), VXML_OK);
        bool progressed = false;
        check_equal(vxml_session_cmeta_run_ready(&session, &progressed), VXML_OK);
        const int recognized = 41;
        vxml_cmeta_collect_result_slot_v1 completion_slot = {
            .name = {"value", sizeof("value") - 1u},
            .data = &cmeta_data_int,
            .value = &recognized
        };
        const vxml_cmeta_collect_completion_v3 completion = {
            .abi_version = VXML_CMETA_COLLECT_COMPLETION_ABI_V3, .struct_size = sizeof(completion),
            .generation = collect.generation,
            .slots = &completion_slot, .slot_count = 1u};
        check_equal(vxml_session_cmeta_collect_try_complete(&session, &completion), VXML_CMETA_COLLECT_INGRESS_ACCEPTED);
        check_equal(vxml_session_cmeta_run_ready(&session, &progressed), VXML_OK);
        check_true(progressed);
        check_equal(vxml_session_get_state(&session), VXML_SESSION_EXITED);
        check_equal(committed(&session)->value, 18);
        check_equal(committed(&session)->other, 8);
        check_equal(vxml_session_cmeta_exit_count(&session), (size_t)0u);
    }
    it("rearms collection after a nonterminal script catch without replaying the old completion") {
        attach_media(&options, &prompt, &collect);
        script.status = VXML_SCRIPT_RESOURCE_PROVIDER_ERROR;
        check_equal(compile(VXML_BEGIN "<form><field name='value'>"
            "<grammar type='application/srgs+xml' src='digits'/>"
            "<filled><script src='step.js'/><exit expr='value'/></filled>"
            "<catch event='error.badfetch'><script>other += 1;</script></catch>"
            "</field></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_quickjs_fia(&session, &program, &options, &scripts), VXML_OK);
        bind_script_document(&session, &store, "https://voice.example/app/current.vxml");
        check_equal(vxml_session_start(&session), VXML_OK);
        bool progressed = false;
        check_equal(vxml_session_cmeta_run_ready(&session, &progressed), VXML_OK);
        const int recognized = 41;
        vxml_cmeta_collect_result_slot_v1 completion_slot = {
            .name = {"value", sizeof("value") - 1u},
            .data = &cmeta_data_int,
            .value = &recognized
        };
        vxml_cmeta_collect_completion_v3 completion = {
            .abi_version = VXML_CMETA_COLLECT_COMPLETION_ABI_V3, .struct_size = sizeof(completion),
            .generation = collect.generation,
            .slots = &completion_slot, .slot_count = 1u};
        check_equal(vxml_session_cmeta_collect_try_complete(&session, &completion), VXML_CMETA_COLLECT_INGRESS_ACCEPTED);
        check_equal(vxml_session_cmeta_run_ready(&session, &progressed), VXML_OK);
        check_equal(vxml_session_get_state(&session), VXML_SESSION_RUNNING);
        check_equal(committed(&session)->other, 6);
        check_equal(script.opens, (size_t)1u);
        script.status = VXML_SCRIPT_RESOURCE_OK;
        check_equal(vxml_session_cmeta_run_ready(&session, &progressed), VXML_OK);
        check_not_equal(collect.generation, completion.generation);
        check_equal(vxml_session_cmeta_collect_try_complete(&session, &completion), VXML_CMETA_COLLECT_INGRESS_STALE);
        check_equal(vxml_session_cmeta_run_ready(&session, &progressed), VXML_OK);
        check_false(progressed);
        check_equal(script.opens, (size_t)1u);
        completion.generation = collect.generation;
        check_equal(vxml_session_cmeta_collect_try_complete(&session, &completion), VXML_CMETA_COLLECT_INGRESS_ACCEPTED);
        check_equal(vxml_session_cmeta_run_ready(&session, &progressed), VXML_OK);
        check_equal(exit_value(&session).data.sint, (int64_t)41);
        check_equal(committed(&session)->other, 7);
        check_equal(script.opens, (size_t)2u);
    }
    it("keeps a failing form catch out of the active field catch scope") {
        attach_media(&options, &prompt, &collect);
        script.status = VXML_SCRIPT_RESOURCE_PROVIDER_ERROR;
        check_equal(compile(VXML_BEGIN "<form><field name='value'>"
            "<grammar type='application/srgs+xml' src='digits'/>"
            "<catch event='error.badfetch'><exit expr='99'/></catch></field>"
            "<catch event='custom'><script>other = 98;</script><script src='missing.js'/></catch>"
            "<catch event='error.badfetch'><exit expr='other'/></catch>"
            "</form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_quickjs_fia(&session, &program, &options, &scripts), VXML_OK);
        bind_script_document(&session, &store, "https://voice.example/app/current.vxml");
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(vxml_session_cmeta_raise(&session, "custom", 6u), VXML_OK);
        check_equal(exit_value(&session).data.sint, (int64_t)5);
    }
    it("retains the field filled origin when mixed initiative supplied its value") {
        attach_media(&options, &prompt, &collect);
        script.status = VXML_SCRIPT_RESOURCE_PROVIDER_ERROR;
        /* Session borrows this table through after_each teardown. */
        static vxml_cmeta_collect_adapter_v3 adapter;
        adapter = collect_adapter;
        adapter.capabilities |= VXML_CMETA_COLLECT_CAP_INITIAL_MULTI;
        adapter.prepare_initial = prepare_initial_collect;
        options.collect = &adapter;
        options.max_collect_result_slots = 1u;
        vxml_cmeta_compile_options_v1 config = compile_options();
        config.max_initials = 1u;
        const vxml_quickjs_fia_limits limits = engine_limits();
        static const struct { const char *source; int64_t expected; size_t opens; } cases[] = {
            {VXML_BEGIN "<form>"
                "<grammar type='application/srgs+xml' src='form'/>"
                "<initial><catch event='accepted'><exit expr='99'/></catch></initial>"
                "<field name='value'><grammar type='application/srgs+xml' src='digits'/>"
                "<filled><throw event='accepted'/></filled>"
                "<catch event='accepted'><exit expr='value'/></catch></field>"
                "<filled><exit expr='97'/></filled>"
                "<catch event='accepted'><exit expr='98'/></catch></form>" VXML_END, 41, 0u},
            {VXML_BEGIN "<form>"
                "<grammar type='application/srgs+xml' src='form'/>"
                "<initial><catch event='error.badfetch'><exit expr='99'/></catch></initial>"
                "<field name='value'><grammar type='application/srgs+xml' src='digits'/>"
                "<filled><script src='missing.js'/></filled>"
                "<catch event='error.badfetch'><exit expr='other'/></catch></field>"
                "<catch event='error.badfetch'><exit expr='98'/></catch></form>" VXML_END, 5, 1u}};
        for (size_t i = 0u; i < sizeof(cases) / sizeof(cases[0]); ++i) {
            const char *source = cases[i].source;
            const size_t prior_opens = script.opens;
            collect = (collect_probe){0};
            check_equal(vxml_compile_cmeta_backend(source, strlen(source), NULL, &config,
                &vxml_quickjs_fia_backend, &limits, &program, NULL), VXML_OK);
            check_equal(vxml_session_init_quickjs_fia(&session, &program, &options, &scripts), VXML_OK);
            bind_script_document(&session, &store, "https://voice.example/app/current.vxml");
            check_equal(vxml_session_start(&session), VXML_OK);
            bool progressed = false;
            check_equal(vxml_session_cmeta_run_ready(&session, &progressed), VXML_OK);
            const int recognized = 41;
            const vxml_cmeta_collect_result_slot_v1 slot = {{"value", 5u}, &cmeta_data_int, &recognized};
            const vxml_cmeta_collect_completion_v3 completion = {
                .abi_version = VXML_CMETA_COLLECT_COMPLETION_ABI_V3, .struct_size = sizeof(completion),
                .generation = collect.generation, .slots = &slot, .slot_count = 1u};
            check_equal(vxml_session_cmeta_collect_try_complete(&session, &completion), VXML_CMETA_COLLECT_INGRESS_ACCEPTED);
            check_equal(vxml_session_cmeta_run_ready(&session, &progressed), VXML_OK);
            check_equal(exit_value(&session).data.sint, cases[i].expected);
            check_equal(script.opens - prior_opens, cases[i].opens);
            vxml_session_destroy(&session);
            vxml_program_destroy(&program);
        }
    }
    it("shares the dispatch budget across resource failure rethrow and another failing catch") {
        script.status = VXML_SCRIPT_RESOURCE_PROVIDER_ERROR;
        options.max_event_dispatch_depth = 2u;
        check_equal(compile(VXML_BEGIN
            "<catch event='error.badfetch'><script src='missing.js'/></catch>"
            "<form><block><script src='missing.js'/></block>"
            "<catch event='error.badfetch'><rethrow/></catch></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_quickjs_fia(&session, &program, &options, &scripts), VXML_OK);
        bind_script_document(&session, &store, "https://voice.example/app/current.vxml");
        check_equal(vxml_session_start(&session), VXML_LIMIT_EXCEEDED);
        check_equal(script.opens, (size_t)2u);
        check_equal(committed(&session)->other, 5);
    }
    it("restores owned values before a resource catch publishes its exit snapshot") {
        const char *source = VXML_BEGIN "<form><block>"
            "<script>text += ':pending';</script><script src='missing.js'/></block>"
            "<catch event='error.badfetch'><exit expr='text'/></catch></form>" VXML_END;
        fia_owned_root initial = {3, tstr_dup("original")};
        vxml_cmeta_compile_options_v1 config = compile_options();
        config.root = owned_descriptor();
        const vxml_quickjs_fia_limits limits = engine_limits();
        const vxml_status compiled = vxml_compile_cmeta_backend(source, strlen(source), NULL,
            &config, &vxml_quickjs_fia_backend, &limits, &program, NULL);
        options.initial_root = &initial;
        script.status = VXML_SCRIPT_RESOURCE_PROVIDER_ERROR;
        script.partial = true;
        const vxml_status initialized = compiled == VXML_OK
            ? vxml_session_init_quickjs_fia(&session, &program, &options, &scripts) : compiled;
        tstr_free(initial.text);
        check_equal(initialized, VXML_OK);
        bind_script_document(&session, &store, "https://voice.example/app/current.vxml");
        check_equal(vxml_session_start(&session), VXML_OK);
        const vxml_cmeta_value_view result = exit_value(&session);
        check_equal(result.data.string.size, (size_t)8u);
        check_equal(result.data.string.data, "original", 8u);
        const vxml_cmeta_session_data *runtime = ((vxml_session_impl *)session.impl)->profile_data;
        check_equal(((const fia_owned_root *)runtime->committed_root.storage)->text, "original");
        check_equal(script.closes, (size_t)1u);
    }
    it("settles the recording lease before reselecting after a local filled script catch") {
        script.status = VXML_SCRIPT_RESOURCE_PROVIDER_ERROR;
        options.record = &record_adapter;
        options.record_user = &collect;
        options.max_record_bytes = 1024u;
        vxml_cmeta_compile_options_v1 config = compile_options();
        config.max_records = 2u;
        config.max_record_media_type_bytes = 32u;
        config.max_record_duration_us = 10000000u;
        config.max_record_final_silence_us = 2000000u;
        const vxml_quickjs_fia_limits limits = engine_limits();
        const char *source = VXML_BEGIN "<form><record name='voice' type='audio/wav'>"
            "<filled><script src='step.js'/><throw event='record.done'/></filled>"
            "<catch event='record.done'><exit expr='other'/></catch>"
            "<catch event='error.badfetch'><script>other += 1;</script></catch>"
            "</record><catch event='error.badfetch'><exit expr='99'/></catch></form>" VXML_END;
        check_equal(vxml_compile_cmeta_backend(source, strlen(source), NULL, &config,
            &vxml_quickjs_fia_backend, &limits, &program, NULL), VXML_OK);
        check_equal(vxml_session_init_quickjs_fia(&session, &program, &options, &scripts), VXML_OK);
        bind_script_document(&session, &store, "https://voice.example/app/current.vxml");
        check_equal(vxml_session_start(&session), VXML_OK);
        bool progressed = false;
        check_equal(vxml_session_cmeta_run_ready(&session, &progressed), VXML_OK);
        static const unsigned char recording[] = {1u, 2u};
        vxml_cmeta_record_completion_v1 result = {
            .abi_version = VXML_CMETA_RECORD_COMPLETION_ABI_V1, .struct_size = sizeof(result),
            .generation = collect.generation, .outcome = VXML_CMETA_RECORD_OUTCOME_SUCCESS,
            .duration_us = 1000u, .media_type = {"audio/wav", 9u},
            .recording = {recording, sizeof(recording), &collect, release_recording, &collect}};
        check_equal(vxml_session_cmeta_record_try_complete(&session, &result), VXML_CMETA_RECORD_INGRESS_ACCEPTED);
        check_equal(vxml_session_cmeta_run_ready(&session, &progressed), VXML_OK);
        check_true(progressed);
        check_equal(collect.releases, (size_t)1u);
        check_equal(collect.quiesces, (size_t)1u);
        check_equal(committed(&session)->other, 6);
        check_equal(vxml_session_cmeta_run_ready(&session, &progressed), VXML_OK);
        check_not_equal(result.generation, collect.generation);
        script.status = VXML_SCRIPT_RESOURCE_OK;
        result.generation = collect.generation;
        check_equal(vxml_session_cmeta_record_try_complete(&session, &result), VXML_CMETA_RECORD_INGRESS_ACCEPTED);
        check_equal(vxml_session_cmeta_run_ready(&session, &progressed), VXML_OK);
        check_equal(exit_value(&session).data.sint, (int64_t)7);
        check_equal(collect.releases, (size_t)1u);
        check_equal(vxml_session_close(&session), VXML_OK);
        check_equal(collect.releases, (size_t)2u);
        check_equal(collect.quiesces, (size_t)2u);
        check_equal(collect.cancels, (size_t)0u);
    }
    it("retains transfer-local recovery scope after settling the producer generation") {
        script.status = VXML_SCRIPT_RESOURCE_PROVIDER_ERROR;
        options.transfer = &transfer_adapter;
        options.transfer_user = &collect;
        vxml_cmeta_compile_options_v1 config = compile_options();
        config.max_transfers = 2u;
        config.max_transfer_uri_bytes = 128u;
        config.max_transfer_connect_timeout_us = 5000000u;
        config.max_transfer_duration_us = 10000000u;
        const vxml_quickjs_fia_limits limits = engine_limits();
        static const struct { const char *source; int64_t expected; size_t opens; } cases[] = {
            {VXML_BEGIN "<form><transfer name='call' dest='tel:+15551212' bridge='true'>"
                "<filled><script>other += 2;</script><throw event='done'/></filled>"
                "<catch event='done'><exit expr='other'/></catch>"
                "</transfer><catch event='done'><exit expr='98'/></catch></form>" VXML_END, 7, 0u},
            {VXML_BEGIN "<form><transfer name='call' dest='tel:+15551212' bridge='true'>"
                "<filled><script>other = 99;</script><script src='missing.js'/></filled>"
                "<catch event='error.badfetch'><exit expr='other'/></catch>"
                "</transfer><catch event='error.badfetch'><exit expr='98'/></catch></form>" VXML_END, 5, 1u}};
        for (size_t i = 0u; i < sizeof(cases) / sizeof(cases[0]); ++i) {
            const char *source = cases[i].source;
            const size_t prior_opens = script.opens;
            collect = (collect_probe){0};
            check_equal(vxml_compile_cmeta_backend(source, strlen(source), NULL, &config,
                &vxml_quickjs_fia_backend, &limits, &program, NULL), VXML_OK);
            check_equal(vxml_session_init_quickjs_fia(&session, &program, &options, &scripts), VXML_OK);
            bind_script_document(&session, &store, "https://voice.example/app/current.vxml");
            check_equal(vxml_session_start(&session), VXML_OK);
            bool progressed = false;
            check_equal(vxml_session_cmeta_run_ready(&session, &progressed), VXML_OK);
            const vxml_cmeta_transfer_completion_v1 result = {
                .abi_version = VXML_CMETA_TRANSFER_COMPLETION_ABI_V1, .struct_size = sizeof(result),
                .generation = collect.generation, .kind = VXML_CMETA_TRANSFER_COMPLETION_RESULT,
                .result = VXML_CMETA_TRANSFER_RESULT_BUSY};
            check_equal(vxml_session_cmeta_transfer_try_complete(&session, &result), VXML_CMETA_TRANSFER_INGRESS_ACCEPTED);
            check_equal(vxml_session_cmeta_run_ready(&session, &progressed), VXML_OK);
            check_equal(exit_value(&session).data.sint, cases[i].expected);
            check_equal(script.opens - prior_opens, cases[i].opens);
            check_equal(collect.quiesces, (size_t)1u);
            check_equal(collect.cancels, (size_t)0u);
            vxml_session_destroy(&session);
            vxml_program_destroy(&program);
        }
    }
    it("preserves subdialog data on filled throw and rolls it back on script failure") {
        script.status = VXML_SCRIPT_RESOURCE_PROVIDER_ERROR;
        const fia_child_root initial = {{0}, 5};
        static const vxml_cmeta_name_view undefined[] = {{"child", 5u}};
        options.initial_root = &initial;
        options.initially_undefined = undefined;
        options.initially_undefined_count = 1u;
        options.subdialog = &subdialog_adapter;
        options.subdialog_user = &collect;
        options.max_subdialog_snapshot_bytes = 512u;
        options.max_subdialog_completion_entries = 2u;
        options.max_subdialog_completion_bytes = 512u;
        vxml_cmeta_compile_options_v1 config = compile_options();
        config.root = child_descriptor();
        config.max_subdialogs = 2u;
        config.max_subdialog_uri_bytes = 128u;
        const vxml_quickjs_fia_limits limits = engine_limits();
        static const struct { const char *source; int64_t expected; size_t opens; } cases[] = {
            {VXML_BEGIN "<form><subdialog name='child' src='child.vxml'>"
                "<filled><throw event='done'/></filled>"
                "<catch event='done'><exit expr='dialog.child.value'/></catch></subdialog>"
                "<catch event='done'><exit expr='99'/></catch></form>" VXML_END, 41, 0u},
            {VXML_BEGIN "<form><subdialog name='child' src='child.vxml'>"
                "<filled><script>if (dialog.child !== application.child) throw new Error();"
                "other = dialog.child.value;</script><script src='missing.js'/></filled>"
                "<catch event='error.badfetch'><script>other += dialog.child === undefined ? 1 : 90;</script>"
                "<exit expr='other'/></catch></subdialog>"
                "<catch event='error.badfetch'><exit expr='99'/></catch></form>" VXML_END, 6, 1u}};
        for (size_t i = 0u; i < sizeof(cases) / sizeof(cases[0]); ++i) {
            const char *source = cases[i].source;
            const size_t prior_opens = script.opens;
            collect = (collect_probe){0};
            check_equal(vxml_compile_cmeta_backend(source, strlen(source), NULL, &config,
                &vxml_quickjs_fia_backend, &limits, &program, NULL), VXML_OK);
            check_equal(vxml_session_init_quickjs_fia(&session, &program, &options, &scripts), VXML_OK);
            bind_script_document(&session, &store, "https://voice.example/app/current.vxml");
            check_equal(vxml_session_start(&session), VXML_OK);
            bool progressed = false;
            check_equal(vxml_session_cmeta_run_ready(&session, &progressed), VXML_OK);
            const vxml_cmeta_subdialog_result_entry_v1 entry = {
                .name = {"value", 5u}, .value = {.kind = VXML_CMETA_VALUE_SINT, .data.sint = 41}};
            const vxml_cmeta_subdialog_completion_v1 result = {
                .abi_version = VXML_CMETA_SUBDIALOG_COMPLETION_ABI_V1, .struct_size = sizeof(result),
                .generation = collect.generation, .kind = VXML_CMETA_SUBDIALOG_RETURN_DATA,
                .entries = &entry, .entry_count = 1u};
            check_equal(vxml_session_cmeta_subdialog_try_complete(&session, &result), VXML_CMETA_SUBDIALOG_INGRESS_ACCEPTED);
            check_equal(vxml_session_cmeta_run_ready(&session, &progressed), VXML_OK);
            check_true(progressed);
            check_equal(exit_value(&session).data.sint, cases[i].expected);
            check_equal(script.opens - prior_opens, cases[i].opens);
            check_equal(collect.cancels, (size_t)0u);
            vxml_session_destroy(&session);
            vxml_program_destroy(&program);
        }
    }
    it("keeps an unadmitted runtime Event terminal with the original failure status") {
        script.status = VXML_SCRIPT_RESOURCE_ALLOCATION_FAILED;
        options.max_event_name_bytes = 8u;
        check_equal(compile(VXML_BEGIN "<form><block><script src='missing.js'/></block>"
            "<catch event='custom'><exit expr='99'/></catch></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_quickjs_fia(&session, &program, &options, &scripts), VXML_OK);
        bind_script_document(&session, &store, "https://voice.example/app/current.vxml");
        check_equal(vxml_session_start(&session), VXML_ALLOCATION_FAILED);
        check_equal(vxml_session_get_state(&session), VXML_SESSION_FAILED);
        check_equal(script.opens, (size_t)1u);
    }
    it("executes document form block and conditional external scripts in source order") {
        check_equal(compile(VXML_BEGIN "<script src='step.js'/><form><script src='step.js'/>"
            "<block><script>other *= 2;</script><script src='step.js' charset='uTf-8'/>"
            "<if cond='other === 15'><script src='step.js'/></if><exit expr='other'/>"
            "</block></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_quickjs_fia(&session, &program, &options, &scripts), VXML_OK);
        bind_script_document(&session, &store, "https://voice.example/app/current.vxml");
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(exit_value(&session).data.sint, (int64_t)16);
        check_equal(script.opens, (size_t)4u);
        check_equal(script.closes, (size_t)4u);
        check_equal(script.uri, "https://voice.example/app/step.js");
    }
    it("shares dynamic URI effects with external source and later inline actions") {
        script_body(&script, "value = other ** 2;");
        check_equal(compile(VXML_BEGIN "<form><block>"
            "<script srcexpr='(++other, `../scripts/${other}.js`)'/>"
            "<script>other = value + 1;</script><exit expr='other'/></block></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_quickjs_fia(&session, &program, &options, &scripts), VXML_OK);
        bind_script_document(&session, &store, "https://voice.example/app/dialog/current.vxml");
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(exit_value(&session).data.sint, (int64_t)37);
        check_equal(script.uri, "https://voice.example/app/scripts/6.js");
        check_equal(script.closes, (size_t)1u);
    }
    it("decodes reference entities once and accepts an empty external source") {
        script.source = NULL;
        script.source_size = 0u;
        check_equal(compile(VXML_BEGIN "<form><block>"
            "<script src='empty.js?a=1&amp;b=2' charset='UTF&#45;8'/><exit expr='value'/>"
            "</block></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_quickjs_fia(&session, &program, &options, &scripts), VXML_OK);
        bind_script_document(&session, &store, "https://voice.example/app/current.vxml");
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(exit_value(&session).data.sint, (int64_t)3);
        check_equal(script.uri, "https://voice.example/app/empty.js?a=1&b=2");
        check_equal(script.closes, (size_t)1u);
    }
    it("copies adapter and limits while borrowing the provider user through close") {
        vxml_script_resource_adapter_v1 adapter = script_adapter;
        scripts.resources = &adapter;
        scripts.max_source_bytes = 40u;
        check_equal(compile(VXML_BEGIN "<form><block><script src='step.js'/><exit expr='value'/>"
            "</block></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_quickjs_fia(&session, &program, &options, &scripts), VXML_OK);
        adapter = (vxml_script_resource_adapter_v1){0};
        scripts = (vxml_quickjs_fia_scripts){0};
        script_body(&script, "value = 17;");
        bind_script_document(&session, &store, "https://voice.example/app/current.vxml");
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(exit_value(&session).data.sint, (int64_t)17);
        check_equal(script.max_bytes, (size_t)40u);
    }
    it("keeps resources and document bases independent for Sessions sharing a Program") {
        check_equal(compile(VXML_BEGIN "<form><block><script src='step.js'/><exit expr='value'/>"
            "</block></form>" VXML_END, &program), VXML_OK);
        script_body(&script, "value = 11;");
        script_body(&second, "value = 22;");
        check_equal(vxml_session_init_quickjs_fia(&session, &program, &options, &scripts), VXML_OK);
        scripts.user = &second;
        check_equal(vxml_session_init_quickjs_fia(&peer, &program, &options, &scripts), VXML_OK);
        bind_script_document(&session, &store, "https://voice.example/one/current.vxml");
        bind_script_document(&peer, &store, "https://voice.example/two/current.vxml");
        check_equal(vxml_session_start(&peer), VXML_OK);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(exit_value(&session).data.sint, (int64_t)11);
        check_equal(exit_value(&peer).data.sint, (int64_t)22);
        check_equal(script.uri, "https://voice.example/one/step.js");
        check_equal(second.uri, "https://voice.example/two/step.js");
    }
    it("owns the bound URI and keeps a valid binding when a replacement is rejected") {
        char uri[] = "https://voice.example/app/current.vxml";
        check_equal(compile(VXML_BEGIN "<form><block><script src='step.js'/><exit/>"
            "</block></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_quickjs_fia(&session, &program, &options, &scripts), VXML_OK);
        bind_script_document(&session, &store, uri);
        memset(uri, 'x', strlen(uri));
        check_equal(vxml_session_bind_document(&session, &store, "", 0u), VXML_INVALID_ARGUMENT);
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(script.uri, "https://voice.example/app/step.js");
        check_equal(vxml_session_bind_document(&session, &store, "next", 4u), VXML_INVALID_STATE);
        check_equal(vxml_session_close(&session), VXML_OK);
        check_null(((vxml_session_impl *)session.impl)->document_context.uri);
        check_equal(vxml_session_close(&session), VXML_OK);
    }
    it("fails missing provider or document binding before resource admission") {
        check_equal(compile(VXML_BEGIN "<form><block><script src='step.js'/><exit/>"
            "</block></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_quickjs_fia(&session, &program, &options, NULL), VXML_OK);
        bind_script_document(&session, &store, "https://voice.example/app/current.vxml");
        check_equal(vxml_session_start(&session), VXML_INVALID_CONTRACT);
        check_equal(vxml_session_init_quickjs_fia(&peer, &program, &options, &scripts), VXML_OK);
        check_equal(vxml_session_start(&peer), VXML_INVALID_CONTRACT);
        check_equal(script.opens, (size_t)0u);
    }
    it("rejects invalid dynamic targets and rolls back their writes before provider admission") {
        static const char *sources[] = {
            VXML_BEGIN "<form><block><script srcexpr=\"(++other, 4)\"/><exit/></block></form>" VXML_END,
            VXML_BEGIN "<form><block><script srcexpr=\"(++other, '')\"/><exit/></block></form>" VXML_END,
            VXML_BEGIN "<form><block><script srcexpr=\"(++other, 'a\\0b')\"/><exit/></block></form>" VXML_END,
            VXML_BEGIN "<form><block><script srcexpr=\"(++other, 'step.js#part')\"/><exit/></block></form>" VXML_END};
        for (size_t i = 0u; i < sizeof(sources) / sizeof(sources[0]); ++i) {
            check_equal(compile(sources[i], &program), VXML_OK);
            check_equal(vxml_session_init_quickjs_fia(&session, &program, &options, &scripts), VXML_OK);
            bind_script_document(&session, &store, "https://voice.example/app/current.vxml");
            check_equal(vxml_session_start(&session), VXML_SEMANTIC_ERROR);
            check_equal(committed(&session)->other, 5);
            check_equal(script.opens, (size_t)0u);
            vxml_session_destroy(&session);
            vxml_program_destroy(&program);
        }
    }
    it("enforces the source bound exactly and closes the rejected source lease") {
        script_body(&script, "value = 11;");
        scripts.max_source_bytes = script.source_size;
        check_equal(compile(VXML_BEGIN "<form><block><script src='step.js'/><exit expr='value'/>"
            "</block></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_quickjs_fia(&session, &program, &options, &scripts), VXML_OK);
        bind_script_document(&session, &store, "https://voice.example/app/current.vxml");
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(exit_value(&session).data.sint, (int64_t)11);
        --scripts.max_source_bytes;
        check_equal(vxml_session_init_quickjs_fia(&peer, &program, &options, &scripts), VXML_OK);
        bind_script_document(&peer, &store, "https://voice.example/app/current.vxml");
        check_equal(vxml_session_start(&peer), VXML_LIMIT_EXCEEDED);
        check_equal(committed(&peer)->value, 3);
        check_equal(script.opens, (size_t)2u);
        check_equal(script.closes, (size_t)2u);
    }
    it("enforces URI bounds before provider admission") {
        scripts.max_uri_bytes = 8u;
        check_equal(compile(VXML_BEGIN "<form><block><script src='step.js'/><exit/>"
            "</block></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_quickjs_fia(&session, &program, &options, &scripts), VXML_OK);
        bind_script_document(&session, &store, "https://voice.example/app/current.vxml");
        check_equal(vxml_session_start(&session), VXML_LIMIT_EXCEEDED);
        check_equal(script.opens, (size_t)0u);
    }
    it("rolls back URI and earlier action effects on source syntax execution and typed export failures") {
        static const char *bodies[] = {"const = ;", "value = 99; throw new Error();", "value = 99; other = 'wrong type';"};
        check_equal(compile(VXML_BEGIN "<form><block><assign name='value' expr='44'/>"
            "<script srcexpr=\"(++other, 'step.js')\"/><exit/>"
            "</block></form>" VXML_END, &program), VXML_OK);
        for (size_t i = 0u; i < sizeof(bodies) / sizeof(bodies[0]); ++i) {
            script_body(&script, bodies[i]);
            check_equal(vxml_session_init_quickjs_fia(&session, &program, &options, &scripts), VXML_OK);
            bind_script_document(&session, &store, "https://voice.example/app/current.vxml");
            check_equal(vxml_session_start(&session), VXML_SEMANTIC_ERROR);
            check_equal(committed(&session)->value, 3);
            check_equal(committed(&session)->other, 5);
            check_equal(script.closes, i + 1u);
            vxml_session_destroy(&session);
        }
    }
    it("closes invalid source bytes without publishing dynamic URI effects") {
        static const char body[] = "value=9;\0other=8;";
        script.source = body;
        script.source_size = sizeof(body) - 1u;
        check_equal(compile(VXML_BEGIN "<form><block><script srcexpr=\"(++other, 'step.js')\"/>"
            "<exit/></block></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_quickjs_fia(&session, &program, &options, &scripts), VXML_OK);
        bind_script_document(&session, &store, "https://voice.example/app/current.vxml");
        check_equal(vxml_session_start(&session), VXML_SEMANTIC_ERROR);
        check_equal(committed(&session)->other, 5);
        check_equal(script.closes, (size_t)1u);
    }
    it("closes a partial failure lease exactly once and rolls back the entire action range") {
        script.status = VXML_SCRIPT_RESOURCE_PROVIDER_ERROR;
        script.partial = true;
        check_equal(compile(VXML_BEGIN "<form><block><assign name='value' expr='44'/>"
            "<script srcexpr=\"(++other, 'step.js')\"/><exit/>"
            "</block></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_quickjs_fia(&session, &program, &options, &scripts), VXML_OK);
        bind_script_document(&session, &store, "https://voice.example/app/current.vxml");
        check_equal(vxml_session_start(&session), VXML_SEMANTIC_ERROR);
        check_equal(committed(&session)->value, 3);
        check_equal(committed(&session)->other, 5);
        check_equal(script.opens, (size_t)1u);
        check_equal(script.closes, (size_t)1u);
    }
    it("interrupts external source execution and closes its lease before Session destruction") {
        script_body(&script, "value = 99; while (true) {}");
        check_equal(compile(VXML_BEGIN "<form><block><script src='step.js'/><exit/>"
            "</block></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_quickjs_fia(&session, &program, &options, &scripts), VXML_OK);
        bind_script_document(&session, &store, "https://voice.example/app/current.vxml");
        check_equal(vxml_session_start(&session), VXML_LIMIT_EXCEEDED);
        check_equal(committed(&session)->value, 3);
        check_equal(script.closes, (size_t)1u);
    }
    it("rolls back typed writes on external script heap exhaustion and closes its lease") {
        const char *source = VXML_BEGIN "<form><block><script src='heap.js'/><exit/>"
            "</block></form>" VXML_END;
        vxml_cmeta_compile_options_v1 config = compile_options();
        vxml_quickjs_fia_limits limits = engine_limits();
        limits.engine.max_eval_milliseconds = 5000u;
        script_body(&script, "value = 99; let large = 'x'.repeat(64 * 1024 * 1024);");
        check_equal(vxml_compile_cmeta_backend(source, strlen(source), NULL, &config,
            &vxml_quickjs_fia_backend, &limits, &program, NULL), VXML_OK);
        check_equal(vxml_session_init_quickjs_fia(&session, &program, &options, &scripts), VXML_OK);
        bind_script_document(&session, &store, "https://voice.example/app/current.vxml");
        check_equal(vxml_session_start(&session), VXML_SEMANTIC_ERROR);
        check_equal(committed(&session)->value, 3);
        check_equal(script.closes, (size_t)1u);
    }
    it("rolls back owning string exports when an action after external source fails") {
        const char *source = VXML_BEGIN "<form><block><script src='owning.js'/>"
            "<script>throw new Error();</script><exit/></block></form>" VXML_END;
        vxml_cmeta_compile_options_v1 config = compile_options();
        const vxml_quickjs_fia_limits limits = engine_limits();
        config.root = owned_descriptor();
        check_equal(vxml_compile_cmeta_backend(source, strlen(source), NULL, &config,
            &vxml_quickjs_fia_backend, &limits, &program, NULL), VXML_OK);
        fia_owned_root initial = {3, tstr_dup("original")};
        check_not_null(initial.text);
        options.initial_root = &initial;
        const vxml_status status = vxml_session_init_quickjs_fia(&session, &program, &options, &scripts);
        tstr_free(initial.text);
        check_equal(status, VXML_OK);
        script_body(&script, "text += ':external'; value = 11;");
        bind_script_document(&session, &store, "https://voice.example/app/current.vxml");
        check_equal(vxml_session_start(&session), VXML_SEMANTIC_ERROR);
        const vxml_cmeta_session_data *state = ((vxml_session_impl *)session.impl)->profile_data;
        check_equal(((const fia_owned_root *)state->committed_root.storage)->text, "original");
        check_equal(((const fia_owned_root *)state->committed_root.storage)->value, 3);
        check_equal(script.closes, (size_t)1u);
    }
    it("rejects incomplete provider configuration without publishing a Session") {
        check_equal(compile(VXML_BEGIN "<form><block><script src='step.js'/><exit/>"
            "</block></form>" VXML_END, &program), VXML_OK);
        vxml_script_resource_adapter_v1 adapter = script_adapter;
        scripts.resources = &adapter;
        adapter.close = NULL;
        check_equal(vxml_session_init_quickjs_fia(&session, &program, &options, &scripts), VXML_INVALID_CONTRACT);
        check_null(session.impl);
        adapter = script_adapter;
        adapter.struct_size = sizeof(adapter) + 1u;
        check_equal(vxml_session_init_quickjs_fia(&session, &program, &options, &scripts), VXML_INVALID_CONTRACT);
        check_null(session.impl);
        adapter = script_adapter;
        scripts.max_uri_bytes = SIZE_MAX;
        check_equal(vxml_session_init_quickjs_fia(&session, &program, &options, &scripts), VXML_INVALID_CONTRACT);
        check_null(session.impl);
        check_equal(script.opens, (size_t)0u);
    }
    it("executes external scripts in a scoped catch") {
        attach_media(&options, &prompt, &collect);
        check_equal(compile(VXML_BEGIN "<form><field name='value'>"
            "<grammar type='application/srgs+xml' src='digits'/></field>"
            "<catch event='custom'><script src='step.js'/><exit expr='other'/></catch>"
            "</form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_quickjs_fia(&session, &program, &options, &scripts), VXML_OK);
        bind_script_document(&session, &store, "https://voice.example/app/current.vxml");
        check_equal(vxml_session_start(&session), VXML_OK);
        check_equal(vxml_session_cmeta_raise(&session, "custom", 6u), VXML_OK);
        check_equal(exit_value(&session).data.sint, (int64_t)6);
        check_equal(script.closes, (size_t)1u);
    }
    it("executes an external filled script after a delayed collect completion") {
        attach_media(&options, &prompt, &collect);
        script_body(&script, "value = value ** 2;");
        check_equal(compile(VXML_BEGIN "<form><field name='value'>"
            "<grammar type='application/srgs+xml' src='digits'/>"
            "<filled><script src='step.js'/><exit expr='value'/></filled>"
            "</field></form>" VXML_END, &program), VXML_OK);
        check_equal(vxml_session_init_quickjs_fia(&session, &program, &options, &scripts), VXML_OK);
        bind_script_document(&session, &store, "https://voice.example/app/current.vxml");
        check_equal(vxml_session_start(&session), VXML_OK);
        bool progressed = false;
        check_equal(vxml_session_cmeta_run_ready(&session, &progressed), VXML_OK);
        check_true(progressed);
        check_equal(script.opens, (size_t)0u);
        check_equal(vxml_session_cmeta_run_ready(&session, &progressed), VXML_OK);
        check_false(progressed);
        const int recognized = 7;
        vxml_cmeta_collect_result_slot_v1 completion_slot = {
            .name = {"value", sizeof("value") - 1u},
            .data = &cmeta_data_int,
            .value = &recognized
        };
        const vxml_cmeta_collect_completion_v3 completion = {
            .abi_version = VXML_CMETA_COLLECT_COMPLETION_ABI_V3, .struct_size = sizeof(completion),
            .generation = collect.generation,
            .slots = &completion_slot, .slot_count = 1u};
        check_equal(vxml_session_cmeta_collect_try_complete(&session, &completion), VXML_CMETA_COLLECT_INGRESS_ACCEPTED);
        check_equal(vxml_session_cmeta_run_ready(&session, &progressed), VXML_OK);
        check_true(progressed);
        check_equal(exit_value(&session).data.sint, (int64_t)49);
        check_equal(script.closes, (size_t)1u);
    }
}
