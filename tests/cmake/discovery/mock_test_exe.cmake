# Fake mutiny test executable for use in discovery script tests.
#
# "-ll" prints the runnable units and "-lgl" the groups, one
# "<unit> <line> <file>" entry per line, as _mutiny_discovery.cmake expects.

set(mode "")
math(EXPR last "${CMAKE_ARGC} - 1")
foreach(i RANGE 0 "${last}")
    if("${CMAKE_ARGV${i}}" STREQUAL "-ll")
        set(mode ll)
    elseif("${CMAKE_ARGV${i}}" STREQUAL "-lgl")
        set(mode lgl)
    endif()
endforeach()

if(mode STREQUAL "ll")
    execute_process(COMMAND "${CMAKE_COMMAND}" -E echo "Group1.Test1 10 file1.cpp")
    execute_process(COMMAND "${CMAKE_COMMAND}" -E echo "Group1.Test2 20 file1.cpp")
    execute_process(COMMAND "${CMAKE_COMMAND}" -E echo "Group2.Test3 30 file2.cpp")
    execute_process(COMMAND "${CMAKE_COMMAND}" -E echo "OrderedGroup 35 file3.cpp")
elseif(mode STREQUAL "lgl")
    execute_process(COMMAND "${CMAKE_COMMAND}" -E echo "Group1 5 file1.cpp")
    execute_process(COMMAND "${CMAKE_COMMAND}" -E echo "Group2 25 file2.cpp")
    execute_process(COMMAND "${CMAKE_COMMAND}" -E echo "OrderedGroup 35 file3.cpp")
else()
    message(FATAL_ERROR "Expected -ll or -lgl flag")
endif()
