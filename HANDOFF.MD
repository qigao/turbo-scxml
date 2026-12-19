# 拆分 SDK 的版本与 ABI

QuickJS 配置曾在 Windows x64 上同时链接完整 Salts 和 SaltsUtils 的两份 CMeta 静态实现，测试在创建会话时发生访问冲突。现在 SCXML 和 QuickJS 都通过拆分 SDK 的同一份 `cmeta_cmeta` 链接。遇到类似问题，检查应用导出的 `pkg.json` 中的 `dependencyVersions` 和实际 Ninja 链接行。用 `slate test --preset quickjs --compiler msvc` 验证会话和超时恢复行为。

当 Slate 报告 `chttp_client requires SDK cnet version 0.1.29, found 0.1.30` 时，CHttp 归档中的链接契约仍指向旧 CNet。用发布清单中的源提交、生产者 CI 和每个平台的摘要核对 CMeta、SaltsUtils、CHttp 三个归档的依赖链。CNet 0.1.30 的 `cache_source` 是 vcpkg-cache 源码提交，CMeta 的 `vcpkg-cache` 是其自行恢复的基础缓存版本。

LLVM-MinGW 报告 `runtime staging collision ... libc++.dll` 时，检查工具链和 SaltsBase 的 `runtimeBins`。SaltsBase SDK 已提供 `bin/libc++.dll` 和 `bin/libunwind.dll`，工具链应引用相同安装前缀。以 SaltsBase 0.1.17、CMeta 0.1.16 和 SaltsUtils 0.1.17 验证，Windows x64 的 MSVC 和 LLVM-MinGW 在 release、base、quickjs 配置下分别通过 32、25、31 项正式测试。

与 SaltsCNet 0.1.30 对齐的正式版本为 CHttp 0.2.5。Windows x64 的 MSVC 和 LLVM-MinGW 使用其发布归档分别运行 `quickjs-chttp`，两者均通过 40 项测试，包括 DataBind、QuickJS、W3C 和 HTTP 环回。`resource` 在两种编译器上均通过 34 项。选择匹配的 SDK 根后，可用 `slate test --preset quickjs-chttp --compiler msvc` 在 MSVC 开发者环境中复验，用 `slate test --preset release-msvc --label package` 单独核验 VoiceXML 的安装头文件、链接库和上游依赖。

MSVC x64 Release 的 `voicexml_cmeta_session_test` 曾以 `0xC00000FD` 退出。反汇编显示，一个 TinyTest 套件函数的栈帧为 1,107,736 字节，超过 PE 默认的 1 MiB 保留值。该测试目标在 MSVC 下使用 2 MiB 栈。

## SaltsBase 0.1.17 同版本重发

若各平台均在 `ci/restore-sdk.py` 下载清单时报告 `source download digest mismatch`，先核对上游发布 ID。[SaltsBase 0.1.17](https://github.com/qigao/salts-base/releases/tag/v0.1.17) 已从 467237632 重发为 484809237。发布提交 `fa81cc8` 和生产者 CI 49800663010 检出的源码树相同，均为 `1bb2a287`。按发布 API、清单和生产者记录核对七个平台的包名、triplet、大小和摘要，更新锁后将 SDK 恢复到带发布 ID 的独立目录。保留旧安装，禁止跳过摘要校验。

Windows x64 使用新版 SDK 运行 `slate build --preset full --compiler llvm-mingw --tests --build-dir out/full-484809237-mingw` 和相同目录的 `slate test`，53 个目标全部通过。vcpkg 目录取自对应 triplet 的 `receipt.json` 中的 `root`。

# VoiceXML 菜单切换后的播放回调

若旧、新两轮播放的完成通知都返回 `STALE`，检查旧写入者是否跨过取消和重新提交。过去的邮箱分开检查 generation 和槽位状态，旧回调可能关闭新槽位。现在写入者独占载荷，只有精确匹配的 generation 才能原子发布。单纯在菜单切换后发送旧回调无法覆盖这个时序。

使用 `slate test --preset release-mingw --build-dir out/menu-prompt-fixes --filter voicexml_cmeta_session_test` 运行正式回归。Windows x64 上另用临时双线程用例在复制与发布之间暂停旧写入者，推进菜单后验证槽位占用期间返回 `FULL`，旧写入者恢复后返回 `STALE`，新一轮完成返回 `ACCEPTED`。

# SCXML QuickJS 外部数组绑定

若同一数组字段用 `expr` 赋值成功，改为 `<data src>` 却在编译时出现 `CMeta external data destination lacks replacement traits`，先核对执行绑定的模块。DataBind 通过原生存储类型替换值。QuickJS 使用 CMeta 数据描述符创建、移动和销毁值，集合的存储类型可能没有独立的原生移动操作。QuickJS 的准入与快照现在都使用 `quickjs_cmeta_value_lifecycle_supported`，CMeta 仍检查原生替换操作。

Windows x64 使用 `slate test --preset full --compiler llvm-mingw --build-dir out/full-484809237-mingw --filter scxml_quickjs_test` 验证 W3C 446、558 和失败回滚，56 个用例全部通过。

# SCXML QuickJS 赋值后无法读取变量

若单个对象或 XML 看起来在 `max_properties` 内，下一次求值却在导入环境时失败，检查提交前是否保留了原生字段、其他变量和只读 XML 的成本。旧实现对动态赋值清零计数，脚本导出也漏计了保留的 DOM，导致超限值先提交，后续错误处理器也无法读取作用域。

以两个标量字段、两个脚本变量、带一个命名空间声明的 XML 元素和单成员对象为例，合计七个属性。上限为七时，等量替换应成功，新增成员应触发 `error.execution` 并保留原值。快照现随值保存已校验的属性数。用上节的 Windows 命令复验，64 项测试和 1,201 个断言通过，覆盖赋值、脚本导出、数据初始化及同一程序下的双会话隔离。
