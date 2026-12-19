# TurboSCXML Remaining W3C Conformance Design

**Date:** 2026-09-02

**Status:** Accepted for implementation

**Standards:** [SCXML 1.0](https://www.w3.org/TR/scxml/), W3C IRP tests
150, 151, 301-304, 307, and 552.

## Decision

The remaining assertions are implemented as four independently testable
features over one shared execution model:

1. `<data src>` uses a host-owned resource adapter at the exact early/late
   binding point. CMeta consumes explicitly formatted bytes through DataBind.
   QuickJS consumes separately authorized UTF-8 through a session adapter.
2. `<foreach>` may create a finite, program-declared supplemental variable
   when `item` or `index` is absent from the application CMeta root.
3. CMeta value expressions retain unresolved data paths under an explicit
   runtime policy. Both an unbound late declaration and a missing child path
   produce the same `error.execution` behavior.
4. `datamodel="quickjs-sandbox"` is an optional build feature. It evaluates
   scripts and ECMAScript expressions without filesystem, network, process,
   environment, native module, or credential access.

The Statechart instance remains the owner of active configuration, queues,
macrostep ordering, and published CMeta state. TurboSCXML owns compiled
resource/script descriptors and session-local supplemental variables. The
host owns resource authorization, logical-URI resolution, authentication, and
deployment. An optional TurboSCXML adapter may perform bounded HTTP/1
acquisition through `Salts::CHTTP`; it is not linked into the SCXML core.

## Data resource boundary

Compilation retains the decoded URI and destination descriptor. The session
opens resources at early binding or on the first late entry. The host
authorizes each logical URI and enforces transport policy and deadlines.
Every successful open gets exactly one close, even on conversion failure.
The session copies adapter operations. The host keeps the adapter user
alive through session destruction.

CMeta session V5 uses `scxml_data_resource_adapter_v2` for counted bytes
and an explicit DataBind format. The compiled native plan and session
workspace govern decoding, replacement and cleanup. Environment overrides
can suppress top-level initialization. See the
[DataBind boundary](scxml-xml-databind-boundary.md) for ownership details.

### QuickJS data resources

[SCXML §5.2](https://www.w3.org/TR/scxml/#data) and
[§B.2.1](https://www.w3.org/TR/scxml/#ecma-datamodel) specify the binding
time and interpretation. Using the compile-time script loader for data
would extend its authority and fetch late data too early. Session V2
accepts an independently configured instance of the existing UTF-8 text
adapter type. A document with `<data src>` requires it and a positive
byte limit below `SIZE_MAX`. Missing authorization or invalid configuration
returns `CFLOW_STATECHART_INSTANCE_INVALID_ARGUMENT` before the first read.

Given a compiled program in `config`, a host adapter `authorized_data`,
its context `policy` and a matching native object `initial`, initialize the
session as follows.

```c
scxml_quickjs_session_options_v2 options = {
    .abi_version = SCXML_QUICKJS_SESSION_OPTIONS_ABI_V2,
    .struct_size = sizeof(options),
    .initial_state = &initial,
    .data_resources = &authorized_data,
    .data_resource_user = policy,
    .max_data_resource_bytes = 4096u,
    .allow_data_xml_dom = false
};
cflow_statechart_instance_status status =
    scxml_session_init_quickjs(&session, &config, &options);
```

Use the session only on `CFLOW_STATECHART_INSTANCE_OK`. The provider returns
a counted UTF-8 view borrowed until close. The engine checks the byte bound
before copying, rejects embedded NUL and invalid UTF-8, and accepts an
initial UTF-8 BOM. Inline input is limited by `max_literal_bytes` before
XML reference decoding. Plain external text bypasses XML reference decoding.
The conversion owns one temporary input copy plus its terminator.
Provider I/O precedes the QuickJS evaluation deadline.

The parser reads JSON without executing the bytes. Only a JSON syntax
mismatch selects plain text with collapsed XML whitespace. JSON string
spacing survives. Data beginning with `<` after leading XML whitespace
requires a script-owned XML binding. Native fields reject inline markup.
At runtime, denied XML, invalid data, quota violations and provider failures
queue `error.execution`. The native destination remains intact, scripts
see `undefined` and sibling initializers continue.
`scxml_session_copy_data_resource_diagnostic` reports the last external
failure at acquisition or native binding with `has_format == false`.
Tests 446, 557 and 558 exercise inline and external sources.

External XML requires two independent decisions. The data provider must
authorize each read, including the final origin after redirects, and the
host must set `options.allow_data_xml_dom = true` before session creation.
The flag defaults to false. Setting it without a provider is invalid.
With a provider but no grant, XML for a script variable reports
`SCXML_RESOURCE_DENIED`. The provider must restrict all responses in an
enabled session to XML that the script may inspect. The session copies
validated XML before closing the lease. Inline markup uses the document
permission and event XML uses the event permission.

The SCXML and VoiceXML profiles share the private read-only DOM projection.
The Salts XML parser checks structure and namespaces. DTDs are rejected.
XML byte, depth and node limits apply, and attributes and other nodes count
toward the QuickJS property limit. The DOM is rebuilt in each working
context. Input text enters through string arguments to a fixed factory.
An XML element named `script` remains data.

Recompile all callers against the extended, unreleased Session V2 layout.
The exact size check rejects the shorter layout. Zero-initialize options
and leave data fields zeroed for programs without external resources.
Budget a scope effect ticket for optional native fields and script slots.
Before a rollback, replace script-only declarations with supported typed
initializers, remove external data and DOM access, then rebuild the host
and library together against the matching previous header.

### Script-owned data

An initialized `<data>` with a new, non-reserved simple ASCII name uses a
managed slot in the existing session scope. Matching native fields retain
their CMeta type. For example, `<data id="obj" expr="({n:0})"/>` followed by
`<assign location="obj.n" expr="1"/>` updates a member. A variable can change
from a number to an object. Dotted assignments traverse own data members.
The supported data shapes are ordinary objects with enumerable string keys
and dense arrays without extra properties. Computed locations and persistent
prototype or object identity are outside this profile. Use native sequence
fields for `foreach`.

The working context dies after each evaluation. Retaining a live JS context
would also retain mutations from failed blocks. Instead, a slot owns a
bounded snapshot of data properties, validated XML, or a complete function
literal from the document. Function declarations are supported as a single
named function in a script. A function can read current globals when called.
Captured lexical environments, nested function properties, accessors and
proxies cannot be saved. Only the engine's own data snapshots are decoded
as objects, with bytecode disabled. Resource text never supplies executable
source. A new script variable counts against `max_script_variables`.
The session divides remaining scope storage between committed, staged and
checkpoint copies. Script snapshots also reserve room for the native root,
scope and presence flags under `max_snapshot_bytes`. Failed assignments and
scripts restore the block checkpoint. Failed initializers leave the variable
undefined. Tests 452 and 453 check constructor/member assignment and calling
a function across events.

`max_properties` covers the root fields, supplemental slots and their
contents together. For example, two scalar fields, two script variables,
an XML element with one namespace declaration and an object with one member
use seven properties. At a limit of seven a replacement of equal size can
succeed. Adding a member raises `error.execution` before publication. This
keeps the previous scope readable by the error handler. Immutable DOM nodes
still count during script export. Each private snapshot records the validated
property count alongside its payload. Include one extra `size_t` per stored
value in the byte budget. The counter and the data move or roll back together
and never become part of the public ABI or a persisted data format.

### Optional CHTTP transport adapter

`TurboSCXML::CHttpResource` is a separate optional target. It links
`Salts::CHTTP` and adapts an authorized HTTP response into the generic
data or compile-time text resource contract. `TurboSCXML::SCXML` neither links
CHTTP nor exposes a CHTTP type.

CHTTP deliberately separates `connection_uri`, HTTP `authority`, and the
origin-form `target`. Therefore the adapter does not parse an arbitrary SCXML
`src` into a network destination. A host-supplied resolver must authorize the
logical URI and return those three values. Resolver output is bounded and
borrowed only for the call. A denied, ambiguous, or unsupported URI fails
before network admission. Production SSRF policy must use an allowlisted
mapping or a pre-authorized concrete endpoint; passing untrusted host text
through unchanged is outside the contract.

The adapter accepts only a final 2xx response. It never follows redirects,
retries a request, changes media type, or falls back to inline content. The
host must initialize the borrowed CHTTP client with positive
connect/read/write deadlines and a hard `max_response_body_bytes` no greater
than the adapter's acceptance limit; CHTTP currently provides no client-config
introspection, so the adapter cannot verify this precondition. The adapter
passes a positive HTTP-result wait deadline to CHTTP and checks its own
source/decode limit after transport completion. CHTTP may continue terminal
cancellation/drain after the result deadline, so that deadline is not a hard
wall-clock bound for `open()`. CMeta data acquisition maps an authorized
`Content-Type` to an explicit format and holds the response bytes until
`close`. The text adapter requires valid UTF-8.

Current CHTTP supports HTTP/1 over `tcp://` or local Pipe only; it has no TLS.
Consequently the adapter rejects `https` rather than downgrading it. TLS can
be admitted only after CHTTP exposes a verified TLS transport contract, or by
using a different host resource adapter. Blocking acquisition occurs at the
W3C binding boundary and blocks that session's serial executor through any
CHTTP terminal drain. A host requiring a hard wall-clock bound or non-blocking
execution must use a bounded authorized artifact cache with equivalent
resource semantics or introduce a future suspend/resume resource protocol.

## Supplemental variables

The application CMeta root stays immutable. Analysis first collects every
undeclared `foreach` item/index name and every admitted script-declared global
into a finite program table. Duplicate names share one slot only when their
value contracts are compatible. A conflicting type rejects compilation.

Each session allocates one bounded aligned storage block plus bound bits from
that table. A slot records its name, value descriptor, offset, and lifecycle
traits. `foreach` element type determines an auto-item slot type; index slots
use the CMeta `size_t` descriptor. Script-created slots use the bounded dynamic
value representation owned by the optional QuickJS module.

The supplemental scope is staged once per rollback-capable microstep. Commit
publishes its storage and bound bits; discard restores the previous scope.
There is no process-global variable map and no unbounded name insertion at
runtime. Expression and location resolution checks the application CMeta root,
read-only SCXML system values, then the compiled supplemental table.

## Missing-path execution semantics

Expression compilation distinguishes syntax/type corruption from a valid
data-model path that is not addressable at compile time. Under runtime path
policy, the latter becomes an immutable unresolved operand rather than a
compile failure. Evaluation returns `SCXML_EXPR_UNKNOWN_LOCATION` for:

- a declared late-binding range whose initializer has not committed; and
- a syntactically valid child path absent from a currently loaded value.

Existing executable boundaries translate that one status to one internal
`error.execution`. Guards remain false plus the same queued error. No value is
fabricated and no undefined/null fallback is introduced.

## QuickJS sandbox

The prior QuickJS/HTTP design from the original TurboUtils repository is
retained with current names and boundaries:

- the Slate `quickjs` and `full` presets enable the sandbox;
- exact `datamodel="quickjs-sandbox"` admission only through
  `scxml_compile_quickjs()`;
- no QuickJS type appears in an installed header;
- one runtime per session, called only by that session executor;
- hard heap, stack, source, conversion, collection, string, and evaluation
  time limits; one deadline covers the complete import/eval/export transaction,
  including accessor and Proxy traps reached during export;
- compile-time admission rejects a root plus supplemental-variable schema whose
  static minimum property count already exceeds the runtime conversion budget;
- no `quickjs-libc`, `std`, `os`, module loader, `fetch`, socket, filesystem,
  environment, process, thread, clock, random, or dynamic code by default;
- read-only `_name`, `_sessionid`, `_event`, `_ioprocessors`, and `In()`;
- [SCXML Appendix B.2](https://www.w3.org/TR/scxml/#ecma-datamodel) effective
  booleans for transition and executable conditions. The evaluator distinguishes
  conditions from typed destinations so assigning to a CMeta boolean still
  requires an exact boolean. `In(id)` returns false for inactive and unknown
  string IDs. `_ioprocessors` is an array with named processor properties.
  Its reserved `length` property cannot serve as a QuickJS processor name.
  Use a distinct processor name and explicit boolean guards for documents
  shared with the previous SDK. The QuickJS regression suite runs the
  [local W3C transformations](../../tests/w3c/README.md) for assertions
  278, 444, 445, 446, 448, 449, 451, 452, 453, 456, 457, 459, 460,
  557, 558, 560, 561, 562, 569 and 578.
  Tests 560, 561, 562 and 578 use
  `#_internal` to exercise event conversion independently of transport.
  The standard `ecmascript` profile
  remains outside the admitted datamodels.
- [SCXML §B.2.1](https://www.w3.org/TR/scxml/#ecma-datamodel) assigns
  `undefined` to an empty declaration. In `quickjs-sandbox`, use a single
  `<data id="value"/>` for an existing scalar or one-level sequence root
  field with a simple, non-reserved ASCII identifier. The global exists
  even before late initialization and hides any native initial value.
  Late initialization runs once on first entry. Scripts and `assign` can
  set a typed value or clear it with `undefined`. A typed event payload or
  `foreach` source cannot represent an undefined value and raises
  `error.execution`. Guard the read or provide an explicit expression.
  The session tracks presence separately because a zero sentinel would
  conflate valid values and replacing the host field would break the ABI.
  Native storage keeps its normal ownership and destruction rules.
  Native declarations lacking `expr` use three presence tables
  indexed by root field under `max_storage_bytes`. One additional table
  fits within each script's `max_snapshot_bytes`. Publication and rollback
  share one effect ticket with script variables. Budget for that ticket
  alongside late binding and other effects. Older SDKs reject these empty
  declarations. Before rollback, supply initializers and remove reliance
  on `undefined`.
- A QuickJS `<data id="values" expr="[1, 2, 3]"/>` can initialize an
  owning sequence field. An `<assign location="values" expr="values.concat([4])"/>`
  exports into a separate, zero-initialized value under the existing item,
  property, depth, snapshot and deadline limits. The collector clears its
  destination before visiting elements. Staging allows a single move after
  success and preserves the live field on conversion, getter or timeout
  failure. The sandbox discards expression side effects on other fields.
  No JS object is retained across evaluations.
- [SCXML §4.6](https://www.w3.org/TR/scxml/#foreach) iteration uses a snapshot
  of the typed sequence at entry, limited by both `max_iterations` and
  `max_array_items`. Tests 457, 459 and 460 cover integer arrays, inferred
  item and index slots, and replacement during iteration. Array sources
  remain CMeta paths. Arbitrary array expressions and persistent JS object
  identity are outside this profile. In QuickJS, an unresolved or non-array
  path or an invalid binding name raises `error.execution` when reached
  and terminates the enclosing block. Use simple ASCII identifiers for
  item and index, avoiding keywords, system names and dotted paths.
  Malformed array syntax, incompatible field types and invalid children
  still fail admission. To migrate, handle the event and keep arrays
  within both limits. Before rolling back, remove array-valued assignments
  and any reliance on runtime binding errors.
- Under [SCXML B.2.8.1](https://www.w3.org/TR/scxml/#ecma-datamodel),
  named parameters are bound first. For plain UTF-8 event or completion
  content the session admits the original byte count before decoding XML
  references in inline text. Host text is already decoded. The session keeps
  a terminated copy through eventless transitions. Each fresh QuickJS
  context detects XML after leading whitespace and parses other text as
  JSON before normalizing whitespace, preserving
  spaces in keys and string values. Only a JSON syntax error selects the
  space-normalized string interpretation. Heap and stack failures and
  excessive nesting, string bytes, array length or cumulative property
  count fail evaluation. Parsed objects live only in the working context.
  Forwarding retains the text before whitespace normalization.
  Event and completion envelopes preserve the XML content kind. QuickJS
  exposes the document through `_event.data` with the same DOM limits.
  Typed scalar payloads and CMeta sessions retain their native representation.
  To pass literal text such as `[1]`, select a typed string. Before rolling
  back, remove guards that depend on structured JSON or XML data.
- Named internal parameters and completion data can select or reorder
  fields from the root layout. Only the selected fields are visible on
  `_event.data`. The shared bridge checks each field's offset and native
  type and charges the session's remaining property budget. It uses
  `salts_quickjs_push_cmeta` from the pinned SaltsUtils SDK for booleans,
  strings, integers up to 32 bits and flat structures composed of these.
  The SDK owns the conversion and the context owns the resulting JS values.
  Using its default conversion for every type would change 64-bit integers
  to BigInt and ordinary enums to symbolic strings. The interpreter retains
  numeric conversion, nested property accounting and transactional writes
  for its stricter profile. No new SDK or runtime loader is required.
  For rollback, restore the previous SDK and remove documents that rely
  on projected event fields or normalized text.
- scripts run synchronously; Promise/async work is rejected;
- schema-backed state and the staged supplemental scope are imported into a
  fresh working context and exported transactionally;
- CMeta signed/unsigned values are limited to ECMAScript's exact safe-integer
  range; enum values use the same exact numeric bridge, while nested generic
  sequences are rejected during admission because their type arguments cannot
  be reconstructed from a CMeta element descriptor;
- exception or conversion failure discards the working context and raises
  `error.execution`; timeout/OOM additionally rebuilds the session runtime.

`<script src>` is resolved during workflow admission, before program
publication, by a separate compile-time text resource provider. The optional
CHTTP target can implement that provider with the same resolver and transport
policy. Missing, non-2xx, timed-out, oversized, or invalid script source
rejects the document. Runtime scripts never fetch resources.

HTTP ingress/egress and Bearer handling remain outside TurboSCXML. Scripts
cannot see credentials and cannot initiate network operations. External
effects continue through the existing event-I/O/invoke prepare, commit, and
discard adapters.

## Compatibility and dependencies

- Null and CMeta entry points retain their layout. QuickJS sessions use
  V2 exclusively. Compile options and the shared text adapter remain V1.
- The CMeta data provider returns bytes with an explicit DataBind format.
  The engine owns the format reader and native plan.
- `Salts::CHTTP` is required only by the separately exported optional
  `TurboSCXML::CHttpResource` target. Its blocking client has one progress
  owner and is not shared concurrently between sessions.
- QuickJS is optional and private. Disabled builds retain the current package
  surface and reject `quickjs-sandbox` explicitly.
- The resource adapter is synchronous at the binding boundary. A host that
  needs asynchronous download must resolve immutable workflow resources before
  session execution or provide a bounded synchronous artifact cache.

## Verification

Each feature starts with a failing focused TinyTest and promotes only its
covered W3C rows. The suites exercise the following cases.

- Tests 446 and 558 cover typed arrays and normalized text. Adjacent tests
  check V2 admission, late reentry, provider denial, byte and array limits,
  invalid UTF-8, XML references, cleanup, diagnostic copies and recovery.
- 552: open timing for early and late binding, one decode, exactly-once close,
  environment override suppression, provider/decode/trailing-token failures,
  and bound limits;
- 150/151: declared reuse, undeclared item/index creation, persistence after
  foreach, snapshot iteration, rollback, managed element lifecycle, and slot
  capacity/type conflicts;
- 307: identical runtime status, `error.execution`, and no fabricated value for
  unbound late and missing child paths;
- 301-304: bad `src` rejects admission, root scripts run at load, nested scripts
  run in executable order, script variables are valid locations, transaction
  rollback, API absence, timeout/OOM isolation, and feature-OFF behavior.

Debug/ASan and Release builds, focused tests, complete CTest, strict W3C corpus,
`git diff --check`, and installed C/C++ consumer checks are the completion gate.
