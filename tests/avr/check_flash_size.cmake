# Fail if an AVR program's flash image is larger than QEMU can run.
#
# QEMU's ATmega2560 ignores RAMPZ when ELPM reads flash, so every read above 64
# KiB returns the byte 64 KiB lower.  The start-up code copies the initial
# values of .data from the end of the image, so a program whose image is larger
# starts with corrupted vtables and resets or hangs without a message.
#
#   usage: cmake -D IMAGE=<raw image> -D NAME=<program> -P check_flash_size.cmake
file(SIZE "${IMAGE}" size)
if(size GREATER 65536)
    message(FATAL_ERROR
        "${NAME} has a ${size} byte flash image; QEMU cannot run more than "
        "65536.  Move a test file to another program in tests/avr/CMakeLists.txt."
    )
endif()
