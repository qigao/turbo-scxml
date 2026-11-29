# CMeta Custom Executable Action Design

## Scope

TurboSCXML supports compile-scoped foreign-namespace executable elements for
the CMeta data model. SCXML owns XML element identity, attribute-expression
binding, lifecycle and `error.execution` behavior. CMeta owns reflected
function semantics. Exact callable execution remains a separate admitted
representation.

## Canonical FunctionDesc-first contract

Use `scxml_compile_cmeta_v4()` with
`scxml_cmeta_custom_action_v2` rows:

- exact namespace URI and local name identify the XML element;
- `cmeta_function_desc` is the sole semantic source for parameter names,
  order, types, directions, effects and properties;
- `cmeta_function_abi_desc` supplies the exact reflected C ABI contract;
- `cmeta_callable` supplies the finite exact execution adapter.

The caller does **not** repeat a `parameter_names[]` array or parameter count.
During compilation TurboSCXML validates that FunctionDesc, ABI and callable
describe the same finite scalar shape. Only IN parameters are admitted by this
profile because XML attributes are input expressions, not output storage.

The previous custom-action V1 registration and earlier compile APIs are
removed. No duplicate parameter metadata, alternative registry or aliases.

## Compile-time lowering

The compiler uses the canonical reflected action table directly:

```text
scxml_cmeta_custom_action_v2
        |
        +--> cmeta_function_desc validation
        +--> cmeta_function_abi_desc validation
        +--> exact callable bind/signature validation
        |
        v
FunctionDesc parameter names/types
        |
        v
XML attribute -> parameter expression programs
        |
        v
immutable Program
  - bound callable
  - compiled argument expressions
  - concrete parameter types
```

The compiler borrows the original registration rows during compilation;
no compatibility rows are created. Runtime execution never walks the
FunctionDesc, ABI descriptor or registration table.

## CFlow projection boundary

Current CMeta/CFlow exposes `cflow_function_projection_admit()` for reflected
functions mapped to specific CFlow dataflow operators. That API currently
admits proven operator shapes such as value transforms; an SCXML executable
action is not implicitly a MAP/FILTER/REDUCE operator.

TurboSCXML does **not** invent a fake CFlow operator mapping. The canonical
V4 path admits each reflected executable through
`cflow_function_action_projection_admit()`, which proves FunctionDesc,
FunctionAbi, exact callable, type, effect, and property consistency without
assigning a Graph operator. TurboSCXML then applies its narrower XML profile:
unique named IN scalar parameters whose attributes compile to immutable
argument-expression programs.

Only the already-bound callable is copied into the immutable Program runtime
artifact; steady-state execution performs no FunctionDesc/ABI lookup. CFlow
remains independent of XML and SCXML metadata.

## Ownership and lifetime

- FunctionDesc/ABI descriptors and callable code are borrowed from their
  provider through Program lifetime.
- Provider rows and XML-name strings are borrowed only during compilation.
- The Program copies the bound callable and owns compiled argument programs.
- Argument/return scratch is bounded and Session-owned.
- Static provider descriptors and callable context must outlive borrowing
  Programs and Sessions; no dynamic module loader is supported.

## Validation

V4 compilation rejects before Program publication:

- invalid row size, namespace/local-name or duplicate action key;
- invalid FunctionDesc or ABI descriptor;
- ABI/function semantic mismatch;
- unbound/unsupported callable protocol;
- callable/function return or parameter type mismatch;
- unknown, OUT or INOUT parameter direction;
- duplicate/empty reflected parameter names;
- unsupported scalar shape;
- missing, extra, qualified or empty XML argument attributes.

## Verification

Tests cover:

- a successful ordinary FunctionDesc-first custom action without duplicated
  parameter metadata;
- compiled expression evaluation and normal Program execution;
- OUT-direction rejection;
- reflected/callable type mismatch rejection;
- ABI/function mismatch rejection;
- missing/extra attributes, duplicate registrations, foreach/finalize execution,
  and invocation failure propagation through the single V4 compile path.
