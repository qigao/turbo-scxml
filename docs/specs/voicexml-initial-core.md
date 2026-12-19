# VoiceXML mixed-initiative initial core

This slice implements the bounded Form Interpretation Algorithm core for
`<initial>` without adding an application-root value for the control item.

## Program model

A mixed form owns a private source-order form-item table:

```text
form.items[] = FIELD(index) | INITIAL(index)
```

Field rows remain the existing typed application-root bindings. Initial rows
own only a form-scope Boolean control slot plus optional `expr` and `cond`.
The form owns one immutable external SRGS grammar `{type, src}`.

## Selection

SELECT walks the private item table in document order.

For a FIELD, existing eligibility applies: the root value must be undefined and
the optional field condition must evaluate true.

For an INITIAL, its control slot must be undefined. With an explicit `cond`,
that condition is evaluated by the bounded CMeta expression engine. Without a
condition, the item is eligible only while no input field in the form is
filled.

No hidden application-root field is synthesized for an initial item.

## Provider boundary

Initial recognition uses a separate caller-owned
`vxml_cmeta_initial_collect_request_v2`. The exact Collect Adapter V3 exposes
`prepare_initial` alongside its field/menu operations; capability admission
determines which operations are available.

Admission requires the following capabilities.

- `VXML_CMETA_COLLECT_CAP_SRGS_XML`
- `VXML_CMETA_COLLECT_CAP_INITIAL_MULTI`
- `VXML_CMETA_COLLECT_CAP_INITIAL_TIMEOUT` when the selected prompt has an explicit timeout

Capability or required-callback mismatches fail before the provider callback.

## Completion and PROCESS

An initial generation accepts the exact named-slot completion without
recording. Every slot must resolve to a real field in the same form. Unknown, duplicate, or
out-of-form slots are incompatible and do not mutate Session state.

The owner-thread progress point performs one transaction:

```text
copy all semantic slots into staged root
    -> mark every initial control in the form filled
    -> run completed field-level filled handlers
    -> run eligible form-level filled handlers
    -> commit
    -> FIA SELECT
```

Any failure rolls the whole transaction back. A single named slot is valid
when it belongs to the active form, under the same rules as multiple slots.

`<clear/>` clears initial controls together with fields so mixed-initiative
entry can be revisited deterministically.

## Recovery

Initial-local prompts and retry counters share the
[prompt selection and timing rules](voicexml-initial-prompts.md).
Initial handlers for `catch`, `help`, `noinput` and `nomatch` take
precedence over form and document handlers.
