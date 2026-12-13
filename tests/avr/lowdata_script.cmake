# Generate a linker script that keeps the initial values of .data, and every
# table that code reads from flash, in the first 64 KiB of the image.
#
# QEMU's ATmega2560 ignores RAMPZ when ELPM reads flash, so every read above 64
# KiB returns the byte 64 KiB lower.  The start-up code copies the initial
# values of .data from flash with ELPM, and jump tables are read with it too.
# The default script puts both after all of the code, so a program larger than
# 64 KiB starts with corrupted vtables and resets or hangs without a message.
# Code is fetched correctly above 64 KiB, so only the tables need to be low.
#
# The script is derived from the one the installed linker uses, so that it
# follows the toolchain instead of being a copy of it:
#
#   .text   everything up to the start of main()   (low)
#   .data   its initial values                     (low)
#   .text_high
#           the rest of the code                   (may go above 64 KiB)
#
# with .jumptables moved into the first part.  It does no harm on hardware, where
# the layout is merely a different order of the same sections.
function(mutiny_avr_lowdata_script output_file)
    execute_process(
        COMMAND ${CMAKE_C_COMPILER} -print-prog-name=ld
        OUTPUT_VARIABLE linker
        OUTPUT_STRIP_TRAILING_WHITESPACE
    )
    execute_process(
        COMMAND ${linker} -mavr6 --verbose
        OUTPUT_VARIABLE verbose
        RESULT_VARIABLE result
    )
    if(NOT result EQUAL 0)
        message(FATAL_ERROR "Could not run '${linker} -mavr6 --verbose'")
    endif()

    # The script is between two lines of '='.
    string(REGEX MATCH "=+\n(.*)\n=+" ignored "${verbose}")
    set(script "${CMAKE_MATCH_1}")

    set(data_block_regex
        "\n  \\.data +:\n  \\{[^}]*\\}  > data AT> text"
    )
    string(REGEX MATCH "${data_block_regex}" data_block "${script}")
    set(jump_tables "    *(.jumptables)\n    *(.jumptables*)\n")
    set(init0 "    *(.init0)  /* Start here after reset.  */\n")
    set(init9 "    KEEP (*(.init9))\n")

    foreach(part IN ITEMS data_block jump_tables init0 init9)
        string(FIND "${script}" "${${part}}" at)
        if(data_block STREQUAL "" OR at EQUAL -1)
            message(FATAL_ERROR
                "The AVR linker script has an unexpected layout (no ${part}); "
                "lowdata_script.cmake needs updating for this toolchain."
            )
        endif()
    endforeach()

    string(REPLACE "${data_block}" "" script "${script}")
    string(REPLACE "${jump_tables}" "" script "${script}")
    string(REPLACE "${init0}" "${jump_tables}${init0}" script "${script}")
    string(REPLACE "${init9}"
        "${init9}  }  > text${data_block}\n  .text_high :\n  {\n"
        script "${script}"
    )
    string(APPEND script
        "\nASSERT(LOADADDR(.data) + SIZEOF(.data) <= 0x10000,"
        " \"The initial values of .data end above 64 KiB, where QEMU cannot"
        " read them; move a test file to another program in"
        " tests/avr/CMakeLists.txt.\")\n"
    )
    file(WRITE "${output_file}" "${script}\n")
endfunction()
