cmake_minimum_required(VERSION 3.10)
project(test LANGUAGES CXX)
include("${CMAKE_CURRENT_LIST_DIR}/../expect_compile_failure.cmake")
# `a::b` and `a :: b` are the same group, so the second is a redefinition.
expect_compile_failure(
    "${CMAKE_CURRENT_LIST_DIR}/source.cpp"
    "redefinition|already (been )?defined|C2953"
)
