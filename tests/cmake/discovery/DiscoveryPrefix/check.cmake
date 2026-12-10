# Verify that NAME_PREFIX replaces the "<target>." start of the CTest name: the group passed to the
# executable (-sg) keeps its own name.

set(generated_file "${RunCMake_BINARY_DIR}/DiscoveryPrefix-generated.cmake")
if(NOT EXISTS "${generated_file}")
    set(RunCMake_TEST_FAILED "Generated file not found: ${generated_file}")
    return()
endif()

file(READ "${generated_file}" content)

set(patterns
    "add_test\\( ns::Group1 .* -sg Group1\\)"
    "set_tests_properties\\( ns::Group1 PROPERTIES DEF_SOURCE_LINE file1\\.cpp:5 SKIP_RETURN_CODE 77\\)"
    "add_test\\( ns::Group2 .* -sg Group2\\)"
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
