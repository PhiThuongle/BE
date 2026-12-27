cmake_minimum_required(VERSION 3.16)

project(BroadcastEncryption)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

###############################################################
# Compiler
###############################################################

if(MSVC)
    add_compile_options(/W4 /utf-8)
else()
    add_compile_options(-Wall -Wextra -O3)
endif()

###############################################################
# OpenSSL
###############################################################

find_package(OpenSSL REQUIRED)

###############################################################
# Include
###############################################################

include_directories(
    ${PROJECT_SOURCE_DIR}
)

###############################################################
# Source Files
###############################################################

set(SOURCES
    main.cpp
    Setup.cpp
    KeyGen.cpp
    Encrypt.cpp
    partial_decrypt.cpp
    collaborative_decrypt.cpp
    ecc.cpp
    util.cpp
    lss.cpp
)
# be.cpp is an older, incompatible version of the API and is not built.

###############################################################
# Executable
###############################################################

add_executable(
    BroadcastEncryption
    ${SOURCES}
)

###############################################################
# Link
###############################################################

target_link_libraries(
    BroadcastEncryption

    OpenSSL::SSL
    OpenSSL::Crypto
)

if(WIN32)
    target_link_libraries(BroadcastEncryption ws2_32 crypt32 bcrypt)
endif()

###############################################################
# Output
###############################################################

set_target_properties(
    BroadcastEncryption
    PROPERTIES

    RUNTIME_OUTPUT_DIRECTORY
    ${PROJECT_SOURCE_DIR}/bin
)

###############################################################
# Benchmark (Table 3)
###############################################################

add_executable(bench_be
    bench_be.cpp
    Setup.cpp KeyGen.cpp Encrypt.cpp partial_decrypt.cpp collaborative_decrypt.cpp
    ecc.cpp util.cpp lss.cpp)
target_link_libraries(bench_be OpenSSL::SSL OpenSSL::Crypto)
if(WIN32)
    target_link_libraries(bench_be ws2_32 crypt32 bcrypt)
endif()
set_target_properties(bench_be PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}/bin)
