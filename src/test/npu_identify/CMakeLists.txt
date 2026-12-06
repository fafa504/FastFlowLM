cmake_minimum_required(VERSION 3.22)
project(npu_identify VERSION 1.0.0 LANGUAGES CXX)

# Host-side logic only: no NPU, XRT or engine library is linked, so this target
# deliberately does not use add_npu_test() from ../CMakeLists.txt.
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(test_npu_identify test.cpp)

target_include_directories(test_npu_identify PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/../../include
)

add_custom_target(test_npu_identify_target
    DEPENDS test_npu_identify
    COMMENT "Building test_npu_identify executable"
)
