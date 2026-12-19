# VoiceXML support and conformance evidence matrix

## Status

TurboSCXML VoiceXML support is **incubating and profile-specific**. This matrix
states the currently qualified surface; it is not a claim of full VoiceXML 2.0
or VoiceXML 2.1 conformance.

Normative references:

- VoiceXML 2.0: https://www.w3.org/TR/voicexml20/
- VoiceXML 2.1: https://www.w3.org/TR/voicexml21/
- CCXML dialog integration: https://www.w3.org/TR/ccxml/#dialogstart

The SCXML W3C manifest under `tests/w3c/` is **not VoiceXML evidence** and is
never used to promote a row in this matrix.

## Status vocabulary

| Status | Meaning |
| --- | --- |
| **SUPPORTED** | The listed profile/contract is implemented and has executable positive and negative evidence. |
| **PARTIAL** | A deliberate subset is implemented; the restriction is explicit and fail-closed. |
| **UNSUPPORTED** | TurboSCXML deliberately does not implement the surface and does not approximate it. |
| **N/A** | The construct is outside the named profile/provider boundary. |

A SUPPORTED row means only the exact profile and provider contract stated in the
row. Provider availability, media engines, network policy, TTS/ASR/SIP/RTP and
application authorization remain external.

## Executable evidence matrix

Witness notation is `path :: "test name"`.

| Surface | Version | Profile / provider | Status | Positive executable witness | Negative / fail-closed witness | Standards / restriction |
| --- | --- | --- | --- | --- | --- | --- |
| document / form / block / exit | 2.0 | Base | **SUPPORTED** | `tests/voicexml/test_voicexml_program.c :: "compiles explicit exit and empty blocks into ordered rows"` | `tests/voicexml/test_voicexml_program.c :: "requires at least one form and one block per form"` | VoiceXML 2.0 core dialog structure |
| named form entry / fragment handoff | 2.0 | Base | **SUPPORTED** | `tests/voicexml/test_voicexml_session.c :: "starts a literal session at one named form for external fragment handoff"` | `tests/voicexml/test_voicexml_session.c :: "fails a start-at-form request when the compiled form ID is absent"` | VoiceXML 2.0 form identity |
| local and external `goto` | 2.0 | Base + DocumentStore for external documents | **SUPPORTED** | `tests/voicexml/test_voicexml_session.c :: "follows local goto with fetchaudio without entering fetch navigation"`; `tests/voicexml_dialog_manager_test.c :: "Navigation honors an initial source fragment before any external navigation"` | `tests/voicexml/test_voicexml_program.c :: "rejects self and multi-form literal goto cycles before publication"` | VoiceXML 2.0 control transfer; external resource ownership is provider-backed |
| literal GET/POST urlencoded `submit` | 2.0 | Base handoff + SubmitResource | **SUPPORTED** | `tests/voicexml/test_voicexml_program.c :: "retains one POST urlencoded submit target in immutable Program storage"`; `tests/voicexml_submit_resource_test.c :: "encodes one POST body and exact urlencoded content type"` | `tests/voicexml/test_voicexml_program.c :: "rejects unsupported literal submit shapes before publication"` | VoiceXML 2.0 submit; one provider attempt, no implicit POST retry |
| typed variables / assign / clear / conditional executable content | 2.0 | CMeta | **SUPPORTED** | `tests/voicexml/test_voicexml_cmeta_program.c :: "lowers typed declarations actions and block metadata"`; `tests/voicexml/test_voicexml_cmeta_session.c :: "takes the first matching branch and declares only executed vars"` | `tests/voicexml/test_voicexml_cmeta_program.c :: "rejects unknown incompatible and non Boolean semantics"` | CMeta is an explicit typed profile, not ECMAScript emulation |
| directed `field` + `filled` FIA | 2.0 | CMeta + collect provider | **SUPPORTED** | `tests/voicexml/test_voicexml_cmeta_program.c :: "compiles one directed field and literal SRGS grammar into immutable rows"`; `tests/voicexml/test_voicexml_cmeta_session.c :: "runs field filled against the newly staged collect value"` | `tests/voicexml/test_voicexml_cmeta_session.c :: "rejects collect capability mismatch before calling the provider"` | Recognition engine is external and capability-gated |
| scoped catch / throw / rethrow / help / noinput / nomatch / reprompt | 2.0 | CMeta | **SUPPORTED** | `tests/voicexml/test_voicexml_cmeta_session.c :: "breaks equal catch counts by inner scope then source order"` and `"uses the highest eligible count across scopes and counts each prefix once per item"` | `tests/voicexml/test_voicexml_cmeta_session.c :: "turns an uncaught Event into a stable Session failure"` | [Scoped event subset and migration](voicexml-scoped-events.md) |
| prompt text / audio fallback / static SSML | 2.0 | CMeta + prompt/media provider | **SUPPORTED** | `tests/voicexml/test_voicexml_cmeta_session.c :: "reserves one mixed TEXT AUDIO TEXT prompt batch in exact document order"`; `tests/voicexml/test_voicexml_cmeta_session.c :: "projects one static SSML prompt and enforces SSML capability"` | `tests/voicexml/test_voicexml_cmeta_session.c :: "does not call the media provider for no prompt capability mismatch or refusal"` | TurboSCXML projects media; it is not a TTS/audio engine |
| prompt marks / `mark@nameexpr` / timing result | 2.1 | CMeta + prompt/media provider | **SUPPORTED** | `tests/voicexml/test_voicexml_cmeta_session.c :: "evaluates mark nameexpr when the selected prompt is queued and keeps that generation-owned name"`; `tests/voicexml/test_voicexml_cmeta_session.c :: "publishes timed dynamic mark results on completion and snapshots filled fields"` | `tests/voicexml/test_voicexml_cmeta_session.c :: "does not fabricate mark timing when terminal timing is absent"` | VoiceXML 2.1 mark additions; provider-reported timing only |
| prompt `foreach` | 2.1 | CMeta | **SUPPORTED** | `tests/voicexml/test_voicexml_cmeta_session.c :: "expands nested foreach in outer-major order and retains distinct outer item state"` | `tests/voicexml/test_voicexml_cmeta_session.c :: "rejects nested snapshot arena overflow before provider publication"` | Bounded shallow typed snapshots; not arbitrary JS object iteration |
| static grammar and dynamic `grammar@srcexpr` | 2.0 / 2.1 | CMeta + collect provider | **SUPPORTED** | `tests/voicexml/test_voicexml_cmeta_session.c :: "reevaluates field grammar srcexpr for every activation"` | `tests/voicexml/test_voicexml_cmeta_session.c :: "rejects invalid dynamic grammar URI before provider admission"` | Dynamic grammar URI is the VoiceXML 2.1 extension |
| `menu` / `choice` | 2.0 | CMeta + collect provider | **SUPPORTED** | `tests/voicexml/test_voicexml_cmeta_session.c :: "projects static menus through collect ABI and re-arms after a handled Event"` | `tests/voicexml/test_voicexml_cmeta_program.c :: "fails closed for invalid or deferred static menu syntax"` | Exact/approximate speech and explicit grammar require matching provider capability |
| `menu` and `initial` prompt timeout | 2.0 | CMeta + collect provider | **SUPPORTED** | `tests/voicexml/test_voicexml_cmeta_session.c :: "keeps the played prompt timeout if a handler changes its condition before collect"` and `tests/voicexml/test_voicexml_cmeta_session.c :: "selects tapered INITIAL prompts on the shared media request path"` | `tests/voicexml/test_voicexml_cmeta_session.c :: "requires menu timing capability only for the selected timed prompt"` | Exact microseconds. The recognizer owns the silence timer. |
| `initial` mixed initiative | 2.0 | CMeta + collect provider | **SUPPORTED** | `tests/voicexml/test_voicexml_cmeta_session.c :: "commits initial multi-slot semantics and fills every initial before PROCESS"` | `tests/voicexml/test_voicexml_cmeta_session.c :: "fails closed when INITIAL and FIELD owners are simultaneously active"` | Bounded multi-slot typed completion |
| `subdialog` | 2.0 | CMeta + subdialog provider / owner | **SUPPORTED** | `tests/voicexml/test_voicexml_cmeta_session.c :: "atomically binds RETURN_DATA before subdialog and form filled PROCESS"`; `tests/voicexml_subdialog_owner_test.c :: "routes RETURN_EVENT through the parent subdialog scope"` | `tests/voicexml/test_voicexml_cmeta_session.c :: "rejects unknown duplicate and incompatible RETURN_DATA atomically"` | Generation-safe child lifecycle; no hidden worker |
| `record` and owned result lease | 2.0 | CMeta + record provider | **SUPPORTED** | `tests/voicexml/test_voicexml_cmeta_session.c :: "moves one accepted recording lease without copying payload bytes"` | `tests/voicexml/test_voicexml_cmeta_session.c :: "rejects missing record capabilities before provider prepare"` | Recording bytes remain Session-owned; provider capability is explicit |
| `transfer` + VoiceXML 2.1 `transfer@type` | 2.0 / 2.1 | CMeta + transfer provider | **SUPPORTED** | `tests/voicexml/test_voicexml_cmeta_session.c :: "admits VoiceXML 2.1 transfer type and preserves consultation request policy"` | `tests/voicexml/test_voicexml_cmeta_session.c :: "preserves exact transfer connection and unsupported Event names"` | Blind / bridge / consultation are capability-gated |
| CMeta external `data` + typed DataBind decode | 2.1 | CMeta + data provider + DataBind | **SUPPORTED** | `tests/voicexml/test_voicexml_cmeta_session.c :: "evaluates document data srcexpr and ordered POST namelist in source order"`; `tests/voicexml/test_voicexml_cmeta_session.c :: "loads JSON external data into the CMeta root before form execution"` | `tests/voicexml/test_voicexml_cmeta_session.c :: "rolls back staged writes when a dynamic data provider refuses without retry"` | Typed profile only; no DOM approximation |
| QuickJS external `data` | 2.1 | QuickJS + data provider | **PARTIAL** | `tests/voicexml_quickjs_test.c :: "exposes authorized XML through read-only document and form bindings after lease close"` | `tests/voicexml_quickjs_test.c :: "rejects unauthorized or invalid named XML and closes each lease once"` | [Read-only XML binding](voicexml-architecture-design.md#named-xml-data) requires an explicit grant. Unnamed responses are discarded. |
| external QuickJS script `src` / `srcexpr` | 2.0 / 2.1 | QuickJS + ScriptResource | **PARTIAL** | `tests/voicexml_quickjs_test.c :: "executes static and dynamic scripts transactionally and resumes after each action"` | `tests/voicexml_script_resource_test.c :: "rejects invalid external script language shapes before resource admission"` | External script profile only; no persistent browser DOM/global object model |
| QuickJS execution budget | profile contract | QuickJS | **PARTIAL** | `tests/voicexml_quickjs_test.c :: "interrupts a timed-out external script, closes its lease, and rolls back state"`; `tests/voicexml_quickjs_test.c :: "rolls back typed state and closes the lease when external script exhausts the QuickJS heap"` | `docs/specs/quickjs-execution-quota.md` | Heap, stack, result storage and monotonic deadline are enforced; exact deterministic bytecode-instruction quota is not claimed |
| typed CMeta urlencoded submit | 2.0 | CMeta + Session V4 + SubmitResource | **SUPPORTED** | `tests/voicexml/test_voicexml_cmeta_session.c :: "publishes ordered typed POST submit fields through V4 and stops later actions"` | `tests/voicexml/test_voicexml_cmeta_session.c :: "fails unsupported float submit value before publishing the handoff"` | Static target; bounded bool/int/string snapshot; one attempt |
| typed CMeta multipart recording submit | 2.0 / 2.1 policy additions | CMeta + Session V4 + SubmitResource | **SUPPORTED** | `tests/voicexml/test_voicexml_cmeta_session.c :: "publishes ordered scalar-recording-scalar multipart submit with policy and borrowed lease"`; `tests/voicexml_dialog_manager_test.c :: "Submit forwards ordered scalar and recording multipart views through one segmented attempt"` | `tests/voicexml/test_voicexml_cmeta_session.c :: "fails a missing lastresult recording before publishing multipart submit"` | Explicit recording selection only; recording lease remains Session-owned |
| submit timeout / fetchaudio policy | 2.1 policy surface | Generic Session V3/V4 + DialogManager / Store | **SUPPORTED** | `tests/voicexml_dialog_manager_test.c :: "Submit projects submit timeout and brackets one attempt with Store-owned fetchaudio"` | `tests/voicexml_dialog_manager_test.c :: "Submit rejects unsupported submit timeout before fetchaudio or provider admission"` | Timeout capability and fetch-audio provider are explicit; no fallback that drops policy |
| recorded utterance metadata / recording shadows | 2.1 | CMeta + collect provider | **SUPPORTED** | `tests/voicexml/test_voicexml_cmeta_session.c :: "owns recorded-utterance results only after committed recognition"` | `tests/voicexml/test_voicexml_cmeta_session.c :: "rejects recorded-utterance policy outside the explicit bounded contract"` | Generation-owned Session result; stale aliases lose replaced lease |
| CHTTP document resource adapter | deployment option | VoiceXMLDocumentStore + installed CHTTP | **SUPPORTED** | `tests/voicexml_chttp_resource_test.c :: "borrows the underlying CHTTP text lease until document close"` | `tests/voicexml_chttp_resource_test.c :: "fails closed when a per-request timeout cannot be honored"` | Optional adapter only; no CHTTP dependency in VoiceXML core |
| arbitrary VoiceXML DOM / persistent browser-style object graph | 2.0 / 2.1 | Base / CMeta / QuickJS | **UNSUPPORTED** | N/A | `tests/voicexml_quickjs_test.c :: "rejects executable-scope named data before provider admission with the exact Event"` | Only authorized external data at document and form scope has a read-only binding. |
| unsupported elements/attributes outside the selected profile | 2.0 / 2.1 | all | **UNSUPPORTED** | N/A | `tests/voicexml/test_voicexml_program.c :: "rejects unsupported attributes on every admitted element"`; `tests/voicexml/test_voicexml_cmeta_program.c :: "explicitly rejects disabled or deferred syntax and implicit prompt text"` | Fail closed rather than approximate semantics |

## Standards review for IVR deployments

The inventory below covers the 43 element names in [VoiceXML 2.0 §1.4](https://www.w3.org/TR/voicexml20/)
and the eight feature groups in [VoiceXML 2.1 §§2–9](https://www.w3.org/TR/voicexml21/).
Each row identifies the tested subset or a gap. Acceptance of an element
does not establish conformance for all placements, attributes, algorithms
or platform behavior. Apply §F.3 of 2.0 and §C.3 of 2.1 to the assembled
processor, including the SSML and SRGS implementations.

### VoiceXML 2.0 elements

The executable evidence matrix above lists positive and negative cases.
For unsupported constructs see the [CMeta compiler tests](../../tests/voicexml/test_voicexml_cmeta_program.c),
especially “rejects unsupported dialog, prompt and metadata constructs before publication”
and “explicitly rejects disabled or deferred syntax and implicit prompt text”.
A deployment using one of the rejected constructs must stop at document admission.

| Section | Element | Behavior to qualify |
| --- | --- | --- |
| 1.5 | `vxml` | Document and named entry are supported. Verify application-root transitions and final processing with the actual dialog manager. |
| 2.1 | `form` | Ordered selection over admitted form items. Exercise mixed and directed paths separately. |
| 2.2.1 | `menu` | Selected prompt audio, input timing and local event handlers. Test recovery before document handlers. |
| 2.2.2–3 | `choice` | Literal event or navigation targets, generated DTMF and provider-gated speech. Dynamic targets remain unsupported. |
| 2.2.4 | `enumerate` | Unsupported in menu prompts. |
| 2.3.1 | `field` | Directed typed slots and external grammars. Validate the recognizer's actual slot mappings. |
| 2.3.1.3 | `option` | Inline field options are unsupported. |
| 2.3.2 | `block` | Bounded executable content. Implicit spoken text is rejected. |
| 2.3.3 | `initial` | Form grammar, multi-slot recognition, tapered prompts and V2 timing. Test late recognition across timeout. |
| 2.3.4 | `subdialog` | Child generation, parameter binding and terminal result require the configured owner. |
| 2.3.5 | `object` | Custom object execution is unsupported. |
| 2.3.6 | `record` | One result lease. Check capture, duration, termination and release against the recording provider. |
| 2.3.7 | `transfer` | Capability-gated telephony. Confirm call disposition and event mappings on the target switch. |
| 2.4 | `filled` | Check field and form processing order, including simultaneous slot fills. |
| 2.5 | `link` | Link activation is unsupported. |
| 3.1 | `grammar` | External SRGS descriptors. The host must qualify grammar loading, activation, recognition and interpretation. |
| 4.1 | `prompt` | One selected eligible row per attempt. General same-count prompt queueing and implicit prompts remain gaps. |
| 4.1.3 | `audio` | Ordered descriptors with supported fallback content. Playback, fetch and codec support depend on the provider. |
| 4.1.4 | `value` | Dynamic value insertion in prompts is unsupported. |
| 5.2.1 | `throw` | Literal or expression event names in blocks, handlers, filled actions and their conditionals. Message attributes remain unsupported. |
| 5.2.2 | `catch` | Event lists, wildcard, prefix counters and guards. Highest eligible count wins before scope and source order. |
| 5.2.3 | `error` | Shorthand for the error family with the same count and condition rules as other handlers. |
| 5.2.3 | `help` | Scoped handler. Check the intended recognition provider emits the event. |
| 5.2.3 | `noinput` | Owner dispatches timeout. Menu and admitted INITIAL work settle before a handled retry. |
| 5.2.3 | `nomatch` | Owner dispatches recognition failure. Verify count escalation independently of silence. |
| 5.3.1 | `var` | Declarations require admitted typed storage and scope limits. |
| 5.3.2 | `assign` | Typed or backend-evaluated assignment within a transaction. |
| 5.3.3 | `clear` | Test the affected items and retry counters after commit and rollback. |
| 5.3.4 | `if` | Bounded condition evaluation. Verify expression errors in the chosen backend. |
| 5.3.4 | `elseif` | Ordered branches use the same transaction as the enclosing block. |
| 5.3.4 | `else` | Fallback branch within the supported conditional structure. |
| 5.3.6 | `reprompt` | One-shot owner signal. Polling the flag does not start an attempt. |
| 5.3.7 | `goto` | Local or resource-backed handoff. Host resolution and navigation limits apply. |
| 5.3.8 | `submit` | Supported field encodings and explicit recording selection. Check ambiguous POST failures without replay. |
| 5.3.9 | `exit` | Session terminal state and bounded exit results. |
| 5.3.10 | `return` | Namelist, literal event or string `eventexpr` through the child owner. Message attributes remain unsupported. |
| 5.3.11 | `disconnect` | Terminal control routed to the telephony owner. Validate final processing on hangup. |
| 5.3.12 | `script` | Opt-in QuickJS execution with engine and resource limits. |
| 5.3.13 | `log` | Executable logging element is unsupported. |
| 6.2.1 | `meta` | CMeta admits descriptive name/content pairs at document scope. HTTP response headers remain unsupported. |
| 6.2.2 | `metadata` | Foreign XML metadata at document scope is descriptive only. No execution or schema interpretation. |
| 6.3 | `property` | Individual fetch and recording policies are supported. Check every required property and precedence rule. |
| 6.4 | `param` | Bounded subdialog binding. Object parameters have no object runtime. |

### VoiceXML 2.1 additions

| Section | Feature | Evidence and remaining boundary |
| --- | --- | --- |
| 2 | Dynamic grammar source | Fields, forms and menu choices project `srcexpr` per activation. Test the resolver and grammar provider with production grammars. |
| 3 | Dynamic script source | The QuickJS resource path evaluates approved scripts under explicit limits. |
| 4 | Prompt marks | The media provider supplies playback timing. Verify mark order and timing during barge-in. |
| 5 | Data | Typed DataBind and bounded QuickJS XML reads at document/form scope. The complete Appendix D interface and executable-scope bindings remain gaps. |
| 6 | Iteration | Bounded prompt snapshots. General ECMAScript array iteration in arbitrary executable content remains outside this evidence. |
| 7 | Recorded utterance | Explicit recognition recording policy and leases. Validate actual formats, duration and cancellation. |
| 8 | Disconnect results | Typed namelist snapshots are covered by the [terminal control contract](voicexml-terminal-control.md). |
| 9 | Transfer type | Blind, bridge and consultation require matching provider capabilities and end-to-end switch tests. |

### Release checks on Linux and Windows

- **HIGH** Compile the deployed documents and verify every required capability
  against the actual providers before routing calls. Verify all three
  [collect request contracts](voicexml-prompt-timeout.md) against the same SDK.
- **HIGH** Run silence, no match, recognition at timeout, barge-in, hangup,
  audio failure, transfer and network interruption on real routes. Observe
  one terminal outcome, no duplicate submit and no callbacks after teardown.
  The [DialogManager](../../tests/voicexml_dialog_manager_test.c) and
  [CNet](../../tests/scxml_cnet_domain_fence_test.c) suites cover local lifecycle
  paths. They cannot establish call quality or remote service behavior.
- **HIGH** Capture the tested SHA, architecture, provider versions, arrival
  rate, peak active dialogs, latency percentiles, resident memory, open handles
  and queue limits under sustained traffic. Check against agreed service
  objectives and confirm resources return to baseline after drain.
  The shared-program Session test starts eight owner threads with 256
  independent samples each. It reports nearest-rank P50 and P99 from
  `hrtime()` in nanoseconds, from initialization through prompt playback
  admission, timeout, retry, stale rejection, terminal choice and teardown.
  Compilation and thread startup are excluded. Playback and collection
  use local test adapters. These measurements do not cover network latency,
  peak concurrency, sustained traffic or a production capacity objective.
- **MED** Reproduce with `slate build --preset full --compiler llvm-mingw --tests --build-dir out/production-review-full`
  and `slate test --preset full --compiler llvm-mingw --build-dir out/production-review-full`
  on Windows x64. Use [Native SDK CI](../../.github/workflows/native-sdk-ci.yml)
  for the Linux Clang, Windows LLVM-MinGW and Linux ASan/UBSan jobs on the
  exact commit. Keep [SCXML corpus results](../../tests/w3c/README.md) separate
  from the VoiceXML element inventory.

## Profile capability summary

| Capability | Base | CMeta | Standalone QuickJS |
| --- | --- | --- | --- |
| immutable form/block/control core | yes | yes | yes |
| typed application state | no | yes | via transactional CMeta bridge |
| fields / FIA / Events | no | yes | no |
| prompt / collect / media provider projection | no | yes | no |
| data response decode into application state | no | yes, DataBind | no; response discarded |
| external JavaScript execution | no | no | yes, opt-in |
| submit scalar snapshot | literal zero-field only | yes | current generic handoff only |
| recording multipart submit | no | yes | no |
| arbitrary DOM | no | no | no |

The standalone QuickJS column covers the script profile. The separate
[QuickJS FIA suite](../../tests/voicexml_quickjs_fia_test.c) exercises a CMeta
dialog with the QuickJS expression backend, including transactional menu
timeout selection. Its results apply to that composition only.

## Provenance policy

### Current rows

All executable witnesses referenced above are **locally authored repository
tests**. No upstream VoiceXML implementation-report test body, assertion text,
fixture, or corpus has been copied into this matrix or into the cited local
tests for the purpose of claiming support.

The W3C documents above are normative standards references only.

The separate SCXML W3C corpus / manifest is intentionally excluded from
VoiceXML evidence because SCXML and VoiceXML are different language surfaces.

### Future upstream-derived rows

If an upstream VoiceXML implementation-report or third-party corpus case is
introduced, its row must record all of the following before it may become
SUPPORTED/PASS:

1. exact source URL/document;
2. upstream test or assertion identifier;
3. license / redistribution provenance;
4. description of the local transformation;
5. local executable witness that preserves the upstream assertion;
6. any deliberate profile restriction that changes applicability.

A source URL without a local executable witness is evidence for provenance, not
evidence for support.

## Bounded hardening evidence

The following local tests supplement the language rows without adding normative
VoiceXML coverage. The [bounded fuzz guide](../../tests/fuzz/README.md) records
the corpus provenance, exact limits and reproduction commands.

| Surface | Executable evidence | Qualification limit |
| --- | --- | --- |
| Base and CMeta compiler / Session publication | `voicexml_base_fuzz_smoke`, `voicexml_cmeta_fuzz_smoke` | Base mutations compile and initialize only; runtime starts use fixed safe seeds. CMeta runtime has a 128-step bound. |
| DocumentStore and SubmitResource boundaries | `voicexml_resource_fuzz_smoke` | Local inert adapters; versioned request prefixes, exact body/segment/part budgets, timeout and fetch-audio admission. No external I/O. |
| QuickJS compiler options and static script metadata | `voicexml_quickjs_fuzz_smoke`, `voicexml_quickjs_test` group "static script metadata admission" | Compile-option size/data-limit sweeps and fixed invalid metadata rejection; arbitrary mutated JavaScript is not executed. |

`TURBOSCXML_ENABLE_FUZZ_TESTS=ON` registers available targets under the CTest
`voicexml-fuzz` label. CMeta and QuickJS targets follow their feature switches;
each target has a 30-second watchdog. The existing Native SDK CI ASan+UBSan
job enables the bounded smoke tests. This is deterministic regression coverage,
not exhaustive fuzzing or a third-party VoiceXML conformance corpus.

CCXML DialogManager transactions and Component/Host Actor lifecycle remain
integration evidence, separately described in the
[DialogManager contract](voicexml-dialog-manager.md) and
[VoiceXML architecture](voicexml-architecture-design.md#independent-host-active-object).
They do not promote an unsupported language row to SUPPORTED.

## Support claim boundary

This matrix is the support truth for the incubating VoiceXML runtime. It does
not imply:

- full VoiceXML 2.0 or 2.1 conformance;
- built-in TTS, ASR, SIP, RTP or media transport;
- built-in network authorization, redirect or host policy;
- DOM compatibility;
- hidden retries for POST;
- unbounded runtime/provider queues;
- a deterministic QuickJS instruction counter not provided by the selected
  engine contract.

The canonical ownership and dependency model remains
[VoiceXML architecture](voicexml-architecture-design.md). Security policy,
bounded fuzzing and supported build-option qualification remain tracked by
issue #51.
