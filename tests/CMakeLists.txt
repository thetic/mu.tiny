add_executable(mutiny_test
    src/main.cpp
    src/ApproxEqualFailure.test.cpp
    src/BinaryEqualFailure.test.cpp
    src/CheckEqualFailure.test.cpp
    src/CheckFailure.test.cpp
    src/CommandLineArguments.test.cpp
    src/CommandLineRunner.test.cpp
    src/Compatibility.test.cpp
    src/CompositeOutput.test.cpp
    src/mutiny_c.test.c
    src/mutiny_c.test.cpp
    src/mutiny_c_fixture.test.cpp
    src/fail_method_c_body.c
    src/EqualsFailure.test.cpp
    src/ExpectFailShell.test.cpp
    src/FailFailure.test.cpp
    src/Failure.test.cpp
    src/FeatureUnsupportedFailure.test.cpp
    src/IntMaxEqualFailure.test.cpp
    src/SkippedShell.test.cpp
    src/MockComparatorCopier.test.cpp
    src/MockFailureReporter.cpp
    src/MockFixedWidthTypes.test.cpp
    src/MockHierarchy.test.cpp
    src/NamedValue.test.cpp
    src/NamedValueComparatorsAndCopiersRepository.test.cpp
    src/MockParameter.test.cpp
    src/MockReturnValue.test.cpp
    src/MockStrictOrder.test.cpp
    src/MockSupport.test.cpp
    src/MockSupport.c
    src/SupportPlugin.test.cpp
    src/MockSupportWithFixture.test.cpp
    src/MockSupport_c.test.cpp
    src/OrderedTestC.test.c
    src/Ordered.test.cpp
    src/OrderedTestC.test.cpp
    src/Preprocessor.test.cpp
    src/SetPointerPlugin.test.cpp
    src/String.test.cpp
    src/StringEqualFailure.test.cpp
    src/StringEqualNoCaseFailure.test.cpp
    src/StringView.test.cpp
    src/UintMaxEqualFailure.test.cpp
    src/UnexpectedExceptionFailure.test.cpp
    src/Filter.test.cpp
    src/JUnitOutput.test.cpp
    src/TapOutput.test.cpp
    src/Installer.test.cpp
    src/Output.test.cpp
    src/Plugin.test.cpp
    src/Registry.test.cpp
    src/Result.test.cpp
    src/Shell.test.cpp
    src/TestShellMacros.test.cpp
    src/ShellPointerArray.test.cpp
    src/TestShellProperty.test.cpp
    src/TestShellStringMacros.test.cpp
)

target_link_libraries(mutiny_test
    PRIVATE
        mu::tiny
)

include(mu.tiny)
mutiny_discover_tests(mutiny_test)

get_cmake_property(_mutiny_is_multi_config GENERATOR_IS_MULTI_CONFIG)
set(_mutiny_try_compile_arg "")
if(CMAKE_TRY_COMPILE_TARGET_TYPE)
    set(_mutiny_try_compile_arg
        "-DCMAKE_TRY_COMPILE_TARGET_TYPE=${CMAKE_TRY_COMPILE_TARGET_TYPE}"
    )
endif()
add_test(
    NAME mutiny_discover_tests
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
