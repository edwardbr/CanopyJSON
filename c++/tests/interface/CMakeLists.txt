cmake_minimum_required(VERSION 3.24)

CanopyGenerate(
  json_test
  json_test/json_test.idl
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${CMAKE_BINARY_DIR}/generated
  ""
  yas_binary
  yas_compressed_binary
  yas_json
  dependencies json_idl
  include_paths ${CMAKE_CURRENT_SOURCE_DIR}/. ${CANOPY_JSON_SOURCE_DIR}/interface
  install_dir include/canopy_json/test/idls)

# Suppress generator bug warning (misleading indentation in generated code)
target_compile_options(json_test_idl PRIVATE -Wno-misleading-indentation)
