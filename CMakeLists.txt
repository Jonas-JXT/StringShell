cmake_minimum_required(VERSION 3.12)
project(string_shell C)

set(CMAKE_C_STANDARD 11)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "src/*.c")

add_executable(string_shell ${SOURCES})

target_compile_options(string_shell PRIVATE
    $<$<OR:$<C_COMPILER_ID:GNU>,$<C_COMPILER_ID:Clang>,$<C_COMPILER_ID:AppleClang>>:
        -Wall
        -Wextra
        -Wshadow
        -Wstrict-prototypes
    >
    $<$<C_COMPILER_ID:MSVC>:
        /W4
    >
)

target_include_directories(string_shell PRIVATE include)