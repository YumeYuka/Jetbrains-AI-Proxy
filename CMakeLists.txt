cmake_minimum_required(VERSION 4.1)

project(Jetbrains-AI-Proxy)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


option(BUILD_STATIC "Build with static linking" ON)

if (BUILD_STATIC AND MSVC)

    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    message(STATUS "Using static MSVC runtime library")
endif ()


if (WIN32)
    add_compile_definitions(
            WINVER=0x0A00
            _WIN32_WINNT=0x0A00
            NOMINMAX
            _CRT_SECURE_NO_WARNINGS
            CPPHTTPLIB_OPENSSL_SUPPORT
            CPPHTTPLIB_NO_NON_BLOCKING_GETADDRINFO
    )
endif ()


set(OPENSSL_ROOT_DIR "C:/dev/OpenSSL-Win64")
set(OPENSSL_INCLUDE_DIR "${OPENSSL_ROOT_DIR}/include")


if (BUILD_STATIC)
    set(OPENSSL_LIB_DIR "${OPENSSL_ROOT_DIR}/lib/VC/x64/MT")
    message(STATUS "Using static OpenSSL libraries (MT)")
else ()
    set(OPENSSL_LIB_DIR "${OPENSSL_ROOT_DIR}/lib/VC/x64/MD")
    message(STATUS "Using dynamic OpenSSL libraries (MD)")
endif ()

set(OPENSSL_SSL_LIBRARY "${OPENSSL_LIB_DIR}/libssl.lib")
set(OPENSSL_CRYPTO_LIBRARY "${OPENSSL_LIB_DIR}/libcrypto.lib")


if (NOT EXISTS "${OPENSSL_SSL_LIBRARY}")
    message(FATAL_ERROR "OpenSSL SSL library not found at: ${OPENSSL_SSL_LIBRARY}")
endif ()
if (NOT EXISTS "${OPENSSL_CRYPTO_LIBRARY}")
    message(FATAL_ERROR "OpenSSL Crypto library not found at: ${OPENSSL_CRYPTO_LIBRARY}")
endif ()


add_library(OpenSSL::SSL STATIC IMPORTED)
add_library(OpenSSL::Crypto STATIC IMPORTED)

set_target_properties(OpenSSL::SSL PROPERTIES
        IMPORTED_LOCATION ${OPENSSL_SSL_LIBRARY}
        INTERFACE_INCLUDE_DIRECTORIES ${OPENSSL_INCLUDE_DIR}
)

set_target_properties(OpenSSL::Crypto PROPERTIES
        IMPORTED_LOCATION ${OPENSSL_CRYPTO_LIBRARY}
        INTERFACE_INCLUDE_DIRECTORIES ${OPENSSL_INCLUDE_DIR}
)


if (NOT EXISTS "${PROJECT_SOURCE_DIR}/cpp-httplib/CMakeLists.txt")
    message(FATAL_ERROR "cpp-httplib submodule not found! Run: git submodule update --init --recursive")
endif ()

if (NOT EXISTS "${PROJECT_SOURCE_DIR}/json/CMakeLists.txt")
    message(FATAL_ERROR "json submodule not found! Run: git submodule update --init --recursive")
endif ()

message(STATUS "Adding cpp-httplib submodule...")
set(HTTPLIB_REQUIRE_OPENSSL ON CACHE BOOL "" FORCE)
add_subdirectory(cpp-httplib)

message(STATUS "Adding nlohmann/json submodule...")
set(JSON_BuildTests OFF CACHE INTERNAL "")
set(JSON_Install OFF CACHE INTERNAL "")
add_subdirectory(json)


file(GLOB_RECURSE SRC_FILES "${PROJECT_SOURCE_DIR}/src/*.cpp")


if (NOT SRC_FILES)
    message(FATAL_ERROR "No source files found in ${PROJECT_SOURCE_DIR}/src/")
endif ()

list(LENGTH SRC_FILES SRC_COUNT)
message(STATUS "Found ${SRC_COUNT} source files")


add_executable(Jetbrains-AI-Proxy ${SRC_FILES})


target_include_directories(Jetbrains-AI-Proxy
        PRIVATE
        ${PROJECT_SOURCE_DIR}/include
        ${PROJECT_SOURCE_DIR}/cpp-httplib
        ${PROJECT_SOURCE_DIR}/json/include
        ${OPENSSL_INCLUDE_DIR}
)


target_link_libraries(Jetbrains-AI-Proxy
        PRIVATE
        httplib::httplib
        nlohmann_json
        OpenSSL::SSL
        OpenSSL::Crypto
)


if (WIN32)
    target_link_libraries(Jetbrains-AI-Proxy
            PRIVATE
            ws2_32
            crypt32
            wldap32
            bcrypt
    )


    if (BUILD_STATIC)
        target_link_libraries(Jetbrains-AI-Proxy
                PRIVATE
                advapi32
                user32
                gdi32
        )
    endif ()
endif ()


if (MSVC)

    target_compile_options(Jetbrains-AI-Proxy PRIVATE
            /W4
            /permissive-
            /Zc:__cplusplus
            /utf-8
    )


    if (CMAKE_BUILD_TYPE STREQUAL "Release" OR CMAKE_BUILD_TYPE STREQUAL "RelWithDebInfo")
        target_compile_options(Jetbrains-AI-Proxy PRIVATE
                /O2
                /Oi
                /Ot
                /GL
                /GS-
        )

        target_link_options(Jetbrains-AI-Proxy PRIVATE
                /LTCG
                /OPT:REF
                /OPT:ICF
        )


        if (CMAKE_BUILD_TYPE STREQUAL "Release")
            target_link_options(Jetbrains-AI-Proxy PRIVATE
                    /INCREMENTAL:NO
            )
        endif ()
    endif ()


    if (CMAKE_BUILD_TYPE STREQUAL "Debug")
        target_compile_options(Jetbrains-AI-Proxy PRIVATE
                /Od
                /Zi
                /RTC1
        )

        target_link_options(Jetbrains-AI-Proxy PRIVATE
                /DEBUG
        )
    endif ()


    target_link_options(Jetbrains-AI-Proxy PRIVATE
            /SUBSYSTEM:CONSOLE
    )
endif ()


message(STATUS "Configuration Summary:")
message(STATUS "  Project: ${PROJECT_NAME}")
message(STATUS "  Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "  Static build: ${BUILD_STATIC}")
message(STATUS "  C++ standard: C++${CMAKE_CXX_STANDARD}")
message(STATUS "  Compiler: ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}")
message(STATUS "  OpenSSL root: ${OPENSSL_ROOT_DIR}")
message(STATUS "  OpenSSL lib dir: ${OPENSSL_LIB_DIR}")
message(STATUS "  Source files: ${SRC_COUNT}")
if (MSVC)
    message(STATUS "  MSVC Runtime: ${CMAKE_MSVC_RUNTIME_LIBRARY}")
endif ()
