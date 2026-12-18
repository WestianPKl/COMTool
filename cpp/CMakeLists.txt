cmake_minimum_required(VERSION 3.21)

project(
    COMTool
    VERSION 0.1.0
    LANGUAGES CXX
)

set(PROJECT_NAME COMTool)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

file(GLOB_RECURSE COM_CORE_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/core/*.cpp"
)

add_library(COMCore STATIC
    ${COM_CORE_SOURCES}
    "${CMAKE_CURRENT_SOURCE_DIR}/src/protocol/support.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/protocol/microdaq_protocol.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/protocol/response_parser.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/protocol/microdaq_client.cpp"
)

target_include_directories(COMCore
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

add_executable(${PROJECT_NAME}
    "${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp"
)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        COMCore
)

add_library(COMToolLib SHARED
    "${CMAKE_CURRENT_SOURCE_DIR}/src/api/com_api.cpp"
)

target_link_libraries(COMToolLib
    PRIVATE
        COMCore
)

target_compile_definitions(COMToolLib
    PRIVATE
        COMTOOL_BUILD
)

if(WIN32)
    target_link_libraries(COMCore PUBLIC ws2_32)
endif()

if(MINGW)
    foreach(target COMTool COMToolLib)
        target_link_options(${target} PRIVATE
            -static
            -static-libgcc
            -static-libstdc++
        )
    endforeach()
endif()

# Compiler warnings

foreach(target COMCore ${PROJECT_NAME} COMToolLib)
    if(MSVC)
        target_compile_options(${target}
            PRIVATE
                /W4
        )
    else()
        target_compile_options(${target}
            PRIVATE
                -Wall
                -Wextra
                -Wpedantic
        )
    endif()
endforeach()

# Output configuration

set_target_properties(COMCore PROPERTIES
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
)

set_target_properties(${PROJECT_NAME} PROPERTIES
    OUTPUT_NAME "${PROJECT_NAME}"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

set_target_properties(COMToolLib PROPERTIES
    OUTPUT_NAME "COMTool"
    PREFIX ""
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
)

include(CTest)

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()