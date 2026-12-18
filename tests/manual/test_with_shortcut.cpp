// ==============================================================================
// test_with_shortcut.cpp - Test with Start Menu Shortcut Creation
// ==============================================================================

#include <Windows.h>
#include <shobjidl.h>
#include <shlobj.h>
#include <propkey.h>
#include <propvarutil.h>
#include <toast_notifications/toast_notification.h>
#include <cstdio>
#include <thread>
#include <chrono>

// Function to create a shortcut in Start Menu
bool createStartMenuShortcut(const wchar_t* appName, const wchar_t* appId) {
    printf("📁 Creating Start Menu shortcut...\n");
    
    // Get Start Menu path
    wchar_t startMenuPath[MAX_PATH];
    if (FAILED(SHGetFolderPathW(NULL, CSIDL_APPDATA, NULL, 0, startMenuPath))) {
        printf("   ❌ Error: Could not find the Start Menu path.\n");
        return false;
    }
    
    wcscat_s(startMenuPath, L"\\Microsoft\\Windows\\Start Menu\\Programs\\");
    wcscat_s(startMenuPath, appName);
    wcscat_s(startMenuPath, L".lnk");
    
    printf("   Pfad: %ls\n", startMenuPath);
    
    // Get current executable path
    wchar_t exePath[MAX_PATH];
    GetModuleFileNameW(NULL, exePath, MAX_PATH);
    
    // Create shortcut using IShellLink
    IShellLinkW* pShellLink = nullptr;
    HRESULT hr = CoCreateInstance(CLSID_ShellLink, NULL, CLSCTX_INPROC_SERVER,
                                   IID_IShellLinkW, (void**)&pShellLink);
    
    if (FAILED(hr)) {
        printf("   ❌ Error: CoCreateInstance failed.\n");
        return false;
    }
    
    pShellLink->SetPath(exePath);
    pShellLink->SetDescription(appName);
    
    // Set AppUserModelID
    IPropertyStore* pPropStore = nullptr;
    hr = pShellLink->QueryInterface(IID_IPropertyStore, (void**)&pPropStore);
    
    if (SUCCEEDED(hr)) {
        PROPVARIANT pv;
        hr = InitPropVariantFromString(appId, &pv);
        
        if (SUCCEEDED(hr)) {
            hr = pPropStore->SetValue(PKEY_AppUserModel_ID, pv);
            pPropStore->Commit();
            PropVariantClear(&pv);
        }
        
        pPropStore->Release();
    }
    
    // Save shortcut
    IPersistFile* pPersistFile = nullptr;
    hr = pShellLink->QueryInterface(IID_IPersistFile, (void**)&pPersistFile);
    
    if (SUCCEEDED(hr)) {
        hr = pPersistFile->Save(startMenuPath, TRUE);
        pPersistFile->Release();
    }
    
    pShellLink->Release();
    
    if (SUCCEEDED(hr)) {
        printf("   ✅ Shortcut created.\n");
        return true;
    } else {
        printf("   ❌ Failed to save shortcut: 0x%08X\n", hr);
        return false;
    }
}

int main() {
    printf("\n");
    printf("========================================\n");
    printf("Toast Test with Start Menu Shortcut\n");
    printf("========================================\n\n");
    
    CoInitialize(NULL);
    
    const wchar_t* appName = L"ToastTestApp";
    const wchar_t* appId = L"ToastTest.WithShortcut.v1";
    
    // Step 1: Create shortcut
    printf("[1/3] Creating Start Menu shortcut...\n");
    if (!createStartMenuShortcut(appName, appId)) {
        printf("\n⚠️  Could not create the shortcut.\n");
        printf("   The toast will still be attempted.\n\n");
    } else {
        printf("\n✅ Shortcut created successfully.\n");
        printf("   (You can find it in the Start Menu.)\n\n");
    }
    
    // Step 2: Create toast notifier
    printf("[2/3] Creating ToastNotifier...\n");
    auto toast = windows_platform::ToastNotifier::create("ToastTest.WithShortcut.v1");
    
    if (!toast) {
        printf("   ❌ Error: Could not create ToastNotifier.\n");
        CoUninitialize();
        return 1;
    }
    
    printf("   ✅ ToastNotifier created.\n\n");
    
    // Step 3: Send toast
    printf("[3/3] Sending toast...\n");
    
    windows_platform::ToastContent content;
    content.title = "🎉 SHORTCUT TEST";
    content.body = "If you can see this, toast notifications are working.\nPress Win+N to open notifications.";
    content.duration = windows_platform::ToastDuration::Long;
    content.scenario = windows_platform::ToastScenario::Reminder;
    
    auto result = toast->show(content);
    
    if (result.isSuccess()) {
        printf("   ✅ Toast sent.\n\n");
    } else {
        printf("   ❌ Error: %s\n\n", result.message);
        CoUninitialize();
        return 1;
    }
    
    printf("========================================\n");
    printf("SUCCESS!\n");
    printf("========================================\n\n");
    
    printf("📋 WHAT TO DO NEXT:\n\n");
    printf("1. Press Windows key + N.\n");
    printf("2. Check the Notifications panel.\n");
    printf("3. Look for the shortcut test toast.\n\n");
    
    printf("💡 HINWEIS:\n");
    printf("The Start Menu shortcut lets Windows identify\n");
    printf("the app and display its toast notifications.\n\n");
    
    printf("Waiting 5 seconds...\n");
    std::this_thread::sleep_for(std::chrono::seconds(5));
    
    printf("\n========================================\n\n");
    
    CoUninitialize();
    return 0;
}
