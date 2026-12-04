cmake_minimum_required(VERSION 4.4)
project(myclibs VERSION 0.1.0 LANGUAGES C)

include(cmake/Format.cmake)

add_library(myclibs STATIC)
add_library(myclibs::myclibs ALIAS myclibs)

function(myclibs_set_compile_options target)
    set_target_properties(${target} PROPERTIES C_EXTENSIONS ON)
    if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(${target} PRIVATE -Wall -Wextra -Werror)
    endif()
endfunction()

target_compile_features(myclibs PUBLIC c_std_23)
myclibs_set_compile_options(myclibs)

target_sources(
    myclibs
    PRIVATE
        FILE_SET SOURCES
            BASE_DIRS
                "src/"
            FILES
                "src/arena.c"
                "src/mempool.c"
                "src/slice.c"
                "src/dynarr.c"
    PUBLIC
        FILE_SET HEADERS
            BASE_DIRS
                "include/"
            FILES
                "include/myclibs/arena.h"
                "include/myclibs/dynarr.h"
                "include/myclibs/mempool.h"
                "include/myclibs/safety.h"
                "include/myclibs/slice.h"
)

set_target_properties(
    myclibs
    PROPERTIES
        POSITION_INDEPENDENT_CODE
            ON
)

option(MYCLIBS_BUILD_TESTS "Build the tests" OFF)
if(MYCLIBS_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

option(MYCLIBS_BUILD_EXAMPLES "Build the examples" OFF)
if(MYCLIBS_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

add_clang_format(myclibs)
