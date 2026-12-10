# Verify that an empty NAME_PREFIX leaves the bare group name, and does not fall
# back to the default "<target>.".

set(generated_file "${RunCMake_BINARY_DIR}/DiscoveryPrefixEmpty-generated.cmake")
if(NOT EXISTS "${generated_file}")
    set(RunCMake_TEST_FAILED "Generated file not found: ${generated_file}")
    return()
endif()

file(READ "${generated_file}" content)

set(patterns
    "add_test\\( Group1 .* -sg Group1\\)"
    "set_tests_properties\\( Group1 PROPERTIES DEF_SOURCE_LINE file1\\.cpp:5 SKIP_RETURN_CODE 77\\)"
    "add_test\\( Group2 .* -sg Group2\\)"
)
foreach(p IN LISTS patterns)
    if(NOT content MATCHES "${p}")
        string(APPEND RunCMake_TEST_FAILED "Pattern not matched: ${p}\n")
    endif()
endforeach()

if(content MATCHES "MyTests\\.")
    string(APPEND RunCMake_TEST_FAILED "Target name was not replaced\n")
endif()

if(RunCMake_TEST_FAILED)
    string(APPEND RunCMake_TEST_FAILED "Actual content:\n${content}")
endif()
