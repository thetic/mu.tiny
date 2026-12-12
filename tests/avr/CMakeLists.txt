# The whole suite is several times the size of an ATmega2560's flash and RAM, so
# it is split over several programs.  Each is one ctest entry, run under
# CMAKE_CROSSCOMPILING_EMULATOR, because discovery would have to run the
# program on the host.
#
# A program's static data must fit in RAM beside the heap and the stack, and
# its flash image in 64 KiB; the linker and a post-build check reject one that
# does not.  When a program grows too large, move a
# file into another one.  Tests that are not listed here do not run on AVR:
# several are too large for the RAM even on their own, or run out of heap while
# they run, and mock/mock.test.c.cpp needs about 10 KB of static data.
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
    )

    # QEMU cannot run a flash image larger than 64 KiB; see the script.
    add_custom_command(TARGET ${target} POST_BUILD
        COMMAND ${CMAKE_OBJCOPY} -O binary -R .eeprom
            $<TARGET_FILE:${target}> ${target}.bin
        COMMAND ${CMAKE_COMMAND}
            -D IMAGE=${target}.bin -D NAME=${target}
            -P ${CMAKE_CURRENT_SOURCE_DIR}/check_flash_size.cmake
        VERBATIM
    )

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
