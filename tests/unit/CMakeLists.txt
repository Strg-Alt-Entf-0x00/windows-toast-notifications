add_executable(unit_tests test_unit.cpp)
target_link_libraries(unit_tests PRIVATE windows-toast-notifications)
set_target_properties(unit_tests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/tests"
)
add_test(NAME unit_tests COMMAND unit_tests)
