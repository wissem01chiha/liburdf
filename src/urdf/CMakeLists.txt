# SPDX-FileCopyrightText: 2024-2026 Wissem Chiha
# SPDX-License-Identifier: MIT

if(NOT LIBURDF_BUILD_SHARED)
    add_library(urdf STATIC)
else()
    add_library(urdf SHARED)
endif()

add_subdirectory(core)
add_subdirectory(utility)
add_subdirectory(internal)
add_subdirectory(common)
add_subdirectory(detail)

target_include_directories(urdf
    PUBLIC
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include/urdf>
        $<INSTALL_INTERFACE:include/urdf>
)

target_include_directories(urdf PRIVATE ${urdf_include_dirs})
target_link_libraries(urdf PUBLIC ${urdf_link_libraries})
target_compile_options(urdf PRIVATE ${urdf_cflags})
target_link_options(urdf PRIVATE ${urdf_link_cflags})

if(LIBURDF_BUILD_SHARED)
    set_target_properties(urdf PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS ON)
endif()
if(LIBURDF_BUILD_FUZZ_TESTS)
    target_compile_options(urdf PRIVATE ${FUZZ_COV_FLAGS})
    target_compile_definitions(urdf PRIVATE
        _DISABLE_STRING_ANNOTATION
        _DISABLE_VECTOR_ANNOTATION
    )
endif()