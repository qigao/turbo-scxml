# VoiceXML INITIAL prompt ownership

INITIAL prompt support reuses the existing prompt/media pipeline. No public
prompt-media struct, provider ticket, completion, barge-in, or MARK ABI is
extended.

## Private Program ownership

```text
vxml_cmeta_prompt_row
  owner_kind = FIELD | INITIAL
  owner       = immutable row index
  ... existing prompt metadata ...
```

FIELD keeps its historical `first_prompt/prompt_count` range. INITIAL now
owns an equivalent private range. A prompt row is valid only when its private
owner kind/index exactly matches the active form item.

## Selection

```text
active FIELD
  -> retry count from FIELD noinput/nomatch counters
  -> FIELD prompt range

active INITIAL
  -> retry count from INITIAL noinput/nomatch counters
  -> INITIAL prompt range

both/none active
  -> fail closed
```

The same declaration-order, count, condition, capability, segment, fallback,
barge-in, timeout and MARK checks are then applied.

INITIAL prompt conditions evaluate in form/document lexical scope.

## Public projection

The canonical public APIs are:

- `vxml_session_cmeta_prompt()`
- `vxml_session_cmeta_prompt_media_batch_request()`
- prompt prepare/commit/discard/completion
- barge-in and MARK progress

For INITIAL, the historical public `field` view is empty rather than exposing
a fake application-root field. The generation is still the active collect
generation.

No application-root storage is allocated or mutated for INITIAL prompt
ownership.

## Input timing

The former INITIAL request could represent the form grammar but lost the
prompt timeout before recognition. INITIAL V2 carries both in one request.
Rebuild all callers against the [V3 adapter](voicexml-menu-collect.md#migrating-to-v3)
and update `prepare_initial` to borrow `const vxml_cmeta_initial_collect_request_v2 *`.
The previous query symbol was removed to prevent writes into smaller buffers.
Roll back the runtime and providers together. Exclude timed initial prompts
from documents during rollback.

```c
vxml_status preview_initial(const vxml_session *session, uint64_t capabilities) {
    vxml_cmeta_initial_collect_request_v2 request;
    vxml_status status = vxml_session_cmeta_initial_collect_request_v2(session, &request);
    if (status != VXML_OK) return status;
    return (request.required_capabilities & capabilities) == request.required_capabilities
        ? VXML_OK : VXML_UNSUPPORTED_FEATURE;
}
```

An explicit timeout requires `VXML_CMETA_COLLECT_CAP_INITIAL_TIMEOUT`,
including zero. The host applies `timeout_us` after playback. Querying the
grammar or prompt leaves the generation unchanged. A handled `noinput` or
`nomatch` before admission can change the selected row within that generation.
After admission, recovery discards reservations, cancels outstanding work
and starts a fresh generation if still running. A claimed or accepted
recognition result wins over recovery. A late result cannot fill the new item.
