# VoiceXML terminal control contract

This slice distinguishes terminal control from terminal payload.

```text
<exit expr|namelist>  -> VXML_CMETA_TERMINAL_EXIT
<return namelist>     -> VXML_CMETA_TERMINAL_RETURN
<return event|eventexpr> -> VXML_CMETA_TERMINAL_RETURN_EVENT
<disconnect namelist?> -> VXML_CMETA_TERMINAL_DISCONNECT
FIA exhaustion        -> VXML_CMETA_TERMINAL_NONE
```

The Session enters `VXML_SESSION_EXITED` for all terminal controls; the
committed terminal kind distinguishes a disconnect suspension from a final
exit. The single terminal kind lives in the common Session owner so
DialogManager can inspect it without linking the CMeta profile.
`vxml_session_cmeta_terminal_kind()` reads the same committed kind;
`vxml_session_cmeta_exit_kind/count/at` expose the bounded terminal value
snapshot. Exit, return and disconnect use one transactional snapshot path;
no provider-owned bytes survive publication.

A literal return event lives in immutable program storage. A return such as
`<return eventexpr="resultName"/>` evaluates a string once and pins it in the
[session event buffer](voicexml-scoped-events.md#transfer-and-failure).
`vxml_session_cmeta_terminal_event()` borrows either name until session
destruction. The subdialog owner routes the event to the parent. The child
does not dispatch it locally. Combining event and namelist attributes fails
at compile time. The profile rejects `message` and `messageexpr`.
`disconnect` suspends the managed dialog and publishes `dialog.disconnect`
through the existing manager Event sink. The CCXML application owns the
connection decision. Normal dialog termination injects exactly
`connection.disconnect.hangup` into the suspended Session's scoped handler;
immediate termination destroys it without invoking that handler.
The bounded profile admits an optional nonempty namelist. The named
scalar snapshot is consumed by CCXML `event$.values.<name>`, as specified
in CCXML 1.0 section 7.3.4. A child global disconnect carries the same
named entries through its existing bounded completion mailbox. On
hangup the retained request view is invalidated; a new exit can publish
different values. The request values never become an implicit exit result.
Normal termination can now follow the existing bounded navigation and
submit-response chain and deliver its final result without admitting new
interactive waiting operations. A returning hangup catch resumes the
existing FIA selection path with the committed scopes and completed-item
guards intact; it does not restart the document. The old disconnect
snapshot is released before this catch and a natural exhaustion is empty.
Document/form initializer and executable data acquisition still runs during
final processing, without starting fetch-audio. Static GET is no longer
preloaded during Session construction. The owner can acknowledge a real
completed detach with `vxml_dialog_manager_confirm_detach()` after the
request is accepted. This clears the association and schedules the same
hangup continuation; a final result retains the dialog ID but no Connection
ID. No synthetic media terminal or call disconnect is generated. The same
source-ordered SELECT path handles block and input items: a final Session
may execute eligible blocks but must exit at its first eligible waiting
item. General reattachment remains separate work.
