# Split SDK CI migration

This branch replaces the October monolithic NuGet graph with the released split
SDK graph, following [TurboWasm native CI](https://github.com/qigao/turbowasm/blob/master/.github/workflows/ci.yml).
SDK archive identities (version, producer, manifest, digest and size) come from
the upstream lock; TurboDB is not a TurboSCXML dependency. The TSan profile adds
the published instrumented archives from those same releases.

- Shared vcpkg-cache v0.1.9 installed target archives and verified curl transport.
- Seven architecture-matched Release configurations: Linux and Windows x64/ARM64,
  macOS ARM64, Android x64/ARM64. Windows uses llvm-mingw; native POSIX uses runner Clang.
- Linux ASan+UBSan instruments TurboSCXML against released SDKs; Linux TSan restores
  the separately instrumented first-party SDK archives.
- Full native language, W3C, Plugin, Host, CNet and HTTP tests; Android cross-build
  only. Additional Linux core run disables QuickJS/Plugin/HTTP.
- Native CTest gates only. No installer, installed-consumer, CMake ABI probe,
  NuGet/Mono restore or fallback to old SDKs.

## Explicit blocker

The former Salts::ComponentPlugin / ComponentPluginABI exports are not present in
CMeta v0.1.11 (the new package exports CMeta::Provider and CMeta::ACE). Component
generation, interceptor and Component-backed Invoke/DSO qualification must be
ported as a separate source/ABI migration before this branch is eligible to
merge. The old Component source and executable test fixtures remain in place,
but the feature is explicitly disabled in the new matrix. This is not equivalent
to passing the old full Component conformance/TSan gate.

Other language or provider ABI breakages exposed by the new matrix must be
repaired without compatibility aliases or weakened expectations. No release or
merge is authorized by this initial migration commit. The historical local
presets and language design docs still describe the old SDK graph; the new CI
uses the direct configure-native.sh entry point.

## CHTTP 0.1.6 Application boundary

The raw Server lifecycle/route functions are private to CHTTP 0.1.6. BasicHTTP ingress is now a reflected CHttp::App controller with one explicit bounded worker configuration (one worker is required for the shared decode scratch). CHTTP owns listener, request snapshots, response publication, worker drain and the Configurator receiver. SCXML retains its existing Session/mailbox and egress owner. The App receives the remaining stop deadline; a retained App handle blocks processor destruction. Real loopback tests use the public App API rather than private server headers. All consumers must rebuild for the revised processor configuration layout; no old ABI fallback is supplied.
