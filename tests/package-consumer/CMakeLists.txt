cmake_minimum_required(VERSION 3.20)
project(windows_toast_notifications_package_consumer LANGUAGES CXX)

include(CTest)
find_package(windows-toast-notifications CONFIG REQUIRED)

add_executable(windows_toast_notifications_package_consumer main.cpp)
target_link_libraries(windows_toast_notifications_package_consumer
    PRIVATE windows-toast-notifications::windows-toast-notifications
)

if(BUILD_TESTING)
    add_test(
        NAME windows-toast-notifications.installed-package
        COMMAND windows_toast_notifications_package_consumer
    )
endif()
