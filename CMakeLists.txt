cmake_minimum_required(VERSION 3.10)
project(RGR)

set(CMAKE_CXX_STANDARD 17)

# Shared library for prime number generation
add_library(key_generator SHARED key_generator.cpp)

# Module for key generation, which can be loaded by the main application
add_library(key_generator_module MODULE key_generator.cpp)
target_link_libraries(key_generator_module PRIVATE key_generator)

# Main RSA cipher module
add_library(RSA_cipher MODULE RSA_cipher.cpp)
target_link_libraries(RSA_cipher PRIVATE key_generator)

# Link against std::filesystem
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND CMAKE_CXX_COMPILER_VERSION VERSION_LESS 9)
    target_link_libraries(RSA_cipher PRIVATE -lstdc++fs)
endif()
