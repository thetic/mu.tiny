cmake_minimum_required(VERSION 3.3...3.29)

if(POLICY CMP0057)
    cmake_policy(SET CMP0057 NEW)
endif()

set(script)

if(NOT DEFINED NAME_PREFIX)
    set(NAME_PREFIX "${TARGET_NAME}.")
endif()

function(add_command NAME)
    set(_args "")
    # use ARGV* instead of ARGN, because ARGN splits arrays into multiple arguments
    math(EXPR _last_arg ${ARGC}-1)
    foreach(_n RANGE 1 ${_last_arg})
        set(_arg "${ARGV${_n}}")
        if(_arg MATCHES "[^-./:a-zA-Z0-9_]")
            set(_args "${_args} [==[${_arg}]==]") # form a bracket_argument
        else()
            set(_args "${_args} ${_arg}")
        endif()
    endforeach()
    set(script "${script}${NAME}(${_args})\n" PARENT_SCOPE)
endfunction()

if(NOT EXISTS "${EXECUTABLE}")
    message(FATAL_ERROR
        "Executable \"${EXECUTABLE}\" does not exist"
    )
endif()

set(MUTINY_SKIP_CODE 77)

macro(add_test_to_script TEST_NAME TEST_LOCATION SELECT_ARG)
    # The executable exits with this code when it only skipped tests, and CTest
    # reports that code as a skipped test.
    set(_test_args "-skip-code=${MUTINY_SKIP_CODE}" ${ARGS})
    if(JUNIT_REPORT)
        # The package prefixes the class names: the NAME, or the target name.
        # The report file is named like the CTest test, so each is unique.
        string(REGEX REPLACE "(::|\\.)$" "" _junit_package "${NAME_PREFIX}")
        list(APPEND _test_args
            "-pjunit=${_junit_package}"
            "-pjunit-file=${NAME_PREFIX}${TEST_NAME}"
        )
    endif()
    set(_test_properties
        DEF_SOURCE_LINE "${TEST_LOCATION}"
        SKIP_RETURN_CODE "${MUTINY_SKIP_CODE}"
    )
    # NAME_PREFIX only changes the CTest name; the executable is still given the
    # group's own name.
    set(_ctest_name "${NAME_PREFIX}${TEST_NAME}")
    add_command(
        add_test
        "${_ctest_name}"
        ${EMULATOR}
        "${EXECUTABLE}"
        ${_test_args}
        ${SELECT_ARG}
        ${TEST_NAME}
    )
    add_command(
        set_tests_properties
        "${_ctest_name}"
        PROPERTIES
        ${_test_properties}
    )
endmacro()

# Every list flag prints one "<unit> <line> <file>" entry per line, where a unit
# is a group, "group.name", or (for an ordered group) its group name. Only the
# file may contain spaces or dots.
string(CONCAT UNIT_LINE_REGEX
    "^([^ ]+)"  # unit
    " "
    "([0-9]+)"  # line number
    " "
    "(.*)"      # file name
    "\n"
)

if(TESTS_DETAILED)
    set(list_flag -ll)
    set(select_flag -st)
else()
    set(list_flag -lgl)
    set(select_flag -sg)
endif()
execute_process(
    COMMAND ${EMULATOR} "${EXECUTABLE}" ${list_flag}
    OUTPUT_VARIABLE discovered_units
    RESULT_VARIABLE result
    ERROR_VARIABLE error
)
if(NOT ${result} EQUAL 0)
    message(FATAL_ERROR
        "Error executing ${EXECUTABLE} ${list_flag}:\n"
        "${error}"
    )
endif()

string(REGEX MATCHALL "[^\n]+\n" discovered_unit_lines "${discovered_units}")
foreach(line IN LISTS discovered_unit_lines)
    string(REGEX MATCH "${UNIT_LINE_REGEX}" __unused "${line}")
    if(CMAKE_MATCH_1)
        file(TO_CMAKE_PATH "${CMAKE_MATCH_3}" _unit_file)
        add_test_to_script(
            "${CMAKE_MATCH_1}" "${_unit_file}:${CMAKE_MATCH_2}" ${select_flag}
        )
    endif()
endforeach()

file(WRITE "${CTEST_FILE}" "${script}")
