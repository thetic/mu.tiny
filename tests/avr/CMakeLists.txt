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
# heap.  That is String, test/Shell, test/JUnitOutput, test/CommandLineRunner,
# mock/ExpectedCall, mock/Support and mock/mock.test.c.cpp, which also needs
# about 10 KB of static data.  String.test.cpp does not compile for a 32-bit
# double either.
include(${CMAKE_CURRENT_SOURCE_DIR}/lowdata_script.cmake)
set(lowdata_script ${CMAKE_CURRENT_BINARY_DIR}/avr6_lowdata.x)
mutiny_avr_lowdata_script(${lowdata_script})

function(mutiny_add_avr_test index)
    set(target mutiny_test_avr_${index})
    add_executable(${target} main.cpp ${ARGN})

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

    # __FILE__ is absolute and every test file keeps a copy of it in RAM.
    target_compile_options(${target}
        PRIVATE
            -fmacro-prefix-map=${PROJECT_SOURCE_DIR}/=
    )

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
    ../test/ExpectFailShell.test.cpp
    ../test/GroupName.test.cpp
    ../test/ordered.test.c
    ../test/ordered.test.cpp
)

mutiny_add_avr_test(9
    ../test/OrderedInstaller.test.cpp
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
    ../test/ShellPointerArray.test.cpp
    ../test/Terminator.test.cpp
    ../test/fail_method_c_body.c
)

mutiny_add_avr_test(12
    ../RomString.test.cpp
    ../test/EqualsFailure.test.cpp
    ../test/IntMaxEqualFailure.test.cpp
    ../test/OrderedShell.test.cpp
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
    ../test/SkippedShell.test.cpp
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
