# VoiceXML transactional prompt media admission

This slice connects the existing CMeta tapered-prompt selector to a bounded
provider-facing media admission contract without adding a TTS/audio backend.

## Control-plane source

Prompt selection remains owned by the existing retry/taper model:

```text
field, initial or menu retry counters
  -> vxml_session_cmeta_prompt()
  -> selected immutable prompt row
```

The media layer does not select prompt rows, recompute `count`, reevaluate a
second retry table, or parse VoiceXML.

## Canonical request

`vxml_cmeta_prompt_media_batch_request_v1` represents an ordered segment array
for both single- and multi-segment prompts. Its views describe TEXT, SSML,
AUDIO and MARK; fallback ranges are explicit conditional metadata.

The immutable query is `vxml_session_cmeta_prompt_media_batch_request()`.
No selected prompt yields a zero-segment request. Dynamic marks and foreach
are materialized only by transactional prepare, not by the immutable query.
An empty foreach expansion performs no provider work.

## Transactional provider

The CMeta session borrows one exact `vxml_cmeta_prompt_media_adapter_v2`.
Its sole `prepare()` callback receives one or more segments and returns one
move-only commit/discard ticket for the entire request:

- commit publishes exactly one media generation;
- discard publishes nothing;
- both callbacks are nonblocking and no-fail;
- provider refusal or capability mismatch stores no ticket.

Each media kind requires its corresponding capability. Multiple segments
require CAP_BATCH, and conditional audio fallback requires CAP_AUDIO_FALLBACK.
There is no single-segment adapter or size-prefix fallback.

## Generation authority

Prompt media does not own a second generation counter.

The active field, initial or menu supplies the collect generation copied
into the media request. The aggregate driver attempts admission once per
generation, including when a catch handles provider refusal.

Current settlement points are:

- Directed FIA selects the next collect generation;
- a menu choice advances the dialog;
- `noinput` or `nomatch` begins a new retry/prompt admission opportunity;
- Session close/destroy.

Pending reservations are discarded. Outstanding playback receives one
no-fail/nonblocking `cancel(generation)`. A published completion needs no
cancellation. See [menu settlement](voicexml-menu-collect.md#menu-prompts)
and [playback completion](voicexml-prompt-completion-bargein.md).

## Ownership

Field names and TEXT payloads borrow immutable Program storage.

The Session owns only provider ticket/generation state. It never retains a
provider callback-scoped request pointer, never owns a provider/device thread,
and never creates a playback worker.

Provider and provider-user pointers are borrowed until Session destruction.

## Dependency boundary

No TTS, codec, audio device or media transport dependency enters
`TurboSCXML::VoiceXML` or `TurboSCXML::VoiceXMLCMeta`.

Tests use a deterministic fake provider only.

Further media features must preserve the same ticket, generation and ownership rules.
