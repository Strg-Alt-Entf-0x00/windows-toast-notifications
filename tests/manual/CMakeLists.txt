function(add_toast_manual_test target source)
    add_executable(${target} "${source}")
    target_link_libraries(${target} PRIVATE windows-toast-notifications)
    set_target_properties(${target} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/tests"
    )
endfunction()

add_toast_manual_test(arm64_confirmation_test arm64_confirmation_test.cpp)
add_toast_manual_test(visual_test visual_test.cpp)
add_toast_manual_test(persistent_test persistent_test.cpp)
add_toast_manual_test(test_with_shortcut test_with_shortcut.cpp)
