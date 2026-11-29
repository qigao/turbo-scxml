# VoiceXML per-request document fetch policy

This slice adds a bounded per-request fetch deadline to the existing
DocumentStore/document-adapter boundary without adding a timer, worker, or
mutable global transport setting.

## Contract

`vxml_document_fetch_policy_v1` carries:

- `has_timeout` — distinguishes no override from an explicit zero deadline;
- `timeout_us` — exact integer microseconds.

The policy is borrowed only for the provider callback.

`vxml_dialog_document_adapter_v1` exposes one `open` callback taking an optional
policy, one `close` callback, and `supports_timeout`. DocumentStore requires
the complete current layout. NULL policy requests an ordinary fetch.

## Cache behavior

`vxml_document_store_acquire()` normalizes the URI and checks the
cache before requiring provider policy support.

- cache hit: no provider callback, so timeout capability is not required;
- cache miss: the single `open` receives the optional policy;
- explicit timeout on a miss requires `supports_timeout`, including zero;
- missing capability fails before fetch-audio or provider admission.

The cache key remains the normalized document URI. Timeout values do not create
parallel cache identities.

## Publication and lifetime

A successful provider lease is copied into store-owned immutable bytes and
closed exactly once before compilation. Compile failure, byte-limit failure,
or later cache-admission failure publishes no cache row.

Fetch-audio is owned and settled by DocumentStore, not by the document provider.

## CHTTP bridge

The current `scxml_chttp_resource` owns an immutable configured
`timeout_ms` and exposes no safe per-call override. The VoiceXML bridge
therefore does not pretend to support arbitrary request deadlines.

The bridge declares `supports_timeout = false`. Its sole `open` accepts a
NULL or untimed policy and rejects an explicit timeout without resolver/network
admission, reporting `SCXML_RESOURCE_FAILED` to direct callers.

A future CHTTP per-request deadline API can replace that fail-closed branch
without changing the VoiceXML adapter contract.
