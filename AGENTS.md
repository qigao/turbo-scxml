# Refactoring contract

These are mandatory rules for changes in this repository:

1. Keep one production implementation and one public API for each function.
2. Delete superseded entry points, aliases, compatibility layers, empty
   facades and silent fallbacks; migrate callers directly.
3. Propagate errors immediately. Do not guess recovery or repeat internal
   checks of already admitted state.
4. Preserve real external/network input validation, capacity and arithmetic
   bounds, allocation failure handling and resource ownership/terminal
   contracts. These are production semantics, not compatibility defenses.
5. Keep tests that verify distinct, observable behavior. Consolidate duplicate
   witnesses and delete empty runs, source-text scans, installer/consumer and
   configure probes. Do not remove real failure, lifetime or boundary tests
   merely to make CI pass.

Use statically linked current CMeta/ACE providers, the ordinary released SDK
graph and the existing native CI matrix. Do not introduce DSO loaders, legacy
ABI bridges or mandatory sanitizer SDK publication. Report actual upstream
defects in the repository that owns the implementation. Merge only the exact
qualified HEAD; record CI and commit identity.
