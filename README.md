# Moonlight Duo

Moonlight Duo is an unofficial fork of [Moonlight for iOS/tvOS](https://github.com/moonlight-stream/moonlight-ios) for streaming PC games to iPhone Duo with Sunshine or NVIDIA GameStream. This source matches the installed test version **9.0.2 (build 4)**.

## What's in build 4

- **Match display** (*An Display anpassen*) picks a resolution when a stream starts based on the active display, with a 2560-pixel limit on the long edge.
- **Touch controls** move when the window changes size. Select **Touch Mode → Touchpad** and **On-Screen Controls → Full** to use the full on-screen gamepad.
- **Duo tabletop mode** uses the upper half for video and the lower half for touch controls when the device is partially open with a horizontal fold. It is on by default and can be turned off in Settings.
- **Per-stream profiles** appear before launch or resume. **On the go** (*Unterwegs*) requests 1280 × 900 at 60 FPS and 10 Mbps. **Data saver** (*Sparprofil*) requests 1280 × 900 at 30 FPS and 5 Mbps. **My settings** uses your saved preferences. The presets apply only to the selected stream.

The test build was built with the iOS 27.2 SDK, signed, installed, and launched on a physical iPhone Duo. Display changes and the tabletop layout were checked with a test image in the Duo simulator. Preset selection was checked with simulated launches. A live stream over cellular has yet to be verified.

## Build and install

Use Xcode 27.1 or later with an iOS 27.1 or later SDK. Build 4 was tested with Xcode 27.2.

```sh
git clone --recursive https://github.com/Cesarus85/moonlight-duo.git
cd moonlight-duo
open Moonlight.xcodeproj
```

Select the **Moonlight** target and your development team under **Signing & Capabilities**. Use a unique bundle identifier if Xcode rejects the placeholder. Connect and pair your iPhone, enable Developer Mode on the phone, then choose it as the run destination and click **Run**. The app appears as **Moonlight Duo**. For host setup, see the [Moonlight setup guide](https://github.com/moonlight-stream/moonlight-docs/wiki/Setup-Guide).

This fork builds on [Moonlight iOS](https://github.com/moonlight-stream/moonlight-ios) and the scene lifecycle and resizing changes from [upstream PR #729](https://github.com/moonlight-stream/moonlight-ios/pull/729). See [LICENSE.txt](LICENSE.txt) for GPLv3.
