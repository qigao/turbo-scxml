# Split SDK CI migration

This branch replaces the October monolithic NuGet graph with the released split
SDK graph, following [TurboWasm native CI](https://github.com/qigao/turbowasm/blob/master/.github/workflows/ci.yml).
SDK archive identities (version, producer, manifest, digest and size) come from
the upstream lock; TurboDB is not a TurboSCXML dependency. The lock contains
only the seven ordinary released SDK profiles.

- Shared vcpkg-cache v0.1.9 installed target archives and verified curl transport.
- Seven architecture-matched Release configurations: Linux and Windows x64/ARM64,
  macOS ARM64, Android x64/ARM64. Windows uses llvm-mingw; native POSIX uses runner Clang.
- Linux ASan+UBSan instruments TurboSCXML against ordinary released SDKs; it does
  not qualify uninstrumented dependency internals.
- TSan remains an owner-repository source qualification activity, not a mandatory
  downstream SDK artifact or release gate. No instrumented dependency downloads
  or mixed-instrumentation TSan claims. Historical successful TSan runs remain
  evidence for their original snapshots only.
- Use CNet 0.1.23 and CHttp 0.1.7 ordinary SDKs. CHttp 0.1.7 was built against
  CNet 0.1.22; CNet's 0.1.23 source changes are release metadata and test
  fixtures only. The actual binary combination still requires native regression.
  Report a reproducible downstream integration defect in TurboSCXML; if its
  owning implementation is upstream, file or link the issue in that repository
  with exact source, SDK versions and CI evidence. Do not demand a new release
  merely to supply an instrumented profile.
- Full native language, W3C, Plugin, ACE Component, Host, CNet and HTTP tests; Android cross-build
  only. Additional Linux core run disables QuickJS/Plugin/ACE Component/HTTP.
- Native CTest gates only. No installer, installed-consumer, CMake ABI probe,
  NuGet/Mono restore or fallback to old SDKs.

## CMeta 0.1.11 ACE boundary

Component scopes now directly own a canonical ServiceHost scope. ServiceHost is
the sole generation/DSO-lease owner; Configurator owns static deployments and
typed provider bindings. Dynamic fixtures publish the current
`salts.service_host.provider.v2` contract and use the current Configurator
provider binding ABI. The TurboSCXML scope still prevents release while Event
I/O or Invoke adapters remain bound, and releases only after quiescence. No
compatibility aliases, legacy provider contracts or duplicate generation
runtime are introduced.

The full CI matrix enables the Component bridge and its existing executable
static/DSO, typed interceptor, CNet Invoke/ACT, and VoiceXML DialogManager
tests. The minimal core profile explicitly disables Component. The
ServiceHost migration remains subject to successful native tests and
sanitizer runs; a green build of the earlier Component-disabled graph is not
evidence for this stage.

Local builds and CI use the same root CMakePresets.json. Historical design notes
may record earlier SDK contracts; current build and ABI instructions are in README.

## CHTTP 0.1.6 Application boundary

The raw Server lifecycle/route functions are private to CHTTP 0.1.6. BasicHTTP ingress is now a reflected CHttp::App controller with one explicit bounded worker configuration (one worker is required for the shared decode scratch). CHTTP owns listener, request snapshots, response publication, worker drain and the Configurator receiver. SCXML retains its existing Session/mailbox and egress owner. The App receives the remaining stop deadline; a retained App handle blocks processor destruction. Real loopback tests use the public App API rather than private server headers. All consumers must rebuild for the revised processor configuration layout; no old ABI fallback is supplied.

## Dynamic Provider admission

CI #700 passed static Component tests, but ServiceHost rejected DSO providers with legacy R/V method rows. All public SCXML provider interfaces and the test-only CNet probe now publish explicit FunctionDesc/FunctionAbi, enum/scalar and borrowed pointer direction metadata with stable native type identities. ServiceHost's strict dynamic admission remains unchanged. Windows' RPC header uuid_t macro is isolated in the Winsock-only test translation unit; no UUID ABI alias is introduced.
