# Fake Heart Rate — Android ARM64 project

Target requested:
- Geometry Dash Android: 2.2.145 (user-reported)
- Geode: v6.2.0 (shown in user's screenshot)
- ABI: Android ARM64

## Status — NOT RELEASE READY
This is a buildable-project starting point, not a completed or tested `.geode` mod.
The HUD mockup code is included, but the progress API, touch dragging, position persistence,
and min/max settings remain TODOs. The project has not been compiled or tested on-device.
Do not install it as a finished mod.

## Cloud build
The included GitHub Actions workflow uses the official Geode build action for Android64.
A build requires putting this project in a GitHub repository and running the workflow.
The resulting artifact is only a compile result; runtime testing is still required.

Official instructions:
https://docs.geode-sdk.org/
https://github.com/geode-sdk/build-geode-mod

## Planned final behavior
- Red heart and yellow BPM text, in a dark panel with white border inspired by the reference.
- Fake BPM increases with level completion percentage.
- Small fluctuations to avoid a perfectly linear counter.
- Drag HUD with touch and persist X/Y.
- Settings for visibility, minimum BPM, maximum BPM, and reset position.
