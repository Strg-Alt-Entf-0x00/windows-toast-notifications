// ==============================================================================
// visual_test.cpp - Visual Confirmation Test
// ==============================================================================

#include <toast_notifications/toast_notification.h>
#include <cstdio>
#include <atomic>
#include <thread>
#include <chrono>
#include <cstring>

int main() {
    printf("\n========================================\n");
    printf("  MANUAL TOAST VISIBILITY TEST\n");
    printf("========================================\n\n");

    printf("This test shows one toast notification.\n");
    printf("Check the popup and the Windows notification center.\n");
    printf("Then click one of the buttons.\n\n");

    auto toast = windows_platform::ToastNotifier::create("VisualTest.ToastNotifications");
    
    if (!toast) {
        fprintf(stderr, "[FAIL] Could not create ToastNotifier.\n");
        return 1;
    }
    
    printf("[OK] ToastNotifier created.\n\n");
    
    std::atomic<bool> responseReceived{false};
    std::atomic<bool> wasVisible{false};

    toast->onActivated([&](const char* args, const char*) {
        if (args && std::strcmp(args, "action=visible") == 0) {
            wasVisible = true;
            printf("\n[PASS] Visibility confirmed: button callback received.\n");
        } else if (args && std::strcmp(args, "action=not_visible") == 0) {
            wasVisible = false;
            printf("\n[RESULT] User reported that the toast was not visible.\n");
        } else {
            printf("\n[INFO] Toast activation received: %s\n", args ? args : "(no arguments)");
        }
        responseReceived = true;
    });

    toast->onDismissed([&]() {
        if (!responseReceived) {
            printf("\n[INFO] Toast was dismissed or expired before a button was selected.\n");
        }
    });

    windows_platform::ToastContent content;
    content.title = "Toast visibility test";
    content.body = "Choose whether the toast was visible.";
    content.duration = windows_platform::ToastDuration::Long;

    windows_platform::ToastButton buttons[] = {
        { "Visible", "action=visible" },
        { "Not visible", "action=not_visible" }
    };

    auto result = toast->showWithButtons(content, buttons, 2);
    if (result.isSuccess()) {
        printf("[SENT] Toast was submitted to Windows.\n");
    } else {
        printf("[FAIL] Could not send toast: %s\n", result.message);
        return 1;
    }

    printf("\nClick a button in the popup or notification center.\n");
    printf("Waiting up to 60 seconds for your response...\n");
    for (int i = 0; i < 60; ++i) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
        if (responseReceived) {
            break;
        }
        if (i == 9 || i == 29 || i == 49) {
            printf("   Still waiting: %d seconds elapsed\n", i + 1);
        }
    }

    printf("\n========================================\n");
    printf("  TEST RESULT\n");
    printf("========================================\n");
    if (wasVisible) {
        printf("[PASS] Visibility and callback verified.\n");
        return 0;
    }
    if (responseReceived) {
        printf("[INFO] User reported that the toast was not visible.\n");
        return 2;
    }
    printf("[TIMEOUT] No user response received within 60 seconds.\n");
    return 3;
}
