cmake_minimum_required(VERSION 3.24)

# Make json dom objects available to other IDLs. You don't actually need to link against this as it automagically
# appears; the reason is that the cpp_quote/#include below is not parsed — it is copied verbatim — and so cannot see
# inside to realise that there is actually something there.

CanopyGenerate(
  json
  json/json.idl
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${CMAKE_BINARY_DIR}/generated
  ""
  yas_binary
  yas_compressed_binary
  yas_json
  include_paths ${CMAKE_CURRENT_SOURCE_DIR}/.
  install_dir include/canopy_json/idls)

if(WIN32)
  # Sneak in a Win32-specific dependency
  target_link_libraries(json_idl_enclave PUBLIC mpark_variant)
endif()

# Suppress generator bug warning (misleading indentation in generated code)
target_compile_options(json_idl PRIVATE -Wno-misleading-indentation)
target_include_directories(json_idl PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../c++/include)
