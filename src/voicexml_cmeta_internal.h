#ifndef TURBO_VOICEXML_CMETA_INTERNAL_H
#define TURBO_VOICEXML_CMETA_INTERNAL_H

#include "cmeta_location.h"
#include "voicexml_cmeta_backend.h"
#include "voicexml_internal.h"

#include <data_bind_native.h>
#include <stdatomic.h>

#define VXML_CMETA_NO_INDEX ((size_t)-1)

typedef enum vxml_cmeta_scope_kind {
    VXML_CMETA_SCOPE_DOCUMENT = 0,
    VXML_CMETA_SCOPE_FORM,
    VXML_CMETA_SCOPE_BLOCK
} vxml_cmeta_scope_kind;

typedef enum vxml_cmeta_action_kind {
    VXML_CMETA_ACTION_VAR = 0,
    VXML_CMETA_ACTION_ASSIGN,
    VXML_CMETA_ACTION_CLEAR,
    VXML_CMETA_ACTION_IF,
    VXML_CMETA_ACTION_EXIT,
    VXML_CMETA_ACTION_RETURN,
    VXML_CMETA_ACTION_DISCONNECT,
    VXML_CMETA_ACTION_THROW,
    VXML_CMETA_ACTION_RETHROW,
    VXML_CMETA_ACTION_REPROMPT,
    VXML_CMETA_ACTION_GOTO,
    VXML_CMETA_ACTION_SUBMIT,
    VXML_CMETA_ACTION_DATA,
    VXML_CMETA_ACTION_SCRIPT
} vxml_cmeta_action_kind;

typedef struct vxml_cmeta_scope_row {
    vxml_cmeta_scope_kind kind;
    size_t owner;
    cmeta_scope_schema schema;
} vxml_cmeta_scope_row;

typedef enum vxml_cmeta_form_item_kind {
    VXML_CMETA_FORM_ITEM_FIELD = 1,
    VXML_CMETA_FORM_ITEM_INITIAL,
    VXML_CMETA_FORM_ITEM_SUBDIALOG,
    VXML_CMETA_FORM_ITEM_RECORD,
    VXML_CMETA_FORM_ITEM_TRANSFER,
    VXML_CMETA_FORM_ITEM_BLOCK
} vxml_cmeta_form_item_kind;

typedef struct vxml_cmeta_form_item_row {
    vxml_cmeta_form_item_kind kind;
    size_t index;
} vxml_cmeta_form_item_row;

typedef struct vxml_cmeta_initial_row {
    size_t form;
    size_t form_item_slot;
    const char *name;
    size_t name_size;
    size_t initial_expression;
    size_t condition;
    size_t first_prompt;
    size_t prompt_count;
} vxml_cmeta_initial_row;

typedef struct vxml_cmeta_subdialog_row {
    size_t form;
    size_t root_field;
    size_t field_offset;
    const cmeta_data_desc *result_data;
    const char *name;
    size_t name_size;
    const char *src;
    size_t src_size;
    size_t condition;
    size_t first_param;
    size_t param_count;
    size_t filled;
} vxml_cmeta_subdialog_row;

typedef struct vxml_cmeta_subdialog_param_row {
    size_t subdialog;
    const char *name;
    size_t name_size;
    vxml_cmeta_subdialog_param_source source;
    size_t expression;
    const char *literal;
    size_t literal_size;
} vxml_cmeta_subdialog_param_row;

typedef struct vxml_cmeta_record_row {
    size_t form;
    size_t form_item_slot;
    const char *name;
    size_t name_size;
    size_t condition;

    bool modal;
    bool beep;
    bool dtmf_term;

    bool has_maxtime;
    uint64_t maxtime_us;
    uint64_t max_duration_us;

    bool has_final_silence;
    uint64_t final_silence_us;
    uint64_t max_final_silence_us;

    const char *media_type;
    size_t media_type_size;
    size_t max_media_type_bytes;
    uint64_t required_capabilities;
    size_t filled;
} vxml_cmeta_record_row;

typedef struct vxml_cmeta_transfer_row {
    size_t form;
    size_t form_item_slot;
    size_t result_slot;
    const char *name;
    size_t name_size;
    const char *destination;
    size_t destination_size;
    size_t condition;
    vxml_cmeta_transfer_mode mode;
    bool has_connect_timeout;
    uint64_t connect_timeout_us;
    uint64_t max_connect_timeout_us;
    bool has_maxtime;
    uint64_t maxtime_us;
    uint64_t max_duration_us;
    const char *transfer_audio;
    size_t transfer_audio_size;
    uint64_t required_capabilities;
    size_t filled;
} vxml_cmeta_transfer_row;

extern const cmeta_data_desc vxml_cmeta_transfer_result_data;
bool vxml_cmeta_transfer_result_name(
    vxml_cmeta_transfer_result result,
    vxml_cmeta_name_view *out);

typedef struct vxml_cmeta_fetchaudio_policy {
    const char *uri;
    size_t uri_size;
    bool has_delay;
    uint64_t delay_us;
    bool has_minimum;
    uint64_t minimum_us;
} vxml_cmeta_fetchaudio_policy;

typedef struct vxml_cmeta_data_fetch_policy {
    vxml_cmeta_fetchaudio_policy fetchaudio;
    bool has_timeout;
    uint64_t timeout_us;
    vxml_cmeta_data_fetch_hint fetch_hint;
    bool has_max_age;
    uint64_t max_age_seconds;
    bool has_max_stale;
    uint64_t max_stale_seconds;
} vxml_cmeta_data_fetch_policy;

typedef struct vxml_cmeta_form_row {
    size_t scope;
    size_t first_declaration;
    size_t declaration_count;
    size_t first_data;
    size_t data_count;
    size_t first_initializer;
    size_t initializer_count;
    size_t first_field;
    size_t field_count;
    size_t first_initial;
    size_t initial_count;
    size_t first_subdialog;
    size_t subdialog_count;
    size_t first_record;
    size_t record_count;
    size_t first_transfer;
    size_t transfer_count;
    size_t first_item;
    size_t item_count;
    size_t first_filled;
    size_t filled_count;
    size_t first_block;
    size_t block_count;
    size_t menu;
    const char *grammar_type;
    size_t grammar_type_size;
    const char *grammar_src;
    size_t grammar_src_size;
    size_t grammar_expression;
    uint64_t grammar_required_capabilities;

    vxml_cmeta_fetchaudio_policy fetchaudio;
    vxml_cmeta_data_fetch_policy data_fetch;

    /* VoiceXML 2.1 form-scoped recorded-utterance policy. */
    bool record_utterance;
    const char *recording_media_type;
    size_t recording_media_type_size;
    size_t max_recording_media_type_bytes;
    uint64_t max_recording_duration_us;
} vxml_cmeta_form_row;

typedef enum vxml_cmeta_prompt_owner_kind {
    VXML_CMETA_PROMPT_OWNER_FIELD = 0,
    VXML_CMETA_PROMPT_OWNER_INITIAL,
    VXML_CMETA_PROMPT_OWNER_MENU
} vxml_cmeta_prompt_owner_kind;

typedef struct vxml_cmeta_prompt_mark_expr_row {
    size_t segment_index;
    size_t expression;
} vxml_cmeta_prompt_mark_expr_row;

typedef struct vxml_cmeta_prompt_foreach_row {
    size_t prompt;
    size_t parent_foreach;
    size_t depth;
    size_t collection_location;
    size_t scope;
    size_t item_slot;
    size_t first_segment;
    size_t segment_count;
    size_t first_fallback;
    size_t fallback_count;
    size_t dynamic_mark_count;
    const cmeta_data_desc *element;
} vxml_cmeta_prompt_foreach_row;

typedef struct vxml_cmeta_prompt_row {
    vxml_cmeta_prompt_owner_kind owner_kind;
    size_t owner;
    const char *text;
    size_t text_size;
    vxml_cmeta_prompt_media_segment_kind media_kind;
    const char *media_payload;
    size_t media_payload_size;
    size_t first_segment;
    size_t segment_count;
    size_t first_fallback;
    size_t fallback_count;
    size_t dynamic_mark_count;
    size_t first_foreach;
    size_t foreach_count;
    uint64_t required_capabilities;
    bool bargein;
    vxml_cmeta_prompt_bargein_type bargein_type;
    bool has_timeout;
    uint64_t timeout_us;
    unsigned count;
    size_t condition;
} vxml_cmeta_prompt_row;

typedef enum vxml_cmeta_menu_choice_target_kind {
    VXML_CMETA_MENU_CHOICE_EVENT = 1,
    VXML_CMETA_MENU_CHOICE_NEXT
} vxml_cmeta_menu_choice_target_kind;

typedef struct vxml_cmeta_menu_choice_target_row {
    vxml_cmeta_menu_choice_target_kind kind;
    const char *target;
    size_t target_size;
    size_t grammar_expression;
} vxml_cmeta_menu_choice_target_row;

typedef struct vxml_cmeta_menu_row {
    size_t form;
    size_t first_prompt;
    size_t prompt_count;
    size_t first_choice;
    size_t choice_count;
    size_t first_speech_policy;
    size_t speech_policy_count;
    size_t first_grammar;
    size_t grammar_count;
    size_t dynamic_grammar_count;
} vxml_cmeta_menu_row;

typedef struct vxml_cmeta_field_row {
    size_t form;
    size_t root_field;
    size_t field_offset;
    const cmeta_data_desc *field_data;
    const char *name;
    size_t name_size;
    size_t condition;
    const char *grammar_type;
    size_t grammar_type_size;
    const char *grammar_src;
    size_t grammar_src_size;
    size_t grammar_expression;
    uint64_t required_capabilities;
    size_t first_prompt;
    size_t prompt_count;
    size_t filled;
} vxml_cmeta_field_row;

typedef enum vxml_cmeta_filled_mode {
    VXML_CMETA_FILLED_FIELD = 0,
    VXML_CMETA_FILLED_ALL,
    VXML_CMETA_FILLED_ANY
} vxml_cmeta_filled_mode;

typedef struct vxml_cmeta_filled_row {
    size_t form;
    size_t field;
    vxml_cmeta_filled_mode mode;
    size_t first_target;
    size_t target_count;
    size_t first_transfer_target;
    size_t transfer_target_count;
    size_t first_action;
    size_t action_end;
} vxml_cmeta_filled_row;

typedef struct vxml_cmeta_block_row {
    size_t form;
    size_t scope;
    size_t form_item_slot;
    const char *name;
    size_t name_size;
    size_t initial_expression;
    size_t condition;
    size_t first_action;
    size_t action_end;
} vxml_cmeta_block_row;

typedef struct vxml_cmeta_declaration_row {
    size_t scope;
    size_t slot;
    const char *name;
    size_t name_size;
    size_t expression;
    xml_location location;
} vxml_cmeta_declaration_row;

typedef enum vxml_cmeta_initializer_kind {
    VXML_CMETA_INITIALIZER_DECLARATION = 0,
    VXML_CMETA_INITIALIZER_DATA,
    VXML_CMETA_INITIALIZER_SCRIPT
} vxml_cmeta_initializer_kind;

typedef struct vxml_cmeta_initializer_row {
    vxml_cmeta_initializer_kind kind;
    size_t index;
} vxml_cmeta_initializer_row;

typedef enum vxml_cmeta_expression_source_kind {
    VXML_CMETA_EXPRESSION_GENERIC = 0,
    VXML_CMETA_EXPRESSION_LASTRESULT_RECORDING_SIZE,
    VXML_CMETA_EXPRESSION_LASTRESULT_RECORDING_DURATION,
    VXML_CMETA_EXPRESSION_FIELD_RECORDING_SIZE,
    VXML_CMETA_EXPRESSION_FIELD_RECORDING_DURATION,
    VXML_CMETA_EXPRESSION_LASTRESULT_MARK_NAME,
    VXML_CMETA_EXPRESSION_LASTRESULT_MARK_TIME,
    VXML_CMETA_EXPRESSION_FIELD_MARK_NAME,
    VXML_CMETA_EXPRESSION_FIELD_MARK_TIME
} vxml_cmeta_expression_source_kind;

typedef struct vxml_cmeta_expression_row {
    vxml_cmeta_expr_program program;
    void *backend_program;
    xml_location location;
    vxml_cmeta_expression_source_kind source_kind;
    vxml_cmeta_value_kind value_kind;
    size_t source_field;
} vxml_cmeta_expression_row;

typedef struct vxml_cmeta_location_candidate_row {
    size_t scope;
    size_t root_field;
    const cmeta_scope_schema *schema;
    cmeta_location location;
} vxml_cmeta_location_candidate_row;

typedef struct vxml_cmeta_location_row {
    const char *name;
    size_t name_size;
    const cmeta_data_desc *value;
    size_t first_candidate;
    size_t candidate_count;
    bool collection;
    xml_location location;
} vxml_cmeta_location_row;

typedef struct vxml_cmeta_branch_row {
    size_t condition;
    size_t first_action;
    size_t action_end;
    xml_location location;
} vxml_cmeta_branch_row;

typedef enum vxml_cmeta_event_scope_kind {
    VXML_CMETA_EVENT_DOCUMENT = 0,
    VXML_CMETA_EVENT_FORM,
    VXML_CMETA_EVENT_FIELD,
    VXML_CMETA_EVENT_INITIAL,
    VXML_CMETA_EVENT_SUBDIALOG,
    VXML_CMETA_EVENT_RECORD,
    VXML_CMETA_EVENT_TRANSFER,
    VXML_CMETA_EVENT_BLOCK
} vxml_cmeta_event_scope_kind;

typedef struct cmeta_event_origin {
    vxml_cmeta_event_scope_kind kind;
    size_t owner;
} cmeta_event_origin;

typedef struct vxml_cmeta_event_handler_row {
    vxml_cmeta_event_scope_kind scope_kind;
    size_t owner;
    const char *event;
    size_t event_size;
    unsigned count;
    size_t condition;
    size_t first_action;
    size_t action_end;
} vxml_cmeta_event_handler_row;

typedef struct vxml_cmeta_event_counter {
    vxml_cmeta_event_scope_kind scope_kind;
    size_t owner;
    char *event;
    size_t event_size;
    unsigned count;
    unsigned dispatch_count;
    bool clear_pending;
} vxml_cmeta_event_counter;

typedef enum vxml_cmeta_data_destination_kind {
    VXML_CMETA_DATA_DESTINATION_ROOT = 0,
    VXML_CMETA_DATA_DESTINATION_SCOPE
} vxml_cmeta_data_destination_kind;

typedef struct vxml_cmeta_external_data_row {
    const char *name;
    size_t name_size;

    const char *uri;
    size_t uri_size;
    size_t uri_expression;

    vxml_submit_method method;
    vxml_submit_enctype enctype;
    size_t first_location;
    size_t location_count;

    vxml_cmeta_data_destination_kind destination_kind;
    size_t field_index;
    size_t field_offset;
    size_t scope;
    size_t slot;
    const cmeta_data_desc *field_data;

    DataBindNativePlan *plan;
    size_t decode_workspace_bytes;
    size_t workspace_alignment;
    vxml_cmeta_data_fetch_policy fetch_policy;

} vxml_cmeta_external_data_row;

typedef struct vxml_cmeta_action_row {
    vxml_cmeta_action_kind kind;
    xml_location location;
    size_t next_action;
    size_t scope;
    size_t slot;
    size_t target;
    size_t expression;
    size_t first_location;
    size_t location_count;
    size_t first_branch;
    size_t branch_count;
    vxml_cmeta_exit_kind exit_kind;
    const char *event_name;
    size_t event_name_size;
    const char *navigation_uri;
    size_t navigation_uri_size;
    vxml_cmeta_fetchaudio_policy fetchaudio;
    vxml_submit_method submit_method;
    vxml_submit_enctype submit_enctype;
    bool submit_has_timeout;
    uint64_t submit_timeout_us;
    size_t submit_recording_count;
    size_t submit_part_count;
    size_t data_index;
    bool clear_all_form_items;
} vxml_cmeta_action_row;

static inline bool cmeta_namelist_next(
    xml_string_view list, size_t *cursor,
    xml_string_view *out_name) {
    size_t start;
    while (*cursor < list.size &&
           (list.data[*cursor] == ' ' || list.data[*cursor] == '\t' ||
            list.data[*cursor] == '\r' || list.data[*cursor] == '\n'))
        ++*cursor;
    if (*cursor == list.size) return false;
    start = *cursor;
    while (*cursor < list.size &&
           list.data[*cursor] != ' ' && list.data[*cursor] != '\t' &&
           list.data[*cursor] != '\r' && list.data[*cursor] != '\n')
        ++*cursor;
    out_name->data = list.data + start;
    out_name->size = *cursor - start;
    return true;
}

static inline xml_string_view cmeta_event_prefix(xml_string_view name) {
    while (name.size != 0u && name.data[name.size - 1u] == '.') --name.size;
    return name;
}

static inline bool vxml_cmeta_event_token_valid(
    const char *data, size_t size) {
    size_t index;
    bool component_start = true;
    if (data == NULL || size == 0u)
        return false;
    for (index = 0u; index < size; ++index) {
        const unsigned char value =
            (unsigned char)data[index];
        if (value == 0u || value == ' ' || value == '\t' ||
            value == '\r' || value == '\n')
            return false;
        if (value == '.') {
            if (component_start)
                return false;
            component_start = true;
            continue;
        }
        if (value < 0x80u) {
            const bool alpha =
                (value >= 'A' && value <= 'Z') ||
                (value >= 'a' && value <= 'z');
            const bool digit =
                value >= '0' && value <= '9';
            if (!(alpha || digit || value == '_' ||
                  (!component_start && value == '-')))
                return false;
        }
        component_start = false;
    }
    return !component_start;
}

typedef struct vxml_cmeta_program_data {
    const cmeta_data_desc *root;
    vxml_cmeta_expression_backend expression_backend;
    vxml_cmeta_fetchaudio_policy document_fetchaudio;
    vxml_cmeta_data_fetch_policy document_data_fetch;
    const cmeta_data_desc **semantic_data;
    size_t semantic_data_count;
    vxml_cmeta_scope_row *scopes;
    size_t scope_count;
    size_t document_scope;
    vxml_cmeta_form_row *forms;
    size_t form_count;
    vxml_cmeta_menu_row *menus;
    size_t menu_count;
    vxml_cmeta_menu_choice_v1 *menu_choices;
    vxml_cmeta_menu_choice_target_row *menu_choice_targets;
    size_t menu_choice_count;
    vxml_cmeta_menu_speech_policy_v1 *menu_speech_policies;
    size_t menu_speech_policy_count;
    vxml_cmeta_menu_grammar_ref_v1 *menu_grammars;
    size_t menu_grammar_count;
    vxml_cmeta_field_row *fields;
    size_t field_count;
    vxml_cmeta_initial_row *initials;
    size_t initial_count;
    vxml_cmeta_subdialog_row *subdialogs;
    size_t subdialog_count;
    vxml_cmeta_subdialog_param_row *subdialog_params;
    size_t subdialog_param_count;
    vxml_cmeta_record_row *records;
    size_t record_count;
    vxml_cmeta_transfer_row *transfers;
    size_t transfer_count;
    vxml_cmeta_form_item_row *form_items;
    size_t form_item_count;
    vxml_cmeta_prompt_row *prompts;
    size_t prompt_count;
    vxml_cmeta_prompt_media_segment_v1 *prompt_segments;
    size_t prompt_segment_count;
    vxml_cmeta_prompt_mark_expr_row *prompt_mark_exprs;
    size_t prompt_mark_expr_count;
    size_t max_dynamic_mark_name_bytes;
    vxml_cmeta_prompt_foreach_row *prompt_foreach;
    size_t prompt_foreach_count;
    size_t max_prompt_foreach_items;
    size_t max_prompt_foreach_snapshot_bytes;
    size_t max_prompt_expanded_segments;
    size_t max_prompt_foreach_depth;
    size_t max_prompt_foreach_element_alignment;
    vxml_cmeta_prompt_media_fallback_v1 *prompt_fallbacks;
    size_t prompt_fallback_count;
    vxml_cmeta_filled_row *filled;
    size_t filled_count;
    size_t *filled_root_fields;
    size_t filled_root_field_count;
    size_t *filled_transfer_targets;
    size_t filled_transfer_target_count;
    vxml_cmeta_event_handler_row *event_handlers;
    size_t event_handler_count;
    size_t max_dynamic_event_bytes;
    vxml_cmeta_block_row *blocks;
    size_t block_count;
    vxml_cmeta_declaration_row *declarations;
    size_t declaration_count;
    vxml_cmeta_initializer_row *initializers;
    size_t initializer_count;
    size_t first_document_initializer;
    size_t document_initializer_count;
    size_t first_document_declaration;
    size_t document_declaration_count;
    vxml_cmeta_external_data_row *external_data;
    size_t external_data_count;
    size_t first_document_data;
    size_t document_data_count;
    size_t max_data_uri_bytes;
    size_t max_data_namelist_fields;
    size_t max_data_request_value_bytes;
    size_t max_submit_fields;
    size_t max_submit_value_bytes;
    size_t max_submit_uri_bytes;
    size_t max_submit_recordings;
    size_t max_submit_parts;
    size_t max_submit_recording_name_bytes;
    size_t max_submit_fetchaudio_uri_bytes;
    uint64_t max_submit_timeout_us;
    vxml_cmeta_action_row *actions;
    size_t action_count;
    vxml_cmeta_branch_row *branches;
    size_t branch_count;
    vxml_cmeta_expression_row *expressions;
    size_t expression_count;
    vxml_cmeta_location_row *locations;
    size_t location_count;
    vxml_cmeta_location_candidate_row *location_candidates;
    size_t location_candidate_count;
    char *strings;
    size_t string_size;
    size_t expression_scratch_bytes;
    size_t max_string_bytes;
    size_t max_grammar_bytes;
    size_t max_menu_grammar_bytes;
    size_t menu_projection_rows;
    size_t menu_projection_uris;
    size_t max_conditional_depth;
    size_t max_data_bind_depth;
    size_t max_data_bind_items;
    size_t max_subdialog_param_value_bytes;
} vxml_cmeta_program_data;

typedef struct vxml_cmeta_root_storage {
    void *allocation;
    unsigned char *storage;
    unsigned char *bound;
} vxml_cmeta_root_storage;

typedef struct vxml_cmeta_exec_frame {
    size_t next_action;
    size_t action_end;
} vxml_cmeta_exec_frame;

typedef struct vxml_cmeta_exit_snapshot {
    vxml_cmeta_exit_kind kind;
    vxml_cmeta_exit_entry *entries;
    size_t count;
    size_t entry_capacity;
    char *names;
    size_t name_size;
    size_t name_capacity;
    char *strings;
    size_t string_size;
    size_t string_capacity;
} vxml_cmeta_exit_snapshot;

typedef enum vxml_cmeta_collect_item_kind {
    VXML_CMETA_COLLECT_ITEM_FIELD = 0,
    VXML_CMETA_COLLECT_ITEM_MENU,
    VXML_CMETA_COLLECT_ITEM_INITIAL
} vxml_cmeta_collect_item_kind;

typedef enum vxml_cmeta_subdialog_mailbox_state {
    VXML_CMETA_SUBDIALOG_MAILBOX_DISARMED = 0,
    VXML_CMETA_SUBDIALOG_MAILBOX_EMPTY,
    VXML_CMETA_SUBDIALOG_MAILBOX_WRITING,
    VXML_CMETA_SUBDIALOG_MAILBOX_READY,
    VXML_CMETA_SUBDIALOG_MAILBOX_CLOSED
} vxml_cmeta_subdialog_mailbox_state;

typedef struct vxml_cmeta_subdialog_completion_mailbox {
    atomic_uint state;
    atomic_uint_fast64_t generation;
    vxml_cmeta_subdialog_completion_kind kind;
    vxml_cmeta_subdialog_global_exit_kind global_exit_kind;
    vxml_cmeta_subdialog_result_entry_v1 *entries;
    size_t entry_count;
    size_t entry_capacity;
    char *storage;
    size_t storage_size;
    size_t storage_capacity;
    vxml_cmeta_name_view event;
} vxml_cmeta_subdialog_completion_mailbox;

typedef enum vxml_cmeta_collect_mailbox_state {
    VXML_CMETA_COLLECT_MAILBOX_DISARMED = 0,
    VXML_CMETA_COLLECT_MAILBOX_EMPTY,
    VXML_CMETA_COLLECT_MAILBOX_WRITING,
    VXML_CMETA_COLLECT_MAILBOX_READY,
    VXML_CMETA_COLLECT_MAILBOX_CLOSED
} vxml_cmeta_collect_mailbox_state;

typedef struct vxml_cmeta_collect_mailbox {
    atomic_uint state;
    atomic_uint_fast64_t generation;
    vxml_cmeta_collect_item_kind item_kind;
    size_t choice_index;
    const cmeta_data_desc *data;
    void *allocation;
    unsigned char *storage;
    size_t storage_bytes;
    size_t storage_alignment;
    size_t storage_stride;
    size_t *root_fields;
    size_t slot_count;
    size_t slot_capacity;

    bool record_utterance_expected;
    uint64_t max_recording_duration_us;
    uint64_t recording_duration_us;
    char *recording_media_type;
    size_t recording_media_type_size;
    size_t recording_media_type_capacity;
    vxml_cmeta_recording_lease_v1 recording;
} vxml_cmeta_collect_mailbox;

typedef struct vxml_cmeta_collect_utterance_result_slot {
    bool live;
    uint64_t generation;
    uint64_t duration_us;
    char *media_type;
    size_t media_type_size;
    size_t media_type_capacity;
    vxml_cmeta_recording_lease_v1 recording;
} vxml_cmeta_collect_utterance_result_slot;

typedef struct vxml_cmeta_field_recording_shadow {
    bool assigned;
    bool has_recording;
    uint64_t generation;
    size_t size;
    uint64_t duration_ms;
} vxml_cmeta_field_recording_shadow;

typedef struct vxml_cmeta_mark_result_slot {
    bool live;
    uint64_t generation;
    char *name;
    size_t name_size;
    size_t name_capacity;
    uint64_t marktime_ms;
} vxml_cmeta_mark_result_slot;

typedef struct vxml_cmeta_field_mark_shadow {
    bool assigned;
    bool has_mark;
    char *name;
    size_t name_size;
    size_t name_capacity;
    uint64_t marktime_ms;
} vxml_cmeta_field_mark_shadow;

/* The open gate is the exact generation. A producer publishes only by
 * replacing that value with READY, even if cancellation raced its copy. */
#define VXML_CMETA_PROMPT_MEDIA_MAILBOX_DISARMED UINT64_C(0)
#define VXML_CMETA_PROMPT_MEDIA_MAILBOX_READY (UINT64_MAX - UINT64_C(1))
#define VXML_CMETA_PROMPT_MEDIA_MAILBOX_CLOSED UINT64_MAX

typedef struct vxml_cmeta_prompt_media_mailbox {
    atomic_uint_fast64_t gate;
    /* A canceled writer retains exclusive payload access until it returns. */
    atomic_bool writing;
    vxml_cmeta_prompt_media_outcome outcome;
    vxml_cmeta_prompt_media_failure failure;
    bool timing_valid;
    uint64_t playback_elapsed_ms;
} vxml_cmeta_prompt_media_mailbox;

/* Called with the single payload writer reserved. Losing a race to the
 * owner must leave both a disarmed slot and a newly armed slot untouched. */
static inline bool vxml_cmeta_prompt_mailbox_publish(
    vxml_cmeta_prompt_media_mailbox *mailbox, uint_fast64_t generation) {
    return atomic_compare_exchange_strong_explicit(
        &mailbox->gate, &generation, VXML_CMETA_PROMPT_MEDIA_MAILBOX_READY,
        memory_order_release, memory_order_relaxed);
}

typedef enum vxml_cmeta_record_mailbox_state {
    VXML_CMETA_RECORD_MAILBOX_DISARMED = 0,
    VXML_CMETA_RECORD_MAILBOX_EMPTY,
    VXML_CMETA_RECORD_MAILBOX_WRITING,
    VXML_CMETA_RECORD_MAILBOX_READY,
    VXML_CMETA_RECORD_MAILBOX_CLOSED
} vxml_cmeta_record_mailbox_state;

typedef struct vxml_cmeta_record_completion_mailbox {
    atomic_uint state;
    atomic_uint_fast64_t generation;
    vxml_cmeta_record_outcome outcome;
    uint64_t duration_us;
    bool has_termchar;
    char termchar;
    char *media_type;
    size_t media_type_size;
    size_t media_type_capacity;
    vxml_cmeta_recording_lease_v1 recording;
} vxml_cmeta_record_completion_mailbox;

typedef struct vxml_cmeta_record_result_slot {
    bool live;
    vxml_cmeta_record_outcome outcome;
    uint64_t duration_us;
    bool has_termchar;
    char termchar;
    char *media_type;
    size_t media_type_size;
    vxml_cmeta_recording_lease_v1 recording;
} vxml_cmeta_record_result_slot;

typedef enum vxml_cmeta_transfer_mailbox_state {
    VXML_CMETA_TRANSFER_MAILBOX_DISARMED = 0,
    VXML_CMETA_TRANSFER_MAILBOX_EMPTY,
    VXML_CMETA_TRANSFER_MAILBOX_WRITING,
    VXML_CMETA_TRANSFER_MAILBOX_READY,
    VXML_CMETA_TRANSFER_MAILBOX_CLOSED
} vxml_cmeta_transfer_mailbox_state;

typedef struct vxml_cmeta_transfer_completion_mailbox {
    atomic_uint state;
    atomic_uint_fast64_t generation;
    vxml_cmeta_transfer_completion_kind kind;
    vxml_cmeta_transfer_result result;
    unsigned protocol_code;
} vxml_cmeta_transfer_completion_mailbox;

typedef struct vxml_cmeta_session_data {
    const vxml_session_impl *owner;
    void *backend_session;
    void (*backend_session_destroy)(void *);
    size_t max_transaction_bytes;
    size_t max_execution_steps;
    size_t transaction_bytes_required;
    size_t execution_steps;
    size_t active_form;
    size_t active_field;
    size_t active_initial;
    size_t active_subdialog;
    uint64_t subdialog_generation;
    const vxml_cmeta_subdialog_adapter_v1 *subdialog_adapter;
    void *subdialog_user;
    vxml_cmeta_subdialog_ticket_v1 subdialog_ticket;
    bool subdialog_prepared;
    bool subdialog_in_flight;
    vxml_cmeta_subdialog_param_v1 *subdialog_snapshot_params;
    size_t subdialog_snapshot_param_count;
    uint64_t subdialog_snapshot_generation;
    char *subdialog_snapshot_storage;
    size_t subdialog_snapshot_storage_size;
    size_t subdialog_snapshot_storage_capacity;
    size_t max_subdialog_snapshot_bytes;
    vxml_cmeta_subdialog_completion_mailbox subdialog_mailbox;

    size_t active_record;
    uint64_t record_generation;
    const vxml_cmeta_record_adapter_v1 *record_adapter;
    void *record_user;
    vxml_cmeta_record_ticket_v1 record_ticket;
    bool record_prepared;
    bool record_in_flight;
    size_t max_record_bytes;
    uint64_t record_quiesced_generation;
    vxml_cmeta_record_completion_mailbox record_mailbox;
    vxml_cmeta_record_result_slot *record_results;
    char *record_result_media_storage;
    size_t record_result_count;
    size_t record_result_media_stride;

    size_t active_transfer;
    uint64_t transfer_generation;
    uint64_t transfer_quiesced_generation;
    const vxml_cmeta_transfer_adapter_v1 *transfer_adapter;
    void *transfer_user;
    vxml_cmeta_transfer_ticket_v1 transfer_ticket;
    bool transfer_prepared;
    bool transfer_in_flight;
    vxml_cmeta_transfer_completion_mailbox transfer_mailbox;

    size_t active_menu;
    size_t active_block;
    uint64_t collect_generation;
    /* Derived admission marker for the opt-in aggregate owner driver. */
    uint64_t progress_prompt_generation;
    /* Admission APIs preserve their original status after a handled Event. */
    bool progress_admission_event_handled;
    const vxml_cmeta_collect_adapter_v3 *collect_adapter;
    void *collect_user;
    vxml_cmeta_collect_ticket_v1 collect_ticket;
    bool collect_prepared;
    bool collect_in_flight;
    /* Writable request expressions own the FIA snapshot until admission settles. */
    bool collect_media_transaction;
    bool collect_prompt_selection_owned;
    uint64_t collect_quiesced_generation;
    vxml_cmeta_collect_mailbox collect_mailbox;
    char *collect_dynamic_grammar_uri;
    size_t collect_dynamic_grammar_uri_capacity;
    size_t collect_dynamic_grammar_uri_size;
    vxml_cmeta_menu_grammar_ref_v1 *collect_menu_grammars;
    char *collect_menu_uris;
    size_t max_collect_recording_bytes;
    uint64_t collect_lastresult_generation;
    vxml_cmeta_collect_utterance_result_slot collect_utterance_result;
    char *collect_utterance_result_media_type;
    vxml_cmeta_field_recording_shadow *field_recording_shadows;
    size_t field_recording_shadow_count;
    vxml_cmeta_event_counter *event_counters;
    size_t event_counter_count;
    unsigned char *field_shadow_reset_pending;
    size_t event_counter_capacity;
    char *event_counter_names;
    size_t event_name_stride;
    size_t max_event_dispatch_depth;
    char *dynamic_event;
    size_t dynamic_event_capacity;
    vxml_cmeta_name_view thrown_event;
    bool rethrow_requested;
    bool handler_reprompt_requested;
    bool reprompt_requested;
    bool event_dispatch_active;
    /* Error provenance is control state, not part of the rolled-back value snapshot. */
    vxml_cmeta_name_view backend_failure_event;
    cmeta_event_origin pending_event_origin;
    const vxml_cmeta_prompt_media_adapter_v2 *prompt_media_adapter;
    void *prompt_media_user;
    vxml_cmeta_prompt_media_ticket_v1 prompt_media_ticket;
    vxml_cmeta_prompt_media_segment_v1 *prompt_media_projected_segments;
    size_t *prompt_media_projected_source_segments;
    size_t prompt_media_projected_segment_capacity;
    vxml_cmeta_prompt_media_fallback_v1 *prompt_media_projected_fallbacks;
    size_t prompt_media_projected_fallback_capacity;
    unsigned char *prompt_foreach_snapshot_allocation;
    unsigned char *prompt_foreach_snapshot;
    size_t prompt_foreach_snapshot_capacity;
    bool prompt_media_transaction;
    /* One selected row per admitted backend prompt activation. The immutable
     * rows borrow this Session's Program; abort invalidates the selection. */
    bool prompt_selection_valid;
    uint64_t prompt_selection_generation;
    size_t prompt_selection_field_index;
    size_t prompt_selection_initial_index;
    const vxml_cmeta_field_row *prompt_selection_field;
    const vxml_cmeta_prompt_row *prompt_selection_row;
    unsigned prompt_selection_count;
    bool prompt_media_noop_prepared;
    char *prompt_media_dynamic_mark_storage;
    size_t prompt_media_dynamic_mark_storage_capacity;
    uint64_t prompt_media_projected_generation;
    size_t prompt_media_projected_first_segment;
    size_t prompt_media_projected_segment_count;
    uint64_t prompt_media_generation;
    uint64_t prompt_media_barged_generation;
    uint64_t prompt_media_mark_generation;
    size_t prompt_media_last_mark_segment;
    size_t prompt_media_last_mark_batch_segment;
    atomic_bool prompt_media_last_mark_elapsed_valid;
    atomic_uint_fast64_t prompt_media_last_mark_elapsed_ms;
    char *prompt_media_last_mark_name;
    size_t prompt_media_last_mark_name_size;
    size_t prompt_media_last_mark_name_capacity;
    vxml_cmeta_mark_result_slot prompt_mark_result;
    char *prompt_mark_result_name;
    vxml_cmeta_field_mark_shadow *field_mark_shadows;
    char *field_mark_shadow_name_storage;
    size_t field_mark_shadow_count;
    size_t field_mark_shadow_name_stride;
    bool prompt_media_prepared;
    bool prompt_media_in_flight;
    vxml_cmeta_prompt_media_mailbox prompt_media_mailbox;
    vxml_cmeta_root_storage committed_root;
    vxml_cmeta_root_storage staged_root;
    cmeta_scope_storage *committed_scopes;
    cmeta_scope_storage *staged_scopes;
    size_t *declared_offsets;
    unsigned char *committed_declared;
    unsigned char *staged_declared;
    size_t declared_count;
    unsigned char *expression_scratch;
    size_t expression_scratch_bytes;
    unsigned char *read_scratch;
    size_t read_scratch_bytes;
    unsigned char *data_workspace_allocation;
    unsigned char *data_workspace;
    size_t data_workspace_bytes;
    unsigned char *data_value_allocation;
    unsigned char *data_value;
    size_t data_value_bytes;

    const vxml_cmeta_data_resource_adapter_v1 *data_resources;
    void *data_resource_user;
    size_t max_data_bytes;
    size_t max_data_owned_bytes;
    const struct vxml_fetch_audio_adapter_v1 *data_fetch_audio;
    void *data_fetch_audio_user;

    vxml_cmeta_data_field_v1 *data_request_fields;
    size_t data_request_field_capacity;
    char *data_request_values;
    size_t data_request_value_capacity;
    char *data_request_uri;
    size_t data_request_uri_capacity;

    vxml_submit_field_v1 *submit_fields;
    size_t submit_field_capacity;
    char *submit_values;
    size_t submit_value_capacity;
    vxml_submit_recording_field_v1 *submit_recordings;
    size_t submit_recording_capacity;
    vxml_submit_multipart_part_ref_v1 *submit_parts;
    size_t submit_part_capacity;
    const char *pending_submit_uri;
    size_t pending_submit_uri_size;
    vxml_submit_method pending_submit_method;
    vxml_submit_enctype pending_submit_enctype;
    size_t pending_submit_field_count;
    size_t pending_submit_recording_count;
    size_t pending_submit_part_count;
    bool pending_submit_has_timeout;
    uint64_t pending_submit_timeout_us;
    vxml_cmeta_fetchaudio_policy pending_submit_fetchaudio;
    bool submit_requested;

    vxml_cmeta_expr_runtime_scope *runtime_scopes;
    size_t runtime_scope_capacity;
    vxml_cmeta_exec_frame *exec_frames;
    bool document_initialized;
    size_t exec_frame_capacity;
    vxml_cmeta_exit_snapshot pending_exit;
    vxml_cmeta_exit_snapshot terminal_exit;
    vxml_cmeta_terminal_kind pending_terminal_kind;
    const char *pending_terminal_event;
    size_t pending_terminal_event_size;
    const char *terminal_event;
    size_t terminal_event_size;
    const char *pending_navigation_uri;
    size_t pending_navigation_uri_size;
    vxml_cmeta_fetchaudio_policy pending_navigation_fetchaudio;
    bool exit_requested;
} vxml_cmeta_session_data;

vxml_status vxml_cmeta_session_init_profile(
    vxml_session_impl *session, const void *options);
vxml_status vxml_cmeta_session_start_profile(vxml_session_impl *session);
vxml_status vxml_cmeta_session_start_profile_at(
    vxml_session_impl *session, size_t form_index);
vxml_status vxml_cmeta_session_raise_event_profile(
    vxml_session_impl *session,
    const char *event_name,
    size_t event_name_size);
void vxml_cmeta_session_destroy_profile(vxml_session_impl *session);
void vxml_cmeta_program_destroy_profile(vxml_program_impl *program);
bool vxml_cmeta_form_uses_root_field(
    const vxml_cmeta_program_data *program, size_t form, size_t root_field);

#endif /* TURBO_VOICEXML_CMETA_INTERNAL_H */
