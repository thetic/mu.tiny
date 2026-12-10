#[=======================================================================[.rst:
Provides CTest integration for the mutiny unit-testing framework.

.. code-block:: cmake

   include(mu.tiny)

After including this module the :command:`mutiny_discover_tests` command is
available.  It attaches a post-build step to a test executable that enumerates
its tests and registers each one as an individual CTest test, giving
fine-grained pass/fail reporting without requiring a CMake re-run when tests
are added or removed.

Cache Variables
^^^^^^^^^^^^^^^

The following cache variables control default behaviour globally.  Each may
be overridden per target through the matching keyword argument of
:command:`mutiny_discover_tests`.

.. variable:: MUTINY_TESTS_DETAILED

  Boolean option.  When ``ON``, each discovered test case is run as its own
  CTest invocation instead of sharing a single test-executable run.
  Default: ``OFF``.

.. variable:: MUTINY_JUNIT_REPORT

  Boolean option.  When ``ON``, each discovered test invocation receives
  :option:`-pjunit=\<package\>` and :option:`-pjunit-file=\<name\>` arguments,
  so the executable emits a JUnit-format XML report named after the CTest test
  (``<name>.xml``, with ``::`` written as ``.``) in the test's working
  directory.  The package is the target name, or ``NAME``.  One file is
  produced per CTest test, avoiding
  collisions when tests run in parallel.  Default: ``OFF``.

.. variable:: MUTINY_SKIP_RETURN_CODE

  Integer from 1 to 255, or empty to disable.  When set, each discovered test
  is run with :option:`-skip-code=\<n\>` and given the CTest property
  :prop_test:`SKIP_RETURN_CODE <cmake:prop_test:SKIP_RETURN_CODE>`, so CTest
  reports a test that ran nothing but skipped tests as skipped instead of
  passed.  Choose a code the test executable does not otherwise return.  Default:
  empty.

.. variable:: MUTINY_EXTRA_ARGS

  Semicolon-separated list of extra command-line arguments forwarded to each
  discovered test invocation.  Default: :option:`-v`.

Commands
^^^^^^^^

.. command:: mutiny_discover_tests

  Automatically register CTest tests by querying the compiled test executable:

  .. code-block:: cmake

     mutiny_discover_tests(target
                           [DETAILED <bool>]
                           [EXTRA_ARGS <arg>...]
                           [NAME <name>]
                           [SKIP_RETURN_CODE <code>])

  ``mutiny_discover_tests()`` adds a post-build command on *target* that runs
  the executable to list its test groups and names, then writes a generated
  ``.cmake`` file.  CTest includes that file at test time to register each
  case individually.  The function is a no-op when
  :variable:`BUILD_TESTING <cmake:variable:BUILD_TESTING>` is ``OFF``.

  ``target``
    Name of an executable target built by the current project.  A
    ``FATAL_ERROR`` is raised if the target does not exist or is not an
    executable.

  ``DETAILED <bool>``
    Override :variable:`MUTINY_TESTS_DETAILED` for this target.

  ``EXTRA_ARGS <arg>...``
    Override :variable:`MUTINY_EXTRA_ARGS` for this target.

  ``SKIP_RETURN_CODE <code>``
    Override :variable:`MUTINY_SKIP_RETURN_CODE` for this target.  *code* is
    an integer from 1 to 255.

  ``NAME <name>``
    Replaces the target name that starts each CTest test name.  By default a
    test is named ``<target>.<group>[.<test>]``; with ``NAME`` it is named
    ``<name>::<group>[.<test>]``.  Use it to name tests after a namespace
    instead of the executable, e.g. ``NAME mu::tiny`` names the group
    ``mock::Support`` as ``mu::tiny::mock::Support``.  An empty *name* leaves
    the bare group name.  It affects only the CTest name: the group is still
    selected with its own name.  Test names must be unique within the project,
    so a name shared between targets can collide.

  **Cross-compilation:** when
  :variable:`CMAKE_CROSSCOMPILING <cmake:variable:CMAKE_CROSSCOMPILING>` is
  set, the target must have a
  :prop_tgt:`CROSSCOMPILING_EMULATOR <cmake:prop_tgt:CROSSCOMPILING_EMULATOR>`
  defined; if absent, discovery is skipped with a warning.

#]=======================================================================]

set(_MUTINY_DISCOVERY_SCRIPT ${CMAKE_CURRENT_LIST_DIR}/_mutiny_discovery.cmake
    CACHE INTERNAL "mutiny discovery scripts"
)

option(MUTINY_TESTS_DETAILED "Run discovered tests individually")
option(MUTINY_JUNIT_REPORT "Output JUnit test reports")
set(MUTINY_SKIP_RETURN_CODE "" CACHE STRING
    "Exit code that reports a skipped test to CTest; empty to disable"
)
set(MUTINY_EXTRA_ARGS "-v" CACHE STRING
    "Default extra arguments passed to each discovered test run"
)

function(mutiny_discover_tests target)
    if(DEFINED BUILD_TESTING AND NOT BUILD_TESTING)
        return()
    endif()

    set(oneValueArgs DETAILED NAME SKIP_RETURN_CODE)
    set(multiValueArgs EXTRA_ARGS)
    cmake_parse_arguments(
        ""
        ""
        "${oneValueArgs}"
        "${multiValueArgs}"
        ${ARGN}
    )

    # Validate arguments.
    if(NOT TARGET ${target})
        message(FATAL_ERROR
            "Cannot discover tests for target \"${target}\" "
            "which is not built by this project."
        )
    endif()

    get_property(target_type
        TARGET ${target}
        PROPERTY TYPE
    )
    if(NOT target_type STREQUAL "EXECUTABLE")
        message(FATAL_ERROR
        "Cannot discover tests for target \"${target}\" "
        "which is not an executable."
        )
    endif()
    
    get_property(emulator
        TARGET ${target}
        PROPERTY CROSSCOMPILING_EMULATOR
    )
    if(CMAKE_CROSSCOMPILING)
        if(NOT emulator)
            message(WARNING "Cannot discover cross compiled tests without an emulator")
            return()
        endif()
    endif()

    if(NOT DEFINED _EXTRA_ARGS)
        set(_EXTRA_ARGS ${MUTINY_EXTRA_ARGS})
    endif()

    if(NOT DEFINED _DETAILED)
        set(_DETAILED ${MUTINY_TESTS_DETAILED})
    endif()

    if(NOT DEFINED _SKIP_RETURN_CODE)
        set(_SKIP_RETURN_CODE "${MUTINY_SKIP_RETURN_CODE}")
    endif()
    set(_skip_return_code_arg)
    if(NOT _SKIP_RETURN_CODE STREQUAL "")
        if(NOT _SKIP_RETURN_CODE MATCHES "^[1-9][0-9]*$" OR
           _SKIP_RETURN_CODE GREATER 255)
            message(FATAL_ERROR
                "SKIP_RETURN_CODE must be an integer from 1 to 255, not "
                "\"${_SKIP_RETURN_CODE}\"."
            )
        endif()
        set(_skip_return_code_arg -D "SKIP_RETURN_CODE=${_SKIP_RETURN_CODE}")
    endif()

    # cmake_parse_arguments() leaves a keyword's variable undefined when its
    # value is an empty string, so recognize `NAME ""` from the arguments.
    list(FIND ARGN NAME _name_index)
    if(NOT DEFINED _NAME AND NOT _name_index EQUAL -1)
        math(EXPR _name_value_index "${_name_index} + 1")
        list(LENGTH ARGN _argn_length)
        if(_name_value_index LESS _argn_length)
            list(GET ARGN ${_name_value_index} _name_value)
            if(_name_value STREQUAL "")
                set(_NAME "")
            endif()
        endif()
    endif()

    set(_name_prefix_arg)
    if(DEFINED _NAME)
        if(_NAME STREQUAL "")
            set(_name_prefix "")
        else()
            set(_name_prefix "${_NAME}::")
        endif()
        set(_name_prefix_arg -D "NAME_PREFIX=${_name_prefix}")
        set_target_properties(${target} PROPERTIES
            MUTINY_DISCOVER_NAME_PREFIX "${_name_prefix}"
        )
    endif()

    set_target_properties(${target} PROPERTIES
        MUTINY_DISCOVER_ARGS    "${_EXTRA_ARGS}"
        MUTINY_DISCOVER_DETAILED "${_DETAILED}"
        MUTINY_DISCOVER_SKIP_RETURN_CODE "${_SKIP_RETURN_CODE}"
    )

    set(CTEST_INCLUDE_FILE "${CMAKE_CURRENT_BINARY_DIR}/${target}_include.cmake")
    if(CMAKE_CONFIGURATION_TYPES)
        set(CTEST_GENERATED_FILE "${CMAKE_CURRENT_BINARY_DIR}/${target}.$<CONFIG>.cmake")
        file(WRITE "${CTEST_INCLUDE_FILE}"
            "if(EXISTS \"${CMAKE_CURRENT_BINARY_DIR}/${target}.\${CTEST_CONFIGURATION_TYPE}.cmake\")\n"
            "  include(\"${CMAKE_CURRENT_BINARY_DIR}/${target}.\${CTEST_CONFIGURATION_TYPE}.cmake\")\n"
            "endif()\n"
        )
    else()
        set(CTEST_GENERATED_FILE "${CMAKE_CURRENT_BINARY_DIR}/${target}.cmake")
        file(WRITE "${CTEST_INCLUDE_FILE}"
            "if(EXISTS \"${CTEST_GENERATED_FILE}\")\n"
            "  include(\"${CTEST_GENERATED_FILE}\")\n"
            "endif()\n"
        )
    endif()

    add_custom_command(
        TARGET ${target} POST_BUILD
        BYPRODUCTS "${CTEST_GENERATED_FILE}"
        COMMAND
            "${CMAKE_COMMAND}"
            -D "TESTS_DETAILED:BOOL=${_DETAILED}"
            -D "EXECUTABLE=$<TARGET_FILE:${target}>"
            -D "TARGET_NAME=${target}"
            ${_name_prefix_arg}
            ${_skip_return_code_arg}
            -D "EMULATOR=${emulator}"
            -D "ARGS=${_EXTRA_ARGS}"
            -D "JUNIT_REPORT:BOOL=${MUTINY_JUNIT_REPORT}"
            -D "CTEST_FILE=${CTEST_GENERATED_FILE}"
            -P "${_MUTINY_DISCOVERY_SCRIPT}"
        WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
        VERBATIM
    )

    set_property(
        DIRECTORY APPEND
        PROPERTY TEST_INCLUDE_FILES "${CTEST_INCLUDE_FILE}"
    )

endfunction()
