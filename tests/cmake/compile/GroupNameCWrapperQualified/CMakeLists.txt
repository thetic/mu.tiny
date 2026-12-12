cmake_minimum_required(VERSION 3.10)
project(test LANGUAGES CXX)
include("${CMAKE_CURRENT_LIST_DIR}/../expect_compile_failure.cmake")
# The C wrapper pastes the group name into an identifier, so `a::b` splits it
# and the compiler complains about `group_a`.
expect_compile_failure("${CMAKE_CURRENT_LIST_DIR}/source.cpp" "group_a")
