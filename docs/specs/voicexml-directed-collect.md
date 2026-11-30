# VoiceXML directed field collect admission

This document describes the Directed FIA collect admission, bounded fixed-scalar
completion, and PROCESS/`filled` slices for the CMeta profile.

## Supported form shape

Block and input items share one source-ordered FIA form-item table. A form
can contain both synchronous blocks and provider-driven input items:

```xml
<form id="order">
  <var name="flag" expr="true"/>
  <field name="first" cond="flag">
    <grammar type="application/srgs+xml" src="first.grxml"/>
  </field>
  <field name="second">
    <grammar type="application/srgs+xml" src="second.grxml"/>
  </field>
</form>
```

Block guards and the supported input item initializers are initialized in
source order. SELECT visits all items in that order and executes eligible
blocks synchronously. After an input completion and its filled actions, the
same SELECT path resumes. A final-processing dialog executes eligible blocks
until its first eligible waiting item, without admitting that provider or
executing subsequent items. Form-level filled follows all form items and
retains the existing bounded input-target rules. Named block guards must
not collide with other form-item names. This does not widen individual
input/grammar/provider capability contracts.

## Immutable compile model

Each field becomes one immutable CMeta row containing:

- owning form index;
- exact application-root CMeta field index, offset and semantic descriptor;
- copied field name;
- optional compiled boolean condition;
- copied grammar media type and source URI;
- required provider capability mask.

Only literal `application/srgs+xml` grammar descriptors are admitted here.
No grammar fetch, parse, ASR backend or media device exists in this layer.

## SELECT

After transactional document/form declaration initialization, the CMeta
session scans field rows in document order.

A field is skipped when:

- its bound application-root field is already defined; or
- its optional condition evaluates false.

The first remaining field becomes the active field and receives one nonzero
collect generation. If no field is eligible, the form exhausts normally.

The selected request borrows Program-owned name/type/source bytes. Those views
remain valid while the Program outlives the Session.

## Collect admission

The host explicitly drives provider admission:

```text
vxml_session_start()
    -> vxml_session_cmeta_collect_request_v2()
    -> vxml_session_cmeta_collect_prepare()
         provider reservation only
    -> vxml_session_cmeta_collect_commit()
       OR
       vxml_session_cmeta_collect_discard()
```

The exact V2 adapter is a borrowed C contract. The complete FIELD request
includes explicit recorded-utterance policy, even when capture is disabled. Capability mismatch is checked
before `prepare()` and therefore cannot publish a provider reservation.

A successful provider prepare returns a no-fail commit/discard ticket. The
ticket is stored inside the Session rather than exposed as a callback carrying
a Session pointer; this avoids stale-ticket use-after-destroy hazards.

Only one reservation or committed generation may exist at a time.

## Shutdown

Session close/destruction settles provider state before releasing CMeta session
storage:

- a prepared but uncommitted ticket is discarded;
- a committed generation invokes the provider's no-fail/nonblocking
  `cancel(generation)`.

The adapter and provider user remain host-owned and must outlive any Session
that borrows them.

## Completion ingress and owner progress

After provider commit, the Session arms one fixed mailbox with the active
collect generation and exact selected-field CMeta descriptor.

Completion admission is separate from semantic mutation:

```text
provider/host completion producer(s)
    |
    | generation + named slots (exact descriptor + native object)
    v
vxml_session_cmeta_collect_try_complete()
    |
    +-- MPSC bounded slot-set admission
    +-- fixed byte copy only
    +-- FULL / CLOSED / STALE / INCOMPATIBLE_RESULT
    |
    v
READY mailbox
    |
    | exactly one Session owner
    v
vxml_session_cmeta_collect_run_ready()
    |
    +-- CMeta transaction begin
    +-- semantic copy into staged root field
    +-- transaction commit
    +-- disarm generation
    +-- Directed FIA SELECT
```

The scalar slots accept only exact fixed CMeta descriptors:
`BOOL`, `SINT`, `UINT`, and `FLOAT`. The native objects are copied using
each descriptor's fixed `storage_type->size` into preallocated aligned
Session storage. No string, aggregate, or borrowed scalar value survives
admission. The optional recording lease has its own explicit ownership
contract.

A wrong descriptor or stale generation does not claim the slot. A second
producer after one accepted completion sees `FULL`; no overwrite or drop is
performed.

The Session must outlive concurrent `try_complete` calls. Lifecycle
operations are control-plane operations: stop/cancel producers before destroy.
Exactly one owner thread calls `run_ready`, close, and destroy.

A successful progress turn makes the selected field defined before scanning the
form again. The next undefined/true-cond field receives a new nonzero
generation. If no field remains eligible the form exits normally.

## Completion shutdown

Close/destruction first closes completion admission, then settles provider
ownership:

- prepared tickets are discarded;
- committed generations are cancelled through the existing no-fail provider
  cancel callback;
- any copied but unprocessed fixed-scalar completion is simply discarded with
  Session-owned mailbox storage.

The provider must treat cancel of an already-completed generation as an
idempotent settlement.

## Canonical bounded completion

The exact V3 completion accepts a bounded named slot set, including a single slot:

```text
generation
slots[] = { name, exact CMeta descriptor, fixed native value }
```

Every borrowed name/value is resolved and copied before mailbox READY
publication. Duplicate/unknown/wrong-descriptor slots, a missing selected
field, stale generation, or capacity overflow publish nothing.

Owner progress stages every accepted slot inside one CMeta transaction. A later
directed field may therefore be pre-filled by the same recognition result and
will be skipped by the next SELECT.

A recording-enabled FIELD may additionally transfer an optional recording
lease at ACCEPTED. An ordinary FIELD or INITIAL rejects a recording payload.
No recording is represented by empty recording fields, not a separate ABI.

## PROCESS and filled

The PROCESS phase extends that same transaction:

```text
READY completion
  -> transaction_begin
  -> stage all result slots
  -> selected field-level filled
  -> eligible form-level filled in document order
  -> commit once
  -> exit barrier OR SELECT
```

A field may contain at most one field-level `filled`. Form-level `filled`
handlers follow the directed fields and support:

- `mode="all"` (default): all named target fields are defined in staged state;
- `mode="any"`: the current completion supplied at least one named target;
- optional `namelist`; omission means every directed field in the form.

Namelist names are resolved to immutable root-field indices at compile time.
Runtime does not parse or search names.

Filled executable content reuses the same CMeta action rows and expression VM
as block content. This slice supports `assign`, `clear`, `if`, and
`exit`. Handler-local `var` is explicitly deferred rather than being
approximated as form scope.

Any result assignment or filled-handler failure resets the entire staged
transaction; no recognition slot or earlier handler effect reaches committed
state. `exit` inside field filled is a transfer-of-control barrier: later
form-level filled handlers do not execute, the staged result still commits,
and terminal exit storage is published afterward.

An empty `clear` treats directed fields as form items and clears their staged
application-root values before the next SELECT.

## Still deferred

Managed STRING/BYTES/aggregate semantic payloads, handler-local variable scope,
noinput/nomatch Events, prompt tapering, and prompt/media playback remain
deferred. Managed recognition results require an independent retained-byte
budget and are never approximated by unbounded copies.
