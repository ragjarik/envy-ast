################################################################################
# CMakeLists.txt — mind-the-ast
#
# Single source of truth for the build. Generated Visual Studio solution /
# project files are never hand-edited.
################################################################################

cmake_minimum_required(VERSION 3.28)

# CMP0091 NEW: the MSVC runtime library is chosen via CMAKE_MSVC_RUNTIME_LIBRARY
# rather than hard-coded /M* flags. Must be set before project().
cmake_policy(SET CMP0091 NEW)

project(mind-the-ast
    VERSION   1.0.2
    # C is enabled for one reason: the vendored zlib is C, and with CXX alone
    # CMake ignores a .c source **silently** — no warning, no object, and a link
    # error naming a symbol whose source is right there in the target.
    LANGUAGES C CXX)

# -----------------------------------------------------------------------------
# Build configuration: Release-family only.
#
# The prebuilt Clang libraries use the release, static C runtime. A plain Debug
# build would select a debug runtime and fail to link, so Debug is refused.
# -----------------------------------------------------------------------------
set(MIND_THE_AST_ALLOWED_CONFIGS Release RelWithDebInfo)

get_property(mind_the_ast_multi_config GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)
if(mind_the_ast_multi_config)
    set(CMAKE_CONFIGURATION_TYPES ${MIND_THE_AST_ALLOWED_CONFIGS} CACHE STRING
        "mind-the-ast build configurations" FORCE)
else()
    if(NOT CMAKE_BUILD_TYPE)
        set(CMAKE_BUILD_TYPE RelWithDebInfo CACHE STRING
            "mind-the-ast build configuration" FORCE)
    endif()
    if(NOT CMAKE_BUILD_TYPE IN_LIST MIND_THE_AST_ALLOWED_CONFIGS)
        message(FATAL_ERROR
            "mind-the-ast must be built Release or RelWithDebInfo, not '${CMAKE_BUILD_TYPE}'.\n"
            "The prebuilt Clang libraries use the release static C runtime; a "
            "Debug build selects a debug runtime and will not link (ASM-05).")
    endif()
endif()

# -----------------------------------------------------------------------------
# C runtime: static release (/MT) — MUST match the prebuilt Clang libraries.
#
# The archives under third_party/clang/ were compiled with the static CRT (/MT,
# libcmt). The final executable must use the same CRT, or the link fails with
# LNK2038 (RuntimeLibrary mismatch); forcing past that corrupts the heap at
# runtime on cross-CRT frees. "MultiThreaded" maps to /MT for the release-family
# configurations above. See the toolchain notes in the project documentation.
# -----------------------------------------------------------------------------
set(CMAKE_MSVC_RUNTIME_LIBRARY MultiThreaded)

# -----------------------------------------------------------------------------
# Language: C++23, no compiler extensions.
# -----------------------------------------------------------------------------
set(CMAKE_CXX_STANDARD          23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS        OFF)

# Source files carry a UTF-8 banner (© ...); tell MSVC the source is UTF-8.
add_compile_options($<$<CXX_COMPILER_ID:MSVC>:/utf-8>)

# -----------------------------------------------------------------------------
# Where the repository is, from where this file is.
#
# This project builds one component per directory under Development/, so this
# CMakeLists owns Development/cli/ and nothing above it. Everything it needs from
# outside — the vendored toolchain, the rule catalogs, the shipped plans, the
# tests — is reached through this one variable, so that moving the tree again is
# one edit instead of nine. Paths *inside* Development/cli/ stay relative and are
# deliberately not routed through it.
# -----------------------------------------------------------------------------
get_filename_component(MIND_THE_AST_REPO_ROOT "${CMAKE_SOURCE_DIR}/../.." ABSOLUTE)

if(NOT EXISTS "${MIND_THE_AST_REPO_ROOT}/LICENSE")
    message(FATAL_ERROR
        "Expected the repository root two levels above this file, but "
        "${MIND_THE_AST_REPO_ROOT} does not look like one. If Development/cli/ has "
        "moved, this is the line to fix.")
endif()

# The vendored dependencies, unpacked from Release/third_party.zip.
include("${MIND_THE_AST_REPO_ROOT}/Development/unpack_third_party.cmake")

# -----------------------------------------------------------------------------
# Locate the prebuilt Clang/LLVM toolchain.
#
# Repo-relative only — no absolute paths in committed files. Fail early and
# clearly if the toolchain has not been unpacked.
# -----------------------------------------------------------------------------
set(MIND_THE_AST_CLANG_ROOT   "${MIND_THE_AST_REPO_ROOT}/Development/third_party/clang")
set(MIND_THE_AST_CLANG_CONFIG "${MIND_THE_AST_CLANG_ROOT}/lib/cmake/clang/ClangConfig.cmake")

if(NOT EXISTS "${MIND_THE_AST_CLANG_CONFIG}")
    message(FATAL_ERROR
        "Prebuilt Clang/LLVM not found under Development/third_party/clang/.\n"
        "mind-the-ast links Clang statically and cannot configure without it.\n"
        "Obtain 'clang+llvm-22.1.8-x86_64-pc-windows-msvc' and unpack it so that\n"
        "  ${MIND_THE_AST_CLANG_CONFIG}\n"
        "exists, then re-run. See the project setup documentation.")
endif()

find_package(Clang CONFIG REQUIRED
    PATHS           "${MIND_THE_AST_CLANG_ROOT}/lib/cmake/clang"
    NO_DEFAULT_PATH)

message(STATUS "mind-the-ast: using Clang/LLVM ${LLVM_PACKAGE_VERSION} from ${MIND_THE_AST_CLANG_ROOT}")

# LLVM ships its recommended compile definitions (STDC macros, CRT warning
# silencers) as one space-separated string; split it for target consumption.
separate_arguments(MIND_THE_AST_LLVM_DEFINITIONS NATIVE_COMMAND "${LLVM_DEFINITIONS}")

set(MIND_THE_AST_GLAZE_INCLUDE "${MIND_THE_AST_REPO_ROOT}/Development/third_party/glaze/include")

# -----------------------------------------------------------------------------
# Work around an absolute DIA SDK path baked into the prebuilt LLVM exports.
#
# LLVMDebugInfoPDB's link interface hard-codes the diaguids.lib path from the
# machine that built the package (a VS 2022 Enterprise install). That path does
# not exist elsewhere, so the link fails with LNK1104. Strip it and substitute
# diaguids.lib from the Visual Studio installation in use here — it ships with
# every VS install under "DIA SDK/lib/amd64". Repo-relative discovery only.
# -----------------------------------------------------------------------------
if(TARGET LLVMDebugInfoPDB)
    set(MIND_THE_AST_DIA_DIRS "")
    if(CMAKE_GENERATOR_INSTANCE)
        list(APPEND MIND_THE_AST_DIA_DIRS "${CMAKE_GENERATOR_INSTANCE}/DIA SDK/lib/amd64")
    endif()
    if(DEFINED ENV{VSINSTALLDIR})
        list(APPEND MIND_THE_AST_DIA_DIRS "$ENV{VSINSTALLDIR}/DIA SDK/lib/amd64")
    endif()

    find_library(MIND_THE_AST_DIAGUIDS_LIB
        NAMES diaguids
        PATHS ${MIND_THE_AST_DIA_DIRS}
        NO_DEFAULT_PATH)

    get_target_property(MIND_THE_AST_PDB_LIBS LLVMDebugInfoPDB INTERFACE_LINK_LIBRARIES)
    list(FILTER MIND_THE_AST_PDB_LIBS EXCLUDE REGEX "[Dd]iaguids\\.lib")
    if(MIND_THE_AST_DIAGUIDS_LIB)
        list(INSERT MIND_THE_AST_PDB_LIBS 0 "${MIND_THE_AST_DIAGUIDS_LIB}")
        message(STATUS "mind-the-ast: repointed DIA SDK diaguids.lib -> ${MIND_THE_AST_DIAGUIDS_LIB}")
    else()
        message(WARNING
            "diaguids.lib (Visual Studio DIA SDK) not found. If the link fails with "
            "an unresolved DIA reference, install the 'DIA SDK' component with Visual "
            "Studio. Searched: ${MIND_THE_AST_DIA_DIRS}")
    endif()
    set_target_properties(LLVMDebugInfoPDB PROPERTIES
        INTERFACE_LINK_LIBRARIES "${MIND_THE_AST_PDB_LIBS}")
endif()

# -----------------------------------------------------------------------------
# zlib 1.3.2, for the evidence PDF.
#
# Deflate only in the product: a PDF writer never reads a stream back. Inflate is
# listed here for the test binary, which must decompress what the writer wrote,
# and is compiled into nothing else.
# -----------------------------------------------------------------------------
set(MIND_THE_AST_ZLIB_DIR "${MIND_THE_AST_REPO_ROOT}/Development/third_party/zlib")
set(MIND_THE_AST_ZLIB_DEFLATE_SOURCES
    "${MIND_THE_AST_ZLIB_DIR}/adler32.c"
    "${MIND_THE_AST_ZLIB_DIR}/compress.c"
    "${MIND_THE_AST_ZLIB_DIR}/crc32.c"
    "${MIND_THE_AST_ZLIB_DIR}/deflate.c"
    "${MIND_THE_AST_ZLIB_DIR}/trees.c"
    "${MIND_THE_AST_ZLIB_DIR}/zutil.c")
set(MIND_THE_AST_ZLIB_INFLATE_SOURCES
    "${MIND_THE_AST_ZLIB_DIR}/inflate.c"
    "${MIND_THE_AST_ZLIB_DIR}/inftrees.c"
    "${MIND_THE_AST_ZLIB_DIR}/inffast.c")
# (No per-source warning switch: this project builds at MSBuild's default level,
# at which zlib compiles clean, and a /w on the source is itself a command-line
# warning, D9025, for overriding that level.)

# -----------------------------------------------------------------------------
# The sRGB output-intent profile, compiled in (Compact-ICC-Profiles, CC0).
#
# Read at configure time into a byte list only pdf.cpp can see, so there is no
# file to find at run time and nothing a package could lose. Re-read whenever the
# vendored profile changes.
# -----------------------------------------------------------------------------
set(MIND_THE_AST_ICC_PROFILE "${MIND_THE_AST_REPO_ROOT}/Development/third_party/compact-icc/sRGB-v2-micro.icc")
set(MIND_THE_AST_PDF_GENERATED_DIR "${CMAKE_CURRENT_BINARY_DIR}/generated/pdf")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${MIND_THE_AST_ICC_PROFILE}")
file(READ "${MIND_THE_AST_ICC_PROFILE}" MIND_THE_AST_ICC_HEX HEX)
string(REGEX REPLACE "([0-9a-f][0-9a-f])" "0x\\1," MIND_THE_AST_ICC_BYTES "${MIND_THE_AST_ICC_HEX}")
string(REGEX REPLACE "((0x..,)(0x..,)(0x..,)(0x..,)(0x..,)(0x..,)(0x..,)(0x..,)(0x..,)(0x..,)(0x..,)(0x..,))"
       "\\1\n" MIND_THE_AST_ICC_BYTES "${MIND_THE_AST_ICC_BYTES}")
# file(CONFIGURE) rewrites the file only when its content changes, so a
# reconfigure does not rebuild pdf.cpp for nothing.
file(CONFIGURE OUTPUT "${MIND_THE_AST_PDF_GENERATED_DIR}/srgb_icc.inc"
     CONTENT "// Generated from third_party/compact-icc/sRGB-v2-micro.icc -- do not edit.\n${MIND_THE_AST_ICC_BYTES}\n"
     @ONLY)

# -----------------------------------------------------------------------------
# mind_the_ast_core — all analysis, metric and reporting logic.
#
# A static library so both mind-the-ast.exe and the test runner share exactly one copy
# of the logic. One directory per module.
# -----------------------------------------------------------------------------
add_library(mind_the_ast_core STATIC
    Source/violation/violation.cpp
    Source/cache/cache.cpp
    Source/metrics/metrics.cpp
    Source/catalog/catalog.cpp
    Source/import/import.cpp
    Source/install/install.cpp
    Source/version/version.cpp
    Source/sourcetext/sourcetext.cpp
    Source/date/date.cpp
    Source/digest/digest.cpp
    Source/pathcheck/pathcheck.cpp
    # One platform implementation, chosen by CMake rather than by #ifdef: the
    # rule in CLAUDE.md is that conditional compilation on the OS lives only
    # inside Source/platform/, and the cleanest way to keep it there is to let
    # the build decide which file exists at all.
    $<$<PLATFORM_ID:Windows>:Source/platform/platform_win32.cpp>
    Source/rules/rules.cpp
    Source/rules/rules_ctrlexpr.cpp
    Source/rules/rules_reachability.cpp
    Source/rules/rules_diagnostics.cpp
    Source/rules/rules_dataflow.cpp
    Source/rules/rules_controlflow.cpp
    Source/rules/rules_cpp_statements.cpp
    Source/rules/rules_cpp_declarations.cpp
    Source/rules/rules_cpp_objects.cpp
    Source/rules/rules_cpp_exceptions.cpp
    Source/rules/rules_cpp_memory.cpp
    Source/rules/rules_cpp_casts.cpp
    Source/rules/rules_cpp_types.cpp
    Source/rules/rules_cpp_assignment.cpp
    Source/rules/rules_cpp_lifetime.cpp
    Source/rules/rules_cpp_special.cpp
    Source/rules/rules_cpp_classes.cpp
    Source/rules/rules_cpp_predicates.cpp
    Source/rules/rules_cpp_streams.cpp
    Source/rules/rules_cpp_writes.cpp
    Source/rules/rules_switch.cpp
    Source/rules/rules_functions.cpp
    Source/rules/rules_declarations.cpp
    Source/rules/rules_standardc.cpp
    Source/rules/rules_directives.cpp
    Source/rules/rules_expressions.cpp
    Source/rules/rules_sideeffects.cpp
    Source/rules/rules_generic.cpp
    Source/rules/rules_overlap.cpp
    Source/rules/rules_charset.cpp
    Source/rules/rules_unused.cpp
    Source/rules/rules_identifiers.cpp
    Source/rules/rules_resources.cpp
    Source/rules/essential_type.cpp
    Source/rules/cpp_type.cpp
    Source/rules/object_identity.cpp
    Source/rules/rules_conversions.cpp
    Source/rules/rules_essential.cpp
    Source/rules/rules_init.cpp
    Source/rules/rules_literals.cpp
    Source/rules/rules_pointers.cpp
    Source/rules/rules_types.cpp
    Source/rules/rules_stdlib.cpp
    Source/rules/rules_preprocessor.cpp
    Source/rules/rules_system.cpp
    Source/rules/rules_cpp_system.cpp
    Source/config/config.cpp
    Source/profile/profile.cpp
    Source/analyzer/analyzer.cpp
    Source/report/report.cpp
    Source/evidence/evidence.cpp
    Source/truetype/truetype.cpp
    Source/pdf/pdf.cpp
    Source/layout/layout.cpp
    Source/render/render.cpp
    # zlib's deflate half, for the evidence PDF's Flate streams. Vendored verbatim, see
    # third_party/zlib/README.mind-the-ast.md, and compiled as C, into this library,
    # with no build system of its own.
    ${MIND_THE_AST_ZLIB_DEFLATE_SOURCES}
    Source/cli/cli.cpp)

# Source/ is a usage requirement (consumers include "module/module.hpp");
# Clang, LLVM and glaze headers are internal to the library's own translation
# units.
target_include_directories(mind_the_ast_core
    PUBLIC
        "${CMAKE_SOURCE_DIR}/Source"
    PRIVATE
        ${CLANG_INCLUDE_DIRS}
        ${LLVM_INCLUDE_DIRS}
        "${MIND_THE_AST_GLAZE_INCLUDE}"
        "${MIND_THE_AST_ZLIB_DIR}")

set_source_files_properties("${CMAKE_SOURCE_DIR}/Source/pdf/pdf.cpp"
    PROPERTIES INCLUDE_DIRECTORIES "${MIND_THE_AST_PDF_GENERATED_DIR}")

# -----------------------------------------------------------------------------
# The platform this build targets: a directory name for the ship location below,
# and a name and an architecture for what `--version` says.
# -----------------------------------------------------------------------------
if(WIN32)
    set(MIND_THE_AST_PLATFORM      "windows")
    set(MIND_THE_AST_PLATFORM_NAME "Windows")
elseif(APPLE)
    set(MIND_THE_AST_PLATFORM      "macos")
    set(MIND_THE_AST_PLATFORM_NAME "macOS")
else()
    set(MIND_THE_AST_PLATFORM      "linux")
    set(MIND_THE_AST_PLATFORM_NAME "Linux")
endif()

if(CMAKE_SIZEOF_VOID_P EQUAL 8)
    set(MIND_THE_AST_ARCH_NAME "x64")
else()
    set(MIND_THE_AST_ARCH_NAME "x86")
endif()

# -----------------------------------------------------------------------------
# The version, stated once.
#
# The project() line above is the only place mind-the-ast's version is written, and
# LLVM_PACKAGE_VERSION is what find_package(Clang) found -- so neither can drift
# from the build it describes. Both are substituted into a header in the build
# tree that only version.cpp can see: changing the version then rebuilds one
# translation unit, and nothing else has any business knowing the values except
# through mind_the_ast::version. The product NAME is the
# one value the build does not know; it is written once, in version.hpp.in. The
# platform and the compiler go into the same header, as CMake detected them.
# -----------------------------------------------------------------------------
set(MIND_THE_AST_VERSION_GENERATED_DIR "${CMAKE_CURRENT_BINARY_DIR}/generated/version")
configure_file("${CMAKE_SOURCE_DIR}/Source/version/version.hpp.in"
               "${MIND_THE_AST_VERSION_GENERATED_DIR}/version_values.hpp" @ONLY)
set_source_files_properties("${CMAKE_SOURCE_DIR}/Source/version/version.cpp"
    PROPERTIES INCLUDE_DIRECTORIES "${MIND_THE_AST_VERSION_GENERATED_DIR}")
message(STATUS "mind-the-ast: version ${PROJECT_VERSION}, Clang/LLVM ${LLVM_PACKAGE_VERSION}")

# -----------------------------------------------------------------------------
# The build's date and commit, stamped by every build rather than by the configure.
#
# A configure-time value would go on naming the day of the last configure through
# every incremental build after it. So Source/version/build_stamp.cmake runs once
# here, for the header to exist before anything compiles, and again as a step that
# mind_the_ast_core waits for. It rewrites the header only when the day or the
# commit has changed, so most builds recompile nothing for it; when one has,
# version.cpp alone recompiles. No git, or no repository, is "unknown", never an
# error.
# -----------------------------------------------------------------------------
find_package(Git QUIET)

set(MIND_THE_AST_STAMP_HEADER "${MIND_THE_AST_VERSION_GENERATED_DIR}/build_stamp.hpp")
set(MIND_THE_AST_STAMP_GIT    "${GIT_EXECUTABLE}")
set(MIND_THE_AST_STAMP_REPO   "${MIND_THE_AST_REPO_ROOT}")
include("${CMAKE_SOURCE_DIR}/Source/version/build_stamp.cmake")

add_custom_target(mind_the_ast_build_stamp
    COMMAND "${CMAKE_COMMAND}"
            "-DMIND_THE_AST_STAMP_HEADER=${MIND_THE_AST_STAMP_HEADER}"
            "-DMIND_THE_AST_STAMP_GIT=${MIND_THE_AST_STAMP_GIT}"
            "-DMIND_THE_AST_STAMP_REPO=${MIND_THE_AST_STAMP_REPO}"
            -P "${CMAKE_SOURCE_DIR}/Source/version/build_stamp.cmake"
    BYPRODUCTS "${MIND_THE_AST_STAMP_HEADER}"
    COMMENT "Stamping mind-the-ast's build date and commit"
    VERBATIM)
add_dependencies(mind_the_ast_core mind_the_ast_build_stamp)

target_compile_options(mind_the_ast_core PRIVATE
    ${MIND_THE_AST_LLVM_DEFINITIONS}
    # /bigobj: Clang's RecursiveASTVisitor and glaze both instantiate enough
    # template code to exceed the default COFF section limit in one object file.
    $<$<CXX_COMPILER_ID:MSVC>:/bigobj>)

# -----------------------------------------------------------------------------
# Clang resource directory — the bundled builtin headers (stdarg.h, stddef.h, …).
#
# A LibTooling driver computes its resource directory from the running
# executable's path, which for mind-the-ast.exe / mind_the_ast_tests.exe does not resolve to
# the toolchain. Without it, Clang cannot find its own <stdarg.h> and silently
# falls back to whatever MSVC/WinSDK headers are installed — so va_start/va_arg
# expand to MSVC pointer-arithmetic macros instead of the portable __builtin_va_*
# / VAArgExpr forms, and analysis depends on the host's Visual Studio version.
#
# Pin the resource directory to the toolchain we link against, so every parse
# sees a consistent, known standard-library surface. The path is repo-relative
# at configure time (like CMAKE_SOURCE_DIR everywhere else); only the generated
# build bakes an absolute path. Shipping packages the resource dir beside the
# exe — a deployment concern handled later.
# -----------------------------------------------------------------------------
set(MIND_THE_AST_CLANG_RESOURCE_DIR "${MIND_THE_AST_CLANG_ROOT}/lib/clang/${LLVM_VERSION_MAJOR}")
if(NOT EXISTS "${MIND_THE_AST_CLANG_RESOURCE_DIR}/include/stdarg.h")
    message(FATAL_ERROR
        "Clang resource headers not found under\n  ${MIND_THE_AST_CLANG_RESOURCE_DIR}/include\n"
        "Expected the bundled builtin headers (stdarg.h, …) there.")
endif()
target_compile_definitions(mind_the_ast_core PRIVATE
    "MIND_THE_AST_CLANG_RESOURCE_DIR=\"${MIND_THE_AST_CLANG_RESOURCE_DIR}\"")

# -----------------------------------------------------------------------------
# Rule catalog — loaded at runtime from rules.json (data, not compiled in), so
# it can be revised without a rebuild. Only the metadata is externalised; the
# detection logic stays compiled. The path is baked in at build time exactly as
# the Clang resource directory is, and a package carries the catalogs beside the
# executable, where they are looked for first. rules.json is committed:
# guideline numbers and mind-the-ast's own descriptions, never the standard's text.
# -----------------------------------------------------------------------------
set(MIND_THE_AST_RULES_CATALOG "${MIND_THE_AST_REPO_ROOT}/Docs/Rules/rules.json")
if(NOT EXISTS "${MIND_THE_AST_RULES_CATALOG}")
    message(FATAL_ERROR "Rule catalog not found at\n  ${MIND_THE_AST_RULES_CATALOG}")
endif()
# The MISRA C++:2023 half of the catalog is a second file, one per standard. The
# mind-the-ast ID space is shared (C R001-R212, C++ from R300). Unlike rules.json this
# one is optional at runtime — its absence is a C-only install, not a broken one
# — but it is required at build time, since it is committed.
set(MIND_THE_AST_RULES_CATALOG_CPP "${MIND_THE_AST_REPO_ROOT}/Docs/Rules/rules_cpp.json")
if(NOT EXISTS "${MIND_THE_AST_RULES_CATALOG_CPP}")
    message(FATAL_ERROR "C++ rule catalog not found at\n  ${MIND_THE_AST_RULES_CATALOG_CPP}")
endif()

target_compile_definitions(mind_the_ast_core PRIVATE
    "MIND_THE_AST_RULES_CATALOG=\"${MIND_THE_AST_RULES_CATALOG}\""
    "MIND_THE_AST_RULES_CATALOG_CPP=\"${MIND_THE_AST_RULES_CATALOG_CPP}\"")

# -----------------------------------------------------------------------------
# Shipped guideline re-categorization plans — the profiles `--profile <name>`
# resolves against. Data, like rules.json, and found by a baked-in absolute path
# for exactly the same reason and with exactly the same shipping consequence:
# packaging must place profiles/ beside the executable, with the schema/ directory
# inside it that the shipped plans' "$schema" names. Nothing here is required
# at runtime — a project may always name its own plan by path, and no plan at
# all is the standard as written.
# -----------------------------------------------------------------------------
set(MIND_THE_AST_PROFILES_DIR "${MIND_THE_AST_REPO_ROOT}/Docs/Profiles")
if(NOT EXISTS "${MIND_THE_AST_PROFILES_DIR}")
    message(FATAL_ERROR "Shipped profiles not found at
  ${MIND_THE_AST_PROFILES_DIR}")
endif()

target_compile_definitions(mind_the_ast_core PRIVATE
    "MIND_THE_AST_PROFILES_DIR=\"${MIND_THE_AST_PROFILES_DIR}\"")

# Link the high-level Clang tooling targets PUBLIC so the closure reaches every
# consumer of mind_the_ast_core. Their imported targets carry the full transitive
# Clang + LLVM set and correct link order; mind-the-ast never hand-maintains .lib
# lists.
target_link_libraries(mind_the_ast_core PUBLIC
    clangTooling
    clangFrontend
    clangASTMatchers
    clangAnalysis
    clangAnalysisLifetimeSafety
    clangAST
    clangBasic)

# -----------------------------------------------------------------------------
# mind-the-ast.exe — the CLI. Entry point only; all logic is in mind_the_ast_core.
#
# On Windows the executable carries platform/platform_win32.manifest, which makes
# the process's ANSI code page UTF-8: argv, getenv and every std::filesystem::path
# built from a std::string then read UTF-8 on a machine of any locale, as Clang
# and the compilation database already do. The linker merges it with the manifest
# it generates itself. It belongs to the EXECUTABLE, not to mind_the_ast_core: a
# manifest is a property of a process, and mind_the_ast_core's narrow paths are UTF-8
# only inside a process that declares it.
#
# It also carries a version resource, which is what Windows shows in the file's
# properties: description, product, versions, copyright and licence. Generated
# from platform/platform_win32.rc.in, so the version comes from the project() line
# and is never typed a second time. The resource holds no manifest, so the one
# above is still the linker's to merge.
# -----------------------------------------------------------------------------
set(MIND_THE_AST_PLATFORM_GENERATED_DIR "${CMAKE_CURRENT_BINARY_DIR}/generated/platform")
if(WIN32)
    configure_file("${CMAKE_SOURCE_DIR}/Source/platform/platform_win32.rc.in"
                   "${MIND_THE_AST_PLATFORM_GENERATED_DIR}/platform_win32.rc" @ONLY)
endif()

add_executable(mind-the-ast
    Source/main.cpp
    $<$<PLATFORM_ID:Windows>:Source/platform/platform_win32.manifest>
    $<$<PLATFORM_ID:Windows>:${MIND_THE_AST_PLATFORM_GENERATED_DIR}/platform_win32.rc>)

target_link_libraries(mind-the-ast PRIVATE mind_the_ast_core)

# -----------------------------------------------------------------------------
# Ship location: the final binary lands in build/<platform>/mind-the-ast.exe, so that
# `build/` holds the deliverable and nothing else — the CMake tree itself is
# generated elsewhere (configure with `-B out`). Only mind-the-ast.exe is placed there;
# the test binary and any .pdb stay in the build tree. MIND_THE_AST_PLATFORM is set
# above, beside the version.
# -----------------------------------------------------------------------------
set(MIND_THE_AST_SHIP_DIR "${CMAKE_SOURCE_DIR}/build/${MIND_THE_AST_PLATFORM}")
set_target_properties(mind-the-ast PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY                 "${MIND_THE_AST_SHIP_DIR}"
    RUNTIME_OUTPUT_DIRECTORY_RELEASE         "${MIND_THE_AST_SHIP_DIR}"
    RUNTIME_OUTPUT_DIRECTORY_RELWITHDEBINFO  "${MIND_THE_AST_SHIP_DIR}"
    PDB_OUTPUT_DIRECTORY                     "${CMAKE_BINARY_DIR}/pdb")

# -----------------------------------------------------------------------------
# The evidence PDF's eight faces, beside the development executable. A package
# carries them in fonts/ beside mind-the-ast.exe and the binary looks THERE AND
# NOWHERE ELSE -- no build-time path is compiled in -- so the development build
# is given the same layout rather than a route of its own: a fallback that works
# only where it was built cannot arise. Copied by name, so no OFL.txt or README
# lands in fonts/.
#
# One rule per face, whose OUTPUT is the copy and whose DEPENDS is the vendored
# file, rather than a POST_BUILD step of the link: that ran only when mind-the-ast.exe
# relinked, so a changed face or a deleted build/<platform>/fonts/ with the
# executable up to date left the pdf tests reading stale files or reporting the
# fonts missing. The copies sit at MIND_THE_AST_SHIP_DIR, which is the executable's
# directory in every configuration this project builds (Release, RelWithDebInfo).
# -----------------------------------------------------------------------------
set(MIND_THE_AST_FONT_FILES
    "${MIND_THE_AST_REPO_ROOT}/Development/third_party/bricolage-grotesque/BricolageGrotesque-SemiBold.ttf"
    "${MIND_THE_AST_REPO_ROOT}/Development/third_party/libre-franklin/LibreFranklin-Regular.ttf"
    "${MIND_THE_AST_REPO_ROOT}/Development/third_party/libre-franklin/LibreFranklin-SemiBold.ttf"
    "${MIND_THE_AST_REPO_ROOT}/Development/third_party/libre-franklin/LibreFranklin-Bold.ttf"
    "${MIND_THE_AST_REPO_ROOT}/Development/third_party/libre-franklin/LibreFranklin-Italic.ttf"
    "${MIND_THE_AST_REPO_ROOT}/Development/third_party/jetbrains-mono/JetBrainsMono-Regular.ttf"
    "${MIND_THE_AST_REPO_ROOT}/Development/third_party/jetbrains-mono/JetBrainsMono-SemiBold.ttf"
    "${MIND_THE_AST_REPO_ROOT}/Development/third_party/jetbrains-mono/JetBrainsMono-Bold.ttf")

set(MIND_THE_AST_FONT_COPIES "")
foreach(font_source IN LISTS MIND_THE_AST_FONT_FILES)
    get_filename_component(font_name "${font_source}" NAME)
    set(font_copy "${MIND_THE_AST_SHIP_DIR}/fonts/${font_name}")
    add_custom_command(
        OUTPUT  "${font_copy}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${MIND_THE_AST_SHIP_DIR}/fonts"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${font_source}" "${font_copy}"
        DEPENDS "${font_source}"
        COMMENT "Placing ${font_name} beside mind-the-ast.exe"
        VERBATIM)
    list(APPEND MIND_THE_AST_FONT_COPIES "${font_copy}")
endforeach()

add_custom_target(mind_the_ast_fonts DEPENDS ${MIND_THE_AST_FONT_COPIES})
add_dependencies(mind-the-ast mind_the_ast_fonts)

# -----------------------------------------------------------------------------
# Aggressive optimisation of mind-the-ast's own code (opt-in, off by default).
#
# The release-family configs already build mind-the-ast with /O2. This adds full
# inlining (/Ob3), intrinsics (/Oi), speed-over-size (/Ot) and whole-program /
# link-time code generation (/GL + /LTCG) — but only to mind-the-ast's own objects.
# The bulk of the runtime is inside the prebuilt Clang libraries (parse + sema),
# which are already optimised and cannot be recompiled, so the ceiling this can
# reach is small. Kept as a switch for measurement, not the default build.
# -----------------------------------------------------------------------------
option(MIND_THE_AST_MAX_OPT "Aggressively optimise mind-the-ast's own code (/GL /LTCG, …)" OFF)
if(MIND_THE_AST_MAX_OPT AND MSVC)
    foreach(mind_the_ast_target mind_the_ast_core mind-the-ast)
        target_compile_options(${mind_the_ast_target} PRIVATE
            $<$<CONFIG:Release,RelWithDebInfo>:/Ob3 /Oi /Ot /GL>)
        target_link_options(${mind_the_ast_target} PRIVATE
            $<$<CONFIG:Release,RelWithDebInfo>:/LTCG>)
    endforeach()
    message(STATUS "mind-the-ast: MIND_THE_AST_MAX_OPT on — /Ob3 /Oi /Ot /GL /LTCG for mind-the-ast's own code")
endif()

# -----------------------------------------------------------------------------
# Tests (REQ-TEST). Data-driven corpus under tests/.
# -----------------------------------------------------------------------------
enable_testing()
# Tests/ is a top-level directory, i.e. outside this project's source tree, so
# add_subdirectory needs the second argument naming where to build it. The
# one-argument form is a hard configure error for an out-of-tree directory — and
# note that on Windows the old spelling add_subdirectory(tests) would still have
# resolved case-insensitively to Tests/, so this would have looked fine here and
# failed on Linux.
add_subdirectory("${MIND_THE_AST_REPO_ROOT}/Tests" "${CMAKE_BINARY_DIR}/Tests")
