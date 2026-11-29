# VoiceXML static menu collect boundary

This boundary implements bounded static VoiceXML `menu` / `choice`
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

The complete `vxml_cmeta_menu_collect_request_v2` covers DTMF, exact
and approximate generated speech, and external grammar references.
The exact `vxml_cmeta_collect_adapter_v2` has one typed `prepare_menu`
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


## V2 speech policy and explicit grammar

The V1 menu choice array remains fixed stride:

```c
vxml_cmeta_menu_choice_v1 {
    vxml_cmeta_name_view dtmf;
    vxml_cmeta_name_view speech;
}
```

Neither accept mode nor external grammar metadata is appended to that row.
Providers may iterate V1 choices by `sizeof(vxml_cmeta_menu_choice_v1)`.

V2 adds two fixed-stride Program-owned side tables:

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

The first explicit grammar profile accepts only external
`application/srgs+xml` with literal `src`. An explicit grammar suppresses
automatic generated speech for that choice. URI acquisition remains outside
CMeta; no network dependency enters VoiceXML core.

The choice array remains fixed stride. All providers use the exact current
adapter and request layout, with speech-policy and grammar side tables.
