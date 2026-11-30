# VoiceXML dialog manager

## Asynchronous profile progress

The factory's `run_ready` / `quiesce` pair connects a profile's existing
completion mailboxes to the manager. Both callbacks must be supplied or both
omitted. Only the current complete factory layout is accepted.

The manager remains the sole owner of each Session, Program and document
borrow. Provider producers use the profile's existing bounded, generation-
checked ingress; the manager adds no payload queue or second interpreter.
The owner calls `run_ready`, which visits each eligible row at most once per
call, with a round-robin cursor and at most `max_work` visits. An idle visit
counts toward that budget. A profile callback performs at most one admission
or completion, never waits for a completion, and returns its exact status.

After a successful callback the manager observes Session state, follows
navigation/submit/script handoffs using the existing per-dialog limits, and
publishes `dialog.exit` at EXITED. `dialog.started` is published only once,
including across asynchronous navigation and submit. Preparation failure
publishes `error.dialog.notprepared`; a failure before the started event
publishes `error.dialog.notstarted`, and a failure after it publishes
`error.dialog`. These names follow CCXML 1.0 §7.3.7, §7.3.8 and §7.3.12.
FULL retains the event and Session; retries publish only, without repeating
profile work.

Before releasing any initialized Session (normal exit, failure, terminate,
close, navigation or submit replacement), the manager calls factory `quiesce`.
It must stop and join external completion producers for that exact Session;
no producer may enter it after return. The callback may block and cannot
reenter the manager or destroy the Session/providers. Session close then
settles outstanding tickets and owned results before the manager releases
the Program/document. Callback context and providers outlive manager close.
Owner-affine providers with no external producers can implement a no-op
barrier. Cancellation alone is not a barrier.

This keeps profile execution outside the neutral manager and preserves its
dependency graph. An alternative direct CMeta dependency would make optional
profiles mandatory; exposing manager-owned Session pointers without a barrier
would leave replacement/destruction unsafe. Applications supply the complete factory and existing profile/provider context;
omitting both progress callbacks restores manual asynchronous progression. No live Session
or provider payload is migrated between owners.

For CMeta, forward `run_ready` to `vxml_session_cmeta_run_ready(session,
out_progressed)`. This selects the active FIA item, admits the selected prompt
once per collect generation, and prepares/commits the configured collect,
subdialog, record or transfer provider. It settles at most one ready completion
per call; playback completion precedes recognition when both are ready.
No completion is an idle result. A handled admission Event counts as progress,
so an `error.noresource` or `error.semantic` catch is not replaced by a manager
failure. Existing manual prepare/commit APIs remain available for hosts that
choose their own scheduling; do not mix them with the aggregate driver on one
Session. The application still supplies provider engines, timers, child-owner
progress, barge-in signals and the producer barrier.

Executable evidence: `voicexml_dialog_cmeta_test` covers real delayed collect,
FULL, idle-row fairness, failure settlement and asynchronous navigation;
`voicexml_cmeta_session_test` covers aggregate prompt/collect, record lease,
transfer, subdialog completion and handled admission errors. These are local
provider fixtures, not TTS/ASR/telephony device qualification.

`TurboSCXML::VoiceXMLDialogManager` is the bounded, media-engine-neutral bridge
between CCXML dialog lifecycle actions and VoiceXML profile Sessions.

## Ownership

```text
CCXML session
  -> VoiceXMLDialogManager telephony decorator
       -> fixed-capacity dialog registry
       -> document provider
       -> VoiceXML program/session
       -> bounded host Event sink
  -> upstream CCXML telephony provider for non-dialog operations
```

The manager owns copied source/media/connection bytes, VoiceXML Sessions and
registry rows. Fetched Programs are generation-safe borrows from the
caller-owned `VoiceXMLDocumentStore`. Submit response Programs are transient
dialog-owned objects compiled by the Store's compiler. The caller keeps the
Store, upstream telephony adapter/user and Event sink/user alive until manager
destruction.

## Ticket protocol

Dialog `prepare_*` callbacks do not fetch, compile, start, or publish Events.
They only validate/copy borrowed input and reserve one bounded row.

Successful prepare returns one move-only CFlow effect ticket:

- `commit` is nonblocking and infallible; it only changes the reserved row to
  pending;
- `discard` releases the reservation or restores the previous row state;
- CCXML's existing returned-ID datamodel ticket is committed before the
  provider ticket for `dialogprepare` and direct `dialogstart`.

The caller then invokes `vxml_dialog_manager_run_ready()` from its chosen
serialized progress point.

`ccxml_session_test` covers direct start through a real CCXML Session: an
Event sink returning FULL retains the dialog until publication succeeds, then
the single slot can be reused with a new ID. A later telephony action failure
discards both the dialog reservation and returned-ID ticket before any document
opens; a subsequent dispatch can use the released capacity. Both literal and
typed dynamic `src` variants exercise these paths. CCXML evaluates a dynamic
source immediately before prepare; the manager copies that borrowed result
under the same capacity and ownership limits as a literal source.

With Component enabled, `voicexml_component_dialog_test` additionally dispatches
real CCXML prepare, prepared start and terminate through an old static resource
generation after a new generation is published. It checks returned-ID writeback,
matching Event IDs, no refetch on prepared start/terminate, BUSY controller
destruction until upstream quiescence, and new-generation direct start after
the old generation drains. The controller and manager are destroyed before their
borrowed Component scope is released.

## Component document adapter

When Component support is enabled, include
`<voicexml/component_resource.h>` and link `TurboSCXML::Component`.
Bind a dedicated `scxml_component_text_resource_provider` in the selected
scope, then set the DialogManager or DocumentStore's `documents` field
to `vxml_component_document_adapter()` and `document_user` to the binding.
The public adapter maps the VoiceXML media contract to the existing
canonical UTF-8 text Resource Interface; it does not implement HTTP,
caching or URI authorization.

The binding and scope remain live until every borrower is destroyed.
An open document blocks binding destruction and a live binding blocks
scope release. The text Interface has no explicit deadline argument:
DocumentStore rejects an explicit per-fetch timeout on a cache miss
before provider admission. A cache hit is not a fetch. The existing
DocumentStore owns and compiles its copied document bytes, not the
Component provider. Use the existing transport-specific adapter for
any unsupported fetch policy. No duplicate provider registry or actor
is introduced.

### Component script adapter

The same header and Component target expose
`vxml_component_script_adapter()`. Bind a dedicated text Resource
Provider for script acquisition and pass that binding as the adapter user
to the existing `vxml_script_resource_acquire()` and
`vxml_script_resource_close()` API in `TurboSCXML::VoiceXMLScriptResource`.
The resolver owns URI normalization and the existing script resource
layer rejects fragments. Only UTF-8 is admitted. The Component adapter
maps resource bounds and invalid data to the existing script status
domain, retains exactly one active lease, and introduces no script
cache or interpreter. Retire script borrowers and close their leases
before destroying the binding or releasing its scope. QuickJS execution
and its configured limits remain with the existing language runtime.

### Component policy-aware data resource

`<voicexml/provider.h>` publishes the native reflected
`vxml_data_resource_provider` Interface with one exact V3 request `open` and
`close`. Bind the selected provider with
`vxml_component_data_resource_provider_bind()`, then pass its adapter/user
to the existing VoiceXML CMeta or QuickJS data-resource options. The one
exact request preserves explicit zero timeout, fetch hint, max age/stale,
method, enctype and ordered fields. Unsupported policy is a provider error,
never a retry with a weaker request.

The binding holds one scope pin and at most one upstream resource lease.
The existing language runtime retains ownership of parsing, native state,
fetch-audio, execution and request budgets. No extra cache or transport is
introduced. Retire borrowers and close accepted leases before binding
destruction and scope release.

The static Component regression exercises a real CMeta Session initialized
before generation publication but activated afterward. Each generation has
its own provider instance and observes only its own POST namelist and policy;
a held old-generation resource prevents binding destruction and scope drain.
After its Session and lease retire, the old generation drains while the
new generation continues to serve a policy-aware activation-time GET. The owner
keeps borrowed bindings alive; a Session does not create a second scope pin.
No module loader or alternate resource API is involved.

## Progress

`run_ready()` performs the expensive/fallible work:

```text
pending prepare/start
  -> document open
  -> bounded vxml_compile
  -> optional vxml_session_init/start
  -> nonblocking Event sink
```

A FULL Event sink publishes nothing and leaves the terminal Event pending. A
later `run_ready()` retries only publication; it does not reopen/recompile the
document.

## Configuration

The store-backed manager uses only `vxml_dialog_manager_config_v4` and
`vxml_dialog_manager_init_v4`. A zero `max_navigation_hops` disables external
goto and initial fragments; positive bounds enable navigation. A NULL
`submit` provider disables submit; otherwise the navigation bound and all
submit bounds must be positive. The complete current configuration, factory,
upstream telephony and Event sink layouts are required. Optional telephony
callbacks remain explicit capabilities, not a historical table prefix.
The manager copies the admitted tables directly. No V2/V3 conversion or
prefix acceptance remains at manager admission.
All document providers, including static Component/Actor bindings, are
installed on the Store. There is no separate manager-owned direct document
fetch/compile path. Cached Programs can be reused by successive dialog IDs;
a prepared dialog retains its borrow until start, termination or close.

## External navigation

External goto remains transport-independent:

```text
current cached document + Program
    |
    | VoiceXML core yields NAVIGATING + borrowed target
    v
DialogManager
    |
    +-- resolve target relative to current document URI
    +-- acquire/view next DocumentStore ref
    +-- destroy old VoiceXML session
    +-- release old document ref
    +-- initialize next session
    +-- optional fragment -> vxml_session_start_at_form()
    |
    v
continue until EXITED or another bounded handoff
```

The next document is acquired before the old borrow is released, so a failed
resolution/acquisition never leaves the row without an owned Program. Each
successful handoff increments one row-local counter. When
`max_navigation_hops` is reached, the manager publishes
`error.dialog.notstarted` or `error.dialog` with `VXML_LIMIT_EXCEEDED` and cleanup follows the same
row terminal path.

`dialog.started` is published once for the CCXML dialog after the complete
synchronous navigation chain settles, not once per leaf document.

The non-media base core exits synchronously, so a successful start produces
`dialog.started` followed by `dialog.exit`. Asynchronous profiles remain
RUNNING and advance through the optional factory progress callback.

## Profile-neutral script progress

The store-backed manager pairs a DocumentStore compiler with
`vxml_session_factory_v1`. Its optional `execute_script`/`max_script_steps`
pair lets the same serialized `run_ready()` owner consume `SCRIPTING` handoffs.
This closes the gap where a QuickJS Session could be initialized but an external
script left the dialog waiting indefinitely after `dialog.started`.

The manager copies the complete factory table and borrows its user until
destruction. Each callback borrows the current Session and absolute document
URI only during the call, executes one script, settles its resource leases,
and resumes the Session. It must not reenter the manager. The Session remains
the committed-state owner; the manager neither inspects JavaScript nor copies
profile state. A QuickJS application adapter can use:

```c
/* app owns the Store, script provider/user, and matching Session init options. */
static vxml_status execute_script(void *user, vxml_session *session,
    const char *uri, size_t uri_size) {
    struct app *app = user;
    vxml_quickjs_script_execution_v1 execution =
        VXML_QUICKJS_SCRIPT_EXECUTION_V1_INIT;
    execution.resolver = app->store;
    execution.script_resources = app->scripts;
    execution.script_resource_user = app->script_user;
    execution.base_document_uri = uri;
    execution.base_document_uri_size = uri_size;
    return vxml_quickjs_session_execute_script(session, &execution);
}
```

Set the callback and a nonzero `max_script_steps` together. Every invocation
consumes one step before executing; the counter belongs to the dialog row and
survives navigation and submit-response Session replacement. It resets only
when the row is released. Exhaustion produces the appropriate startup or runtime error event with
`VXML_LIMIT_EXCEEDED`. This bounds even a callback returning success without
advancing the Session. It is independent of `max_navigation_hops` and of
QuickJS's per-evaluation heap, stack, and time limits. `max_work` still counts
dialog rows, not scripts; a callback must enforce its own time/I/O bounds.

Script, navigation, and submit handoffs compose in the same start chain.
Navigation/submit updates the base URI before the next script callback.
Callback failures produce the appropriate startup or runtime error event with their `vxml_status`, and
the existing terminal-row path destroys the Session and releases the Program.
`dialog.started` is published once after the chain settles; an exited Session
then produces `dialog.exit`. FULL retries only the pending event and never
reexecutes a script. Close releases retained rows before upstream close; the
application must retain the factory user/providers until manager destruction.

A full factory with both script callback and budget omitted keeps manual
handoff behavior. Partial layouts and mismatched callback/budget pairs fail
initialization. The same rule applies to the asynchronous progress/barrier
pair. No additional dependency or separate executor is introduced.

## Dialog operations

- `dialogprepare`: compile and retain one program, then publish
  `dialog.prepared`.
- direct `dialogstart`: compile, initialize, and start through the same
  session path used by prepared start.
- prepared `dialogstart`: reuse the retained program, bind the copied
  connection ID, and start.
- normal `dialogterminate`: quiesce the producers and dispatch hangup.
  A successful exited Session retains its committed terminal result until
  `dialog.exit` is accepted; a failed runtime is settled, and successful
  non-interactive navigation/submit continuations are processed before
  publication. An already-selected pending terminal event keeps its original status,
  reason and result when termination arrives before delivery.

The manager Event carries a callback-scoped `vxml_exit_result_view` into the
same Session-owned typed snapshot used by the native CMeta and QuickJS FIA
profiles. No new result allocation or dependency on the optional CMeta library
is introduced in DialogManager. EMPTY means no result; EXPRESSION has one
unnamed typed value (including explicit undefined); NAMELIST contains named
typed entries. Name and string bytes are borrowed, not NUL-terminated by
contract. The sink copies any retained data before ACCEPTED. FULL does not
advance the Session or invalidate the snapshot; close releases the pending
row. Only successful exit or disconnect events can carry a result. A
disconnect can carry a namelist, never an expression result. For a failed event the
manager exposes the precise VoiceXML enum identifier (for example
`VXML_LIMIT_EXCEEDED`) as a borrowed platform-specific `reason`, and retains
its numeric `voice_status` for the sink. Successful events have no reason.
The same failure reason can accompany `dialog.exit` if normal termination
raises an error; this platform extension preserves the single terminal exit.
The canonical `ccxml_event`
uses this same borrowed result view. CCXML QuickJS follows CCXML 1.0 Appendix
D.7 and section 7.3.4: `event$.values` for exit expr and
`event$.values.<name>` for exit/disconnect namelists.
The synchronous dispatch does not retain result bytes; an owner-local inbox
must copy them before accepting the manager Event. No second event transport
or result allocation is introduced by the CCXML adapter. Native CMeta uses
the same result view, with explicitly declared result field names and scalar
kinds in the datamodel configuration. Scalar and named reads compile once,
then resolve against the bounded callback-scoped entries without coercion.
Both profiles consume the borrowed `event$.reason` string; absent reasons
are undefined in QuickJS and fail explicitly on native typed reads.
The native profile fails explicitly on absent, undefined, duplicate or
wrong-kind requested values; it does not add JavaScript truthiness or a
dynamic type fallback. The existing asynchronous dialog fixture dispatches
two different named results after the manager releases their Sessions.

The constant Boolean `immediate='true'` mode destroys the dialog at the
next manager progress turn without dispatching hangup or returning exit
values. It can cancel a committed but not yet executed prepare or start
without fetching or running the dialog. Producers are quiesced exactly once
before runtime destruction. An empty `dialog.exit` is retained on FULL;
a later turn retries publication only. If a terminal event was already
selected, termination leaves its original outcome intact. Ticket discard
restores the prior row state without executing shutdown.

This owner-driven profile does not synchronously post events inside CCXML
effect commit. Actual media bridge teardown and `conference.unjoined`
remain a separate integration requirement; no synthetic bridge events are
emitted. Normal termination continues to dispatch hangup before closing.

### VoiceXML disconnect suspension

Per [CCXML 1.0 section 7.3.4 and Appendix D.8](https://www.w3.org/TR/ccxml/#Events),
a VoiceXML disconnect requests a CCXML decision rather than independently
closing a Connection. The manager reads the common Session terminal kind,
quiesces the existing external producers, and selects one `dialog.disconnect`
event. `dialog.started` precedes it, including at startup. FULL retains the
Session and selected event, with no repeat progress or provider effects.
After acceptance the row waits without scheduling the Session; an ignored
request remains retained until explicit termination, confirmed detach, or
manager close. The owner may call `vxml_dialog_manager_confirm_detach()`
only after the actual Connection/dialog bridge has been removed and the
request event accepted. The live generation-bearing dialog ID and current
Connection ID must match. A reserved or committed termination, pending
notification, duplicate, or stale generation cannot be acknowledged.
This serialized ingress clears only the Connection association and schedules
the same normal final-processing path. It neither calls the telephony
provider nor emits `conference.unjoined`; the media owner remains responsible
for the actual bridge terminal and its CCXML event. A subsequent `dialog.exit`
keeps the dialog ID and has no associated Connection ID. The call itself is
not disconnected. This is continuation of final processing after detaching
from the user, not general reattachment or interactive resume.
Normal termination injects `connection.disconnect.hangup` into the retained
scoped event handler and publishes its eventual `dialog.exit` values.
The manager retains a final-processing flag across document replacement.
The existing handoff loop executes a handler's goto, submit and enabled
external-script handoffs with their existing budgets. A successor Session
inherits the flag before start; native FIA selection exits successfully
before entering a waiting input item (including menu, initial, field,
record, transfer, or provider-driven subdialog). The manager does not
schedule interactive provider progress during final processing.
Navigation/submit fetchaudio is not played in this state. FULL on the
final event retains its snapshot without redoing any business operation.
Immediate termination bypasses the handler. A discarded termination ticket
restores the waiting state. A committed termination may supersede a pending,
unaccepted disconnect notification, but never a previously selected terminal
exit/error. No automatic call disconnect or synthetic connection event is
emitted. The explicit application transition may issue `<disconnect/>` and
later `<dialogterminate>` on the real connection confirmation. A VoiceXML
`<disconnect namelist="value"/>` captures committed named scalar data once,
using the same result storage as exit. FULL retains the snapshot; ACCEPTED
requires the sink to copy it before any later owner turn. Both native CMeta
and QuickJS can select actual CCXML transitions from these values.
Normal termination replaces the request snapshot with the hangup result
rather than publishing the original data as an exit. Child global disconnect
propagates its data through the existing subdialog completion mailbox.
This is the bounded transitioning path of VoiceXML 2.0 §1.5.4. When a
native CMeta or QuickJS FIA hangup catch returns normally, the same form
selection routine used at entry selects the next eligible item from
committed scopes, without reinitializing declarations or replaying the
completed disconnect block. Block execution keeps the existing transaction
and step budgets; natural exhaustion or the waiting boundary yields an
empty exit. The disconnect request snapshot is released before the catch
executes and cannot reappear as that final exit result. A non-FIA profile
that returns RUNNING without a handoff still settles without scheduling
interactive work. A script handoff with no configured executor fails
explicitly. Mixed block/input forms share a source-ordered FIA table and
selection path. The retained dialog can execute eligible blocks before its
first eligible waiting item, including after confirmed detach. General
reattachment and actual media bridge lifecycle remain separate work.
Document/form initializers and executable data actions use one transactional
fetch path after final-processing state is established. Final processing
suppresses only fetch-audio admission, not data acquisition or results.

## Backpressure and limits

The config explicitly bounds:

- dialog rows;
- source bytes;
- media-type bytes;
- connection-ID bytes;
- generated dialog-ID bytes;
- acquired VoiceXML document bytes;
- VoiceXML compiler limits;
- external navigation hops.

Registry exhaustion returns `SCXML_ADAPTER_FULL`. No operation silently
allocates an unbounded queue or starts a hidden worker.

## Upstream decorator

Non-dialog CCXML telephony operations are forwarded to the configured upstream
adapter with the original request/ticket semantics. The manager does not wrap a
rejected upstream operation in a synthetic ticket.

Manager close:

1. stops new dialog admission;
2. destroys manager-owned Sessions and transient submit Programs, and releases
   each cached Program borrow;
3. calls upstream `close` exactly once.

Quiescence requires both an empty manager registry and upstream
`is_quiescent == true`.

## Future growth

Prompt/collect/media providers reuse the CMeta Interface composition model from
`scxml-cmeta-provider-interfaces.md`. `VoiceXMLCHttpResource` supplies one
optional transport-backed document provider below DocumentStore. Future
asynchronous completions must carry dialog generation/tokens through a bounded
ingress before they are allowed to mutate a row.
