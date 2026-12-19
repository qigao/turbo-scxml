# VoiceXML CMeta scoped events

`vxml_session_cmeta_raise(session, event_name, event_name_size)` synchronously
injects one event on the session owner thread. The caller owns the bytes until
return. The program owns immutable handler names, condition expressions and
literal throws. Each session owns its counters and staged writes.

## Selection and counters

The selector follows [VoiceXML 2.0 sections 5.2.2–5.2.4](https://www.w3.org/TR/voicexml20/).
It visits the current item, dialog and document in that order, preserving
source order within each scope. It evaluates `cond` once per name-matched row.
Among true matches it takes the highest eligible `count` (default 1). The
first row at that count wins. A higher threshold in an enclosing scope can
therefore override a local catch. Prefix length has no priority.

`event` accepts XML whitespace-separated names. A prefix matches only at a
dot boundary. Trailing dots are ignored. Omitting the attribute or using
`.` catches all events, while an explicitly empty list fails compilation.
`error`, `help`, `noinput` and `nomatch` use the same selector. CMeta requires
a boolean guard. QuickJS converts its result to boolean.

```xml
<form>
  <catch event="app.retry" count="2"><exit expr="2"/></catch>
  <field name="value">
    <grammar type="application/srgs+xml" src="digits.grxml"/>
    <catch event="app.retry help" cond="flag"><reprompt/></catch>
  </field>
</form>
```

With the field active and `flag` true, the first `app.retry.short` requests a
reprompt. A subsequent `app.retry.long` reaches the form exit because both
events increment `app.retry`. A `help` occurrence has an independent count.

- Each visit counts a throw once for the full name and each dot prefix.
  The owner is the visited item (including a block), the dialog for a menu
  or form-level operation, or the document during document initialization.
  An inherited catch reads that owner's counters. Overlapping list entries
  qualify if any matched name reaches the threshold. A wildcard uses the
  full thrown name's count.
- Successful collection preserves counts. A committed `clear` resets the
  affected items, leaving dialog counts intact. Re-entering a dialog starts
  a fresh visit. A failed transaction discards pending clears.
- Size `max_event_counters` for distinct owner/name pairs, including
  prefixes. For example, `a.b.c` consumes three slots on a fresh item.
  Each slot has room for `max_event_name_bytes` plus a terminator. Cleared
  slots can be reused by the next throw. Occurrence values saturate at
  `UINT_MAX`.

## Transfer and failure

A literal `<throw event="app.retry"/>` in a block or handler, including an
`if` branch, commits preceding actions and skips the remaining actions.
A nonterminal handler returns to form selection after a block throw. The
block remains visited until cleared. A handler throw starts a new occurrence
at the visited scope. The handler-only `<rethrow/>` extension continues at the
next outer scope with the original occurrence, even after a committed clear.

Each selection and selected handler body share one transaction. Failure rolls
back its staged writes. A mapped script failure begins lookup at the failing
handler's scope with the same visit owner. Earlier committed transfers remain
visible. All chained dispatches share `max_event_dispatch_depth`.

A handled event returns `VXML_OK`. Invalid caller bytes are rejected with
`VXML_INVALID_ARGUMENT`. An uncaught explicit event fails the session with
`VXML_SEMANTIC_ERROR`. An uncaught backend failure retains its status.
Exhausting counter storage or dispatch depth fails with `VXML_LIMIT_EXCEEDED`.
Handler-local `var`, `throw` in `filled`, dynamic event names and throw
messages remain outside this subset.

## Migration

Earlier builds chose the longest prefix within the first matching scope.
That rule could hide a higher-count recovery handler and made source order
unreliable. The single selector now uses the standard order. Put a specific
catch before a broad one when both have the same threshold and scope.
Check the counter budget for dotted event names. To roll back, restore the
previous SDK and its corresponding documents together. There is no mode
switch.
