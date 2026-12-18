#include <toast_notifications/toast_notification.h>
#include <toast_notifications/shortcut_manager.h>

#include <atomic>
#include <chrono>
#include <cstdio>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <string>
#include <thread>

int main() {
    const char* appId = "ToastTest.WithShortcut.v1";
    constexpr const char* shortcutName = "ToastTestApp";
#if defined(_M_ARM64)
    constexpr const char* architecture = "arm64";
    constexpr const char* displayArchitecture = "ARM64";
#elif defined(_M_X64)
    constexpr const char* architecture = "x64";
    constexpr const char* displayArchitecture = "x64";
#elif defined(_M_IX86)
    constexpr const char* architecture = "x86";
    constexpr const char* displayArchitecture = "x86";
#else
    constexpr const char* architecture = "unknown";
    constexpr const char* displayArchitecture = "Windows";
#endif

    auto shortcut = windows_platform::ShortcutManager::createShortcut(
        shortcutName,
        appId,
        "Toast visibility confirmation test"
    );
    if (!shortcut.isSuccess()) {
        std::fprintf(stderr, "[FAIL] Could not create Start Menu shortcut: %s\n", shortcut.message);
        return 1;
    }

    auto toast = windows_platform::ToastNotifier::create(appId);
    if (!toast) {
        std::fprintf(stderr, "[FAIL] Could not create toast notifier.\n");
        return 1;
    }

    std::error_code fileError;
    const auto workingDirectory = std::filesystem::current_path(fileError);
    if (fileError) {
        std::fprintf(stderr, "[FAIL] Could not determine the current directory: %s\n", fileError.message().c_str());
        return 1;
    }

    const auto resultDirectory = workingDirectory / ".logs";
    std::filesystem::create_directories(resultDirectory, fileError);
    if (fileError) {
        std::fprintf(stderr, "[FAIL] Could not create result directory: %s\n", fileError.message().c_str());
        return 1;
    }

    const auto resultPath = resultDirectory / "toast_confirmation.txt";
    std::filesystem::remove(resultPath, fileError);
    if (fileError) {
        std::fprintf(stderr, "[FAIL] Could not remove previous result: %s\n", fileError.message().c_str());
        return 1;
    }

    std::atomic<bool> confirmed{false};

    toast->onActivated([resultPath, &confirmed, architecture](const char* arguments, const char*) {
        std::ofstream output(resultPath, std::ios::trunc);
        if (!output) {
            std::fprintf(stderr, "[FAIL] Could not write the confirmation file.\n");
            return;
        }

        const auto now = std::chrono::system_clock::now();
        const std::time_t currentTime = std::chrono::system_clock::to_time_t(now);
        char timestamp[32] = {};
        std::tm localTime{};
        localtime_s(&localTime, &currentTime);
        std::strftime(timestamp, sizeof(timestamp), "%Y-%m-%dT%H:%M:%S", &localTime);

        output << "result=confirmed\n";
        output << "architecture=" << architecture << "\n";
        output << "appId=ToastTest.WithShortcut.v1\n";
        output << "arguments=" << (arguments ? arguments : "") << "\n";
        output << "timestamp=" << timestamp << "\n";
        output.close();
        if (!output) {
            std::fprintf(stderr, "[FAIL] Could not finish writing the confirmation file.\n");
            return;
        }
        confirmed = true;

        std::printf("[PASS] Confirmation received. Result: %s\n", resultPath.string().c_str());
    });

    windows_platform::ToastContent content;
    const std::string title = std::string(displayArchitecture) + " toast confirmation";
    content.title = title.c_str();
    content.body = "Click the button to confirm that this toast was visible.";
    content.duration = windows_platform::ToastDuration::Long;

    windows_platform::ToastButton buttons[] = {
        { "Toast was visible", "action=confirmed" }
    };

    auto result = toast->showWithButtons(content, buttons, 1);
    if (!result.isSuccess()) {
        std::fprintf(stderr, "[FAIL] Could not send toast: %s\n", result.message);
        return 1;
    }

    std::printf("[READY] Toast sent. Click the button to confirm it was visible.\n");
    std::printf("[WAIT] Result file: %s\n", resultPath.string().c_str());
    std::fflush(stdout);

    for (int second = 0; second < 120 && !confirmed; ++second) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    if (confirmed) {
        return 0;
    }

    std::printf("[TIMEOUT] No confirmation received within 120 seconds.\n");
    return 2;
}
