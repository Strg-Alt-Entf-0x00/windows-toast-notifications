function(add_toast_diagnostic target source)
    add_executable(${target} "${source}")
    target_link_libraries(${target} PRIVATE windows-toast-notifications)
    set_target_properties(${target} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/tests"
    )
endfunction()

add_toast_diagnostic(test_diagnose test_diagnose.cpp)
add_toast_diagnostic(test_winrt_direct test_winrt_direct.cpp)
target_link_libraries(test_winrt_direct PRIVATE windowsapp user32 ole32 shell32)

add_executable(test_debug_factory
    test_debug_factory.cpp
    "${PROJECT_SOURCE_DIR}/src/appid_manager.cpp"
)
target_include_directories(test_debug_factory PRIVATE "${PROJECT_SOURCE_DIR}/src")
target_link_libraries(test_debug_factory PRIVATE user32 ole32 shell32)
set_target_properties(test_debug_factory PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/tests"
)

add_executable(test_notifications_settings test_notifications_settings.cpp)
target_link_libraries(test_notifications_settings PRIVATE windowsapp user32 ole32 shell32)
set_target_properties(test_notifications_settings PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/tests"
)
