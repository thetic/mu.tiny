# Runs include-what-you-use on every C and C++ source file.
#
# -Xiwyu --error makes the build fail on suggestions; CMake only propagates
# include-what-you-use's exit status when it sees this option.
find_program(MUTINY_IWYU_EXECUTABLE include-what-you-use REQUIRED)

set(MUTINY_IWYU_COMMAND
    ${MUTINY_IWYU_EXECUTABLE}
    -Xiwyu --error
    -Xiwyu --mapping_file=${CMAKE_CURRENT_LIST_DIR}/iwyu.imp
)
set(CMAKE_C_INCLUDE_WHAT_YOU_USE ${MUTINY_IWYU_COMMAND})
set(CMAKE_CXX_INCLUDE_WHAT_YOU_USE ${MUTINY_IWYU_COMMAND})
