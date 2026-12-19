# SPDX-FileCopyrightText: 2024-2026 Wissem Chiha
# SPDX-License-Identifier: MIT

add_executable(urdf_fuzzer
    urdf_fuzzer.cc
)
target_link_libraries(urdf_fuzzer PRIVATE urdf)
add_dependencies(urdf_fuzzer urdf)
target_include_directories(urdf_fuzzer 
    PRIVATE 
        ${urdf_test_include_dirs}
        "${CMAKE_SOURCE_DIR}/include")
        #C:\Program Files\LLVM\lib\clang\22\lib\windows
target_compile_options(urdf_fuzzer PRIVATE
    -fsanitize=fuzzer,address
    -g
    -O1
)
target_compile_definitions(urdf_fuzzer PRIVATE
    _DISABLE_STRING_ANNOTATION
    _DISABLE_VECTOR_ANNOTATION
)
target_link_options(urdf_fuzzer PRIVATE
    -fsanitize=fuzzer,address, -fsanitize-coverage=edge
)