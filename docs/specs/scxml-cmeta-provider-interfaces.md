# CMeta provider interfaces

TurboSCXML keeps its existing bounded adapter ABIs as the session-facing
execution contract, but publishes canonical provider identity through CMeta
Interface.

## Interface and exact FunctionAbi

Event I/O, invocation and resource callbacks are stateful provider methods.
They carry borrowed request pointers, output tickets/resources and error
pointers. They are not ordinary CMeta VALUE callables and must not be assigned
fake scalar FunctionDesc semantics.

CMeta Interface already models this exact shape:

```text
provider
  = { self, vtable }
  + implementation identity
  + capability bits
  + method names / dispatch arity
```

TurboSCXML publishes fully reflected FR/FV interface rows for these native
callbacks: exact parameter type identities, direction/borrowing, result class,
and ABI carriers. Static ServiceHost admission uses the current reflected contract. This
metadata does not turn the provider methods into generic VALUE invocation or
change ticket/resource ownership.

## Canonical providers

```mermaid
flowchart LR
    STATIC["existing static adapter"]
    CMETA["CMeta Interface<br/>self + vtable + capabilities"]
    BRIDGE["TurboSCXML adapter bridge"]
    SESSION["existing SCXML Session ABI"]

    STATIC -->|adapter → provider| CMETA
    CMETA -->|provider → adapter| BRIDGE
    BRIDGE --> SESSION
```

Current interfaces:

- `scxml_event_io_provider`
- `scxml_invoke_provider`
- `scxml_data_resource_provider` for canonical raw DataBind resources
- `scxml_text_resource_provider` for compile-time text resources

Future VoiceXML prompt/collect/telephony providers should reuse this pattern
rather than create another provider registry.

## Capability and authority rules

Reflection is descriptive, not authority-granting.

- Event I/O capability dependencies remain identical to
  `scxml_event_io_adapter`.
- Invoke capability dependencies remain identical to
  `scxml_invoke_adapter`.
- Session initialization still checks the Program requirements against the
  final adapter capabilities.
- Effect-ticket ownership, commit/discard, close and quiescence semantics are
  unchanged.
- Resource open/close lifetime and byte budgets are unchanged.
- No hidden worker, queue, timer, transport or event loop is introduced.

## Component raw data resource binding

The existing `TurboSCXML::Component` target exposes
`scxml_component_data_resource_provider_bind()` and the matching V2 adapter,
user and destroy functions. The binding pins one ServiceHost scope and retains
one upstream raw-byte lease. A successful open publishes bounded bytes with the
provider-selected DataBind format, not a parser or a native state object.
An accepted oversized or invalid byte view is closed exactly once before
returning failure. Duplicate active admission and destruction with a live
lease are rejected.

Pass the adapter/user into the existing CMeta V5 Session options. The Session
and its immutable DataBindNativePlan retain ownership of decoding, native
state and transaction semantics. Destroy borrowing Sessions before retiring
the binding and scope. The VoiceXML V2/V3 fetch contract has additional
timeout/cache/method/field semantics and is not silently mapped to this
URI-only SCXML Interface.

## Static lifetime

The Component graph uses statically linked providers and a live ServiceHost
scope. Retire every Session borrowing a provider before destroying its
binding, then release the scope and drain its generation. The old
TurboSCXML::Plugin bridge and dynamic module fixtures are removed.
No alternate provider loader or compatibility ABI is supplied.

## Scoped typed Interceptor qualification

The Component integration tests use CMeta's `CMETA_INTERCEPTOR_TYPE` at the
native `prepare_send` boundary. The chain and adapter in
[`scxml_component_interceptor_probe.h`](../../tests/scxml_component_interceptor_probe.h)
are test fixtures, not an installed TurboSCXML Interceptor API. Their explicit
FunctionAbi describes the typed interception target; it does not replace the
existing provider Interface or infer a generic callable from its vtable.

The chain borrows its provider, hooks and contexts. The containing Component
generation scope pins the selected static provider instance.
Hooks run forward before the target and backward after success or on error.
A rejected call transfers no effect ticket. If rejection happens after the
provider prepared a ticket, the target discards that ticket before returning.
Only an accepted ticket transfers to the Session's CFlow effect journal for
commit or rollback. Policy mutation in these fixtures occurs only while the
Session executor is idle.

The retained `scxml_component_test` checks exact native Interface admission,
capability mismatch and typed interception rejection before and after
dispatch. The same target also runs real Sessions on two static generations:
successful ticket commit, rejection after reservation with exactly one
discard, recoverable error.execution, and continued new-generation progress
after old-generation drain (#344, tracked in #302). The former dynamic
composition benchmark and DSO tests are removed.

Run the existing Component-enabled native test graph with the configured
ordinary SDKs. No loader or installed-consumer probes are needed.

## Static adapter projection

Existing static adapters require no rewrite. They can continue to be passed
directly to session APIs. When reflection/composition is needed, the
adapter-to-provider bridge copies the adapter ops and retains the original user
pointer as a borrow.

Conversely, provider-to-adapter bridges let a CMeta Interface implementation,
use the same session-facing ABI with statically linked providers.

This preserves one execution ABI and one reflection model without creating a
second runtime.
