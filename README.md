# TurboSCXML

**W3C SCXML compiled to Salts CFlow Statechart execution.**

TurboSCXML is the state-machine/statechart application layer of the Salts ecosystem. It compiles SCXML documents into CFlow Statechart programs and provides bounded, versioned host-event I/O, invocation, and CMeta data-model integration.

The core design rule is simple:

```text
SCXML syntax / semantics
        ↓
TurboSCXML compiler + session
        ↓
Salts CFlow Statechart
        ↓
explicit bounded execution
```

TurboSCXML does not create a second state-machine runtime beside CFlow.

**Tags:** C11 · SCXML · state-machine · statechart · W3C · CFlow · CMeta · CCXML · VoiceXML · event-driven

## Built on Salts

TurboSCXML reuses the Salts execution and type foundations:

- **CFlow** for Machine/Statechart semantics and execution.
- **CMeta** for typed data-model and provider-interface reflection.
- **CSerde** for the canonical token stream used at resource boundaries.
- **DataBind** from SaltsUtils for bounded CMeta-native data binding.
- **Core** for common systems support.
- **TinyTest** for repository tests.

Parser/query and HTTP ownership follow the current ecosystem boundary:

- **SaltsBase** owns Core, CSerde, XML Parser, QueryVM and NativeIO.
- **CMeta** owns CFlow, Provider and ACE ServiceHost/Configurator.
- **SaltsUtils** owns DataBind (`Salts::DataBind`); **SaltsCNet** owns CNet.
- **CHTTP** owns HTTP client/server infrastructure through the standalone `CHttp::*` package targets.

TurboSCXML resolves those packages explicitly from their installed roots and does not fall back to the former core-Salts ownership model.

## Ecosystem role

```text
Salts
  ├── CMeta
  └── CFlow Statechart
        ↓
    TurboSCXML
        ↓
 SCXML / CCXML / VoiceXML applications
```

TurboSCXML belongs in the **framework/application layer**, not in the Salts kernel.

The dependency direction must remain one-way:

```text
TurboSCXML
  -> SaltsBase (Core, XML Parser, QueryVM, CSerde)
  -> CMeta (CFlow, ACE)
  -> SaltsUtils (DataBind), SaltsCNet (optional transport)
  -> standalone CHTTP only when an HTTP adapter is enabled
```

CFlow must remain independent of XML and SCXML.

### XML document vs typed-data boundary

Language documents and external typed data intentionally use separate paths:

```text
SCXML / CCXML / VoiceXML bytes
  -> Salts XmlParser
  -> TurboSCXML W3C semantic compiler

CMeta <data src> resource bytes
  -> explicit DataBind format provider
  -> CSerde
  -> precompiled DataBindNativePlan
  -> CMeta-native session state

SCXML QuickJS <data src> authorized UTF-8
  -> JSON or normalized text -> typed field or script variable
  -> explicitly authorized XML -> read-only DOM in a script variable
```

Typed XML resources use the DataBind XML provider. The SCXML and VoiceXML
QuickJS profiles share a read-only DOM projection built with Salts XmlParser.

See [SCXML XML parsing and DataBind boundary](docs/specs/scxml-xml-databind-boundary.md).

### Static Provider reflection and Component composition

Stateful Event I/O, Invoke and resource providers keep the existing bounded
adapter ABI used by sessions, while canonical provider identity is expressed as
CMeta Interface `{self,vtable}` contracts. Existing static adapters can be
projected into those interfaces, and Interface implementations can be bridged
back into the same session-facing adapters.

TurboSCXML uses statically linked Component Providers, bound through the
current CMeta/ACE ServiceHost scope. The former Plugin/DSO bridge is removed;
there is no dynamic loading, legacy provider fallback or compatibility alias.

See [CMeta provider interfaces](docs/specs/scxml-cmeta-provider-interfaces.md).

The CCXML/VoiceXML lifecycle bridge, including bounded asynchronous CMeta progress, is documented in [VoiceXML dialog manager](docs/specs/voicexml-dialog-manager.md).

Multi-document URI resolution and the bounded immutable cache are documented in [VoiceXML document store](docs/specs/voicexml-document-store.md).

The optional CHTTP document projection is documented in [VoiceXML CHTTP document resource](docs/specs/voicexml-chttp-resource.md).

## Repository ownership

TurboSCXML owns:

- SCXML language semantic compilation over Salts XmlParser syntax views;
- SCXML session lifecycle;
- host-event/invocation adapter contracts;
- CMeta data-model adaptation;
- CCXML support;
- VoiceXML profiles;
- W3C conformance fixtures/corpus;
- optional HTTP resource/Event I/O adapters.

TurboSCXML does not own:

- the generic CFlow Statechart runtime;
- CMeta;
- generic parser/query infrastructure;
- generic HTTP infrastructure;
- product authentication/persistence/deployment policy.

## Public components

| Slate target | Responsibility |
| --- | --- |
| `turbo_scxml` | SCXML compiler/session/runtime facade over CFlow Statechart, including CMeta provider bridges |
| `turbo_scxml_component` | ACE ServiceHost-scoped Provider composition, SCXML DataBind resources and VoiceXML document/script/data adapters |
| `turbo_scxml_host` | provider-neutral bounded session routing |
| `turbo_scxml_cnet_event_io` | owner-driven CNet Event I/O |
| `turbo_ccxml` | CCXML layer |
| `turbo_voicexml` | bounded VoiceXML core profile |
| `turbo_voicexml_dialog_manager` | bounded CCXML dialogprepare/start/terminate bridge over the VoiceXML core |
| `turbo_voicexml_document_store` | bounded URI resolution + immutable VoiceXML document/program cache |
| `turbo_voicexml_chttp_resource` | optional CHTTP-backed VoiceXML document provider bridge |
| `turbo_voicexml_cmeta` | optional CMeta-backed VoiceXML data-model profile |
| `turbo_scxml_chttp_resource` | optional host-authorized HTTP resource adapter |
| `turbo_scxml_chttp_event_io` | optional BasicHTTP Event I/O processor |

The public C API is available through:

```c
#include <scxml/scxml.h>
#include <scxml/provider.h> /* optional CMeta provider-interface surface */
#include <voicexml/dialog_manager.h> /* optional CCXML/VoiceXML dialog lifecycle bridge */
#include <voicexml/document_store.h> /* bounded multi-document URI/cache owner */
#include <voicexml/chttp_resource.h> /* optional CHTTP document provider */
```

Functions and types use the `scxml_*` naming convention.

## SCXML execution model

TurboSCXML compiles source documents into immutable program state and creates explicit session state for execution.

The model is intentionally bounded and caller-driven:

- program ownership is explicit;
- session ownership is explicit;
- host events are explicit inputs;
- no hidden worker/event-loop is created by the core;
- statechart execution is delegated to CFlow semantics;
- adapters remain versioned boundaries rather than implicit global services.

## Build

Use Slate 0.1.26, Ninja and SDKs for the target compiler and architecture.
Set their roots in the process environment or copy `.env.example` to `.env`.
Use a separate build directory for each SDK, compiler and preset combination.

### Upstream dependency versions

| Package | Version | Installed root |
| --- | --- | --- |
| SaltsBase | 0.1.17 | `SALTS_BASE_ROOT` |
| CMeta | 0.1.19 | `CMETA_ROOT` |
| SaltsUtils | 0.1.20 | `SALTS_UTILS_ROOT` |
| SaltsCNet | 0.1.32 | `SALTS_CNET_ROOT` |
| CHttp | 0.2.10 | `CHTTP_ROOT` |
| vcpkg-cache | 0.1.9 | `VCPKG_INSTALLED_DIR` (MSVC uses `VCPKG_INSTALLED_DIR_MSVC`) |

[The release lock](ci/sdk-lock.json) records upstream producer commits, archive digests
and the host Slate executables. CI uses Python 3.12 and the release-matched
vcpkg-cache checkout to restore these inputs. Select MSVC roots in a VS developer
shell or LLVM-MinGW roots with `LLVM_MINGW_ROOT`. Android uses NDK API 26 and
`ANDROID_NDK_TOOLCHAIN_DIR`.

| Preset | Features |
| --- | --- |
| `base` | SCXML, CCXML and the VoiceXML core and resource owners |
| `release` | Base plus VoiceXML CMeta and subdialog ownership |
| `quickjs`, `resource`, `event-io`, `chttp` | Release plus the selected script or HTTP adapters |
| `component`, `host`, `cnet` | Static ACE Component, Host routing, or Host with CNet Event I/O |
| `full` | All public language and transport targets |
| `ci-core` | VoiceXML CMeta, Host and CNet |
| `full-asan` | Full graph and deterministic fuzz suites with Linux Clang ASan+UBSan |

[Profiles.json](slates/Profiles.json) also defines combinations such as
`quickjs-chttp` and `base-quickjs-resource`. Build, test and stage all public
targets on Windows LLVM-MinGW with:

```sh
slate build --preset full --compiler llvm-mingw --build-dir build/mingw-full --tests
slate test --preset full --compiler llvm-mingw --build-dir build/mingw-full
slate install --preset full --compiler llvm-mingw --build-dir build/mingw-full --components runtime,dev --prefix stage/full
```

For native Linux x64 select `--platform linux-x64 --compiler clang`. For Android
ARM64 select `--platform android-arm64 --compiler clang` on the build and install
commands. Native CI runs the W3C corpus and module tests. Android CI cross-builds
and checks the load alignment of packaged shared libraries.

### SDK consumption

Set `TURBOSCXML_ROOT` to the installed prefix. Import the desired package
alongside the matching upstream packages in the downstream `slate.json`:

```json
{
  "env": ["TURBOSCXML_ROOT"],
  "libraries": ["${envPath:TURBOSCXML_ROOT}/share/slate/turbo_scxml/pkg.json"]
}
```

Add `"deps": ["turbo_scxml"]` to the consuming target's `public` or `private`
section. Each installed `pkg.json` declares its upstream dependency versions.

## Optional QuickJS profile

The `quickjs` and `full` presets enable the bounded QuickJS-NG profiles. They import
`salts_quickjs_binding`, the Slate export of `Salts::QuickJS` from SaltsUtils.

| Profile | Public entry |
| --- | --- |
| SCXML datamodel | `turbo_scxml`, `<scxml/scxml.h>` |
| CCXML conditions and dynamic strings | `turbo_ccxml_quickjs`, `<ccxml/quickjs.h>` |
| VoiceXML datamodel | `turbo_voicexml_quickjs`, `<voicexml/quickjs.h>` |

SCXML QuickJS callers must rebuild with `scxml_quickjs_session_options_v2`.
For `<data src>`, supply a session data adapter and byte limit separately
from the compile-time script adapter. The new trailing V2 field
`allow_data_xml_dom` defaults to false. Enable it only for a provider that
authorizes the caller to read the returned XML. The
[migration example and error handling](docs/specs/scxml-remaining-conformance-design.md#quickjs-data-resources)
cover authorization, binding time, read-only DOM access, script-owned
objects and functions, JSON and normalized UTF-8 text.

CCXML imports the current CMeta state and `event$` into a fresh context for each
evaluation. Conditions use JavaScript truth conversion; dynamic destinations
and dialog sources require nonempty strings. CMeta retains transactional ID
writeback ownership; JavaScript mutations are discarded. See the
[expression adapter contract and example](docs/specs/ccxml-dynamic-string-expression-design.md#quickjs-ng-adapter)
for bounds, lifetime rules and unsupported syntax.

Native CCXML and VoiceXML QuickJS tests cover event import, rollback, resource leases and shutdown.

For CCXML-hosted VoiceXML, pair the DocumentStore compiler with a Session
factory and its bounded script callback. DialogManager then advances external
scripts across navigation and submit responses through its existing serialized
progress loop. See the [profile-neutral script integration example](docs/specs/voicexml-dialog-manager.md#profile-neutral-script-progress).
For asynchronous CMeta media, supply the factory's `run_ready`/`quiesce` pair:
forward progress to `vxml_session_cmeta_run_ready`, and stop/join completion
producers in the barrier before Session replacement or release.

SCXML, CCXML and both VoiceXML QuickJS execution profiles share one collection
conversion path. A sequence must have a concrete CMeta storage/element
descriptor and ordered collection borrow operations. Import uses CMeta's
borrow cursor, export uses the bounded CMeta collector; no abstract
`cmeta_data_sequence`/declared-type inference or selectable legacy conversion
adapter remains. Generated typed CSTL providers can supply these descriptors
directly. Nested collections remain outside the admitted QuickJS profile.

SCXML native `<foreach>` uses the same concrete CollectionOps contract.
The existing location compiler resolves the sequence and its exact element
descriptor once. Foreach borrows ordered elements at entry and constructs an
independently owned bounded snapshot before executing any body action. The
body can change the original collection without invalidating the snapshot.
Native copy/move/destroy traits still govern owned elements, including
failure cleanup and transactional replacement. No generic container-header
or declared-type recovery path remains in Foreach.

QuickJS owning records require complete `cmeta_reflect_value` schemas and
CMeta's canonical fieldwise copy/move/cleanup. Read-only reflection VIEWs and
legacy partial record schemas cannot own transaction snapshots. For a VoiceXML
state that contains hidden native resources, declare the backing object's
`state_owner` TypeDesc with complete native copy/move/destroy traits and the
actual embedded visible VALUE at `state_root_offset`. Only the visible
subobject is imported/exported; the complete native object is copied, moved,
destroyed and returned by the session-state accessor. No lifecycle is inferred
from the DataDesc ABI. The current compile/session option layouts are required;
historical prefixes are rejected, while optional data support is controlled by
explicit bounds. Invalid owner/projection contracts fail at compilation and
the entire backing object counts toward `max_snapshot_bytes`. Allocation and
state-copy failures remain runtime errors.
SCXML additionally requires native storage traits for CFlow Statechart state
ownership. A generated reflection descriptor alone is insufficient there:
SCXML QuickJS compilation returns `SCXML_INVALID_ARGUMENT` before acquiring
script resources if the root lacks native copy/move/destroy support (or its
trivial equivalent). Compilation also checks the shared snapshot lifecycle:
native storage traits do not make a reflection VIEW, or a VALUE containing
a nested VIEW, eligible for an owning transaction snapshot.

The feature is optional and does not redefine the core CFlow Statechart ownership boundary.

## Optional CHTTP adapters

Two optional adapters exist:

- `turbo_scxml_chttp_resource` — host-authorized synchronous resource access.
- `turbo_scxml_chttp_event_io` — bounded BasicHTTP Event I/O.

They are adapter layers only. HTTP ownership belongs to the standalone CHTTP package.

`turbo_scxml_chttp_resource` publicly depends on `chttp_client`. `turbo_scxml_chttp_event_io` publicly depends on `chttp_client`, `chttp_app` and `chttp_server`. The old `Salts::CHTTP` ownership assumption is not used.

## VoiceXML core profile

TurboSCXML also exports:

```text
<voicexml/voicexml.h>
turbo_voicexml
```

The current VoiceXML core is an intentionally bounded, non-media profile. It does not claim full VoiceXML 2.0/2.1 conformance.

Current profile support and executable witnesses are tracked in [VoiceXML support and conformance evidence matrix](docs/specs/voicexml-support-matrix.md).

The current source requires the [V3 collect adapter and menu request](docs/specs/voicexml-menu-collect.md#migrating-to-v3)
and [V2 initial request](docs/specs/voicexml-initial-prompts.md#input-timing).
Rebuild collect providers and callers together before deploying prompt timing.

Its accepted document subset is explicit and fail-fast. Programs and sessions have single-owner handles, no implicit thread creation, and deterministic lifecycle transitions.

A successful compile owns an immutable representation independent of the source buffer. A session borrows its program, so the program must outlive the session.

## VoiceXML CMeta profile

The `release` and `full` presets also export the VoiceXML CMeta package.

```text
<voicexml/cmeta.h>
turbo_voicexml_cmeta
```

This profile integrates VoiceXML data-model behavior with CMeta while preserving the same explicit program/session ownership rules.

## Design principles

- **One state-machine foundation.** SCXML lowers to CFlow Statechart; it does not create a parallel execution kernel.
- **Explicit ownership.** Programs, sessions, adapters, and results have concrete owners/lifetimes.
- **Bounded execution.** Limits and host-driven progress remain visible.
- **Fail-fast syntax/semantics.** Unsupported or invalid structures are rejected rather than approximated.
- **No hidden I/O runtime.** Core execution is caller-driven; transport adapters are explicit.
- **Acyclic package boundaries.** Salts does not depend on TurboSCXML.
- **Separate domain ownership.** XML/query and HTTP infrastructure remain owned by their ecosystem packages.

---

**Salts CFlow provides the Statechart machine. TurboSCXML provides W3C SCXML semantics on top of it.**

## Refactoring principles

See [AGENTS.md](AGENTS.md) for the mandatory single-implementation/API,
direct migration, fail-fast, production-boundary and behavior-based testing
rules.

CMeta compilation uses only `scxml_compile_cmeta_v4()` and its V4 options.
Custom actions use exact FunctionDesc/FunctionAbi rows; every external data
initializer owns a precompiled DataBindNativePlan. CMeta Session initialization
uses only `scxml_session_init_cmeta_v5()`, including initial state, environment
overrides and raw DataBind resource acquisition. No earlier aliases or runtime
plan-building fallbacks remain.

## ACE provider qualification

`turbo_scxml_component` uses `cmeta_ace` for ServiceHost generation and scope
ownership. Configurator builds the static Provider graph with exact
reflected native ABI. Session adapters borrow scoped providers and must
settle before their generation can drain.

The full native CI runs static Component, typed interceptor, CNet request
and domain lifecycle, and VoiceXML DialogManager/Actor suites, including
ASan+UBSan. Existing tests exercise static Invoke generation publication,
real CNet operation completion during cancellation, Host endpoint reuse,
and direct NativeIO ACT reuse with Session/scope retirement. The CNet and
direct ACT cases are distinct witnesses, not one operation identity.

See [split SDK CI](docs/specs/split-sdk-ci.md) and
[Provider interfaces](docs/specs/scxml-cmeta-provider-interfaces.md).

## SDK artifacts

The native CI stages the seven Release SDKs only after the platform's build and
applicable native tests pass. Each archive includes headers, static libraries,
Slate package metadata, notices, the SDK lock and producer provenance. These are
SDKs, not standalone runtime bundles. They require the matching external SDK
family. A release bundle is assembled only after the entire CI matrix passes;
the manifest and SHA256SUMS bind its seven archives to the producer run.

### Migration from 0.1.2 to 0.2.0

Rebuild applications and providers together. This release changes the native ABI.

- Use the [VoiceXML V3 Collect adapter and menu request](docs/specs/voicexml-menu-collect.md#migrating-to-v3)
  and [V2 initial request](docs/specs/voicexml-initial-prompts.md#input-timing)
  to preserve prompt timeouts. Review overlapping event handlers for the new
  count, scope and document order rules.
- Initialize SCXML QuickJS sessions with `scxml_quickjs_session_options_v2`.
  Authorize external data independently of scripts. Keep XML DOM access
  disabled unless the provider grants read access. See the
  [data resource migration guide](docs/specs/scxml-remaining-conformance-design.md#quickjs-data-resources).

### Migration from 0.1.1 to 0.1.2

Build with Slate 0.1.26 and replace downstream CMake package imports with the
installed Slate target metadata. The SaltsUtils SDK provides the QuickJS
binding. See [SDK consumption](#sdk-consumption) and the
[upstream version table](#upstream-dependency-versions).

Rebuild CCXML and VoiceXML callers against the new headers. The layout of
`ccxml_event` now includes the dialog ID, typed result and error reason.
Copy any result data you retain after synchronous dispatch. SCXML callers
continue to use `scxml_compile_cmeta_v4` and `scxml_session_init_cmeta_v5`.

### Migration from 0.1.0 to 0.1.1

0.1.1 is a pre-1.0 SDK revision with deliberate source/ABI breaks, not an
ABI-compatible patch for prebuilt applications. Rebuild callers against the
matching static SDK family and its included dependency lock.

- Use current CMeta/ACE static Providers and scoped ServiceHost ownership;
  the former TurboSCXML Plugin/DSO graph is gone.
- Use `scxml_compile_cmeta_v4` and `scxml_session_init_cmeta_v5`. Replace V1–V4 session options with `scxml_cmeta_session_options_v5` and use
  the exact current option/descriptor shapes and concrete reflection lifecycle.
- Use `vxml_session_submit_v4`, `vxml_session_navigation_request` and
  `vxml_dialog_manager_init_v4`. Migrate old submit/navigation projections
  and manager configurations directly.
- Use the VoiceXML V2 Collect adapter,
  the V2 PromptMedia adapter and V3 completion/progress records.
- Rebuild CCXML callers against the current exact datamodel and telephony
  adapter contracts.

The consolidation is tracked in [#320](https://github.com/qigao/turbo-scxml/issues/320)
and was qualified on main at
[`f02fe87e`](https://github.com/qigao/turbo-scxml/commit/f02fe87e29df4b209f9849fbfd72980c0f5ea163)
by [Native SDK CI #793](https://github.com/qigao/turbo-scxml/actions/runs/46280178642).
The published [0.1.1 SDK](https://github.com/qigao/turbo-scxml/releases/tag/v0.1.1)
identifies its release producer and source commit.

### Publishing an SDK release

Use the **Publish native SDK** workflow on `main` with a successful
`Native SDK CI` main push run ID and its project version (`X.Y.Z`).
The default `publish=false` verifies the original producer's artifact, source,
dependency lock, manifest, tar contents and checksums without writing a release.
Set `publish=true` to create a new draft, upload and verify all nine release
assets (seven SDK archives, manifest, SHA256SUMS), create the exact producer
source tag, and make the release public. Existing tags/releases are never
overwritten; any failed draft upload requires explicit maintainer cleanup.
No release is triggered by pull requests or ordinary pushes.

```sh
gh workflow run release-sdk.yml --ref main -f version=0.2.0 -f producer_run="$PRODUCER_RUN" -f publish=false
```

Set `PRODUCER_RUN` to the successful **main push** Native SDK CI run ID
for the version being released. After verification and explicit publication
approval, invoke the same workflow with `publish=true` and the same run ID.
