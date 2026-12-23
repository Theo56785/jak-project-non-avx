# Agent Development Guide (Non-AVX / Legacy SSE4.2 Fork)

A file for [guiding AI coding agents](https://agents.md).

## Project Overview

This repository (`Theo56785/jak-project-non-avx`) is an unofficial community fork of [OpenGOAL](https://github.com) adapted to run natively on **x86-64 CPUs without AVX/AVX2 support** (minimum target: **SSE4.2**).

The upstream project's goal is to port the original trilogy (Jak 1 -> Jak 3) to PC. Over 98% of the games were written in GOAL, a custom LISP language developed by Naughty Dog. Our strategy is:
- decompile the original game code into human-readable GOAL code
- develop our own compiler for GOAL and recompile the game code for x86-64 (using legacy 2-operand SSE4.2 encodings instead of VEX/AVX)
- create a tool to extract game assets into formats that can be easily viewed or modified
- create tools to repack game assets into a format that our port uses.

Our objectives are:
- make the port a "native application" on x86-64 without requiring AVX/AVX2 hardware, preventing `0xc000001d` (`Illegal Instruction`) crashes on pre-2011 and budget CPUs (e.g., 1st-gen Intel Core i5-650, Xeon 5500/5600, Celeron/Pentium, AMD Phenom/FX).
- Our GOAL compiler's performance should be around the same as unoptimized C.
- try to match things from the original game and development as possible, including live modification of code while the game is running.
- support modifications without breaking compatibility with Non-AVX CPUs.

At the moment this fork targets **x86_64 (SSE4.2 minimum)** on Windows (Clang + Ninja).

### Non-AVX Technical Constraints (Critical for AI Agents)

When modifying C++ code, CMake files, or the GOAL compiler emitter in this fork, **NEVER reintroduce AVX/AVX2 or VEX-encoded instructions**:
- **Compiler Flags:** Always target `-msse4.2` (never `-mavx`, `-mavx2`, or `-march=native` on AVX hosts).
- **Runtime CPU Detection:** Keep AVX/AVX2 runtime flags disabled in `common/util/os.cpp` unless explicitly testing legacy SSE4.2 paths.
- **C++ SIMD Intrinsics:** Use SSE/SSE2/SSE4.1/SSE4.2 intrinsics (`<smmintrin.h>`, `<nmmintrin.h>`) instead of `<immintrin.h>` 256-bit AVX2 helpers (such as in `SkyBlendCPU.cpp`).
- **GOAL x86-64 Emitter (`goalc/emitter/IGenX86.cpp` & `Instruction.h`):** Never emit `VEX3` / `VexPrefix` (`0xC4`/`0xC5`) instructions. All vector/scalar float and integer SIMD instructions must use legacy 2-operand SSE encodings (`0x0F`, `0x66 0x0F`, `0xF2 0x0F`, `0xF3 0x0F`) via `make_sse_3op` or `SubInstr`, preserving 16-byte stack alignment safety (`movups` + scratch XMM when `dst == src2` on non-commutative ops).

### Project Structure

There are four main components to the project:

1. `goalc` - the GOAL compiler for x86-64 (legacy SSE4.2 emitter)
2. `decompiler` - the decompiler and ISO asset extractor
3. `goal_src/` - the folder containing all OpenGOAL / GOOS code
4. `game` - the runtime written in C++

## Commands

### Windows Non-AVX Build (Clang + Ninja)

```cmd
call "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat"
set "PATH=C:\Program Files\LLVM\bin;%PATH%"
cmake --preset windows-clang-release
cmake --build out/build/Release --target goalc gk extractor -- -j 2
```

### Taskfile Commands (Cross-Platform)

- `task gen-cmake-[release|debug]` - Generates CMake
- `task build-[release|debug]` - Builds the Project
- `task set-game-[jak1|jak2|jak3]` - Persists the game you are operating on
- `task extract` - Runs the decompiler on the game files to extract the required assets
- `task repl` - Opens the goalc compiler
- `task run-game` - Runs the game, has to be started via the REPL
- `task boot-game` - Runs the game and boots it without the REPL
- `task format` - Formats the project's code
- `task fix-translations` - Checks the translation files for errors / attempts to fix them.

## Contributing, Issue and PR Guidelines

- **Do NOT open issues or Pull Requests on the upstream `open-goal/jak-project` repository** for changes specific to this Non-AVX fork.
- Always disclose the usage of AI in any communication (commits, PRs, comments, issues, etc.) by adding `(AI-assisted)` to messages.
- Never create an automated issue or PR without human review and testing on real Non-AVX hardware.
