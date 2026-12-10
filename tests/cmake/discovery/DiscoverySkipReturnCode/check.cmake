# Verify that SKIP_RETURN_CODE adds -skip-code= to each test and sets the CTest
# property that makes CTest report that exit code as a skipped test.
set(generated_file "${RunCMake_BINARY_DIR}/DiscoverySkipReturnCode-generated.cmake")
if(NOT EXISTS "${generated_file}")
    set(RunCMake_TEST_FAILED "Generated file not found: ${generated_file}")
    return()
endif()

file(READ "${generated_file}" content)

set(patterns
    "add_test\\( MyTests\\.Group1 .* \\[==\\[-skip-code=77\\]==\\] -sg Group1\\)"
    "set_tests_properties\\( MyTests\\.Group1 PROPERTIES DEF_SOURCE_LINE file1\\.cpp:5 SKIP_RETURN_CODE 77\\)"
    "add_test\\( MyTests\\.Group2 .* \\[==\\[-skip-code=77\\]==\\] -sg Group2\\)"
)
foreach(p IN LISTS patterns)
    if(NOT content MATCHES "${p}")
        string(APPEND RunCMake_TEST_FAILED "Pattern not matched: ${p}\n")
    endif()
endforeach()

if(RunCMake_TEST_FAILED)
    string(APPEND RunCMake_TEST_FAILED "Actual content:\n${content}")
endif()
