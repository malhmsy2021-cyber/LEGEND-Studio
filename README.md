# LEGEND Studio

LEGEND Studio is a Windows-first desktop streaming application with its own dark charcoal/red interface and the goal of an integrated media engine. The intended engine is OBS libobs; the application is branded and launched as LEGEND Studio, not as OBS Studio.

## Current milestone — 0.1.0

This first repository milestone is a **desktop UI shell**. It is not yet a functional broadcaster:
- Scene/profile layout and dashboard UI are present.
- Broadcast destinations, audio controls, replay and recording controls are placeholders.
- No game capture, encoder, RTMP output, replay buffer, or alerts are active yet.

Those engine features must be implemented and validated in later milestones before describing the app as ready to stream.

## Build on Windows 11 x64

GitHub Actions builds the Qt desktop shell on a Windows runner:
1. Open the **Actions** tab.
2. Select **Windows Build** and open the latest run.
3. After it succeeds, download the `LEGEND-Studio-Windows-x64` artifact.
4. Extract the ZIP and launch `LEGENDStudio.exe`.

This is an unsigned development build. Windows SmartScreen may show a warning because the app does not yet have a code-signing certificate.

## Development stack

- C++20
- Qt 6 Widgets
- CMake
- Planned media engine: OBS libobs
- Planned NVIDIA encoding: NVENC, subject to driver/device support

## Roadmap

1. Buildable Windows desktop shell (current).
2. Integrate libobs lifecycle and scene/source model.
3. Add Game Capture / Display Capture and live preview.
4. Add audio capture/mixing and NVENC encoding.
5. Add RTMP output and multi-destination management.
6. Add recording and replay buffer.
7. Add chat/alerts integrations, health monitor and packaging.

## Security

Never commit stream keys, passwords, OAuth tokens, or other credentials. Production credentials should be stored using Windows Credential Manager / DPAPI. Third-party services may require their own platform approval and API access.
