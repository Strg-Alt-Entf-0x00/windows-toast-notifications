// ==============================================================================
// test_notifications_settings.cpp - Check Windows Notification Settings
// ==============================================================================

#include <Windows.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Notifications.h>
#include <cstdio>

int main() {
    printf("\n");
    printf("========================================\n");
    printf("Windows Notification Settings\n");
    printf("========================================\n\n");
    
    try {
        winrt::init_apartment();
        
        printf("[1/2] Checking toast notification status...\n");
        
        auto notifier = winrt::Windows::UI::Notifications::ToastNotificationManager::CreateToastNotifier(
            L"VisualTest.ToastNotifications"
        );
        auto setting = notifier.Setting();
        
        printf("      Status: ");
        
        using winrt::Windows::UI::Notifications::NotificationSetting;
        
        switch (setting) {
            case NotificationSetting::Enabled:
                printf("✅ ENABLED\n");
                printf("      → Notifications are enabled.\n");
                printf("      → Windows reports notifications enabled for this app.\n");
                break;
                
            case NotificationSetting::DisabledForApplication:
                printf("❌ DISABLED FOR THIS APPLICATION\n");
                printf("      → Notifications are disabled for this app.\n");
                printf("\n");
                printf("      TO ENABLE THEM:\n");
                printf("      1. Open Windows Settings (Win + I)\n");
                printf("      2. Go to System → Notifications\n");
                printf("      3. Find the app and enable its notifications\n");
                break;
                
            case NotificationSetting::DisabledForUser:
                printf("❌ DISABLED FOR USER\n");
                printf("      → Notifications are disabled for this user.\n");
                printf("\n");
                printf("      TO ENABLE THEM:\n");
                printf("      1. Open Windows Settings (Win + I)\n");
                printf("      2. Go to System → Notifications\n");
                printf("      3. Turn on the Notifications switch\n");
                break;
                
            case NotificationSetting::DisabledByGroupPolicy:
                printf("❌ DISABLED BY GROUP POLICY\n");
                printf("      → Notifications are blocked by an administrator.\n");
                break;
                
            case NotificationSetting::DisabledByManifest:
                printf("❌ DISABLED BY APPLICATION MANIFEST\n");
                break;
                
            default:
                printf("⚠️ UNKNOWN: %d\n", (int)setting);
                break;
        }
        
        printf("\n");
        
        printf("[2/2] Additional information...\n\n");
        
        if (setting == NotificationSetting::Enabled) {
            printf("✅ Notifications are enabled.\n");
            printf("   If no toast is visible:\n\n");
            printf("   • Check Focus Assist or Do not disturb\n");
            printf("   • Open the Notifications panel with Win+N\n");
            printf("   • Check the app's notification settings\n");
        } else {
            printf("❌ Notifications are disabled.\n");
            printf("   Enable them in Windows Settings first.\n");
        }
        
    } catch (const winrt::hresult_error& ex) {
        printf("❌ ERROR: 0x%08X\n", static_cast<int32_t>(ex.code()));
        return 1;
    }
    
    printf("\n");
    printf("========================================\n");
    printf("Open Windows notification settings?\n");
    printf("========================================\n\n");
    printf("Command:\n");
    printf("  start ms-settings:notifications\n\n");
    printf("Open the settings page? (y/n): ");
    
    int input = getchar();
    char c = static_cast<char>(input);
    if (c == 'y' || c == 'Y' || c == 'j' || c == 'J') {
        printf("\n✅ Opening Windows Settings...\n");
        system("start ms-settings:notifications");
    }
    
    printf("\n========================================\n\n");
    
    return 0;
}
