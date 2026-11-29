# Supported VoiceXML build profiles

The full native preset enables VoiceXML CMeta, QuickJS, HTTP adapters, Plugin,
ACE Component, Host and CNet. CI runs the full graph on all seven supported
platforms and runs native tests on the five host platforms; Android is a cross-build.

Linux also runs a reduced graph with QuickJS, Plugin, Component and HTTP disabled.
VoiceXML CMeta remains enabled. ASan+UBSan and TSan run the full graph.

All profiles use the architecture-matched published SDKs and shared vcpkg-cache
lock; feature flags change the actual target graph, not the cache's installed
port set. Additional CMake option combinations are not separately CI-qualified.

See [split SDK CI](split-sdk-ci.md) and the root [build instructions](../../README.md#build).
