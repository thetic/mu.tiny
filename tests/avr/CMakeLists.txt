# The whole suite is several times the size of an ATmega2560's flash and RAM, so
# only the tests that cover what differs on AVR are built: a 32-bit double, a
# 16-bit int and size_t, and the output hooks.  The linker rejects the program
# if its static data no longer fits in RAM.
add_executable(mutiny_test_avr
    main.cpp
    ../RomString.test.cpp
    ../format_g.test.cpp
    ../test/CheckEqualFailure.test.cpp
    ../test/CheckFailure.test.cpp
    ../test/EqualsFailure.test.cpp
    ../test/FailFailure.test.cpp
    ../test/IntMaxEqualFailure.test.cpp
    ../test/StringEqualNoCaseFailure.test.cpp
    ../test/UintMaxEqualFailure.test.cpp
    ../time.test.cpp
)

target_link_libraries(mutiny_test_avr
    PRIVATE
        mu::tiny
)

# time.test.cpp exercises an implementation helper that is not installed.
target_include_directories(mutiny_test_avr
    PRIVATE
        ${PROJECT_SOURCE_DIR}/src
)

target_compile_definitions(mutiny_test_avr
    PRIVATE
        MUTINY_HELP_TEXT=$<BOOL:${MUTINY_HELP_TEXT}>
        MUTINY_HOSTED=$<BOOL:${MUTINY_HOSTED}>
)

# __FILE__ is absolute and every test file keeps a copy of it in RAM.
target_compile_options(mutiny_test_avr
    PRIVATE
        -fmacro-prefix-map=${PROJECT_SOURCE_DIR}/=
)

target_link_options(mutiny_test_avr
    PRIVATE
        -Wl,--gc-sections
)

# Discovery would have to run the program on the host.  CMake runs the test
# under CMAKE_CROSSCOMPILING_EMULATOR.
add_test(NAME mu::tiny::avr COMMAND mutiny_test_avr)
