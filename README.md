<p align="center">
  <img width="500" height="100%" src="./docs/img/logo-text-colored-new.png">
</p>

# OpenGOAL — Non-AVX / Legacy SSE4.2 Edition

# About This Fork (Non-AVX / SSE4.2 Support)

> [!IMPORTANT]
> **This is an unofficial community fork of [open-goal/jak-project](https://github.com/open-goal/jak-project)** designed to run on **older x86-64 CPUs that do not support AVX/AVX2** (minimum requirement: **SSE4.2**).
>
> For the graphical installer and automatic version downloader without the AVX CPU lock, check out the companion launcher repository: **[Theo56785/launcher-non-avx](https://github.com)**.
>
> **Please do NOT open bug reports or support requests for this fork in the official OpenGOAL Discord or upstream GitHub repository.** If you encounter issues specific to this Non-AVX build, please report them in this repository's [Issues](https://github.com/Theo56785/jak-project-non-avx/issues) tab.

## What Changed in This Fork?

Upstream OpenGOAL requires AVX instructions in both the C++ runtime/compiler binaries and the x86-64 machine code emitted by `goalc` (the GOAL compiler), causing immediate `0xc000001d` (`Illegal Instruction`) crashes on pre-2011 and budget x86-64 processors.

This fork removes all AVX/VEX dependencies across the entire stack:

- **Compiler & Runtime Build Flags:** Replaced `-mavx` / `-mavx2` flags with `-msse4.2` across CMake configurations and disabled AVX/AVX2 runtime CPU dispatch.
- **C++ SIMD Paths:** Replaced AVX2 intrinsics in the software sky renderer (`SkyBlendCPU`) with SSE4.2 equivalents.
- **GOAL x86-64 Code Emitter (`goalc`):** Rewrote ~70 VEX-encoded 3-operand instructions (`C4`/`C5` prefixes) into legacy 2-operand SSE instructions (`0F`/`66 0F`/`F2 0F`/`F3 0F`), handling non-commutative operands, RIP-relative addressing, and stack alignment safely.
- **Companion Launcher:** Available at **[launcher-non-avx](https://github.com)** with the AVX CPU check removed and release fetching pointed to this repository.
- **Verified Hardware:** Tested and verified running natively on an **Intel Core i5-650 (Clarkdale, 2010 — SSE4.2, no AVX)** + **AMD Radeon RX 550** on Windows 11.

## Supported CPUs

Any x86-64 processor with **SSE4.2** support, including:

- Intel Core i3 / i5 / i7 1st Generation (*Nehalem* / *Clarkdale* / *Lynnfield* / *Arrandale*, e.g., i5-650, i7-860, i7-920)
- Intel Xeon 5500 / 5600 series (*Westmere*, e.g., X5650, X5675)
- Intel Pentium / Celeron processors without AVX (*Sandy Bridge* through *Comet Lake* Celeron/Pentium lines)
- AMD Phenom II / Athlon II / FX (*Bulldozer*/*Piledriver* without full AVX2)

---

# Please Read First

> [!WARNING]
> **Do not use this decompilation project without the use of your own legally purchased copy of the game.** OpenGOAL does not include any assets from the original games, so you must provide your own legitimately obtained PS2 copy of the game. OpenGOAL supports every retail PAL, NTSC, and NTSC-J build, including Greatest Hits copies. Please note that does NOT include any of the later releases (PS3/PS4/PS5).

For general setup guides and upstream documentation, you can refer to the official OpenGOAL resources:

- Official Setup Video Guide: https://youtu.be
- Official Documentation & FAQ: https://opengoal.dev

## Transparency Note

To accelerate the refactoring of ~70 x86-64 VEX/AVX emitter functions into legacy 2-operand SSE encodings (which would otherwise take weeks or months manually), AI-assisted engineering tools were used alongside manual assembly debugging, unit verification, and real-hardware testing.

---

# Quick Start (End Users)

1. **Recommended:** Download the Non-AVX Launcher from **[Theo56785/launcher-non-avx](https://github.com)**, or grab the standalone engine binaries (`gk.exe`, `goalc.exe`, `extractor.exe`, and required DLLs) directly from the [Releases](https://github.com/Theo56785/jak-project-non-avx/releases) page.
2. If running standalone from the command line, extract and compile your legally obtained PS2 ISO:
   ```cmd
   extractor.exe -f "path\(\to\your\game.\)iso" -g jak3 -e -d -c
   ```
   *(Replace `jak3` with `jak1` or `jak2` depending on your ISO.)*
3. Launch the game:
   ```cmd
   gk.exe -g jak3
   ```

---

# Project Description

The project's goal is to port the original trilogy (Jak 1 -> Jak 3) to PC. Over 98% of the games were written in GOAL, a custom LISP language developed by Naughty Dog. The strategy is:

- decompile the original game code into human-readable GOAL code
- develop a custom compiler for GOAL and recompile the game code for x86-64
- create a tool to extract game assets into formats that can be easily viewed or modified
- create tools to repack game assets into a format that the port uses.

## Current Status

- **Jak 1:** Complete and playable on Non-AVX (SSE4.2) CPUs.
- **Jak 2:** Playable on Non-AVX (SSE4.2) CPUs (matches upstream beta status).
- **Jak 3:** Verified booting and running on Non-AVX (SSE4.2) CPUs (matches upstream progress).

## Methodology

To assist with decompiling, OpenGOAL includes a decompiler that processes GOAL code and unpacks game assets. Function types and casts are specified until decompilation succeeds, cleaned up, and saved in `goal_src/`.

---

# Setting up a Development Environment

## Building from Source (Windows / Clang + Ninja)

To build this Non-AVX fork from source on Windows without AVX support:

1. Install **Visual Studio 2022 Build Tools** (Desktop development with C++), **LLVM/Clang**, and **CMake**.
2. Configure with the `windows-clang-release` preset (already configured for `-msse4.2` in this fork):
   ```cmd
   call "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat"
   set "PATH=C:\Program Files\LLVM\bin;%PATH%"
   cmake --preset windows-clang-release
   cmake --build out/build/Release --target goalc gk extractor -- -j 2
   ```

## Building and Running the Game

1. **Extract & Compile Assets:**
   ```cmd
   out\build\Release\bin\extractor.exe -f "path\(\to\game.\)iso" -g jak1 -e -d -c
   ```
2. **Run the Game:**
   ```cmd
   out\build\Release\bin\gk.exe -g jak1 -v
   ```

---

# Technical Project Overview

For more detail about the various components of the upstream project, see [docs/project-overview.md](/docs/project-overview.md).
