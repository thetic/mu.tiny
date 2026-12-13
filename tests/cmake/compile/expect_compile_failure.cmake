# expect_compile_failure(<source> <regex>)
#
# Fail the configure unless <source> fails to compile and the compiler's output
# matches <regex>.  The source is compiled against the mu.tiny headers listed
# in MUTINY_INCLUDE_DIRS and defined as in MUTINY_COMPILE_DEFINITIONS, both
# "|"-separated lists that survive being passed through -D.  A static library
# keeps the check to compiling, not linking.
function(expect_compile_failure source regex)
    string(REPLACE "|" ";" include_dirs "${MUTINY_INCLUDE_DIRS}")
    string(REPLACE "|" ";" definitions "${MUTINY_COMPILE_DEFINITIONS}")
    list(TRANSFORM definitions PREPEND "-D")
    set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
    try_compile(compiled
        "${CMAKE_CURRENT_BINARY_DIR}/try"
        SOURCES "${source}"
        # Run the compiler directly: a launcher such as ccache, which the try
        # project would take from the environment, adds noise to the output.
        CMAKE_FLAGS
            "-DINCLUDE_DIRECTORIES=${include_dirs}"
            "-DCMAKE_CXX_COMPILER_LAUNCHER="
        COMPILE_DEFINITIONS ${definitions}
        CXX_STANDARD 11
        OUTPUT_VARIABLE output
    )
    if(compiled)
        message(FATAL_ERROR "${source} compiled, but it should not have.")
    endif()
    if(NOT output MATCHES "${regex}")
        message(FATAL_ERROR
            "${source} failed to compile, but not with the expected error "
            "[${regex}]:\n${output}"
        )
    endif()
    message(STATUS "Failed to compile as expected")
endfunction()
