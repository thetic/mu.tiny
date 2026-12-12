# Verify the JUnit arguments: -pjunit= is the package that prefixes class names
# and -pjunit-file= is the CTest name, which keeps each report file unique.
set(generated_file "${RunCMake_BINARY_DIR}/DiscoveryJUnitArgsName-generated.cmake")
if(NOT EXISTS "${generated_file}")
    set(RunCMake_TEST_FAILED "Generated file not found: ${generated_file}")
    return()
endif()

file(READ "${generated_file}" content)

set(patterns
    "add_test\\( ns::Group1 .* \\[==\\[-pjunit=ns\\]==\\] \\[==\\[-pjunit-file=ns::Group1\\]==\\] -sg Group1\\)"
)
foreach(p IN LISTS patterns)
    if(NOT content MATCHES "${p}")
        string(APPEND RunCMake_TEST_FAILED "Pattern not matched: ${p}\n")
    endif()
endforeach()

if(RunCMake_TEST_FAILED)
    string(APPEND RunCMake_TEST_FAILED "Actual content:\n${content}")
endif()
