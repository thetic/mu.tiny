if(CMAKE_SYSTEM_PROCESSOR STREQUAL "avr")
    add_subdirectory(avr)
    return()
endif()

add_executable(mutiny_test
    main.cpp
    RomString.test.cpp
    String.test.cpp
    StringView.test.cpp
    format_g.test.cpp
    mock/ActualCall.test.cpp
    mock/ExpectedCall.test.cpp
    mock/FunctionComparator.test.cpp
    mock/FunctionCopier.test.cpp
    mock/mock.test.c
    mock/mock.test.c.cpp
    mock/mock_values.test.c
    mock/mock_values.test.c.cpp
    mock/MockFailureReporter.cpp
    mock/NamedValue.test.cpp
    mock/NamedValueComparatorsAndCopiersRepository.test.cpp
    mock/nested_test.c.cpp
    mock/Support.test.cpp
    mock/SupportPlugin.test.cpp
    mock/TypedMockComparator.test.cpp
    mock/TypedMockCopier.test.cpp
    test/ApproxEqualFailure.test.cpp
    test/BinaryEqualFailure.test.cpp
    test/CheckEqualFailure.test.cpp
    test/CheckFailure.test.cpp
    test/CommandLineArguments.test.cpp
    test/CommandLineRunner.test.cpp
    test/CompositeOutput.test.cpp
    test/Descriptor.test.cpp
    test/EqualsFailure.test.cpp
    test/fail_method_c_body.c
    test/FailFailure.test.cpp
    test/Failure.test.cpp
    test/FeatureUnsupportedFailure.test.cpp
    test/Filter.test.cpp
    test/GroupName.test.cpp
    test/GroupNameAnonymous.test.cpp
    test/Installer.test.cpp
    test/IntMaxEqualFailure.test.cpp
    test/jump_buffer.test.cpp
    test/JUnitOutput.test.cpp
    test/Node.test.cpp
    test/NodePointerArray.test.cpp
    test/ordered.test.c
    test/ordered.test.cpp
    test/Output.test.cpp
    test/Plugin.test.cpp
    test/Registry.test.cpp
    test/Result.test.cpp
    test/SetPointerPlugin.test.cpp
    test/Shell.test.cpp
    test/ShellFailure.test.cpp
    test/StringEqualFailure.test.cpp
    test/StringEqualNoCaseFailure.test.cpp
    test/TapOutput.test.cpp
    test/Terminator.test.cpp
    test/test.test.c
    test/test.test.c.cpp
    test/UintMaxEqualFailure.test.cpp
    test/UnexpectedExceptionFailure.test.cpp
    time.test.cpp
)

target_link_libraries(mutiny_test
    PRIVATE
        mu::tiny
)

# time.test.cpp exercises an implementation helper that is not installed.
target_include_directories(mutiny_test
    PRIVATE
        ${PROJECT_SOURCE_DIR}/src
)

# Mirrors the library options so assertions match the build.
target_compile_definitions(mutiny_test
    PRIVATE
        MUTINY_HELP_TEXT=$<BOOL:${MUTINY_HELP_TEXT}>
        MUTINY_HOSTED=$<BOOL:${MUTINY_HOSTED}>
)

include(mu.tiny)
mutiny_discover_tests(mutiny_test NAME mu::tiny)

get_cmake_property(_mutiny_is_multi_config GENERATOR_IS_MULTI_CONFIG)
set(_mutiny_try_compile_arg "")
if(CMAKE_TRY_COMPILE_TARGET_TYPE)
    set(_mutiny_try_compile_arg
        "-DCMAKE_TRY_COMPILE_TARGET_TYPE=${CMAKE_TRY_COMPILE_TARGET_TYPE}"
    )
endif()
add_test(
    NAME mu::tiny::cmake
    COMMAND ${CMAKE_COMMAND}
        -D "RunCMake_GENERATOR=${CMAKE_GENERATOR}"
        -D "RunCMake_GENERATOR_PLATFORM=${CMAKE_GENERATOR_PLATFORM}"
        -D "RunCMake_GENERATOR_TOOLSET=${CMAKE_GENERATOR_TOOLSET}"
        -D "RunCMake_GENERATOR_IS_MULTI_CONFIG=${_mutiny_is_multi_config}"
        -D "RunCMake_SOURCE_DIR=${CMAKE_CURRENT_SOURCE_DIR}/cmake"
        -D "RunCMake_BINARY_DIR=${CMAKE_CURRENT_BINARY_DIR}/cmake"
        -D "MUTINY_MODULE_PATH=${MUTINY_MODULE_PATH}"
        -D "_MUTINY_DISCOVERY_SCRIPT=${_MUTINY_DISCOVERY_SCRIPT}"
        -D "CMAKE_CXX_COMPILER=${CMAKE_CXX_COMPILER}"
        ${_mutiny_try_compile_arg}
        -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/RunCMakeTest.cmake"
)
