# This module is included by the Bok root build.
set(sources
    interpret_bok/export.cpp
    interpret_bok/import.cpp
)
add_library(bok_interpret_bok STATIC ${sources})
target_include_directories(bok_interpret_bok PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(bok_interpret_bok PUBLIC bok_bok bok_arithmetic bok_boolean bok_interpret_arithmetic bok_parse_bok bok_parse_expression bok_parse bok_common)

if(BUILD_TESTING)
    set(test_sources)
    if(test_sources)
        add_executable(bok_interpret_bok_test ${test_sources})
        target_include_directories(bok_interpret_bok_test PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/tests")
        target_link_libraries(bok_interpret_bok_test PRIVATE bok_interpret_bok bok_bok bok_arithmetic bok_boolean bok_interpret_arithmetic bok_parse_bok bok_parse_expression bok_parse bok_common GTest::gtest_main)
        add_test(NAME interpret_bok COMMAND bok_interpret_bok_test)
    endif()
endif()
