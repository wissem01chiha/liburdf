# SPDX-FileCopyrightText: 2024-2026 Wissem Chiha
# SPDX-License-Identifier: MIT

set(urdf_script_sources
    urdf_to_graphiz.cc
    check_urdf.cc
)

foreach(urdf_script_source_file IN LISTS urdf_script_sources)
    get_filename_component(urdf_script_excutable ${urdf_script_source_file} NAME_WE)
    add_executable(${urdf_script_excutable} src/${urdf_script_source_file})
    target_include_directories(${urdf_script_excutable} PRIVATE 
                                ${CMAKE_SOURCE_DIR}/include
                                ${CMAKE_SOURCE_DIR}/third_party
                            )
    target_link_libraries(${urdf_script_excutable} PRIVATE urdf)
    target_compile_options(${urdf_script_excutable} PRIVATE ${urdf_cflags})
    target_link_options(${urdf_script_excutable} PRIVATE ${urdf_link_cflags})
    add_dependencies(${urdf_script_excutable} urdf)
endforeach() 

add_executable(urdf_main src/urdf.cc)
target_include_directories(urdf_main PRIVATE ${CMAKE_SOURCE_DIR}/third_party)
set_target_properties(urdf_main PROPERTIES OUTPUT_NAME "urdf")

configure_file(${CMAKE_CURRENT_SOURCE_DIR}/test/nihtest.conf.in
    ${CMAKE_CURRENT_BINARY_DIR}/nihtest.conf @ONLY)

if(LIBURDF_BUILD_REGRESS_TESTS)
    set(REGRESS_TEST_SUITE_NAME "URDFRegressionTestSuite")
    find_program(NIHTEST_EXECUTABLE NAMES nihtest)
    if(NIHTEST_EXECUTABLE)
        add_test(NAME ${REGRESS_TEST_SUITE_NAME}
            COMMAND "${NIHTEST_EXECUTABLE}" --all --config-file "${CMAKE_CURRENT_BINARY_DIR}/nihtest.conf")
        set_tests_properties(${REGRESS_TEST_SUITE_NAME} PROPERTIES
            WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
    else()
        message(STATUS "nihtest not found; skipping regression tests")
    endif()
endif()

