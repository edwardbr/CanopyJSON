# Copyright (c) 2026 Edward Boggis-Rolfe All rights reserved.

cmake_minimum_required(VERSION 3.24)

include(CTest)

add_subdirectory(interface)

# ---------------------------------------------------------------------------
# json_test — standalone test executable (no RPC transport; calls impl directly)
# ---------------------------------------------------------------------------

add_executable(json_test src/main.cpp src/json_test_impl.cpp)

target_compile_definitions(json_test PRIVATE ${CANOPY_DEFINES})

target_include_directories(
  json_test PRIVATE ${CANOPY_INCLUDES} "$<BUILD_INTERFACE:${CMAKE_BINARY_DIR}/generated/include>"
                    "$<BUILD_INTERFACE:${CMAKE_BINARY_DIR}/generated/src>" ${CMAKE_CURRENT_SOURCE_DIR}/src)

target_link_libraries(
  json_test
  PRIVATE json_test_idl
          json_idl
          rpc::rpc
          yas_common
          ${CANOPY_LIBRARIES})

target_compile_options(json_test PRIVATE ${CANOPY_COMPILE_OPTIONS} ${CANOPY_WARN_OK})
target_link_options(json_test PRIVATE ${CANOPY_LINK_EXE_OPTIONS})

add_test(NAME json_test COMMAND json_test)
# Skip gtest_discover_tests when using AddressSanitizer due to protobuf container - overflow false positives
if(NOT CANOPY_DEBUG_ADDRESS)
  include(GoogleTest)
  gtest_discover_tests(json_test)
endif()
