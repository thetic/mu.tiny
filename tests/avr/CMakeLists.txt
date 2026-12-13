# The whole suite is several times the size of an ATmega2560's flash and RAM, so
# it is split over several programs.  Each is one ctest entry, run under
# CMAKE_CROSSCOMPILING_EMULATOR, because discovery would have to run the
# program on the host.
#
# A program's static data must fit in RAM beside the heap and the stack, and
# the initial values of its data in the first 64 KiB of flash (see
# lowdata_script.cmake); the linker rejects one that does not.  When a program
# grows too large, move a file into another one.
#
# Tests that are not listed here do not run on AVR, each on its own: their
# string literals and test objects leave too little of the 8 KiB of RAM for the
# heap.  That is test/JUnitOutput.
include(${CMAKE_CURRENT_SOURCE_DIR}/lowdata_script.cmake)
set(lowdata_script ${CMAKE_CURRENT_BINARY_DIR}/avr6_lowdata.x)
mutiny_avr_lowdata_script(${lowdata_script})

# mutiny_add_avr_test(<index> <file>... [EXCLUDE_TEST <group>.<name>...])
#
# EXCLUDE_TEST leaves out tests that need more RAM than a program has.
function(mutiny_add_avr_test index)
    cmake_parse_arguments(PARSE_ARGV 1 arg "" "" "EXCLUDE_TEST")
    set(target mutiny_test_avr_${index})
    add_executable(${target} main.cpp ${arg_UNPARSED_ARGUMENTS})

    target_link_libraries(${target}
        PRIVATE
            mu::tiny
    )

    # time.test.cpp exercises an implementation helper that is not installed.
    target_include_directories(${target}
        PRIVATE
            ${PROJECT_SOURCE_DIR}/src
    )

    target_compile_definitions(${target}
        PRIVATE
            MUTINY_HELP_TEXT=$<BOOL:${MUTINY_HELP_TEXT}>
            MUTINY_HOSTED=$<BOOL:${MUTINY_HOSTED}>
    )
    if(arg_EXCLUDE_TEST)
        list(JOIN arg_EXCLUDE_TEST "|" excluded_tests)
        target_compile_definitions(${target}
            PRIVATE
                MUTINY_AVR_EXCLUDE_TEST="${excluded_tests}"
        )
    endif()

    target_link_options(${target}
        PRIVATE
            -Wl,--gc-sections
            -Wl,-T,${lowdata_script}
    )
    set_property(TARGET ${target} APPEND PROPERTY LINK_DEPENDS ${lowdata_script})

    add_test(NAME mu::tiny::avr::${index} COMMAND ${target})
endfunction()

mutiny_add_avr_test(1
    ../test/test.test.c
    ../test/test.test.c.cpp
)

mutiny_add_avr_test(2
    ../test/CommandLineArguments.test.cpp
)

mutiny_add_avr_test(3
    ../mock/FunctionComparator.test.cpp
    ../mock/MockFailureReporter.cpp
    ../test/Registry.test.cpp
)

mutiny_add_avr_test(4
    ../StringView.test.cpp
    ../test/Output.test.cpp
)

mutiny_add_avr_test(5
    ../test/Filter.test.cpp
    ../test/TapOutput.test.cpp
)

mutiny_add_avr_test(6
    ../test/BinaryEqualFailure.test.cpp
    ../test/StringEqualFailure.test.cpp
)

mutiny_add_avr_test(7
    ../test/ApproxEqualFailure.test.cpp
    ../test/CompositeOutput.test.cpp
    ../test/Installer.test.cpp
)

mutiny_add_avr_test(8
    ../test/Descriptor.test.cpp
    ../test/GroupName.test.cpp
    ../test/Node.test.cpp
    ../test/ordered.test.c
    ../test/ordered.test.cpp
)

mutiny_add_avr_test(9
    ../test/Plugin.test.cpp
    ../test/Result.test.cpp
)

mutiny_add_avr_test(10
    ../mock/MockFailureReporter.cpp
    ../mock/NamedValueComparatorsAndCopiersRepository.test.cpp
    ../test/CheckEqualFailure.test.cpp
    ../test/StringEqualNoCaseFailure.test.cpp
)

mutiny_add_avr_test(11
    ../test/FeatureUnsupportedFailure.test.cpp
    ../test/SetPointerPlugin.test.cpp
    ../test/NodePointerArray.test.cpp
    ../test/Terminator.test.cpp
    ../test/fail_method_c_body.c
)

mutiny_add_avr_test(12
    ../RomString.test.cpp
    ../test/EqualsFailure.test.cpp
    ../test/IntMaxEqualFailure.test.cpp
)

mutiny_add_avr_test(13
    ../mock/FunctionCopier.test.cpp
    ../mock/MockFailureReporter.cpp
    ../mock/TypedMockComparator.test.cpp
    ../test/CheckFailure.test.cpp
    ../test/jump_buffer.test.cpp
    ../time.test.cpp
)

mutiny_add_avr_test(14
    ../format_g.test.cpp
    ../mock/MockFailureReporter.cpp
    ../mock/TypedMockCopier.test.cpp
    ../test/Failure.test.cpp
    ../test/UintMaxEqualFailure.test.cpp
    ../test/UnexpectedExceptionFailure.test.cpp
)

mutiny_add_avr_test(15
    ../test/FailFailure.test.cpp
    ../test/GroupNameAnonymous.test.cpp
)

mutiny_add_avr_test(16
    ../mock/NamedValue.test.cpp
)

mutiny_add_avr_test(17
    ../mock/MockFailureReporter.cpp
    ../mock/SupportPlugin.test.cpp
)

mutiny_add_avr_test(18
    ../mock/ActualCall.test.cpp
    ../mock/MockFailureReporter.cpp
)

# manyFailingTestsStillExitWithTwo runs 256 failing tests and keeps the output
# of all of them, which needs far more than 8 KiB.
mutiny_add_avr_test(19
    ../test/CommandLineRunner.test.cpp
    EXCLUDE_TEST
        test::CommandLineRunner.manyFailingTestsStillExitWithTwo
)

# These tests build failure messages of several hundred bytes, which a program
# of this size does not have the heap for.
mutiny_add_avr_test(20
    ../mock/ExpectedCall.test.cpp
    ../mock/MockFailureReporter.cpp
    EXCLUDE_TEST
        mock::ExpectedCall.expectOneStringParameterAndValueFails
        mock::ExpectedCall.expectOneMemBufferParameterAndValueFailsDueToSize
        mock::ExpectedCall.expectOneMemBufferParameterAndValueFailsDueToContents
        mock::ExpectedCall.unsignedLongAndLongWithSameBitRepresentationShouldnotBeTreatedAsEqual
)

mutiny_add_avr_test(21
    ../mock/MockFailureReporter.cpp
    ../mock/Support.test.cpp
    EXCLUDE_TEST
        mock::Support.CHECK_NO_MOCK_FAILURE_LOCATION_failed
        mock::Support.CHECK_EXPECTED_MOCK_FAILURE_LOCATION_failed
        mock::Support.checkExpectationsWorksHierarchicallyForLastCallNotFinished
        mock::Support.discardingPriorMatchRemovesStillFinalizedExpectation
        mock::Support.missingParametersToStringWithMultipleInputParameters
)

mutiny_add_avr_test(22
    ../test/Shell.test.cpp
)

# Each of these runs a second test inside it, so it needs a program of its own.
mutiny_add_avr_test(23
    ../test/ShellFailure.test.cpp
)

mutiny_add_avr_test(24
    ../String.test.cpp
)

# The C tests of the mock keep the text of every CHECK in RAM, which is why they
# are in two files.
mutiny_add_avr_test(25
    ../mock/mock.test.c
    ../mock/mock.test.c.cpp
    ../mock/nested_test.c.cpp
)

# These two build failure messages larger than the heap that is left.
mutiny_add_avr_test(26
    ../mock/mock_values.test.c
    ../mock/mock_values.test.c.cpp
    ../mock/nested_test.c.cpp
    EXCLUDE_TEST
        mock_values.failureWithParameterOfTypeCoversValueToString
        mock_values.expectOneMemBufferParameterAndValueFailsDueToContents
)
