# 拆分 SDK 的版本与 ABI

QuickJS 配置曾在 Windows x64 上同时链接完整 Salts 和 SaltsUtils 的两份 CMeta 静态实现，测试在创建会话时发生访问冲突。现在 SCXML 和 QuickJS 都通过拆分 SDK 的同一份 `cmeta_cmeta` 链接。遇到类似问题，检查应用导出的 `pkg.json` 中的 `dependencyVersions` 和实际 Ninja 链接行。用 `slate test --preset quickjs --compiler msvc` 验证会话和超时恢复行为。

当 Slate 报告 `chttp_client requires SDK cnet version 0.1.29, found 0.1.30` 时，CHttp 归档中的链接契约仍指向旧 CNet。用发布清单中的源提交、生产者 CI 和每个平台的摘要核对 CMeta、SaltsUtils、CHttp 三个归档的依赖链。CNet 0.1.30 的 `cache_source` 是 vcpkg-cache 源码提交，CMeta 的 `vcpkg-cache` 是其自行恢复的基础缓存版本。

LLVM-MinGW 报告 `runtime staging collision ... libc++.dll` 时，检查工具链和 SaltsBase 的 `runtimeBins`。SaltsBase SDK 已提供 `bin/libc++.dll` 和 `bin/libunwind.dll`，工具链应引用相同安装前缀。以 SaltsBase 0.1.17、CMeta 0.1.16 和 SaltsUtils 0.1.17 验证，Windows x64 的 MSVC 和 LLVM-MinGW 在 release、base、quickjs 配置下分别通过 32、25、31 项正式测试。

与 SaltsCNet 0.1.30 对齐的正式版本为 CHttp 0.2.5。Windows x64 的 MSVC 和 LLVM-MinGW 使用其发布归档分别运行 `quickjs-chttp`，两者均通过 40 项测试，包括 DataBind、QuickJS、W3C 和 HTTP 环回。`resource` 在两种编译器上均通过 34 项。选择匹配的 SDK 根后，可用 `slate test --preset quickjs-chttp --compiler msvc` 在 MSVC 开发者环境中复验，用 `slate test --preset release-msvc --label package` 单独核验 VoiceXML 的安装头文件、链接库和上游依赖。

MSVC x64 Release 的 `voicexml_cmeta_session_test` 曾以 `0xC00000FD` 退出。反汇编显示，一个 TinyTest 套件函数的栈帧为 1,107,736 字节，超过 PE 默认的 1 MiB 保留值。该测试目标在 MSVC 下使用 2 MiB 栈。
