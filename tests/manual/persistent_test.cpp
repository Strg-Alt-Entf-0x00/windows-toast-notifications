// ==============================================================================
// persistent_test.cpp - Persistent Toast that stays in Action Center
// ==============================================================================

#include <toast_notifications/toast_notification.h>
#include <cstdio>
#include <thread>
#include <chrono>

int main() {
    printf("\n");
    printf("========================================\n");
    printf("PERSISTENT TOAST TEST\n");
    printf("========================================\n\n");
    
    printf("This test sends three long-duration toast notifications.\n");
    printf("Check the Notifications panel to see whether they remain there.\n\n");
    
    auto toast = windows_platform::ToastNotifier::create("PersistentTest");
    
    if (!toast) {
        fprintf(stderr, "ERROR: Could not create ToastNotifier.\n");
        return 1;
    }
    
    // Toast 1: Alarm scenario
    printf("[1/3] Sending alarm toast...\n");
    windows_platform::ToastContent content1;
    content1.title = "🚨 ALARM TEST";
    content1.body = "Check the Notifications panel to see whether this notification remains.";
    content1.duration = windows_platform::ToastDuration::Long;
    content1.scenario = windows_platform::ToastScenario::Alarm;
    content1.audio = windows_platform::ToastAudio::Loop;
    
    auto result1 = toast->show(content1);
    printf("   Result: %s\n\n", result1.isSuccess() ? "SENT ✅" : "FAILED ❌");
    
    std::this_thread::sleep_for(std::chrono::seconds(3));
    
    // Toast 2: Reminder scenario
    printf("[2/3] Sending reminder toast...\n");
    windows_platform::ToastContent content2;
    content2.title = "⏰ REMINDER TEST";
    content2.body = "Check the Notifications panel to see whether this notification remains.";
    content2.duration = windows_platform::ToastDuration::Long;
    content2.scenario = windows_platform::ToastScenario::Reminder;
    
    auto result2 = toast->show(content2);
    printf("   Result: %s\n\n", result2.isSuccess() ? "SENT ✅" : "FAILED ❌");
    
    std::this_thread::sleep_for(std::chrono::seconds(3));
    
    // Toast 3: Interactive toast with buttons
    printf("[3/3] Sending interactive toast with buttons...\n");
    windows_platform::ToastContent content3;
    content3.title = "🎯 BUTTON TEST";
    content3.body = "Click one of the buttons to test activation.";
    content3.duration = windows_platform::ToastDuration::Long;
    
    windows_platform::ToastButton buttons[] = {
        { "✅ Works", "works" },
        { "❌ Not visible", "nothing" }
    };
    
    bool clicked = false;
    toast->onActivated([&](const char* args, const char*) {
        printf("\n>>> BUTTON CLICKED: %s <<<\n\n", args ? args : "(no arguments)");
        clicked = true;
    });
    
    auto result3 = toast->showWithButtons(content3, buttons, 2);
    printf("   Result: %s\n\n", result3.isSuccess() ? "SENT ✅" : "FAILED ❌");
    
    printf("========================================\n");
    printf("TOASTS SUBMITTED!\n");
    printf("========================================\n\n");
    
    printf("📋 WHAT TO DO NEXT:\n\n");
    printf("1. Press Windows key + N\n");
    printf("   (or click the date/time area in the taskbar)\n\n");
    printf("2. The Notifications panel opens.\n\n");
    printf("3. Look for:\n");
    printf("   🚨 'ALARM TEST'\n");
    printf("   ⏰ 'REMINDER TEST'\n");
    printf("   🎯 'BUTTON TEST' (with buttons)\n\n");
    
    printf("⏳ Waiting 15 seconds for a button click...\n");
    printf("   (You can click the buttons in the Notifications panel.)\n\n");
    
    for (int i = 15; i > 0; i--) {
        if (clicked) {
            printf("\n✅✅✅ BUTTON CLICKED! ✅✅✅\n");
            printf(">>> The activation callback was received. <<<\n\n");
            break;
        }
        printf("   ⏳ %2d Sekunden...\r", i);
        fflush(stdout);
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
    
    if (!clicked) {
        printf("\n\n⚠️  No button was clicked.\n\n");
        printf("If the toasts were visible, their display worked,\n");
        printf("but button activation was not confirmed.\n\n");
    }
    
    printf("========================================\n");
    printf("TEST COMPLETE\n");
    printf("========================================\n\n");
    
    printf("💡 HINWEIS:\n");
    printf("If no toast was visible, that does not by itself identify the cause.\n");
    printf("Possible causes include:\n");
    printf("• Focus Assist or Do not disturb suppressing notifications\n");
    printf("• Notifications disabled for the application\n");
    printf("• Windows notification settings or policy\n\n");
    
    return 0;
}
