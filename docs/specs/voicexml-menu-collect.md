# VoiceXML menu collect boundary

This boundary implements bounded VoiceXML `menu` / `choice`
collection without creating a second recognizer runtime and without inventing
an application-root field for the anonymous menu item.

## Program model

```text
document-level <menu id=...>
        |
        v
shared vxml_form_row entry
        |
        +-- CMeta form row: menu = menu index
        |
        +-- immutable public choice-view array
        |      { dtmf, speech(exact normalized phrase or empty) }
        |
        +-- private target side table
               { EVENT | NEXT, Program-owned literal bytes }
```

The public choice array is intentionally separated from the private target
side table. Array element ABI cannot be tail-extended safely because providers
traverse the array using `sizeof(vxml_cmeta_menu_choice_v1)`.

## Collect ABI

The complete `vxml_cmeta_menu_collect_request_v3` covers DTMF, exact
and approximate generated speech, external grammar references and the
selected prompt's input timeout.
The exact `vxml_cmeta_collect_adapter_v3` has one typed `prepare_menu`
callback for every menu. FIELD and INITIAL remain distinct request types.

A menu request always requires `VXML_CMETA_COLLECT_CAP_MENU_CHOICE`. If any
choice carries an automatically generated exact speech phrase, the request also
requires `VXML_CMETA_COLLECT_CAP_MENU_SPEECH_EXACT`. Providers missing either
required capability are rejected before `prepare_menu` is invoked.

```text
field prepare / menu prepare / commit / cancel
                     existing provider lifecycle
                 |
                 v
        generation-scoped mailbox
                 |
        +--------+--------+
        |                 |
     FIELD              MENU
 typed values       choice ordinal
```

The same committed generation cannot accept both completion forms.

### Migrating to V3

Rebuild the host and all collect providers together. Set the adapter type to
`vxml_cmeta_collect_adapter_v3`, its ABI to `VXML_CMETA_COLLECT_ADAPTER_ABI_V3`
and its size to `sizeof(*adapter)`. Update the `prepare_menu` parameter to
`const vxml_cmeta_menu_collect_request_v3 *`. Migrate
[`prepare_initial` to INITIAL V2](voicexml-initial-prompts.md#input-timing).
FIELD V2, choice stride and menu completion V1 are unchanged. A V2 adapter fails Session
initialization even if the pointer layout matches. The old query is removed.

Growing the old request in place could write past a caller's output buffer.
Storing timing on every choice would also break array traversal. The V3
request exposes one interval per generation. Rollbacks must restore the
matching SDK, host and providers together, and remove timed menu prompts
from documents served to the old runtime.

```c
vxml_status preview_menu(const vxml_session *session) {
    vxml_cmeta_menu_collect_request_v3 request;
    vxml_status status = vxml_session_cmeta_menu_collect_request_v3(session, &request);
    if (status != VXML_OK) return status;
    /* A host that only admits untimed menus can reject the request here. */
    return request.has_timeout ? VXML_UNSUPPORTED_FEATURE : VXML_OK;
}
```

## Menu prompts

A menu can declare `<prompt><audio src="welcome.wav"/></prompt>` alongside
its choices. Prompts share the field and initial prompt limits and the
`vxml_cmeta_prompt_media_adapter_v2` provider contract. The menu contributes
its dialog scope for `cond` and its recovery-event count for `count`.
Prompt requests for menus carry an empty `field` view and the same generation
as the corresponding menu collect request.
For `<prompt timeout="1.5s">`, the request carries `has_timeout=true` and
`timeout_us=1500000`. An explicit zero also requires
`VXML_CMETA_COLLECT_CAP_MENU_TIMEOUT`. The host applies the interval after
playback, including when the user did not speak. Omitting the attribute
leaves the provider default in force. Without the required capability,
collect prepare returns `VXML_UNSUPPORTED_FEATURE` before calling the provider.
The [timing contract](voicexml-prompt-timeout.md) describes parsing and units.

The aggregate runner attempts the selected prompt once per generation,
before menu collection. A caught admission failure ends that attempt. If
the handler leaves the Session running, the next step admits collection.
The manual prepare API still returns the original refusal to the host.
Preview and discard roll back writable condition effects. The selected
row fixes the timeout through playback and collection, even if a handler
changes its condition. A caught refusal keeps the row for input timing
without replaying the rolled-back expression. Recovery selects a new row.

The Session owner resolves competing inputs as follows.

| Input | Owner action |
| --- | --- |
| Choice while playback is outstanding | Cancel the matching generation before dispatching the event or navigating. |
| Choice with playback already published | Consume playback first, including failure events and mark timing. Leave the choice queued for the next step if still running. |
| `noinput` or `nomatch` | Discard reservations, cancel outstanding collection and settle playback. Dispatch recovery if still running. A handled recovery that stays running starts a fresh generation. |
| Recovery after a choice claims the mailbox | Return `VXML_INVALID_STATE` without altering either operation. |

This ordering also applies to manual `vxml_session_cmeta_collect_run_ready()`.
For example, after both completions are accepted, call it once for playback
and again for the choice if the Session remains running. A terminal playback
event supersedes the queued choice. Neither completed provider is canceled.
The owner can still retrieve the one-shot `reprompt` bit. Reading it never
starts another attempt or increments the recovery count.

Checking a generation separately from claiming an empty slot lets a delayed
callback claim a newly opened slot. Instead the prompt mailbox publishes by
atomically replacing the exact open generation with READY. One producer
reserves the fixed payload during its copy. Cancellation can retire the
generation immediately while that writer finishes. Other producers receive
`FULL` until it releases the payload. A stale writer cannot publish or
disarm the next generation. The two highest 64-bit values denote READY and
CLOSED. Generation exhaustion fails with `VXML_LIMIT_EXCEEDED` before reuse.

This mailbox is private Session state. Stop producers before destruction.
Hosts using manual progress must check Session state after each step.

## Static DTMF profile

The static profile accepts exactly one literal `choice@event` or
`choice@next` per choice.

- without `menu@dtmf="true"`, every choice supplies a non-empty DTMF
  sequence;
- with `menu@dtmf="true"`, the first nine choices without explicit DTMF
  receive 1..9 in order; later implicit choices remain valid with no DTMF
  assignment;
- explicit DTMF under auto mode is restricted to `0`, `*`, or `#`;
- optional whitespace in explicit DTMF is removed before validation
  (`"1 2 #"` and `"12#"` are equivalent);
- duplicate normalized DTMF sequences reject;
- lowercase A-D normalize to uppercase outside auto mode;
- exact choice PCDATA is normalized by trimming leading/trailing XML
  whitespace and collapsing internal XML whitespace runs to one ASCII space;
- the normalized phrase is stored in the existing stable `choice.speech`
  view and is bounded by `max_menu_choice_bytes`;
- `accept="exact"` is supported at menu or choice scope; choice scope
  overrides the menu setting;
- `accept="approximate"` requires the explicit approximate-speech capability;
- external grammar references require the explicit grammar capability;
  dynamic targets and messages remain deferred rather than approximated;
- literal next targets have an independent `max_menu_target_bytes` bound;
  event-only menus do not require that bound;
- a local `#fragment` must name one valid dialog NCName.

## Completion routing

`vxml_session_cmeta_menu_try_complete()` copies only
`{generation, choice_index}` into the shared mailbox. It retains no provider
bytes.

The single-owner `vxml_session_cmeta_collect_run_ready()` validates the
generation and ordinal and disarms that generation before publishing the
selected target.

For EVENT, it raises the immutable literal Event through the existing scoped
Event dispatcher. If the Event is handled and the Session remains RUNNING, the
menu is re-armed with a fresh generation.

For NEXT, it publishes the Program-owned target into the existing Session
navigation fields and enters `VXML_SESSION_NAVIGATING`. Callers then use the
historical `vxml_session_navigation_request()`; DialogManager/DocumentStore
remain responsible for relative resolution, current-document fragments,
fetching, and form selection. No menu-specific resolver or URI allocation is
introduced.

Stale callbacks from the prior generation cannot publish either an Event or a
navigation request.

## Exact generated speech

The exact-speech slice does not add a second grammar representation. Providers
receive the normalized Program-owned phrase directly in
`vxml_cmeta_menu_choice_v1.speech` and return the same choice ordinal through
the existing menu completion ABI.

Pure DTMF menus do not require the speech capability. A menu with at least one
non-empty `speech` view requires
`VXML_CMETA_COLLECT_CAP_MENU_SPEECH_EXACT` in addition to MENU_CHOICE.

Approximate matching is not expanded in core. The provider owns the
platform/language-dependent approximation policy and advertises its capability.


## Speech policy and explicit grammar

The V1 menu choice array remains fixed stride:

```c
vxml_cmeta_menu_choice_v1 {
    vxml_cmeta_name_view dtmf;
    vxml_cmeta_name_view speech;
}
```

Neither accept mode nor external grammar metadata is appended to that row.
Providers may iterate V1 choices by `sizeof(vxml_cmeta_menu_choice_v1)`.

The request contains two fixed-stride Program-owned side tables.

```text
speech_policy[] = { choice_index, APPROXIMATE }
grammar_ref[]   = { choice_index, media_type, src }
```

Absence of a speech-policy row means exact generated speech. Every menu
uses one complete request and one `prepare_menu` callback.

The runtime checks the required capabilities before calling the provider:

- `VXML_CMETA_COLLECT_CAP_MENU_SPEECH_EXACT`
- `VXML_CMETA_COLLECT_CAP_MENU_SPEECH_APPROXIMATE`
- `VXML_CMETA_COLLECT_CAP_MENU_GRAMMAR_EXTERNAL`

Approximate speech passes one normalized Program-owned phrase plus an explicit
APPROXIMATE policy. The core does not generate subphrase expansions.

An explicit grammar selects external `application/srgs+xml` and suppresses
automatic speech generation for that choice. Specify exactly one literal
`src` or [VoiceXML 2.1](https://www.w3.org/TR/voicexml21/) `srcexpr`.
The host resolves and fetches the URI.

```xml
<menu>
  <noinput><reprompt/></noinput>
  <error><exit/></error>
  <choice event="route">
    <grammar type="application/srgs+xml" srcexpr="grammarUri"/>
  </choice>
</menu>
```

Bind `grammarUri` as a string in the form/document scope. Set
`max_menu_grammar_bytes` for the media type and each URI. Empty, oversized,
non-string or NUL-containing dynamic values fail with `VXML_SEMANTIC_ERROR`.
Preparation raises `error.semantic` after rollback, before provider admission.
Menu-local handlers use the owning dialog scope before document handlers.
`error` matches the error family just like `catch event="error"`.

The immutable Program holds expressions and literal sources. Each Session
reserves rows for the largest menu with dynamic grammars and one URI buffer
per simultaneously active expression. A single scratch buffer would let
later choices overwrite earlier results. Preview and discard roll back
expression writes. Preparation evaluates in choice order and commit publishes
the writes once. Queries during a reservation or active collection reuse the
same sources. A retry evaluates fresh sources. Copy borrowed provider views
before returning from `prepare_menu`. To roll back, supply literal URIs and
move handlers back to the enclosing document before restoring the prior SDK.

The choice array remains fixed stride. All providers use the exact current
adapter and request layout, with speech-policy and grammar side tables.
