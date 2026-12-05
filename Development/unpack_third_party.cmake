################################################################################
# unpack_third_party.cmake — the vendored dependencies.
#
# They are committed as one archive, Release/third_party.zip, rather than as a
# source tree. Configuring unpacks it into Development/third_party/ the first
# time, and again whenever the archive changes. The prebuilt Clang/LLVM is not
# in it and is placed in Development/third_party/clang/ separately.
#
# Included by Development/cli/CMakeLists.txt and Development/gui/CMakeLists.txt
# once ENVY_AST_REPO_ROOT is set.
################################################################################

set(ENVY_AST_THIRD_PARTY_ZIP   "${ENVY_AST_REPO_ROOT}/Release/third_party.zip")
set(ENVY_AST_THIRD_PARTY_STAMP "${ENVY_AST_REPO_ROOT}/Development/third_party/.unpacked")

if(NOT EXISTS "${ENVY_AST_THIRD_PARTY_ZIP}")
    message(FATAL_ERROR "The vendored dependencies are missing: expected\n  ${ENVY_AST_THIRD_PARTY_ZIP}")
endif()

file(SHA256 "${ENVY_AST_THIRD_PARTY_ZIP}" envy_ast_zip_hash)

set(envy_ast_unpacked_hash "")
if(EXISTS "${ENVY_AST_THIRD_PARTY_STAMP}")
    file(READ "${ENVY_AST_THIRD_PARTY_STAMP}" envy_ast_unpacked_hash)
    string(STRIP "${envy_ast_unpacked_hash}" envy_ast_unpacked_hash)
endif()

if(NOT envy_ast_unpacked_hash STREQUAL envy_ast_zip_hash)
    message(STATUS "envy-ast: unpacking Release/third_party.zip into Development/third_party/")
    file(ARCHIVE_EXTRACT INPUT "${ENVY_AST_THIRD_PARTY_ZIP}" DESTINATION "${ENVY_AST_REPO_ROOT}/Development")
    file(WRITE "${ENVY_AST_THIRD_PARTY_STAMP}" "${envy_ast_zip_hash}\n")
endif()

# A changed archive re-runs the configure step, and so the unpack.
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${ENVY_AST_THIRD_PARTY_ZIP}")
