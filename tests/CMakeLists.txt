function(add_toast_test target source)
    add_executable(${target} "${source}")
    target_link_libraries(${target} PRIVATE windows-toast-notifications)
    set_target_properties(${target} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/tests"
    )
endfunction()

add_toast_test(unit_tests unit/test_unit.cpp)
add_test(NAME unit_tests COMMAND unit_tests)

add_toast_test(arm64_confirmation_test manual/arm64_confirmation_test.cpp)
add_toast_test(visual_test manual/visual_test.cpp)
add_toast_test(persistent_test manual/persistent_test.cpp)
add_toast_test(test_with_shortcut manual/test_with_shortcut.cpp)

add_toast_test(test_diagnose diagnostics/test_diagnose.cpp)
add_toast_test(test_winrt_direct diagnostics/test_winrt_direct.cpp)
target_link_libraries(test_winrt_direct PRIVATE windowsapp user32 ole32 shell32)

add_executable(test_debug_factory
    diagnostics/test_debug_factory.cpp
    "${PROJECT_SOURCE_DIR}/src/appid_manager.cpp"
)
target_include_directories(test_debug_factory PRIVATE "${PROJECT_SOURCE_DIR}/src")
target_link_libraries(test_debug_factory PRIVATE user32 ole32 shell32)
set_target_properties(test_debug_factory PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/tests"
)

add_executable(test_notifications_settings diagnostics/test_notifications_settings.cpp)
target_link_libraries(test_notifications_settings PRIVATE windowsapp user32 ole32 shell32)
set_target_properties(test_notifications_settings PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/tests"
)
