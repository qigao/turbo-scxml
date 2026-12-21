# Split SDK CI migration

This branch replaces the October monolithic NuGet graph with the released split
SDK graph, following [TurboWasm native CI](https://github.com/qigao/turbowasm/blob/master/.github/workflows/ci.yml).
SDK archive identities (version, producer, manifest, digest and size) come from
the upstream lock; TurboDB is not a TurboSCXML dependency. The lock contains
only the seven ordinary released SDK profiles.

- Shared vcpkg-cache v0.1.9 installed target archives and verified curl transport.
- [SaltsBase 0.1.17 was reissued](https://github.com/qigao/salts-base/releases/tag/v0.1.17).
  Use release 484809237. Its [producer](https://github.com/qigao/salts-base/actions/runs/49800663010)
  tested the same source tree as [the tagged commit](https://github.com/qigao/salts-base/commit/fa81cc8dabc857916cce6b21986821708721c091).
  Keep a separate installation and build directory for the reissue. Verify the
  manifest and archive digests against the lock even when the version matches.
- Seven architecture-matched Release configurations: Linux and Windows x64/ARM64,
  macOS ARM64, Android x64/ARM64. Windows uses llvm-mingw; native POSIX uses runner Clang.
- Linux ASan+UBSan instruments TurboSCXML against ordinary released SDKs; it does
  not qualify uninstrumented dependency internals.
- TSan remains an owner-repository source qualification activity, not a mandatory
  downstream SDK artifact or release gate. No instrumented dependency downloads
  or mixed-instrumentation TSan claims. Historical successful TSan runs remain
  evidence for their original snapshots only.
- The [SDK lock](../../ci/sdk-lock.json) pins CNet 0.1.32 and CHttp 0.2.10. The CHttp release declares the same CNet version in its package metadata.
- Full native language, W3C, static ACE Component, Host, CNet and HTTP tests; Android cross-build
  only. Additional Linux core run disables QuickJS/ACE Component/HTTP.
- Native tests run through `slate test`. No installer, installed-consumer, CMake ABI probe,
  NuGet/Mono restore or fallback to old SDKs.

## CMeta 0.1.11 ACE boundary

Component scopes own a canonical ServiceHost scope. Configurator builds the
static typed provider graph. The TurboSCXML scope prevents release while
bindings are live and releases only after quiescence. TurboSCXML no longer
ships the dynamic Plugin bridge or DSO fixtures. No legacy ABI aliases or
alternate loading path are retained.

The full CI matrix enables the Component bridge and its existing executable
static Component, typed interceptor, CNet request/domain, and VoiceXML
DialogManager tests. The minimal core profile explicitly disables Component. The
ServiceHost migration remains subject to successful native tests and
sanitizer runs; a green build of the earlier Component-disabled graph is not
evidence for this stage.

Local builds and CI use the same root `slate.json`. Historical design notes
may record earlier SDK contracts; current build and ABI instructions are in README.

## CHTTP 0.1.6 Application boundary

The raw Server lifecycle/route functions are private to CHTTP 0.1.6. BasicHTTP ingress is now a reflected CHttp::App controller with one explicit bounded worker configuration (one worker is required for the shared decode scratch). CHTTP owns listener, request snapshots, response publication, worker drain and the Configurator receiver. SCXML retains its existing Session/mailbox and egress owner. The App receives the remaining stop deadline; a retained App handle blocks processor destruction. Real loopback tests use the public App API rather than private server headers. All consumers must rebuild for the revised processor configuration layout; no old ABI fallback is supplied.

## Current Provider admission

All current public Provider interfaces use explicit FunctionDesc/FunctionAbi metadata and stable native type identities. The retired dynamic fixture and legacy R/V contracts are not part of the supported graph.
