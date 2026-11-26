# 构建阅读路线：产品UI／纯判据／共享核心 → 可执行入口 → 专项测试 → 仅产品分发清单。
# 目录分层不等于目标级链接隔离；cred_folder_core仍包含平台与功能实现，cred_grant_policy更窄。
# configure会复制打包模板到build，不改用户业务夹；install／CPack只组装载荷，不执行安装器。

cmake_minimum_required(VERSION 3.20)
project(CredLedger LANGUAGES CXX)

if(NOT MSVC)
    message(FATAL_ERROR "CredLedger 需要 MSVC：项目使用 Win32/Comctl32 与 #pragma comment(lib, ...)")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# CLI、EXE 资源、CPack 与 Inno 包装均读取同一版本；不通过文件名推断来源。
file(READ "${CMAKE_CURRENT_SOURCE_DIR}/scripts/build/version.json" CRED_VERSION_JSON)
string(JSON CRED_RELEASE_VERSION GET "${CRED_VERSION_JSON}" version)
string(JSON CRED_WINDOWS_VERSION GET "${CRED_VERSION_JSON}" windowsVersion)
string(JSON CRED_RELEASE_CHANNEL GET "${CRED_VERSION_JSON}" channel)
if(NOT CRED_WINDOWS_VERSION MATCHES "^[0-9]+[.][0-9]+[.][0-9]+[.][0-9]+$")
    message(FATAL_ERROR "windowsVersion must contain four numeric components")
endif()
string(REPLACE "." "," CRED_RESOURCE_VERSION "${CRED_WINDOWS_VERSION}")
configure_file("scripts/build/cmake/CredVersion.rc.in" "generated/CredVersion.rc" @ONLY)
file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/release-info.json"
    "{\n  \"product\": \"CredLedger\",\n  \"version\": \"${CRED_RELEASE_VERSION}\",\n  \"windowsVersion\": \"${CRED_WINDOWS_VERSION}\",\n  \"channel\": \"${CRED_RELEASE_CHANNEL}\"\n}\n")

# 随包目录只提供模板；业务工作区由用户选择并由程序生成，不会被构建覆盖。
foreach(workspace permissions_management credential_proxy git_assistant)
    foreach(config IN LISTS CMAKE_CONFIGURATION_TYPES)
        set(workspace_files folder-contract.jsonl)
        if(workspace STREQUAL "permissions_management")
            list(APPEND workspace_files definition.jsonl)
        endif()
        foreach(file IN LISTS workspace_files)
            configure_file("src/pipeline/L2-Common/assets/${workspace}/${file}"
                "bin/${config}/templates/workspaces/${workspace}/${file}" COPYONLY)
        endforeach()
        if(workspace STREQUAL "credential_proxy")
            set(seed proxy.jsonl)
        elseif(workspace STREQUAL "git_assistant")
            set(seed helpers.jsonl)
        else()
            set(seed "")
        endif()
        if(seed)
            configure_file("src/pipeline/L2-Common/assets/${workspace}/${seed}"
                "bin/${config}/templates/workspaces/${workspace}/${seed}" COPYONLY)
        endif()
    endforeach()
endforeach()

# 静态 CRT：Debug/Release 都不依赖 MSVC debug runtime DLL。
foreach(config IN LISTS CMAKE_CONFIGURATION_TYPES)
    configure_file("examples/creds-demo/folder-contract.jsonl"
        "bin/${config}/templates/credential-folder.jsonl" COPYONLY)
endforeach()

set(CMAKE_MSVC_RUNTIME_LIBRARY
    "MultiThreaded$<$<CONFIG:Debug>:Debug>")

enable_language(RC)

# Reusable UI layer: app shell, shared controls/theme, and feature views.
add_library(cred_ui STATIC
    src/pipeline/L5-Workspace/L5-InitializationGuide.cpp
    src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp
    src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp
    src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp
    src/pipeline/L5-Workspace/L5-WorkspaceSeed.cpp
    src/pipeline/L5-Workspace/L5-AppWindow.cpp
    src/pipeline/L2-Common/L2_3-AppActions.cpp
    src/pipeline/L2-Common/L2_3-AppIcon.cpp
    src/pipeline/L2-Common/L2_3-UiControls.cpp
    src/pipeline/L2-Common/L2_3-UiModal.cpp
    src/pipeline/L2-Common/L2_3-UiTheme.cpp
    src/pipeline/L2-Common/L2_3-UiDpi.cpp
    src/pipeline/L2-Common/L2_3-UiLocale.cpp
    src/pipeline/L5-Workspace/L5-WelcomeUi.cpp
    src/pipeline/L3_1-Credentials/L4_1_3-FolderLayout.cpp
    src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp
    src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp
    src/pipeline/L3_1-Credentials/L4_1_3-FolderViewLayout.cpp
    src/pipeline/L3_1-Credentials/L4_1_3-RecordDialog.cpp
    src/pipeline/L3_1-Credentials/L4_1_3-HistoryDialog.cpp
    src/pipeline/L3_1-Credentials/L4_1_3-RawDialog.cpp
    src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp
    src/pipeline/L3_2-Permissions/L4_2_3-AiHttpDialog.cpp
    src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp
    src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp
    src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp
    src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp
    src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp
    src/pipeline/L3_3-Proxy/L4_3_4-ProxyProjection.cpp
    src/pipeline/L3_4-Git/L4_4_3-GitProjection.cpp
    src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.cpp
    src/pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.cpp
    src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp
    src/pipeline/L2-Common/L2_3-WorkspaceUi.cpp
    src/pipeline/L2-Common/L2_3-FieldDialog.cpp
    src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp
    src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp
    src/pipeline/L3_5-Preferences/L4_5_1-UserConfig.cpp
    src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp
    src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp
    src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp
    src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp
    src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp
    src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp
    src/pipeline/L2-Common/L2_3-AuditDialog.cpp
    src/pipeline/L2-Common/L2_3-UiFilePicker.cpp
    src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp
    src/pipeline/L2-Common/L2_3-FolderPicker.cpp
)

target_include_directories(cred_ui PUBLIC
    src
    src/vendor
    src/pipeline/L2-Common/assets
)

target_compile_definitions(cred_ui PUBLIC
    UNICODE
    _UNICODE
    NOMINMAX
    WIN32_LEAN_AND_MEAN
)

target_compile_options(cred_ui PUBLIC
    $<$<COMPILE_LANGUAGE:CXX>:/utf-8>
    $<$<COMPILE_LANGUAGE:CXX>:/W3>
    $<$<COMPILE_LANGUAGE:CXX>:/MP>)

# 系统/第三方头的预编译头；项目头不进 PCH，避免业务改动导致整块重编译。
target_precompile_headers(cred_ui PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src/pipeline/L2-Common/L2_2-pch_ui.h")

target_link_libraries(cred_ui PUBLIC comctl32 user32 gdi32 uxtheme cred_folder_core shell32 ole32 oleaut32 oleacc)
target_link_options(cred_ui INTERFACE
    "/MANIFESTDEPENDENCY:type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'")

add_executable(CredLedger WIN32 src/pipeline/L0-Pre/L0-Gui.cpp src/pipeline/L2-Common/assets/CredLedger.rc)
target_link_libraries(CredLedger PRIVATE cred_ui)
target_compile_definitions(CredLedger PRIVATE "$<$<CONFIG:Debug>:CRED_DEVELOPMENT_EXAMPLES=1>")

set_target_properties(CredLedger PROPERTIES
    OUTPUT_NAME "CredLedger"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

# 受管账号登录宿主：持有独立登录令牌，通过身份校验的管道处理窗口生命周期。
add_executable(CredWorkspaceHost src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)
target_include_directories(CredWorkspaceHost PRIVATE src/vendor)
target_compile_definitions(CredWorkspaceHost PRIVATE UNICODE _UNICODE NOMINMAX WIN32_LEAN_AND_MEAN)
target_compile_options(CredWorkspaceHost PRIVATE /utf-8 /W3)
target_link_libraries(CredWorkspaceHost PRIVATE advapi32 user32 secur32 wtsapi32)
set_target_properties(CredWorkspaceHost PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
add_dependencies(CredLedger CredWorkspaceHost)
add_executable(cred_workspace_native_tests tests/integration/workspace_native_tests.cpp)
target_include_directories(cred_workspace_native_tests PRIVATE src/vendor)
target_compile_definitions(cred_workspace_native_tests PRIVATE UNICODE _UNICODE NOMINMAX WIN32_LEAN_AND_MEAN)
target_compile_options(cred_workspace_native_tests PRIVATE /utf-8 /W3)
target_link_libraries(cred_workspace_native_tests PRIVATE advapi32 user32 secur32 wtsapi32)
set_target_properties(cred_workspace_native_tests PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
add_test(NAME cred_workspace_native COMMAND cred_workspace_native_tests)
add_test(NAME cred_managed_workspace COMMAND powershell -NoProfile -ExecutionPolicy Bypass -File "${CMAKE_CURRENT_SOURCE_DIR}/tests/integration/managed_workspace_tests.ps1")
add_test(NAME cred_reuse_process COMMAND powershell -NoProfile -ExecutionPolicy Bypass -File "${CMAKE_CURRENT_SOURCE_DIR}/tests/integration/reuse_process_tests.ps1")

# 若用 Visual Studio 打开 build/ 下生成的解决方案，默认启动项为 CredLedger
set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT CredLedger)

# ---------------------------------------------------------------------------
# 凭证台账工具（L0）：只元数据，不读写任何凭证值
# ---------------------------------------------------------------------------
# 凭证夹核心：GUI 主线只链接这个目标。
# 窄策略目标仅依赖标准库与 MSVC CRT 日期转换，不继承 core PCH/vendor/平台链接。
 # 单独的纯判据目标便于内存输入测试；不要为了访问便利把Windows／文件I/O依赖传入此库。
add_library(cred_grant_policy STATIC
    src/pipeline/L1-Core/L1-GrantEvaluation.cpp
    src/pipeline/L1-Core/L1-Utc.cpp
)
target_include_directories(cred_grant_policy PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src")
target_compile_features(cred_grant_policy PUBLIC cxx_std_17)
target_compile_options(cred_grant_policy PUBLIC /utf-8 PRIVATE /W3 /MP)

 # 共用实现由GUI／CLI调用；PUBLIC依赖决定消费者可见接口，不代表每个功能都可任意越层访问。
add_library(cred_folder_core STATIC
    src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp
    src/pipeline/L2-Common/L2_2-CliSupport.cpp
    src/pipeline/L3_3-Proxy/L4_3_2-BrokerCli.cpp
    src/pipeline/L2-Common/L2_1-JsonlReader.cpp
    src/pipeline/L2-Common/L2_1-SnapshotQuery.cpp
    src/pipeline/L1-Core/L1-StreamRedactor.cpp
    src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.cpp
    src/pipeline/L3_4-Git/L4_4_1-GitUseCase.cpp
    src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp
    src/pipeline/L2-Common/L2_1-FolderModel.cpp
    src/pipeline/L2-Common/L2_1-FolderProjection.cpp
    src/pipeline/L1-Core/L1-ProxyState.cpp
    src/pipeline/L2-Common/L2_1-EditorDraft.cpp
    src/pipeline/L2-Common/L2_1-EditCommands.cpp
    src/pipeline/L2-Common/L2_1-FolderSupport.cpp
    src/pipeline/L3_1-Credentials/L4_1_1-FolderValidation.cpp
    src/pipeline/L2-Common/L2_1-NetworkView.cpp
    src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp
    src/pipeline/L2-Common/L2_1-AuditView.cpp
    src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp
    src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp
    src/pipeline/L3_2-Permissions/L4_2_1-RouteReadiness.cpp
    src/pipeline/L3_2-Permissions/L4_2_2-HumanGrant.cpp
    src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp
    src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp
    src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp
    src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp
    src/pipeline/L3_3-Proxy/L4_3_2-WinHttpTransport.cpp
    src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp
    src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.cpp
    src/pipeline/L3_2-Permissions/L4_2_1-Placements.cpp
    src/pipeline/L2-Common/L2_1-FolderAudit.cpp
    src/pipeline/L3_1-Credentials/L4_1_1-AuthResolver.cpp
    src/pipeline/L3_4-Git/L4_4_1-HostPolicy.cpp
    src/pipeline/L3_4-Git/L4_4_2-GitCredential.cpp
    src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp
    src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp
    src/pipeline/L2-Common/L2_2-Platform.cpp
)

target_include_directories(cred_folder_core PUBLIC
    src
    src/vendor
)

target_compile_definitions(cred_folder_core PUBLIC
    UNICODE
    _UNICODE
    NOMINMAX
    WIN32_LEAN_AND_MEAN
)

target_compile_options(cred_folder_core PUBLIC
    $<$<COMPILE_LANGUAGE:CXX>:/utf-8>
    $<$<COMPILE_LANGUAGE:CXX>:/W3>
    $<$<COMPILE_LANGUAGE:CXX>:/MP>)

target_precompile_headers(cred_folder_core PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src/pipeline/L2-Common/L2_2-pch_core.h")

target_link_libraries(cred_folder_core PUBLIC cred_grant_policy advapi32 bcrypt winhttp ws2_32)

# 保留既有目标名供构建调用；旧产品实现和链接消费者均已删除。
add_library(cred_legacy INTERFACE)
target_link_libraries(cred_legacy INTERFACE cred_folder_core)

add_executable(cred
    src/pipeline/L0-Pre/L0-Cli.cpp
    src/pipeline/L0-Pre/L0-AuthCli.cpp
)
target_link_libraries(cred PRIVATE cred_folder_core)
target_compile_definitions(cred PRIVATE CRED_VERSION_TEXT="${CRED_RELEASE_VERSION}")
foreach(product CredLedger cred CredWorkspaceHost)
    target_sources(${product} PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/generated/CredVersion.rc")
endforeach()
set_target_properties(cred PROPERTIES
    OUTPUT_NAME "cred"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

 # CTest只登记本机可运行用例；Node／PowerShell存在性会影响实际登记，需看当前ctest列表。
enable_testing()
add_executable(cred_ui_tests tests/ui/cred_ui_tests.cpp tests/ui/round23_tests.cpp tests/ui/round29_tests.cpp tests/ui/round31_ui_tests.cpp tests/ui/ui_support_tests.cpp tests/ui/opt02_ui_tests.cpp tests/ui/ui_dpi_tests.cpp tests/ui/p2_ui_tests.cpp src/pipeline/L2-Common/assets/CredLedger.rc)
target_link_libraries(cred_ui_tests PRIVATE cred_ui)
target_compile_definitions(cred_ui_tests PRIVATE CRED_TEST_FIXTURE_DIR="${CMAKE_SOURCE_DIR}/examples/creds-demo")
set_target_properties(cred_ui_tests PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
add_test(NAME cred_ui_tests COMMAND cred_ui_tests "${CMAKE_SOURCE_DIR}/examples/creds-demo")
add_test(NAME cred_ui_feature_tests COMMAND cred_ui_tests --feature-suite)
add_test(NAME cred_ui_locale_tests COMMAND cred_ui_tests --bilingual-smoke)
# 日常只跑一条同屏双语冒烟；完整尺寸/DPI 回归留给集成或发布。
set_tests_properties(cred_ui_locale_tests PROPERTIES LABELS "ui-smoke")
set_tests_properties(cred_ui_locale_tests PROPERTIES ENVIRONMENT "CRED_UI_LANG=en-US")
# 合成 UI 必须有界失败，避免未处理的平台弹窗无限挂起验证。
set_tests_properties(cred_ui_tests cred_ui_feature_tests cred_ui_locale_tests PROPERTIES TIMEOUT 90 RUN_SERIAL TRUE)

add_executable(cred_workspace_contract_tests tests/ui/workspace_contract_tests.cpp tests/ui/workspace_repaint_tests.cpp src/pipeline/L2-Common/assets/CredLedger.rc)
add_test(NAME cred_ai_workspace_module COMMAND cred_workspace_contract_tests --ai-workspace-module)
set_tests_properties(cred_ai_workspace_module PROPERTIES TIMEOUT 25)
target_link_libraries(cred_workspace_contract_tests PRIVATE cred_ui)
target_compile_definitions(cred_workspace_contract_tests PRIVATE CRED_TEST_FIXTURE_DIR="${CMAKE_SOURCE_DIR}/examples/creds-demo")
set_target_properties(cred_workspace_contract_tests PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
add_test(NAME cred_workspace_contract_tests COMMAND cred_workspace_contract_tests)
add_test(NAME cred_window_presentation_tests COMMAND cred_workspace_contract_tests --window-presentation)
add_test(NAME cred_onboarding_tests COMMAND cred_workspace_contract_tests --initialization-guide)
set_tests_properties(cred_onboarding_tests PROPERTIES TIMEOUT 60)
set_tests_properties(cred_workspace_contract_tests PROPERTIES TIMEOUT 45)

add_executable(cred_tests tests/core/cred_tests.cpp)
target_link_libraries(cred_tests PRIVATE cred_folder_core)
set_target_properties(cred_tests PROPERTIES
    OUTPUT_NAME "cred_tests"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME cred_tests COMMAND cred_tests)
# 合成 Git 仓库不继承宿主注入的配置；Windows PowerShell 会丢失空环境值，造成 COUNT 与 VALUE 不配对。
file(WRITE "${CMAKE_BINARY_DIR}/synthetic-empty.gitconfig" "")
set_tests_properties(cred_tests PROPERTIES ENVIRONMENT "GIT_CONFIG_COUNT=0;GIT_CONFIG_GLOBAL=${CMAKE_BINARY_DIR}/synthetic-empty.gitconfig;GIT_CONFIG_NOSYSTEM=1")

add_executable(cred_edit_commands_tests tests/core/cred_edit_commands_tests.cpp)
target_link_libraries(cred_edit_commands_tests PRIVATE cred_folder_core)
set_target_properties(cred_edit_commands_tests PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
add_test(NAME cred_edit_commands_tests COMMAND cred_edit_commands_tests)

add_executable(cred_git_tests tests/integration/cred_git_tests.cpp)
target_link_libraries(cred_git_tests PRIVATE cred_folder_core)
set_target_properties(cred_git_tests PROPERTIES
    OUTPUT_NAME "cred_git_tests"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME cred_git_tests COMMAND cred_git_tests)

add_executable(cred_ssh_tests tests/integration/cred_ssh_tests.cpp)
target_link_libraries(cred_ssh_tests PRIVATE cred_folder_core)
set_target_properties(cred_ssh_tests PROPERTIES
    OUTPUT_NAME "cred_ssh_tests"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME cred_ssh_tests COMMAND cred_ssh_tests)

add_executable(cred_auth_cli_tests
    tests/integration/cred_auth_cli_tests.cpp
    src/pipeline/L0-Pre/L0-AuthCli.cpp
)
target_link_libraries(cred_auth_cli_tests PRIVATE cred_folder_core)
set_target_properties(cred_auth_cli_tests PROPERTIES
    OUTPUT_NAME "cred_auth_cli_tests"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME cred_auth_cli_tests COMMAND cred_auth_cli_tests)

add_executable(cred_grants_tests tests/core/cred_grants_tests.cpp)
target_link_libraries(cred_grants_tests PRIVATE cred_folder_core)
set_target_properties(cred_grants_tests PROPERTIES
    OUTPUT_NAME "cred_grants_tests"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME cred_grants_tests COMMAND cred_grants_tests)

add_executable(cred_grant_write_tests tests/core/cred_grant_write_tests.cpp)
target_link_libraries(cred_grant_write_tests PRIVATE cred_folder_core)
set_target_properties(cred_grant_write_tests PROPERTIES
    OUTPUT_NAME "cred_grant_write_tests"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME cred_grant_write_tests COMMAND cred_grant_write_tests)

add_executable(cred_placements_tests tests/core/cred_placements_tests.cpp)
target_link_libraries(cred_placements_tests PRIVATE cred_folder_core)
set_target_properties(cred_placements_tests PROPERTIES
    OUTPUT_NAME "cred_placements_tests"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME cred_placements_tests COMMAND cred_placements_tests)

add_executable(cred_folder_audit_tests tests/core/cred_folder_audit_tests.cpp)
target_link_libraries(cred_folder_audit_tests PRIVATE cred_folder_core)
set_target_properties(cred_folder_audit_tests PROPERTIES
    OUTPUT_NAME "cred_folder_audit_tests"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME cred_folder_audit_tests COMMAND cred_folder_audit_tests)

# 仅测试用假 git，输出到独立目录；测试把该目录放在 PATH 最前面。
add_executable(fake_git tests/fixtures/fake_git.cpp)
set_target_properties(fake_git PROPERTIES
    OUTPUT_NAME "git"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/fake-git"
)

add_executable(cred_broker_cli_tests tests/integration/cred_broker_cli_tests.cpp)
target_link_libraries(cred_broker_cli_tests PRIVATE cred_folder_core)
set_target_properties(cred_broker_cli_tests PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
add_test(NAME cred_broker_cli_tests COMMAND cred_broker_cli_tests)
set_tests_properties(cred_broker_cli_tests PROPERTIES TIMEOUT 30)

add_executable(cred_broker_tests tests/integration/cred_broker_tests.cpp)
target_link_libraries(cred_broker_tests PRIVATE cred_folder_core)
set_target_properties(cred_broker_tests PROPERTIES
    OUTPUT_NAME "cred_broker_tests"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
target_compile_definitions(cred_broker_tests PRIVATE
    FAKE_GIT_DIR="$<TARGET_FILE_DIR:fake_git>"
)
add_dependencies(cred_broker_tests fake_git)
add_test(NAME cred_broker_tests COMMAND cred_broker_tests)

add_executable(cred_placement_write_tests tests/core/cred_placement_write_tests.cpp)
target_link_libraries(cred_placement_write_tests PRIVATE cred_folder_core)
set_target_properties(cred_placement_write_tests PROPERTIES
    OUTPUT_NAME "cred_placement_write_tests"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME cred_placement_write_tests COMMAND cred_placement_write_tests)

add_executable(cred_entity_write_tests tests/core/cred_entity_write_tests.cpp)
target_link_libraries(cred_entity_write_tests PRIVATE cred_folder_core)
set_target_properties(cred_entity_write_tests PROPERTIES
    OUTPUT_NAME "cred_entity_write_tests"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME cred_entity_write_tests COMMAND cred_entity_write_tests)

add_executable(cred_broker_http_tests tests/integration/cred_broker_http_tests.cpp)
target_link_libraries(cred_broker_http_tests PRIVATE cred_folder_core)
set_target_properties(cred_broker_http_tests PROPERTIES
    OUTPUT_NAME "cred_broker_http_tests"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME cred_broker_http_tests COMMAND cred_broker_http_tests)

add_executable(cred_broker_auth_tests tests/integration/cred_broker_auth_tests.cpp)
target_link_libraries(cred_broker_auth_tests PRIVATE cred_folder_core)
set_target_properties(cred_broker_auth_tests PROPERTIES
    OUTPUT_NAME "cred_broker_auth_tests"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME cred_broker_auth_tests COMMAND cred_broker_auth_tests)

add_executable(cred_ai_bindings_tests tests/core/cred_ai_bindings_tests.cpp)
target_link_libraries(cred_ai_bindings_tests PRIVATE cred_folder_core)
set_target_properties(cred_ai_bindings_tests PROPERTIES
    OUTPUT_NAME "cred_ai_bindings_tests"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME cred_ai_bindings_tests COMMAND cred_ai_bindings_tests)

add_executable(cred_folder_validation_tests
    tests/core/cred_folder_validation_tests.cpp)
target_link_libraries(cred_folder_validation_tests PRIVATE cred_folder_core)
set_target_properties(cred_folder_validation_tests PROPERTIES
    OUTPUT_NAME "cred_folder_validation_tests"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME cred_folder_validation_tests COMMAND cred_folder_validation_tests)

add_executable(cred_network_view_tests tests/core/cred_network_view_tests.cpp)
target_link_libraries(cred_network_view_tests PRIVATE cred_folder_core)
set_target_properties(cred_network_view_tests PROPERTIES
    OUTPUT_NAME "cred_network_view_tests"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME cred_network_view_tests COMMAND cred_network_view_tests)

# P1a foundation; kept in a separate file to minimize churn in this root file.
include("${CMAKE_CURRENT_SOURCE_DIR}/scripts/build/cmake/CredFoundation.cmake")

# Node tests use loopback servers and temporary synthetic ledgers only. Pass
# the active configuration's CLI path so Debug and Release use their own build.
find_program(CRED_NODE_EXECUTABLE NAMES node)
if(CRED_NODE_EXECUTABLE)
    # 投影契约和正式 PS 入口均只使用合成夹具，不访问运行中网关。
    add_test(NAME fleet_public_contract_tests COMMAND "${CRED_NODE_EXECUTABLE}"
        "${CMAKE_SOURCE_DIR}/tests/integration/fleet_public_contract_tests.mjs")
    set_tests_properties(fleet_public_contract_tests PROPERTIES TIMEOUT 45)
    find_program(CRED_POWERSHELL_EXECUTABLE NAMES powershell)
    if(CRED_POWERSHELL_EXECUTABLE)
        add_test(NAME gateway_process_tests COMMAND "${CRED_POWERSHELL_EXECUTABLE}"
            -NoProfile -ExecutionPolicy Bypass -File "${CMAKE_SOURCE_DIR}/tests/integration/gateway_process_tests.ps1"
            -CredPath "$<TARGET_FILE:cred>" -HostPath "$<TARGET_FILE:CredLedger>")
        set_tests_properties(gateway_process_tests PROPERTIES TIMEOUT 60 RUN_SERIAL TRUE)
        add_test(NAME fleet_projection_tests COMMAND "${CRED_POWERSHELL_EXECUTABLE}"
            -NoProfile -ExecutionPolicy Bypass -File "${CMAKE_SOURCE_DIR}/tests/integration/fleet_projection_tests.ps1")
        set_tests_properties(fleet_projection_tests PROPERTIES TIMEOUT 30)
        add_test(NAME ai_codex_config_tests COMMAND "${CRED_POWERSHELL_EXECUTABLE}"
            -NoProfile -ExecutionPolicy Bypass -File "${CMAKE_SOURCE_DIR}/tests/integration/ai_codex_config_tests.ps1")
        set_tests_properties(ai_codex_config_tests PROPERTIES TIMEOUT 45)
        add_test(NAME workspace_runtime_tests COMMAND "${CRED_POWERSHELL_EXECUTABLE}"
            -NoProfile -ExecutionPolicy Bypass -File "${CMAKE_SOURCE_DIR}/tests/integration/workspace_runtime_tests.ps1")
        set_tests_properties(workspace_runtime_tests PROPERTIES TIMEOUT 45)
    endif()
    add_test(NAME cred_grant_cli_contract_tests COMMAND "${CRED_NODE_EXECUTABLE}"
        "${CMAKE_SOURCE_DIR}/tests/integration/cred_grant_cli_contract_tests.mjs" "$<TARGET_FILE:cred>")
    set_tests_properties(cred_grant_cli_contract_tests PROPERTIES TIMEOUT 30)
    add_test(NAME opencode_gateway_tests COMMAND "${CRED_NODE_EXECUTABLE}"
        "${CMAKE_SOURCE_DIR}/tests/integration/opencode_gateway_tests.mjs" "$<TARGET_FILE:cred>")
    add_test(NAME opencode_adapter_tests COMMAND "${CRED_NODE_EXECUTABLE}"
        "${CMAKE_SOURCE_DIR}/tests/integration/opencode_adapter_tests.mjs")
    # 当前应用层依赖检查，不替代行为验证或全仓结构检查。
    add_test(NAME application_boundaries COMMAND "${CRED_NODE_EXECUTABLE}"
        "${CMAKE_SOURCE_DIR}/scripts/checks/application-boundaries.mjs")
    add_test(NAME repository_structure_check COMMAND "${CRED_NODE_EXECUTABLE}"
        "${CMAKE_SOURCE_DIR}/scripts/checks/structure-check.mjs")
    add_test(NAME repository_structure_tests COMMAND "${CRED_NODE_EXECUTABLE}"
        "${CMAKE_SOURCE_DIR}/tests/integration/structure_checks_tests.mjs")
    add_test(NAME function_map_check COMMAND "${CRED_NODE_EXECUTABLE}"
        "${CMAKE_SOURCE_DIR}/scripts/checks/function-map-check.mjs")
    add_test(NAME function_map_tests COMMAND "${CRED_NODE_EXECUTABLE}"
        "${CMAKE_SOURCE_DIR}/tests/integration/function_map_tests.mjs")
    add_test(NAME function_inventory_view_tests COMMAND "${CRED_NODE_EXECUTABLE}"
        "${CMAKE_SOURCE_DIR}/tests/integration/function_inventory_view_tests.mjs")
    add_test(NAME function_similarity_view_tests COMMAND "${CRED_NODE_EXECUTABLE}"
        "${CMAKE_SOURCE_DIR}/tests/integration/function_similarity_view_tests.mjs")
    add_test(NAME reuse_review_tests COMMAND "${CRED_NODE_EXECUTABLE}"
        "${CMAKE_SOURCE_DIR}/tests/integration/reuse_review_tests.mjs")
    add_test(NAME complete_reuse_review_tests COMMAND "${CRED_NODE_EXECUTABLE}"
        "${CMAKE_SOURCE_DIR}/tests/integration/complete_reuse_review_tests.mjs")
    add_test(NAME reuse_deep_review_tests COMMAND "${CRED_NODE_EXECUTABLE}"
        "${CMAKE_SOURCE_DIR}/tests/integration/reuse_deep_review_tests.mjs")
    add_test(NAME reuse_execution_spec_tests COMMAND "${CRED_NODE_EXECUTABLE}"
        "${CMAKE_SOURCE_DIR}/tests/integration/reuse_execution_spec_tests.mjs")
    add_test(NAME workspace_adapter_boundaries COMMAND "${CRED_NODE_EXECUTABLE}"
        "${CMAKE_SOURCE_DIR}/tests/integration/workspace_adapter_boundary_tests.mjs")
    set_tests_properties(opencode_gateway_tests opencode_adapter_tests PROPERTIES TIMEOUT 45)
else()
    message(WARNING "Node not found: synthetic opencode gateway/adapter tests unavailable")
endif()

# 内存特征测试只链接窄策略库，避免 core 的 PCH/平台依赖掩盖边界。
add_executable(cred_grant_policy_tests tests/core/cred_grant_policy_tests.cpp)
target_link_libraries(cred_grant_policy_tests PRIVATE cred_grant_policy)
set_target_properties(cred_grant_policy_tests PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
add_test(NAME cred_grant_policy_tests COMMAND cred_grant_policy_tests)

# 独立编译同一脱敏实现，不链接 core/PCH/vendor 或平台库。
add_executable(cred_stream_redactor_tests tests/core/cred_stream_redactor_tests.cpp src/pipeline/L1-Core/L1-StreamRedactor.cpp)
target_include_directories(cred_stream_redactor_tests PRIVATE src)
target_compile_features(cred_stream_redactor_tests PRIVATE cxx_std_17)
target_compile_options(cred_stream_redactor_tests PRIVATE /utf-8 /W3)
set_target_properties(cred_stream_redactor_tests PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
add_test(NAME cred_stream_redactor_tests COMMAND cred_stream_redactor_tests)

add_executable(cred_http_access_policy_tests tests/core/cred_http_access_policy_tests.cpp)
target_link_libraries(cred_http_access_policy_tests PRIVATE cred_folder_core)
set_target_properties(cred_http_access_policy_tests PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
add_test(NAME cred_http_access_policy_tests COMMAND cred_http_access_policy_tests)

# OPT-04：业务阶段与异步模型专项，保留原测试入口。
add_executable(cred_pipeline_tests tests/core/cred_pipeline_tests.cpp)
target_link_libraries(cred_pipeline_tests PRIVATE cred_folder_core shell32)
set_target_properties(cred_pipeline_tests PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
add_test(NAME cred_pipeline_tests COMMAND cred_pipeline_tests)
add_executable(cred_desktop_account_tests tests/core/cred_desktop_account_tests.cpp)
target_link_libraries(cred_desktop_account_tests PRIVATE cred_folder_core)
set_target_properties(cred_desktop_account_tests PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
add_test(NAME cred_desktop_account_tests COMMAND cred_desktop_account_tests)
add_test(NAME cred_proxy_runtime_tests COMMAND cred_ui_tests --pipeline-runtime)
add_test(NAME cred_editor_pipeline_tests COMMAND cred_workspace_contract_tests --pipelines)
set_tests_properties(cred_pipeline_tests cred_proxy_runtime_tests cred_editor_pipeline_tests PROPERTIES TIMEOUT 45)
if(CRED_NODE_EXECUTABLE)
    add_test(NAME cred_desktop_account_cli_tests COMMAND "${CRED_NODE_EXECUTABLE}" "${CMAKE_SOURCE_DIR}/tests/integration/cred_desktop_account_cli_tests.mjs" "$<TARGET_FILE:cred>")
    add_test(NAME gateway_pipeline_tests COMMAND "${CRED_NODE_EXECUTABLE}" "${CMAKE_SOURCE_DIR}/tests/integration/gateway_pipeline_tests.mjs")
    add_test(NAME gateway_regression_tests COMMAND "${CRED_NODE_EXECUTABLE}" "${CMAKE_SOURCE_DIR}/tests/integration/gateway_regression_tests.mjs")
    set_tests_properties(gateway_regression_tests PROPERTIES TIMEOUT 30)
    add_test(NAME gateway_reference_tests COMMAND "${CRED_NODE_EXECUTABLE}" "${CMAKE_SOURCE_DIR}/tests/integration/gateway_reference_tests.mjs" "$<TARGET_FILE:cred>")
    set_tests_properties(gateway_reference_tests PROPERTIES TIMEOUT 30)
endif()

# 分发只采集产品与打包模板，不复制构建目录中的本机工作区或配置。
install(TARGETS CredLedger cred CredWorkspaceHost RUNTIME DESTINATION .)
install(FILES "LICENSE" "docs/licenses/THIRD-PARTY-NOTICES.md" DESTINATION .)
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/release-info.json" DESTINATION .)
install(FILES "docs/licenses/nlohmann-json-LICENSE.MIT" "docs/licenses/WIL-LICENSE.MIT"
    "docs/licenses/WIL-ThirdPartyNotices.txt" DESTINATION licenses)
foreach(workspace permissions_management credential_proxy git_assistant)
    install(DIRECTORY "src/pipeline/L2-Common/assets/${workspace}"
        DESTINATION templates/workspaces FILES_MATCHING PATTERN "*.jsonl")
endforeach()
install(FILES "examples/creds-demo/folder-contract.jsonl"
    DESTINATION templates RENAME credential-folder.jsonl)
install(DIRECTORY "src/pipeline/L3_3-Proxy" DESTINATION runtime/pipeline
    FILES_MATCHING PATTERN "*.mjs" PATTERN "L4_3_3-GatewayProcess.ps1")
install(DIRECTORY "src/pipeline/L3_6-Isolation" DESTINATION runtime/pipeline
    FILES_MATCHING PATTERN "*.ps1")
install(FILES "src/pipeline/L2-Common/assets/setup-guide.jsonl" DESTINATION runtime/pipeline/L2-Common/assets)
install(DIRECTORY "src/vendor/proxy-agents" DESTINATION runtime/vendor)

option(CRED_PACKAGE_EXAMPLES "Include the repository's synthetic teaching folder" ON)
if(CRED_PACKAGE_EXAMPLES)
    install(DIRECTORY "examples/creds-demo/" DESTINATION templates/demo
        FILES_MATCHING PATTERN "*.jsonl" PATTERN "README.md" PATTERN "keys" EXCLUDE)
endif()

# Node 可由分发者显式携带；未配置时使用目标设备的 PATH，不自动下载或安装。
set(CRED_BUNDLED_NODE "" CACHE FILEPATH "Node executable to bundle with the Windows package")
set(CRED_NODE_LICENSE "" CACHE FILEPATH "LICENSE from the same Node distribution")
if(CRED_BUNDLED_NODE)
    if(NOT EXISTS "${CRED_BUNDLED_NODE}" OR NOT EXISTS "${CRED_NODE_LICENSE}")
        message(FATAL_ERROR "Bundled Node requires both CRED_BUNDLED_NODE and CRED_NODE_LICENSE")
    endif()
    install(PROGRAMS "${CRED_BUNDLED_NODE}" DESTINATION runtime RENAME node.exe)
    install(FILES "${CRED_NODE_LICENSE}" DESTINATION runtime RENAME LICENSE.node.txt)
endif()

set(CPACK_GENERATOR ZIP)
set(CPACK_PACKAGE_NAME CredLedger)
set(CPACK_PACKAGE_VENDOR CredLedger)
set(CPACK_PACKAGE_VERSION "${CRED_RELEASE_VERSION}")
string(REPLACE "." ";" CRED_VERSION_COMPONENTS "${CRED_WINDOWS_VERSION}")
list(GET CRED_VERSION_COMPONENTS 0 CPACK_PACKAGE_VERSION_MAJOR)
list(GET CRED_VERSION_COMPONENTS 1 CPACK_PACKAGE_VERSION_MINOR)
list(GET CRED_VERSION_COMPONENTS 2 CPACK_PACKAGE_VERSION_PATCH)
set(CPACK_PACKAGE_FILE_NAME "CredLedger-${CPACK_PACKAGE_VERSION}-windows-x64")
set(CPACK_INCLUDE_TOPLEVEL_DIRECTORY ON)
include(CPack)
