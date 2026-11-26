# 为既有核心目标补入上下文／仓储／诊断日志，并登记相应专项测试，不创建另一套领域实现。
# 本片段由根 CMake include，路径相对仓根；测试使用传入的虚构样例，不要求真实凭证夹。

# P1a foundation: Result/log/repository plus their focused test target.
# Included at the end of the root CMakeLists.txt to keep merge churn small.

target_sources(cred_folder_core PRIVATE
    src/pipeline/L2-Common/L2_2-AppContext.cpp
    src/pipeline/L2-Common/L2_1-FolderRepository.cpp
    src/pipeline/L2-Common/L2_2-Log.cpp
)

add_executable(cred_foundation_tests tests/core/cred_foundation_tests.cpp)
target_link_libraries(cred_foundation_tests PRIVATE cred_folder_core)
set_target_properties(cred_foundation_tests PROPERTIES
    OUTPUT_NAME "cred_foundation_tests"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
add_test(NAME cred_foundation_tests COMMAND cred_foundation_tests
    "${CMAKE_SOURCE_DIR}/examples/creds-demo")
