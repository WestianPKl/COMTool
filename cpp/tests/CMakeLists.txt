include(FetchContent)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.17.0
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(googletest)

# add_executable(COMTests
#     test_basic.cpp
#     test_protocol.cpp
# )

# target_link_libraries(COMTests PRIVATE
#     COMCore
#     GTest::gtest_main
# )

add_executable(COMTests
    test_basic.cpp
    test_protocol.cpp
    test_protocol_mock.cpp
)

target_link_libraries(COMTests PRIVATE
    COMCore
    GTest::gmock_main
)

include(GoogleTest)

gtest_discover_tests(COMTests)