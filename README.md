# Ender 3 V3 SE — Camilabs.io

> **Documentación en Español:** [LEEME.md](LEEME.md)  
> **License:** **100% Freeware** supported by the GitHub community for **Creality Ender-3 V3 SE** development. **STRICTLY NOT FOR SALE** — *For the people, by the people.* See [LICENSE](LICENSE).

A lightweight, zero-dependency native **Win32 C++17** desktop control center (~970 KB single portable `.exe`) engineered as an **industrial mini-CNC live controller** for the **Creality Ender-3 V3 SE** 3D printer.

### YouTube Demo Video

[![Watch YouTube Demo — Ender 3 V3 SE Camilabs.io](assets/youtube_thumbnail.jpg)](https://youtu.be/k0t_jYBsI0E)

Watch the full demo on YouTube: https://youtu.be/k0t_jYBsI0E

### Direct Download (Windows 10/11 64-bit)
- **Portable App ZIP (1-click direct download):** [Download Ender3_Control_Center_Win64.zip](https://github.com/CamiLABS-io/ender3-v3-se-camilabs/raw/main/assets/Ender3_Control_Center_Win64.zip) (unzip and run `Ender3_Control_Center.exe`)
- **All files (app, `ia4fix.bin` firmware & `TJC_SET` screen files):** [**Releases**](https://github.com/CamiLABS-io/ender3-v3-se-camilabs/releases)

---

## 1. Hardware & Platform Requirements

### Supported Printer Hardware
| Component | Specification |
|---|---|
| **3D Printer** | Creality **Ender-3 V3 SE** |
| **Mainboard** | **Creality C13** (`GD32F303RET6` / `STM32F103RET6_creality` MCU) |
| **USB-to-Serial Chip** | **WCH CH340** (`115200 baud` default; configurable `57600` / `115200` / `250000`) |
| **Stepper Drivers** | **TMC2208 over UART** (live RMS current `M906`, StealthChop/SpreadCycle `M569`, Hybrid Threshold `M913`) |
| **Probes & Sensors** | **CR-Touch** bed probe + **HX711** bed load cell + X/Y endstops + filament runout sensor |
| **Firmware** | Stock Creality Marlin (`V1.0.6+`) and Community **Marlin `V1.1.0C_IA3` / `V1.1.0C_IA4`** (see [firmware/README.md](firmware/README.md)) |

### PC Runtime Requirements (Running the Portable `.exe`)
- **OS:** **Windows 10 / Windows 11 (64-bit, x64)** — pure Win32 API (no Electron, no .NET, no Python).
- **Visual C++ Redistributable:** **NOT required on target PCs!** Compiled statically with `/MT` into one standalone executable.
- **USB Driver Required:** **WCH CH340 USB-Serial Driver** (`https://www.wch-ic.com/downloads/CH341SER_EXE.html`) + a **data-capable USB-C cable**.

---

## 2. Do You Need to Install the Custom Firmware (`ia4fix.bin` — `V1.1.0C_IA4`)?

> **IMPORTANT — CUSTOM FIRMWARE STRONGLY RECOMMENDED (`ia4fix.bin`):**  
> While basic printing, movement, temperatures, 2D views, and live 6×6 `G30` leveling work on stock Creality firmware, **installing the companion community firmware `V1.1.0C_IA4` (`ia4fix.bin` from GitHub Releases) is required to unlock 100% of the features** (see full details in [firmware/README.md](firmware/README.md)).

| Feature | Stock Creality Firmware | Community Firmware `V1.1.0C_IA4` (`ia4fix.bin`) |
|---|---|---|
| Manual jog, temperatures, SD print, live 2D views, live 6×6 bed leveling (`G30`) | ✅ Yes | ✅ Yes |
| **Live HX711 Load Cell Monitor (`M8016`) + Auto Z-Offset saturation safety guard** | ❌ Not available | ✅ **Yes (requires `ia4fix.bin`)** |
| **Real long SD filenames (`M33`) & fast `EMERGENCY_PARSER`** | ⚠️ Varies by version | ✅ **Yes (enabled)** |
| **Improved CR-Touch probing (`EXTRA_PROBING 1`), `JUNCTION_DEVIATION_MM 0.04` & `AutoOffset` fixes** | ❌ No | ✅ **Yes (included)** |
| **Full CNC tuning tabs (TMC2208 `M906/M569/M913`, Input Shaping `M593`, Linear Advance `M900`, Skew `M852`, `M48`)** | ⚠️ Partial | ✅ **100% verified** |

### Quick Flashing Guide (`ia4fix.bin` — C13 Mainboard Only)
> **Display Prerequisite (Rear LCD microSD Slot):**  
> Before flashing `ia4fix.bin`, your LCD screen must already be on **official Creality display firmware `V1.0.6` or newer** (`TJC_SET` folder flashed via the **microSD slot on the back of the display**). If your printer is **already on `1.0.6` or newer**, you can skip updating the screen and go straight to step 3.  
> The official Creality screen firmware (`V1.1.0`, `TJC_SET/tjc.tft`) is included in **Releases** and in [`firmware/TJC_SET_Screen_V1.1.0.zip`](firmware/TJC_SET_Screen_V1.1.0.zip).

1. Confirm your printer is a **Creality Ender-3 V3 SE with C13 mainboard**.
2. **Only if your screen is older than `1.0.6`:** unzip **`TJC_SET_Screen_V1.1.0.zip`** and copy the **`TJC_SET`** folder (containing `tjc.tft`) to the root of a **microSD** card (FAT32, `4096 bytes`). Power off, insert the microSD into the **rear LCD slot**, power on until the update completes, power off, and remove the microSD.
3. Format a standard **SD card** (**≤ 8 GB**) as **FAT32** with **`4096 bytes` allocation unit size**.
4. Copy **`ia4fix.bin`** (from **Releases**) to the root of the SD card.
5. Power **off** the printer, insert the SD card into the **printer's main SD slot (NOT the LCD)**, and power **on**. Wait **15–20 seconds** for the UI to boot.
6. Connect via USB-C, open the **Sensors** tab, and confirm **`Marlin V1.1.0C_IA4`** + live **HX711** readout.

*(Built on top of the `navaismo/Ender-3V3-SE` `V1.1.0C` community edition & `CrealityOfficial/Ender-3V3-SE`.)*

---

## 3. Highlights

- **Bilingual UI (Spanish default / English)** switchable live in Settings (`Tab 1`).
- **Configurable Measurement Units:** **Celsius (°C) / Fahrenheit (°F)** and **mm·cm / Inches (in)** across temperatures, positions, 2D Cartesian axes, Z-Offset, and bed mesh.
- **Live 6×6 Bed Leveling (`G30` + `M421`):**
  - Displays each point live in the **official Creality Ender-3 V3 SE color palette** (Green `≤0.50`, Blue `≤1.00`, Yellow `≤2.00`, Red `>2.00 mm`) with **instant 1-click stop** (zero `echo:busy: processing` hang, preserves previous EEPROM mesh).
  - Click any square on the 6×6 grid to move the nozzle there for paper-test fine tuning using safe clamped step buttons.
  - Automatic **HX711 saturation guard** disables Auto Z-Offset when load cell raw readings saturate (`8388607`).
- **Real-Time Dual 2D Cartesian Print Visualizer:**
  - *Front View (X–Z)* with scalable zoom (`5 / 10 / 15 / 22 cm` or inches) + *Top View (X–Y)* synced to **real physical Z height & XY position**, rendering lower layers in soft ghost gray and the active layer in crisp dark blue.
  - Real long SD filenames (`M33`), high-speed sliding-window `M28` SD upload (`Process`), strict print safety lock, live layer G-code console, ETA + finish clock time, and distinct audio alerts.
- **13-Tab Industrial CNC Settings Popup (Gear Icon above Stop):**
  - **Tabs 1–5 (PC Program, persisted in `%LOCALAPPDATA%\Ender3ControlCenter\config.ini`):** Language/Units/Polling, 4 fully editable Preheat presets & Jog/Service speeds, Native Color Pickers (Mesh, 2D views, UI), Bed dimensions/thresholds/bounds, Live Sensor Diagnostics & Alert settings.
  - **Tabs 6–12 (Live Marlin CNC Firmware via `M503` + RAM Apply + `M500` EEPROM):**
    - `M92` / `M203` / `M201` Kinematics
    - `M204` / `M205` Acceleration & Junction Deviation Planner
    - `M593` Input Shaping X/Y, `M900` Linear Advance, `M200` Volumetric
    - `M906` / `M569` / `M913` TMC2208 UART Driver currents, StealthChop & Hybrid Threshold
    - `M301` / `M304` / `M303` / `M145` Hotend/Bed PID, Autotune & LCD Preheat presets
    - `M851` / `M206` / `M420` / `M852` / `M48` Probe offsets, Fade Height, CNC Skew & CR-Touch Repeatability test
    - `M211` / `M302` / `M412` / `M413` / `M603` / `M85` / `M113` / `M500–M503` Safety, Filament & EEPROM
  - **Tab 13:** About, GitHub Community Credits & Freeware License.

---

## 4. Building From Source (VS Code, Visual Studio, CMake, or MinGW-w64)

Anyone can clone and compile the exact standalone binary in seconds:

### Prerequisites
1. **Git for Windows:** `https://git-scm.com/download/win`
2. **Visual Studio Code:** `https://code.visualstudio.com/` (optional, recommended)
3. **C++17 Windows Compiler (pick one):**
   - **Recommended:** Free **Build Tools for Visual Studio** (or Visual Studio Community 2022 / 2026) with the **`Desktop development with C++`** workload (`MSVC x64` + `Windows SDK`).
   - **Alternative:** **MinGW-w64** (`g++` + `windres` in `PATH`).

### Build Commands
- **In Visual Studio Code:** Open the cloned folder and press **`Ctrl + Shift + B`** (runs `build.bat` via `.vscode/tasks.json`), or press **`F5`** to build & launch.
- **1-Click Script (CMD / PowerShell):**
  ```powershell
  .\build.bat
  ```
- **CMake:**
  ```powershell
  cmake -B build -DCMAKE_BUILD_TYPE=Release
  cmake --build build --config Release
  ```
Output binary: `build\Ender3_Control_Center.exe`.

---

## 5. License

**Camilabs.io Community Non-Commercial Freeware License** — Free to use, build, study, and share. **Selling or monetizing this software is strictly prohibited.** See [LICENSE](LICENSE).
