# VoiceXML literal audio prompt

The transactional prompt-media path supports one standard
literal VoiceXML `audio@src` prompt.

## Supported form

```xml
<field name="value">
  <prompt count="2">
    <audio src="retry.wav"/>
  </prompt>
  <grammar type="application/srgs+xml" src="value.grxml"/>
</field>
```

The compiled prompt row retains:

- field ownership;
- taper count;
- optional compiled `cond`;
- media kind `VXML_CMETA_PROMPT_MEDIA_AUDIO`;
- decoded immutable `src` URI bytes.

The source document may be destroyed immediately after compilation.

## Standard boundary

VoiceXML `audio` uses `src` or `expr` to identify the resource. It does
not define a media-type attribute. This profile therefore does not invent one.

The literal audio profile admits `src`. The media request exposes:

```text
kind = AUDIO
payload = exact decoded URI bytes
media_type = empty
required capability = VXML_CMETA_PROMPT_MEDIA_CAP_AUDIO
```

## Fail-closed restrictions

Dynamic `audio@expr` and unsupported fetch-control attributes are not silently
approximated. Mixed prompts, static SSML and conditional audio fallback use the
same ordered segment request with explicit capability requirements.

Whitespace-only formatting around the one audio element is ignored by the
media payload.

## Selector compatibility

The existing retry/taper selector remains authoritative for TEXT and AUDIO
rows.

For an AUDIO row:

- `vxml_session_cmeta_prompt()` still reports selected count, prompt count,
  field and generation;
- its legacy `text` view is empty;
- `vxml_session_cmeta_prompt_media_batch_request()` returns the AUDIO segment URI.

This preserves the published prompt-view ABI while giving the media provider
the richer payload.

## Provider behavior

A TEXT-only provider rejects the AUDIO request before its callback.

An AUDIO-capable provider uses exactly the same transactional prepare,
commit/discard and generation-cancel lifecycle introduced by #121. No fetch,
codec, device or playback worker exists in core.

## Ordered segment request

Single AUDIO, mixed text/audio and conditional fallback use the same bounded
segment array and one provider prepare/commit/discard ticket.
