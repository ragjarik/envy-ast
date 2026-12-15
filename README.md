<div align="center">

<picture>
  <source media="(prefers-color-scheme: dark)" srcset=".github/media/hero-dark.png">
  <img alt="envy-ast — 375 guidelines. One exit code. No network. A static analyser for MISRA C:2025 and MISRA C++:2023; beside it, its viewer on Lua 5.4.8: 33 translation units, 11 168 findings, 0 parse failures." src=".github/media/hero-light.png" width="100%">
</picture>

<br>

[![License: Apache-2.0](https://img.shields.io/badge/license-Apache--2.0-3e434e?style=flat-square)](LICENSE)
[![Platform: Windows x64 and Linux x86-64](https://img.shields.io/badge/platform-Windows%20x64%20%C2%B7%20Linux%20x86--64-3e434e?style=flat-square)](#which-code-it-reads)
[![Release 1.1.0](https://img.shields.io/github/v/release/ragjarik/envy-ast?style=flat-square&color=3e434e&label=release)](https://github.com/ragjarik/envy-ast/releases/latest)
[![C++23](https://img.shields.io/badge/C%2B%2B-23-3e434e?style=flat-square)](#building-from-source)
[![Clang 22.1.8](https://img.shields.io/badge/Clang%2FLLVM-22.1.8-3e434e?style=flat-square)](#what-it-checks)
[![MISRA C:2025: 202 of 223 guidelines detected](https://img.shields.io/badge/MISRA%20C%3A2025-202%20of%20223-caa864?style=flat-square)](#what-it-checks)
[![MISRA C++:2023: 173 of 179 guidelines detected](https://img.shields.io/badge/MISRA%20C%2B%2B%3A2023-173%20of%20179-8fb6da?style=flat-square)](#what-it-checks)

[Quick start](#quick-start) ·
[What it checks](#what-it-checks) ·
[Plans and deviations](#plans) ·
[In a pipeline](#in-a-pipeline) ·
[Speed](#speed) ·
[Benchmarks](#benchmarks) ·
[The viewer](#the-viewer) ·
[Evidence](#evidence) ·
[Build](#building-from-source)

</div>

<br>

<picture>
  <source media="(prefers-color-scheme: dark)" srcset=".github/media/stats-dark.png">
  <img alt="375 of the 402 guidelines in the two standards have a detector. 26 of 27 Mandatory guidelines are detected. 1 315 translation units of musl libc in 5.2 seconds on twelve threads. 1 340 rule-corpus cases in the suite, all green." src=".github/media/stats-light.png" width="100%">
</picture>

<br><br>

<a id="quick-start"></a>
<img src=".github/media/label-quick-start.png" height="24" alt="Quick start">

## Three commands from a build to a verdict.

envy-ast reads a **compilation database**, because C and C++ mean what their flags say they mean. Scanning a folder for `.c` files is not analysing a program.

**00 · Unpack a release** — one archive per system on the [Releases](https://github.com/ragjarik/envy-ast/releases/latest) page, each with its SHA-256. Nothing is installed or registered, and nothing is downloaded at run time: the analyser, the viewer, the catalogs, the plans and Clang's resource headers all sit in the one folder.

<table>
<tr>
<td width="50%" valign="top">

**Linux x86-64** — glibc 2.38+ for the analyser (Ubuntu 24.04, Debian 13), 2.43+ for the viewer

```bash
V=1.1.0; P=envy-ast-$V-linux-x64
curl -fsSLO https://github.com/ragjarik/envy-ast/releases/download/v$V/$P.tar.gz
curl -fsSLO https://github.com/ragjarik/envy-ast/releases/download/v$V/$P.tar.gz.sha256
sha256sum -c $P.tar.gz.sha256 && tar -xzf $P.tar.gz
export PATH="$PWD/$P:$PATH"
```

</td>
<td width="50%" valign="top">

**Windows x64**

```powershell
$V = '1.1.0'; $P = "envy-ast-$V-windows-x64"
$U = "https://github.com/ragjarik/envy-ast/releases/download/v$V/$P.zip"
Invoke-WebRequest $U -OutFile "$P.zip"
$sum = (Invoke-RestMethod "$U.sha256").Split(' ')[0]
if ((Get-FileHash "$P.zip").Hash -ne $sum) { throw 'checksum' }
Expand-Archive "$P.zip" -DestinationPath $P
$env:PATH = "$PWD\$P;$env:PATH"
```

</td>
</tr>
</table>

**01 · Get the compile commands** — from CMake with a Ninja or Makefile generator, from Bear or any other tool that writes `compile_commands.json`, or from an MSBuild project or solution, property sheets included.

```shell
cmake -S . -B build -G Ninja -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
envy-ast import app.sln --out=build/compile_commands.json
```

**02 · Analyse, and write the reports** — one command, because a tool whose exit code is a verdict cannot gate its output on that verdict. The reports are on disk before the build is failed.

```shell
envy-ast analyse --compile-db=build/compile_commands.json --format=sarif,html --out=reports
```

**03 · Read the SARIF, or just the exit code** — every finding has a rule, the level its category maps to, a message in envy-ast's own words, and a file, line and column.

```shell
jq '.runs[0].results | length' reports/envy-ast.sarif     # 11168 on Lua 5.4.8
```

What a run says at the end — here on Lua 5.4.8, 33 translation units:

```text
Analysed 33 translation unit(s); 11168 violation(s); 0 parse failure(s).
Compliance: 0 Mandatory, 6902 Required, 4266 Advisory.
This run does not satisfy the plan: 6902 finding(s) must be fixed or covered by an approved deviation.
Wrote sarif report to reports\envy-ast.sarif
Wrote html report to reports\envy-ast.html
```

No build set up yet? Name the sources directly — `envy-ast analyse src -r --std=c11 -I include` — but a guessed file list is a different program from the one that is built, so the whole-program guidelines are least reliable that way. `envy-ast help` and `envy-ast <command> --help` describe every command and flag.

<br>

<a id="what-it-checks"></a>
<img src=".github/media/label-what-it-checks.png" height="24" alt="What it checks">

## Two standards, one run, and a unit is only ever judged by its own.

A translation unit's language is decided the way the build decides it — a `-x` flag where the build states one, otherwise the driver's own table. The other standard's rules are not merely quiet on it: they cannot reach it. A command line that contradicts itself about its language is refused rather than analysed, because a clean bill of health that no MISRA C rule ever read is worse than no answer at all.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset=".github/media/standards-dark.png">
  <img alt="MISRA C:2025, R001 to R212: 202 of the 212 catalogued guidelines detected; of the ten without a detector, eight are declined on purpose and two are unreachable on this toolchain. MISRA C++:2023, R300 to R478: 173 of 179 detected, all five Mandatory guidelines among them; the six without a detector are declined on purpose." src=".github/media/standards-light.png" width="100%">
</picture>

**The catalog is not the whole of MISRA C:2025.** The standard publishes 223 guidelines, 22 directives and 201 rules. The catalog holds every rule and 11 of the directives, so 202 of 212 is a share of the catalog; of the whole standard, 202 of 223 have a detector. The other 11 are directives the catalog does not hold at all, Dir 1.1, 3.1, 4.1, 4.2, 4.7, 4.11, 4.13, 4.14, 4.15, 5.1 and 5.2: process or documentation directives that no source file can answer, or ones that need whole-program value, taint or concurrency analysis, which envy-ast does not perform. A project answers those by its own process, and `envy-ast rules --help` and the evidence report both say so. MISRA C++:2023 publishes 179 guidelines, all of them catalogued.

**26 of the 27 Mandatory guidelines are detected** — the category a project may never deviate from. The 27th, MISRA C:2025 Rule 21.22, is about `<tgmath.h>`. That header does not compile against the MSVC runtime, and where it does, as with glibc on Linux, the rule has no detector yet; Rule 21.11 bans the header outright and is reported on both systems, so a conforming project never reaches it.

The declined guidelines ask for a judgement the source does not record — telling commented-out code from prose, or where start-up ends — or would only repeat what other guidelines already report. Each has its reason in [`undetected_reasons.inc`](Development/cli/Source/catalog/undetected_reasons.inc), and `envy-ast rules` lists exactly what an installation detects.

### Six places a guideline can be seen from

Choosing where a detector goes is a question of which layer can see the construct at all — some of them stop existing before a syntax tree does.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset=".github/media/layers-dark.png">
  <img alt="01 Syntax tree: one traversal per unit, where most rules live and the essential type model is applied. 02 Whole program: declarations and uses merged across files. 03 Preprocessor: directives, includes and macro expansions. 04 Tokens: a directive re-lexed exactly as written. 05 Comments: answered here or nowhere. 06 Diagnostics: constructs the language rejects, matched one stable diagnostic at a time." src=".github/media/layers-light.png" width="100%">
</picture>

**Built on a real front end.** envy-ast is not a pattern matcher over text: it parses with Clang/LLVM 22.1.8, linked in statically, so it sees what the compiler sees — the essential type of a bit-field, a macro that expands to nothing, a declaration whose linkage decides whether two files are talking about the same entity. A unit that faults is named, skipped and reported as a defect in the analyser rather than in your code; it never takes the run with it.

<br>

<a id="plans"></a>
<img src=".github/media/label-plans.png" height="24" alt="Under a plan">

## A plan is not a mute button.

There is no `--rules` flag, no ignore file and no suppression comment, and that is a design decision: a tool whose exit code is a compliance verdict must not offer a way to make the verdict true by deleting the evidence. It offers the standard's own two instruments instead.

<table>
<tr>
<td width="50%" valign="top">

**Deviate** — for a Required guideline

One finding, anchored to a file and a line, with a written rationale. Until somebody is named as approving it, the record is a proposal: the finding still counts and still fails the build.

</td>
<td width="50%" valign="top">

**Disapply** — only for an Advisory one

The guideline, everywhere, written into the project's plan. The standard permits that for an Advisory guideline and for nothing else, and the plan says why.

</td>
</tr>
</table>

<picture>
  <source media="(prefers-color-scheme: dark)" srcset=".github/media/plan-dark.png">
  <img alt="The plan editor on Lua 5.4.8: MISRA C:2025 Dir 4.6, Advisory, previewed as Disapplied. The run on screen would go from 4 266 Advisory findings to 2 256; Required stays at 6 902 and the exit code at 1." src=".github/media/plan-light.png" width="100%">
</picture>

<sub>The plan editor offers only the moves the standard permits, and shows what each would do to the run on screen before anything is written. Here Dir 4.6 is previewed as Disapplied: 4 266 Advisory findings become 2 256, and the exit code stays 1 because Required still dominates.</sub>

A plan lives in the project as `envy-ast-profile.json` and is committed with it. Raising a guideline is always allowed; any move the standard does not permit is refused **before a single source file is read**, with exit code 2. Three plans ship — `strict`, `embedded` and `desktop` — and a project's own can extend one:

```json
{
  "name": "board-firmware",
  "extends": "embedded",
  "standard": "MISRA C:2025",
  "recategorize": [
    { "guideline": "Rule 17.8", "to": "Required",
      "rationale": "Parameters are read-only here: a modified one has hidden a defect before." }
  ],
  "deviations": [
    { "guideline": "Rule 11.3",
      "anchor": { "file": "src/flash.c", "line": 88 },
      "rationale": "Flash is programmed a word at a time, through a word pointer to the buffer.",
      "precautions": "The buffer is word-aligned by the linker script, checked at start-up.",
      "approved": { "by": "J. Smith", "date": "28-11-2026" } }
  ]
}
```

Per-finding records can also live in a file of their own, passed with `--deviations=<path>`, so the negotiated plan stays short and reviewable while the records change beside it.

<br>

<a id="in-a-pipeline"></a>
<img src=".github/media/label-pipeline.png" height="24" alt="In a pipeline">

## A command-line tool first. The window came later, and computes nothing.

Every capability is reachable from the command line, because the command line is where a compliance gate actually runs. SARIF is the contract — it is what an auditor's toolchain already consumes — and its shape is a stable public interface.

| Exit code | Meaning |
|:-:|---|
| `0` | Ran, and the run satisfies the plan |
| `1` | Ran, and it does not: a Mandatory finding, or a Required one no approved deviation covers |
| `2` | Usage error — including a plan the standard does not permit, refused before any source is read |
| `3` | The run did not complete |

"Found problems" and "the tool broke" are different outcomes, and they are never collapsed. A run with thousands of Advisory findings and nothing else exits `0`, and that is correct.

<table>
<tr>
<td width="50%" valign="top">

**GitHub Actions, Windows runner**

```yaml
- uses: ragjarik/envy-ast@v1
  with:
    version: 1.1.0
    compile-db: build/compile_commands.json
    format: sarif,metrics
    out: reports
    args: --jobs=4

- uses: actions/upload-artifact@v4
  if: always()
  with:
    name: envy-ast-sarif
    path: reports/envy-ast.sarif
```

The Action runs on a Windows runner such as `windows-latest`. It downloads the selected release, verifies its SHA-256, and returns the analyser's own exit code. `version` selects the `v<version>` release; `args` accepts any additional `analyse` flags. The `report-dir` and `exit-code` outputs are available to later steps.

</td>
<td width="50%" valign="top">

**GitLab CI, or any Linux container**

```yaml
compliance:
  image: ubuntu:24.04   # or your build image: glibc 2.38+
  variables:
    P: envy-ast-1.1.0-linux-x64
    U: https://github.com/ragjarik/envy-ast/releases/download/v1.1.0
  script:
    - apt-get update -qq && apt-get install -y -qq curl ca-certificates
    - curl -fsSL -O $U/$P.tar.gz -O $U/$P.tar.gz.sha256
    - sha256sum -c $P.tar.gz.sha256 && tar -xzf $P.tar.gz
    - >
      $P/envy-ast analyse
      --compile-db=compile_commands.json
      --format=sarif --out=reports
  artifacts:
    when: always
    paths: [ reports/envy-ast.sarif ]
```

The same `curl`, `sha256sum` and `analyse` lines work as a `run:` step on a GitHub `ubuntu-latest` runner, in Jenkins, or in a dev container.

</td>
</tr>
</table>

The analyser needs no service, daemon, licence server or network call; the only download is the release archive itself, and a job that caches the unpacked folder or bakes it into its image needs none at all. Add `--incremental` on a branch build to reuse every unit whose source, headers, command, catalog and plan are unchanged, and `--jobs=<n>` to take less of a shared runner.

<br>

<a id="speed"></a>
<img src=".github/media/label-speed.png" height="24" alt="Measured">

## Speed, measured rather than claimed.

Each project on its own compilation database, the public Windows build, one machine with six cores and twelve threads, the median of three runs. Lines are counted by envy-ast's own metrics, headers included.

| Project | Units | Files | Lines | Findings | Time |
|---|--:|--:|--:|--:|--:|
| Lua 5.4.8 | 33 | 55 | 28 283 | 11 168 | 0.98 s |
| SQLite 3.53.3 | 2 | 3 | 321 335 | 67 778 | 2.97 s |
| musl libc 1.2.5 | 1 315 | 1 512 | 74 529 | 56 182 | 5.23 s |
| Dear ImGui 1.92.8 | 5 | 10 | 67 517 | 33 674 | 1.74 s |
| spdlog 1.15.1 | 7 | 59 | 16 281 | 2 719 | 2.31 s |

Every unit of all five parsed. Cost tracks translation units and header re-parsing, not line count: SQLite's 321 335 lines in two units take less time than musl's 74 529 in 1 315.

A second run with `--incremental` caches the whole-program facts as well as the findings, so the result is identical to a fresh run: **3.2× faster on Lua, 10.1× on spdlog**, and 1.4× on musl, where the whole-program phase over 1 315 units dominates.

The Linux package keeps the same pace on a different machine, an 8-core Ryzen 7 7730U laptop at twelve jobs: the FreeRTOS kernel in 0.10 s, musl in 5.93 s, with a peak of 1.2 GiB of memory on musl — the number to size a CI container by.

<br>

<a id="benchmarks"></a>
<img src=".github/media/label-benchmarks.png" height="24" alt="Scored">

## Scored against an answer key, not only timed.

Speed is easy to measure; being right is not, because most code has no list of its own violations. FreeRTOS has one: its kernel claims MISRA C:2012 conformance checked with Coverity, and marks every violation it accepts with a comment on the line before the statement. On a Cortex-M4F build, 53 of those marks are on compiled code — 33 real violations and 20 on code that is compliant after all. envy-ast 1.1.0 and the open-source Cppcheck 2.22.0 with its MISRA addon read the same compile commands.

| | envy-ast 1.1.0 | Cppcheck 2.22.0 + misra.py |
|---|--:|--:|
| FreeRTOS: real violations found at the statement, of 33 | **32** | 23 |
| FreeRTOS: compliant marks reported anyway, of 20 | **0** | 2 |
| FreeRTOS: findings beyond the marks that are real on reading | **12 of 12** | 27 of 216 |
| Time, FreeRTOS kernel | 0.11 s | 4.02 s |
| Time, musl libc, 1 315 units | 4.93 s | 88.00 s |
| Time, SQLite 3.53.3 | 2.93 s | no report in 17 min |
| Units not analysed, or analyser errors | none | 20 in musl |
| Findings that differ between the Windows and Linux builds | **0 of 126 299** | not measured |

The one real violation envy-ast misses, Rule 14.3 at `tasks.c:3599`, depends on configuration values, where the guideline is undecidable. Every finding no mark explains was read against the MISRA text and given a verdict with its reason.

What it does not show is written down beside it: only FreeRTOS has an answer key, Cppcheck's addon checks MISRA C:2012 where envy-ast checks C:2025, no commercial tool was run, and the author of envy-ast ran it. Every input is public, so all of it can be repeated.

- [`envy-ast-four-codebases-benchmark.pdf`](Benchmark/envy-ast-four-codebases-benchmark.pdf) — 1.1.0 on FreeRTOS, SQLite, musl and spdlog, on Windows and on Linux
- [`envy-ast-freertos-benchmark.pdf`](Benchmark/envy-ast-freertos-benchmark.pdf) — the FreeRTOS method in full, every mark and every verdict

<br>

<a id="the-viewer"></a>
<img src=".github/media/label-viewer.png" height="24" alt="The viewer">

## It starts where a project does: drop one in.

`envy-ast-ui` (`envy-ast-ui.exe` on Windows) is a native window over the command line, and computes nothing itself: it runs the `envy-ast` beside it as a separate process and reads back the reports it wrote. Drop a folder, a `.sln`, a `.vcxproj` or a `compile_commands.json` on it, choose a plan, and read the findings by file, rule or text. It is the same window on both systems — GLFW and Vulkan — running under X11 or XWayland on Linux.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset=".github/media/project-dark.png">
  <img alt="The project page on Lua 5.4.8: the project tree with findings per file, the metrics of the whole project, the counts by category — 0 Mandatory, 6 902 Required, 4 266 Advisory — and the findings with their guideline, message and location." src=".github/media/project-light.png" width="100%">
</picture>

A finding opens in full — the guideline's requirement in envy-ast's own words, the analyser's message, the source around it — with the one instrument its category admits: **Deviate** for a Required guideline, **Disapply** for an Advisory one, nothing at all for a Mandatory one.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset=".github/media/detail-dark.png">
  <img alt="One finding in full: MISRA C:2025 Rule 15.6, Required, at lapi.c line 65 — what the guideline requires, what the analyser reported, the source extract with the line marked, and the Deviate action." src=".github/media/detail-light.png" width="100%">
</picture>

**Ctrl** with the mouse wheel zooms the whole window, from 80 % to as far as the screen holds the smallest page (**Ctrl+=**, **Ctrl+−** and **Ctrl+0** do the same from the keyboard). Zoomed in, the page folds up rather than cutting text: the tree gives way while a finding is read, and the guideline reference moves from each row to its hover. The half-circle in the caption switches between the dark and the light theme.

<br>

<a id="evidence"></a>
<img src=".github/media/label-evidence.png" height="24" alt="Evidence">

## The tool produces the evidence. A person signs for it.

`envy-ast analyse --format=sarif,evidence,pdf` writes `envy-ast-evidence.json` and `envy-ast-evidence.pdf`: what was analysed and by what, the verdict, every guideline's status, the plan and its records, and a sign-off page. The PDF is PDF/A-2b, written by envy-ast's own writer with embedded fonts. Every figure in it is checked against one computed another way, and a run where they disagree writes no document at all.

<p align="center">
  <img alt="The first two pages of the evidence report for Lua 5.4.8: identification, the verdict — does not satisfy the published categories, 6 902 findings to fix or cover — Statement 1 with the findings by category, Statement 2 on deviation records, Statement 3 with the status of all 212 catalogued guidelines, and the sign-off." src=".github/media/evidence.png" width="100%">
</p>

The document records the evidence; a compliance claim is still made by the project, for the project, on its own process. envy-ast certifies nothing.

<br>

<a id="which-code-it-reads"></a>
<img src=".github/media/label-targets.png" height="24" alt="Which code it reads">

## The machine it runs on and the machine your code is for are different questions.

The front end is Clang, a cross-compiler: firmware for a Cortex-M, Linux x86-64 and Windows code are all read from the same executable. The target is stated per unit by the compilation database — with `--target=`, or by the compiler's own name, as `arm-none-eabi-gcc` states `arm-none-eabi` — or once with `--target=`, and never guessed; a unit whose command line contradicts itself, such as an option its target does not have, is refused rather than analysed.

The release packages are **Windows x64** and **Linux x86-64**. The Linux package is built on Ubuntu 26.04 with the C++ runtime linked in, so it asks only for glibc: 2.38 or later for the analyser (Ubuntu 24.04, Debian 13), 2.43 or later for the viewer (Ubuntu 26.04). On an older system, build the viewer from source, tried on Ubuntu 24.04. The platform code is confined to one file per system in each component, and the viewer's graphics stack — GLFW and Vulkan — is the same on both.

**The host does not change the verdict.** Given the same compile commands and the same target, the Windows and Linux packages report the same findings, compared by guideline, file, line, column and message: 0 of 126 299 differ across FreeRTOS, SQLite, musl and spdlog in the [four-codebase benchmark](Benchmark/envy-ast-four-codebases-benchmark.pdf). A database that names no target is read as a program for the host, and that is a different program: `long` changes width, `_WIN32` branches come and go, another C++ library is instantiated. State `--target=` when the two systems must agree.

<br>

<a id="building-from-source"></a>
<img src=".github/media/label-build.png" height="24" alt="From source">

## Building from source

Each system has one script that builds the analyser, runs its rule corpus and builds the viewer: `build_win.bat` on Windows, `build_linux.sh` on Linux. Both take `cli`, `gui` or `clean` to do one part, `Release` instead of the default `RelWithDebInfo`, and `notest` to skip the corpus.

On Windows you need:

- Visual Studio 2022 with the C++ workload, and CMake 3.28 or later. With no CMake on `PATH`, the script uses the one Visual Studio installs.
- The prebuilt **Clang/LLVM 22.1.8** for Windows (`clang+llvm-22.1.8-x86_64-pc-windows-msvc`, from the LLVM project's GitHub releases), unpacked to `Development/third_party/clang/`. It is linked statically and is not committed: it is several gigabytes.

```bat
build_win.bat
```

On Linux you need:

- GCC 13 or later, and CMake 3.28 or later. Ubuntu 22.04's GCC 12 is too old: its standard library lacks C++23 parts the sources use.
- For the viewer, the X11 development headers (`libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev`). GLFW is built for X11 alone, so under Wayland the viewer runs through XWayland.
- The prebuilt **Clang/LLVM 22.1.8** for Linux (`LLVM-22.1.8-Linux-X64`, about 1.9 GB), unpacked to `Development/third_party/clang/`.

To run, the viewer also wants a Vulkan driver, the DejaVu fonts, and `zenity` or `kdialog` for its folder dialog. On Ubuntu 24.04 the script installs the packages and fetches Clang/LLVM itself:

```bash
./build_linux.sh deps     # apt-get install, through sudo
./build_linux.sh llvm     # download and unpack Clang/LLVM 22.1.8
./build_linux.sh
```

On both systems every other dependency is committed as `Release/third_party.zip`, and the first configure unpacks it into `Development/third_party/`. The executables are written to `Development/cli/build/<system>/` and `Development/gui/build/<system>/`.

What the Windows script runs, for building by hand. On Linux the script uses the `out-linux` trees instead, so that one checkout can be built from both sides of WSL, and passes `-DCMAKE_BUILD_TYPE` to each configure:

```powershell
# The analyser and its rule corpus
cmake -S Development/cli -B Development/cli/out
cmake --build Development/cli/out --config RelWithDebInfo
ctest --test-dir Development/cli/out -C RelWithDebInfo

# The viewer: a second CMake tree, which links nothing of the analyser
cmake -S Development/gui -B Development/gui/out
cmake --build Development/gui/out --config RelWithDebInfo
```

Build `RelWithDebInfo` or `Release`, never `Debug`: the configure refuses it, because on Windows the prebuilt Clang libraries use the release static C runtime (`/MT`) and a Debug build cannot link against them. The test suite is the rule corpus — 1 340 cases, each a C or C++ file marking the findings it expects on the lines they belong to, and it runs green on both systems.

### Packaging a release

The product version comes from `Development/cli/CMakeLists.txt`. Each system packages its own build. With the prerequisites above installed, run on Windows:

```powershell
powershell -ExecutionPolicy Bypass -File Release/Build-WindowsRelease.ps1
```

and on Linux:

```bash
Release/build_linux_release.sh
```

Each script builds both executables in `Release`, runs the full corpus, verifies the CLI's reported version, and assembles both programs, the rule catalogs, profiles, PDF fonts, Clang resource headers, licences and notices. The Linux script also refuses a build from a modified tree and prints the newest glibc version each executable needs. They write these files under `Release/windows/` and `Release/linux/`:

```text
envy-ast-1.1.0-windows-x64.zip
envy-ast-1.1.0-windows-x64.zip.sha256
envy-ast-1.1.0-linux-x64.tar.gz
envy-ast-1.1.0-linux-x64.tar.gz.sha256
```

Before tagging, set `version` and `date-released` in [CITATION.cff](CITATION.cff) to match: Zenodo archives each published GitHub Release with that metadata. Publish all four as assets of the GitHub Release tagged `v1.1.0`. The consumer Action in the root `action.yml` downloads the Windows archive and its checksum; no release workflow is required. `-SkipTests` on Windows and `notest` on Linux are available for local packaging iterations, not for a release candidate.

<br>

<a id="misra-and-what-this-is-not"></a>
<img src=".github/media/label-not.png" height="24" alt="What this is not">

## Not affiliated, not yet qualified, not a certificate.

MISRA is a registered trademark of The MISRA Consortium Limited. **envy-ast is not affiliated with, endorsed by or certified by The MISRA Consortium.**

envy-ast contains no part of the MISRA guidelines. Guideline numbers, categories and editions are cited only to identify what is checked; every description in its catalogs is envy-ast's own wording. To read what a guideline requires — its amplification, exceptions and examples — buy the standard from MISRA.

envy-ast is **not a qualified tool yet**: no qualification evidence is supplied for any safety standard today, and nothing here is a certificate of compliance. Its findings are evidence for the people who answer for the code.

**A qualification package is proposed.** It would be the evidence a safety process asks of a tool before relying on its output — the tool qualification DO-178C asks for through DO-330, the confidence in a software tool of ISO 26262-8 or IEC 61508-3. It is planned, and not available yet.

## Citing

To cite envy-ast in a paper, a thesis or a safety case, use the metadata in [CITATION.cff](CITATION.cff): GitHub's **Cite this repository** button, on the right of the repository page, gives it as APA or BibTeX. Author: Iaroslav Zaikin, ORCID [0009-0007-4106-4982](https://orcid.org/0009-0007-4106-4982).

## Licence

Apache License, Version 2.0 — see [LICENSE](LICENSE) and [NOTICE](NOTICE). Third-party components keep their own licences, listed in [Release/notices/THIRD-PARTY-NOTICES.txt](Release/notices/THIRD-PARTY-NOTICES.txt).

<br>

<div align="center">

### You sign the compliance argument.<br>The tool's job is to make every part of it checkable.

</div>
