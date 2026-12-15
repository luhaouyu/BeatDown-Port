# Beat Down: Fists of Vengeance — Native Android ARM64 Port

Native ARM64 static recompilation port of **Beat Down: Fists of Vengeance (USA, Original Xbox, Title ID `0x43430015`, XDK `5849`)** for Android powered by **Vulkan 1.1+** and **SDL3**.

## Features
- **Native ARM64 Static Recompilation** via `XboxXBE-Recomp` (zero x86 JIT/emulation overhead)
- **HD Square-Pixel Widescreen Vulkan 1.1+ Renderer** (50%–200% resolution scale, 4:3 / 16:9 / Fill Screen, FXAA, Anisotropic Filtering, Sharpen / Vivid / CRT post-filters, Mali/Adreno/PowerVR compatible)
- **Custom Street-Brawler Touch Controls** in **Minimalist** & **Iwak** styles with dedicated action icons (`Kick`, `Punch`, `Special`, `Action`), drag & resize Layout Editor, and full physical gamepad support
- **Minimalist Black & Red Overlay Menu** with true game/audio pause when opened
- **Direct Storage Support** — place your legally dumped `Beat Down - Fists of Vengeance.iso` in `/storage/emulated/0/BeatDown/`

## Controls (Default Mapping)
| Button | Action |
|---|---|
| **X (Left)** | Punch / Light Attack |
| **Y (Top)** | Kick / Heavy Attack |
| **B (Right)** | Special / Negotiation |
| **A (Bottom)** | Action / Guard / Confirm |
| **L1 / R1** | Guard / Grab / Weapon |
| **Left / Right Stick** | Move / Camera |

## Setup
1. Install the signed release APK on Android 10+ (ARM64-v8a with Vulkan 1.1+).
2. Grant **All files access** when prompted.
3. Place your legally dumped USA ISO (`Beat Down - Fists of Vengeance.iso`, `default.xbe` SHA-1 `848c5b1d01a503b766db029cf83480b47e9bda77`) in:
   ```
   /storage/emulated/0/BeatDown/
   ```
4. Launch the app and hit the streets of Las Sombras!

## Contributors
- **carmenestar** (`@luhaouyu`) — Android port lead, UI/UX design, testing & direction
- **Antigravity** (Google DeepMind) — Static recompilation engineering, XDK 5849 HLE, Vulkan backend & Android frontend implementation

## Credits & Tools
- **[XboxXBE-Recomp](https://github.com/dext0r/XboxXBE-Recomp)** — Original Xbox x86-to-C++ static recompiler & runtime SDK
- **[SDL3](https://github.com/libsdl-org/SDL)** — Windowing, Vulkan surface, audio & physical controller input
- **[Khronos glslang / SPIR-V](https://github.com/KhronosGroup/glslang)** — Runtime HLSL-to-SPIR-V shader compilation
- **Vulkan 1.1+ & Android NDK** — Native ARM64 graphics and execution
- **Capcom / Cavia** — Original creators of *Beat Down: Fists of Vengeance* (2005)

> *This repository contains no copyrighted game assets or Xbox executables. You must provide your own legally obtained copy of Beat Down: Fists of Vengeance (USA).*
