function(turboscxml_add_test target source)
  set(multi_value_args DEFINITIONS INCLUDES LIBS)
  cmake_parse_arguments(TEST "" "" "${multi_value_args}" ${ARGN})

  add_executable(${target} ${source})
  target_compile_features(${target} PRIVATE c_std_11)
  set_target_properties(${target} PROPERTIES
    C_STANDARD 11
    C_STANDARD_REQUIRED ON
    C_EXTENSIONS OFF)
  target_link_libraries(${target} PRIVATE
    TurboSCXML::SCXML
    Salts::TinyTest
    ${TEST_LIBS})
  if(TEST_INCLUDES)
    target_include_directories(${target} PRIVATE ${TEST_INCLUDES})
  endif()
  if(TEST_DEFINITIONS)
    target_compile_definitions(${target} PRIVATE ${TEST_DEFINITIONS})
  endif()
  add_test(NAME ${target} COMMAND ${target})
endfunction()

if(TURBOSCXML_ENABLE_FUZZ_TESTS)
  add_subdirectory(fuzz)
endif()

add_executable(voicexml_api_test voicexml/test_voicexml_api.c)
target_compile_features(voicexml_api_test PRIVATE c_std_11)
set_target_properties(voicexml_api_test PROPERTIES
  C_STANDARD 11
  C_STANDARD_REQUIRED ON
  C_EXTENSIONS OFF)
target_link_libraries(voicexml_api_test PRIVATE
  TurboSCXML::VoiceXML Salts::TinyTest)
add_test(NAME voicexml_api_test COMMAND voicexml_api_test)

if(TURBOSCXML_ENABLE_VOICEXML_CMETA)
turboscxml_add_test(voicexml_dialog_cmeta_test voicexml_dialog_cmeta_test.c
  LIBS TurboSCXML::VoiceXMLCMeta TurboSCXML::VoiceXMLDialogManager)
add_executable(voicexml_cmeta_api_test voicexml/test_voicexml_cmeta_api.c)
target_compile_features(voicexml_cmeta_api_test PRIVATE c_std_11)
set_target_properties(voicexml_cmeta_api_test PROPERTIES
  C_STANDARD 11
  C_STANDARD_REQUIRED ON
  C_EXTENSIONS OFF)
target_link_libraries(voicexml_cmeta_api_test PRIVATE
  TurboSCXML::VoiceXMLCMeta Salts::TinyTest)
add_test(NAME voicexml_cmeta_api_test COMMAND voicexml_cmeta_api_test)

add_executable(
  voicexml_cmeta_scope_test voicexml/test_voicexml_cmeta_scope.c)
target_compile_features(voicexml_cmeta_scope_test PRIVATE c_std_11)
set_target_properties(voicexml_cmeta_scope_test PROPERTIES
  C_STANDARD 11
  C_STANDARD_REQUIRED ON
  C_EXTENSIONS OFF)
target_include_directories(voicexml_cmeta_scope_test PRIVATE
  ${PROJECT_SOURCE_DIR}/src)
target_link_libraries(voicexml_cmeta_scope_test PRIVATE
  TurboSCXML::_CMetaRuntime CMeta::CMeta Salts::TinyTest)
add_test(NAME voicexml_cmeta_scope_test COMMAND voicexml_cmeta_scope_test)

add_executable(
  voicexml_cmeta_expr_test voicexml/test_voicexml_cmeta_expr.c)
target_compile_features(voicexml_cmeta_expr_test PRIVATE c_std_11)
set_target_properties(voicexml_cmeta_expr_test PROPERTIES
  C_STANDARD 11
  C_STANDARD_REQUIRED ON
  C_EXTENSIONS OFF)
target_compile_definitions(voicexml_cmeta_expr_test PRIVATE
  TURBOSCXML_VOICEXML_TESTING=1)
target_include_directories(voicexml_cmeta_expr_test PRIVATE
  ${PROJECT_SOURCE_DIR}/src)
target_link_libraries(voicexml_cmeta_expr_test PRIVATE
  TurboSCXML::VoiceXMLCMeta Salts::TinyTest)
add_test(NAME voicexml_cmeta_expr_test COMMAND voicexml_cmeta_expr_test)

add_executable(
  voicexml_cmeta_program_test voicexml/test_voicexml_cmeta_program.c)
target_compile_features(voicexml_cmeta_program_test PRIVATE c_std_11)
set_target_properties(voicexml_cmeta_program_test PROPERTIES
  C_STANDARD 11
  C_STANDARD_REQUIRED ON
  C_EXTENSIONS OFF)
target_compile_definitions(voicexml_cmeta_program_test PRIVATE
  TURBOSCXML_VOICEXML_TESTING=1)
target_include_directories(voicexml_cmeta_program_test PRIVATE
  ${PROJECT_SOURCE_DIR}/src)
target_link_libraries(voicexml_cmeta_program_test PRIVATE
  TurboSCXML::VoiceXMLCMeta Salts::DataBind Salts::TinyTest)
add_test(NAME voicexml_cmeta_program_test COMMAND voicexml_cmeta_program_test)

add_executable(
  voicexml_cmeta_session_test voicexml/test_voicexml_cmeta_session.c)
target_compile_features(voicexml_cmeta_session_test PRIVATE c_std_11)
set_target_properties(voicexml_cmeta_session_test PROPERTIES
  C_STANDARD 11
  C_STANDARD_REQUIRED ON
  C_EXTENSIONS OFF)
target_compile_definitions(voicexml_cmeta_session_test PRIVATE
  TURBOSCXML_VOICEXML_TESTING=1)
target_include_directories(voicexml_cmeta_session_test PRIVATE
  ${PROJECT_SOURCE_DIR}/src)
target_link_libraries(voicexml_cmeta_session_test PRIVATE
  TurboSCXML::VoiceXMLCMeta Salts::DataBind Salts::TinyTest)
add_test(NAME voicexml_cmeta_session_test COMMAND voicexml_cmeta_session_test)

add_executable(
  voicexml_subdialog_owner_test voicexml_subdialog_owner_test.c)
target_compile_features(voicexml_subdialog_owner_test PRIVATE c_std_11)
set_target_properties(voicexml_subdialog_owner_test PROPERTIES
  C_STANDARD 11
  C_STANDARD_REQUIRED ON
  C_EXTENSIONS OFF)
target_link_libraries(voicexml_subdialog_owner_test PRIVATE
  TurboSCXML::VoiceXMLSubdialogOwner
  Salts::TinyTest)
add_test(NAME voicexml_subdialog_owner_test
  COMMAND voicexml_subdialog_owner_test)
endif()

add_executable(voicexml_program_test voicexml/test_voicexml_program.c)
target_compile_features(voicexml_program_test PRIVATE c_std_11)
set_target_properties(voicexml_program_test PROPERTIES
  C_STANDARD 11
  C_STANDARD_REQUIRED ON
  C_EXTENSIONS OFF)
target_include_directories(voicexml_program_test PRIVATE
  ${PROJECT_SOURCE_DIR}/src)
target_link_libraries(voicexml_program_test PRIVATE
  TurboSCXML::VoiceXML Salts::TinyTest)
add_test(NAME voicexml_program_test COMMAND voicexml_program_test)

turboscxml_add_test(
  voicexml_document_store_test
  voicexml_document_store_test.c
  LIBS TurboSCXML::VoiceXMLDocumentStore)

turboscxml_add_test(
  voicexml_script_resource_test
  voicexml_script_resource_test.c
  LIBS TurboSCXML::VoiceXMLScriptResource)

turboscxml_add_test(
  voicexml_submit_resource_test
  voicexml_submit_resource_test.c
  LIBS TurboSCXML::VoiceXMLSubmitResource)

add_executable(voicexml_dialog_manager_test
  voicexml_dialog_manager_test.c)
target_compile_features(voicexml_dialog_manager_test PRIVATE c_std_11)
set_target_properties(voicexml_dialog_manager_test PROPERTIES
  C_STANDARD 11
  C_STANDARD_REQUIRED ON
  C_EXTENSIONS OFF)
target_include_directories(voicexml_dialog_manager_test PRIVATE
  ${PROJECT_SOURCE_DIR}/src)
target_link_libraries(voicexml_dialog_manager_test PRIVATE
  TurboSCXML::VoiceXMLDialogManager
  Salts::TinyTest)
add_test(NAME voicexml_dialog_manager_test
  COMMAND voicexml_dialog_manager_test)

add_executable(voicexml_session_test voicexml/test_voicexml_session.c)
target_compile_features(voicexml_session_test PRIVATE c_std_11)
set_target_properties(voicexml_session_test PROPERTIES
  C_STANDARD 11
  C_STANDARD_REQUIRED ON
  C_EXTENSIONS OFF)
target_include_directories(voicexml_session_test PRIVATE
  ${PROJECT_SOURCE_DIR}/src)
target_link_libraries(voicexml_session_test PRIVATE
  TurboSCXML::VoiceXML Salts::TinyTest)
add_test(NAME voicexml_session_test COMMAND voicexml_session_test)

add_executable(
  voicexml_allocator_test voicexml/test_voicexml_allocator.c)
target_compile_features(voicexml_allocator_test PRIVATE c_std_11)
set_target_properties(voicexml_allocator_test PROPERTIES
  C_STANDARD 11
  C_STANDARD_REQUIRED ON
  C_EXTENSIONS OFF)
target_compile_definitions(voicexml_allocator_test PRIVATE
  TURBOSCXML_VOICEXML_TESTING=1)
target_include_directories(voicexml_allocator_test PRIVATE
  ${PROJECT_SOURCE_DIR}/src)
target_link_libraries(voicexml_allocator_test PRIVATE
  TurboSCXML::VoiceXML Salts::TinyTest)
add_test(NAME voicexml_allocator_test COMMAND voicexml_allocator_test)

turboscxml_add_test(scxml_test scxml_test.c
  LIBS Salts::Core
  DEFINITIONS
    SCXML_FIXTURE_DIR="${CMAKE_CURRENT_SOURCE_DIR}/fixtures")

turboscxml_add_test(
  scxml_ast_test
  scxml_ast_test.c
  INCLUDES ${PROJECT_SOURCE_DIR}/src)

turboscxml_add_test(
  scxml_event_io_contract_test
  scxml_event_io_contract_test.c
  LIBS Salts::Core
  DEFINITIONS
    SCXML_W3C_FIXTURE_DIR="${CMAKE_CURRENT_SOURCE_DIR}/w3c")

turboscxml_add_test(
  scxml_invoke_child_materialization_test
  scxml_invoke_child_materialization_test.c
  DEFINITIONS
    SCXML_W3C_FIXTURE_DIR="${CMAKE_CURRENT_SOURCE_DIR}/w3c")

if(TURBOSCXML_ENABLE_COMPONENT)
  turboscxml_add_test(
    scxml_component_test
    scxml_component_test.c
    LIBS TurboSCXML::Component)
  turboscxml_add_test(
    voicexml_component_dialog_test
    voicexml_component_dialog_test.c
    LIBS TurboSCXML::Component TurboSCXML::VoiceXMLDialogManager
      TurboSCXML::VoiceXMLScriptResource)
  if(TURBOSCXML_ENABLE_VOICEXML_CMETA)
    target_link_libraries(voicexml_component_dialog_test PRIVATE TurboSCXML::VoiceXMLCMeta)
    target_compile_definitions(voicexml_component_dialog_test PRIVATE VXML_COMPONENT_TEST_CMETA=1)
  endif()
  if(TURBOSCXML_ENABLE_QUICKJS)
    target_link_libraries(voicexml_component_dialog_test PRIVATE TurboSCXML::VoiceXMLQuickJS)
    target_compile_definitions(voicexml_component_dialog_test PRIVATE VXML_COMPONENT_TEST_QUICKJS=1)
  endif()
  set_tests_properties(voicexml_component_dialog_test PROPERTIES TIMEOUT 60)
endif()

if(TURBOSCXML_ENABLE_HOST)
  turboscxml_add_test(
    scxml_host_router_test
    scxml_host_router_test.c
    LIBS TurboSCXML::Host Salts::Core)
  set_tests_properties(scxml_host_router_test PROPERTIES TIMEOUT 30)
  turboscxml_add_test(
    scxml_host_event_io_test
    scxml_host_event_io_test.c
    LIBS TurboSCXML::Host Salts::Core)
  set_tests_properties(scxml_host_event_io_test PROPERTIES TIMEOUT 30)
  turboscxml_add_test(
    scxml_host_delay_test
    scxml_host_delay_test.c
    LIBS TurboSCXML::Host Salts::Core)
  set_tests_properties(scxml_host_delay_test PROPERTIES TIMEOUT 30)
endif()

if(TURBOSCXML_ENABLE_CNET_EVENT_IO)
  turboscxml_add_test(
    scxml_cnet_ingress_test
    scxml_cnet_ingress_test.c
    LIBS TurboSCXML::CNetEventIO Salts::Core)
  set_tests_properties(scxml_cnet_ingress_test PROPERTIES TIMEOUT 40)
  turboscxml_add_test(
    scxml_cnet_egress_test
    scxml_cnet_egress_test.c
    LIBS TurboSCXML::CNetEventIO Salts::Core)
  set_tests_properties(scxml_cnet_egress_test PROPERTIES TIMEOUT 40)
  turboscxml_add_test(
    scxml_cnet_frame_ingress_test
    scxml_cnet_frame_ingress_test.c
    LIBS TurboSCXML::CNetEventIO Salts::Core)
  set_tests_properties(scxml_cnet_frame_ingress_test PROPERTIES TIMEOUT 30)
  turboscxml_add_test(
    scxml_cnet_domain_fence_test
    scxml_cnet_domain_fence_test.c
    LIBS TurboSCXML::CNetEventIO Salts::Core)
  if(TURBOSCXML_ENABLE_COMPONENT)
    target_link_libraries(scxml_cnet_domain_fence_test PRIVATE TurboSCXML::Component)
    target_compile_definitions(scxml_cnet_domain_fence_test PRIVATE SCXML_CNET_TEST_COMPONENT=1)
    if(TURBOSCXML_ENABLE_HOST)
      target_link_libraries(scxml_cnet_domain_fence_test PRIVATE TurboSCXML::Host)
      target_compile_definitions(scxml_cnet_domain_fence_test PRIVATE SCXML_CNET_TEST_HOST=1)
    endif()
  endif()
  set_tests_properties(scxml_cnet_domain_fence_test PROPERTIES TIMEOUT 40)
  turboscxml_add_test(
    scxml_cnet_request_generation_test
    scxml_cnet_request_generation_test.c
    LIBS TurboSCXML::CNetEventIO Salts::NativeIO Salts::Core CMeta::Provider)
  if(TURBOSCXML_ENABLE_COMPONENT)
    target_link_libraries(scxml_cnet_request_generation_test PRIVATE TurboSCXML::Component)
    target_compile_definitions(scxml_cnet_request_generation_test PRIVATE SCXML_CNET_TEST_COMPONENT=1)
  endif()
  set_tests_properties(scxml_cnet_request_generation_test
    PROPERTIES TIMEOUT 40)
  if(WIN32)
    target_link_libraries(scxml_cnet_request_generation_test PRIVATE ws2_32)
  endif()
endif()


turboscxml_add_test(
  scxml_w3c_conformance_test
  scxml_w3c_conformance_test.c
  LIBS Salts::Core CMeta::CSTL
  DEFINITIONS
    SCXML_W3C_FIXTURE_DIR="${CMAKE_CURRENT_SOURCE_DIR}/w3c")

turboscxml_add_test(
  scxml_expr_test
  scxml_expr_test.c
  LIBS CMeta::CMeta
  INCLUDES ${PROJECT_SOURCE_DIR}/src)

turboscxml_add_test(
  scxml_cmeta_test
  scxml_cmeta_test.c)

turboscxml_add_test(
  scxml_provider_test
  scxml_provider_test.c)


turboscxml_add_test(
  scxml_sequence_test
  scxml_sequence_test.c
  LIBS CMeta::CSTL
  INCLUDES ${PROJECT_SOURCE_DIR}/src)

turboscxml_add_test(
  scxml_foreach_test
  scxml_foreach_test.c
  LIBS CMeta::CSTL
  INCLUDES ${PROJECT_SOURCE_DIR}/src)

turboscxml_add_test(
  scxml_managed_foreach_test
  scxml_managed_foreach_test.c
  LIBS CMeta::CSTL
  INCLUDES ${PROJECT_SOURCE_DIR}/src)

turboscxml_add_test(
  ccxml_program_test
  ccxml_program_test.c
  LIBS TurboSCXML::CCXML
  INCLUDES ${PROJECT_SOURCE_DIR}/src)

turboscxml_add_test(
  ccxml_session_test
  ccxml_session_test.c
  LIBS TurboSCXML::CCXML TurboSCXML::VoiceXMLDialogManager
  INCLUDES ${PROJECT_SOURCE_DIR}/src)

turboscxml_add_test(
  ccxml_send_test
  ccxml_send_test.c
  LIBS TurboSCXML::CCXML
  INCLUDES ${PROJECT_SOURCE_DIR}/src)

turboscxml_add_test(
  ccxml_cmeta_test
  ccxml_cmeta_test.c
  LIBS TurboSCXML::CCXML CMeta::CSTL
  INCLUDES ${PROJECT_SOURCE_DIR}/src)

turboscxml_add_test(
  scxml_quickjs_test
  scxml_quickjs_test.c
  LIBS CMeta::CSTL
  INCLUDES ${PROJECT_SOURCE_DIR}/src
  DEFINITIONS
    SCXML_W3C_FIXTURE_DIR="${CMAKE_CURRENT_SOURCE_DIR}/w3c")

if(TURBOSCXML_ENABLE_QUICKJS)
  turboscxml_add_test(ccxml_quickjs_test ccxml_quickjs_test.c
    LIBS TurboSCXML::CCXMLQuickJS TurboSCXML::VoiceXMLDialogManager
      TurboSCXML::VoiceXMLQuickJS TurboSCXML::VoiceXMLScriptResource)
  set_tests_properties(ccxml_quickjs_test PROPERTIES TIMEOUT 30)
  add_executable(
    voicexml_quickjs_test
    voicexml_quickjs_test.c)
  target_compile_features(voicexml_quickjs_test PRIVATE c_std_11)
  set_target_properties(voicexml_quickjs_test PROPERTIES
    C_STANDARD 11
    C_STANDARD_REQUIRED ON
    C_EXTENSIONS OFF)
  target_include_directories(voicexml_quickjs_test PRIVATE
    ${PROJECT_SOURCE_DIR}/src)
  target_link_libraries(voicexml_quickjs_test PRIVATE
    TurboSCXML::VoiceXMLQuickJS
    TurboSCXML::VoiceXMLScriptResource
    TurboSCXML::VoiceXMLDialogManager
    Salts::TinyTest)
  add_test(NAME voicexml_quickjs_test COMMAND voicexml_quickjs_test)

  if(TURBOSCXML_ENABLE_VOICEXML_CMETA)
    add_executable(voicexml_quickjs_fia_test voicexml_quickjs_fia_test.c)
    target_compile_features(voicexml_quickjs_fia_test PRIVATE c_std_11)
    target_include_directories(voicexml_quickjs_fia_test PRIVATE ${PROJECT_SOURCE_DIR}/src)
    target_link_libraries(voicexml_quickjs_fia_test PRIVATE
      turbo_voicexml_quickjs_fia TurboSCXML::VoiceXMLCMeta
      TurboSCXML::_QuickJSSandbox Salts::DataBind Salts::TinyTest)
    add_test(NAME voicexml_quickjs_fia_test COMMAND voicexml_quickjs_fia_test)
    set_tests_properties(voicexml_quickjs_fia_test PROPERTIES TIMEOUT 30)
    turboscxml_add_test(voicexml_dialog_quickjs_fia_test voicexml_dialog_cmeta_test.c
      LIBS turbo_voicexml_quickjs_fia TurboSCXML::VoiceXMLCMeta
        TurboSCXML::VoiceXMLDialogManager TurboSCXML::_QuickJSSandbox TurboSCXML::CCXMLQuickJS
      INCLUDES ${PROJECT_SOURCE_DIR}/src
      DEFINITIONS TURBOSCXML_TEST_QUICKJS_FIA=1)
    set_tests_properties(voicexml_dialog_quickjs_fia_test PROPERTIES TIMEOUT 30)
  endif()
endif()
set_tests_properties(scxml_quickjs_test PROPERTIES
  TIMEOUT 30)

if(TURBOSCXML_ENABLE_QUICKJS)
  add_executable(
    quickjs_sandbox_test
    quickjs_sandbox_test.c)
  target_compile_features(quickjs_sandbox_test PRIVATE c_std_11)
  set_target_properties(quickjs_sandbox_test PROPERTIES
    C_STANDARD 11
    C_STANDARD_REQUIRED ON
    C_EXTENSIONS OFF)
  target_include_directories(quickjs_sandbox_test PRIVATE
    ${PROJECT_SOURCE_DIR}/src)
  target_link_libraries(quickjs_sandbox_test PRIVATE
    TurboSCXML::_QuickJSSandbox
    Salts::TinyTest)
  add_test(NAME quickjs_sandbox_test COMMAND quickjs_sandbox_test)

  add_executable(
    quickjs_cmeta_bridge_test
    quickjs_cmeta_bridge_test.c)
  target_compile_features(quickjs_cmeta_bridge_test PRIVATE c_std_11)
  # Canonical Salts tstr metadata includes the C11 atomic core declarations.
  target_compile_options(quickjs_cmeta_bridge_test PRIVATE
    $<$<COMPILE_LANG_AND_ID:C,MSVC>:/experimental:c11atomics>)
  set_target_properties(quickjs_cmeta_bridge_test PROPERTIES
    C_STANDARD 11
    C_STANDARD_REQUIRED ON
    C_EXTENSIONS OFF)
  target_include_directories(quickjs_cmeta_bridge_test PRIVATE
    ${PROJECT_SOURCE_DIR}/src)
  target_link_libraries(quickjs_cmeta_bridge_test PRIVATE
    TurboSCXML::_QuickJSCMetaBridge
    TurboSCXML::_QuickJSSandbox
    CMeta::CMeta Salts::TinyTest)
  add_test(NAME quickjs_cmeta_bridge_test COMMAND quickjs_cmeta_bridge_test)
endif()

if(TURBOSCXML_ENABLE_CHTTP_RESOURCE)
  turboscxml_add_test(
    scxml_chttp_resource_test
    scxml_chttp_resource_test.c
    LIBS TurboSCXML::CHttpResource CHttp::App
    INCLUDES ${PROJECT_SOURCE_DIR}/src)
  target_sources(scxml_chttp_resource_test PRIVATE
    ${PROJECT_SOURCE_DIR}/src/chttp_event_io_app.c)

  turboscxml_add_test(
    voicexml_chttp_resource_test
    voicexml_chttp_resource_test.c
    LIBS TurboSCXML::VoiceXMLCHttpResource
    INCLUDES ${PROJECT_SOURCE_DIR}/src)
endif()

if(TURBOSCXML_ENABLE_CHTTP_EVENT_IO)
  target_link_libraries(scxml_w3c_conformance_test PRIVATE
    TurboSCXML::CHttpEventIO)
  target_compile_definitions(scxml_w3c_conformance_test PRIVATE
    TURBOSCXML_TEST_CHTTP_EVENT_IO=1)
  turboscxml_add_test(
    scxml_chttp_codec_test
    scxml_chttp_codec_test.c
    LIBS TurboSCXML::CHttpEventIO
    INCLUDES ${PROJECT_SOURCE_DIR}/src)
  turboscxml_add_test(
    scxml_chttp_lifecycle_test
    scxml_chttp_lifecycle_test.c
    LIBS TurboSCXML::CHttpEventIO
    INCLUDES ${PROJECT_SOURCE_DIR}/src)
  turboscxml_add_test(
    scxml_chttp_egress_test
    scxml_chttp_egress_test.c
    LIBS TurboSCXML::CHttpEventIO
    INCLUDES ${PROJECT_SOURCE_DIR}/src)
  turboscxml_add_test(
    scxml_chttp_ingress_test
    scxml_chttp_ingress_test.c
    LIBS TurboSCXML::CHttpEventIO
    INCLUDES ${PROJECT_SOURCE_DIR}/src)
endif()
