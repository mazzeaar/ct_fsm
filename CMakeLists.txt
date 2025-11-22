cmake_minimum_required(VERSION 3.20)

if (CMAKE_CXX_STANDARD LESS 23)
  message(FATAL_ERROR "At least C++23 required but have ${CMAKE_CXX_STANDARD}")
endif()

project(ct_fsm
        DESCRIPTION  "Compiletime Finite State Machine"
        HOMEPAGE_URL ""
        LANGUAGES CXX
)

set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(ct_fsm INTERFACE)
target_include_directories(ct_fsm
    INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)
target_compile_features(ct_fsm INTERFACE cxx_std_23)

################
# opts
option(YOURLIB_BUILD_TESTS "Build unit tests" ON)
option(YOURLIB_BUILD_EXAMPLES "Build example executables" ON)

if(YOURLIB_BUILD_TESTS)
    add_subdirectory(tests)
endif()

if(YOURLIB_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()
