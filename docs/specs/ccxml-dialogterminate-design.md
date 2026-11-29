# CCXML Dialog Termination Design

## Status and scope

The bounded profile supports both termination modes:

```xml
<dialogterminate dialogid="dialog.id"/>
<dialogterminate dialogid="dialog.id" immediate="true"/>
```

`dialogid` may instead be a nonempty quoted literal. A dotted NCName location
lets the element consume the identifier written by the supported direct
`dialogstart` profile. The standard `immediate` default is retained: this
profile uses normal termination when the attribute is omitted or false.

Standard reference:
[W3C CCXML 1.0, `dialogterminate`](https://www.w3.org/TR/ccxml/#dialogterminate).

## Compiler contract

`dialogid` is required and accepts either a nonempty quoted string literal
without escape processing or a dotted NCName readable string location. The
element must contain no non-whitespace children. The optional `immediate`
attribute accepts the constant Boolean expressions `true` and `false`;
the compiler retains a Boolean in the existing action row. Dynamic Boolean
expressions, `hints`, other attributes and escaped identifier literals remain
unsupported.

The compiler copies either the decoded literal or location into bounded
program storage, charges its trailing NUL, and reserves one effect slot.

## Provider contract

The existing telephony table uses `prepare_dialog_terminate`. Its
borrowed request contains the resolved dialog ID and compiled `immediate` Boolean.
The callback must copy bytes it retains and, on acceptance, transfer one
move-only effect ticket. Prepare reserves the operation without changing
provider-visible dialog state; commit publishes a nonblocking, infallible
termination request.

The manager's normal mode retains the existing hangup and return-value path.
Immediate mode quiesces and destroys the runtime without executing hangup
or returning values, then selects one empty `dialog.exit` on the next owner
progress turn. The same mode can cancel pending preparation or startup.
FULL retains the event for publication only. Previously selected terminal
events retain their original status and values; the termination request
does not manufacture a second terminal event. Terminating a dialog does
not terminate the CCXML session.

## Datamodel and transaction contract

Literal IDs require no datamodel. A location requires the existing readable
string adapter tail. Session initialization validates every compiled location;
dispatch reads it before provider prepare. Empty, NUL-containing, or otherwise
malformed borrowed values are provider contract errors and no termination is
prepared.

Provider refusal or a malformed ticket discards all earlier effects in the
transition in reverse order. Successful termination participates in ordinary
document-order commit.

## Deferred standard surface

Dynamic `immediate` expressions and `hints` remain unsupported. Immediate
publication is at the next explicit manager progress turn, not a reentrant
dispatch during effect commit. Full standard bridge teardown and
`conference.unjoined` delivery require real media ownership and remain
separate work.

## Verification

Tests cover literal/location compilation, strict rejection, byte limits,
source-independent copies, datamodel capability and value validation,
provider request bytes and both constant modes, rollback, malformed tickets,
cancellation of pending preparation, and real CCXML/VoiceXML integration
with hangup return values versus immediate empty results under FULL.
