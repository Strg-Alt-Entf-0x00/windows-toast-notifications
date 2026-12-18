# Windows Toast Notifications

[![Version](https://img.shields.io/badge/version-0.9.0-blue.svg)](https://github.com/Strg-Alt-Entf-0x00/windows-toast-notifications)
[![License](https://img.shields.io/badge/license-PolyForm%20Noncommercial-blue.svg)](LICENSE)
[![CI](https://github.com/Strg-Alt-Entf-0x00/windows-toast-notifications/actions/workflows/ci.yml/badge.svg)](https://github.com/Strg-Alt-Entf-0x00/windows-toast-notifications/actions/workflows/ci.yml)
[![C++](https://img.shields.io/badge/C++-20-orange.svg)](https://isocpp.org/)

A C++20 static library for displaying Windows toast notifications through the
Windows Runtime (WinRT) APIs.

## Supported functionality

The library supports:

- Text content and one optional image URI, with inline, app-logo, or hero placement
- Up to five action buttons, with optional icon URIs
- A text input field with optional action buttons
- Progress notifications and updates by tag
- Activation and dismissal callbacks
- Short or long duration, reminder/alarm/incoming-call scenarios, and default,
  silent, or looping audio modes
- Clearing all notifications for the app or clearing one by tag

The library does not expose scheduled notifications, arbitrary custom toast XML,
video playback, or general file attachments.

## Requirements

- Windows 10 build 10240 or later; delivery and appearance depend on Windows
  version and notification settings
- CMake 3.20 or later
- MSVC with C++20 support and a Windows SDK
- Supported target architectures: `x86` (Win32), `x64`, and `arm64`

## Build

Run these commands from the repository root in PowerShell:

```powershell
.\build.ps1
.\build.ps1 -Configuration Debug -Architecture x64
.\build.ps1 -Architecture arm64
```

The default configuration is `Release`. If `-Architecture` is omitted, the
script selects the host architecture. The build script also creates an
installable CMake package and a ZIP archive, then builds and runs a separate
consumer against the installed package when the target architecture is
executable on the host.

## Usage

### Display a notification

```cpp
#include <toast_notifications/toast_notification.h>

int main() {
    auto toast = windows_platform::ToastNotifier::create("Example.MyApp");
    if (!toast) {
        return 1;
    }

    windows_platform::ToastContent content;
    content.title = "Build complete";
    content.body = "The build finished successfully.";

    const auto result = toast->show(content);
    return result.isSuccess() ? 0 : 1;
}
```

### Display a notification with buttons

Register callbacks before showing the notification. Keep the application alive
while it needs to process activation events.

```cpp
#include <toast_notifications/toast_notification.h>
#include <cstdio>

bool showWithButtons(windows_platform::ToastNotifier& toast) {
    toast.onActivated([](const char* arguments, const char*) {
        std::printf("Activated: %s\n", arguments ? arguments : "");
    });

    windows_platform::ToastContent content;
    content.title = "New message";
    content.body = "A message is ready.";

    const windows_platform::ToastButton buttons[] = {
        { "Open", "action=open" },
        { "Dismiss", "action=dismiss" }
    };

    return toast.showWithButtons(content, buttons, 2).isSuccess();
}
```

Keep the `ToastNotifier` instance alive while the application needs to process
activation events.

### Display a notification with an image

```cpp
#include <toast_notifications/toast_notification.h>
#include <cstdio>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::fprintf(stderr, "Pass an image URI as the only argument.\n");
        return 1;
    }

    auto toast = windows_platform::ToastNotifier::create("Example.MyApp");
    if (!toast) {
        return 1;
    }

    windows_platform::ToastContent content;
    content.title = "Photo uploaded";
    content.body = "The upload is complete.";
    content.imagePath = argv[1];
    content.imagePlacement = windows_platform::ToastImagePlacement::Inline;

    const auto result = toast->show(content);
    return result.isSuccess() ? 0 : 1;
}
```

`imagePath` is passed to Windows as an image URI. The toast schema accepts
`http://` and `https://` URIs, `file:///` URIs for desktop apps,
`ms-appx:///` package resources, and `ms-appdata:///local/` app-local data.
See Microsoft's [toast image schema](https://learn.microsoft.com/en-us/uwp/schemas/tiles/toastschema/element-image).

`ToastButton::iconPath` supplies an optional button icon URI. Windows requires
an icon for every button in a notification when button icons are used. See the
[toast action schema](https://learn.microsoft.com/en-us/uwp/schemas/tiles/toastschema/element-action)
for supported sources and requirements.

The library does not check image file extensions, decode images, or convert
formats. Microsoft's toast schema documents image URI sources but does not
provide an exhaustive list of image file formats; use a format supported by the
target Windows image decoder and verify it on the target OS. The library does
not support video in toast content. The Windows toast visual binding describes
text, images, groups, and progress elements, not video
([schema reference](https://learn.microsoft.com/en-us/uwp/schemas/tiles/toastschema/element-binding)).

## Application identity

Pass a stable AppUserModelID to `ToastNotifier::create`. For an unpackaged
desktop application, create a Start Menu shortcut associated with the same ID.
`ShortcutManager` provides a helper for creating that shortcut:

```cpp
#include <toast_notifications/shortcut_manager.h>
#include <toast_notifications/toast_notification.h>

int main() {
    constexpr char appId[] = "Example.MyApp";

    const auto shortcut =
        windows_platform::ShortcutManager::createShortcut("Example My App", appId);
    if (!shortcut.isSuccess()) {
        return 1;
    }

    auto toast = windows_platform::ToastNotifier::create(appId);
    return toast ? 0 : 1;
}
```

Create or update the shortcut during installation or application startup, not
for every notification. Packaged applications should follow their package
identity and deployment requirements.

## API overview

`ToastNotifier` provides these operations:

- `show(content)`
- `showWithButtons(content, buttons, buttonCount)`
- `showWithInput(content, input, buttons, buttonCount)`
- `showWithProgress(content, progress, tag)`
- `updateProgress(tag, progress)`
- `clearAll()` and `clearByTag(tag)`
- `onActivated(callback)` and `onDismissed(callback)`

Operations return `ErrorInfo`; check `isSuccess()` for the result. Creating a
notifier returns a `std::unique_ptr` or `nullptr` if initialization fails.

## CMake integration

When adding the source tree to another CMake project:

```cmake
add_subdirectory(path/to/windows-toast-notifications)
target_link_libraries(your_app PRIVATE windows-toast-notifications)
```

For an installed package:

```cmake
find_package(windows-toast-notifications CONFIG REQUIRED)
target_link_libraries(your_app PRIVATE
    windows-toast-notifications::windows-toast-notifications
)
```

The project options are `BUILD_EXAMPLES` (default `ON`) and `BUILD_TESTING`
(default `ON`).

## License

This project is distributed under the
[PolyForm Noncommercial License 1.0.0](LICENSE).
