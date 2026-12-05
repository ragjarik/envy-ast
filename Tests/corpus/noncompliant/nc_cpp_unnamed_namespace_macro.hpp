/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_unnamed_namespace_macro.hpp
* Description: Companion header of nc_cpp_unnamed_namespace_macro.cpp.
********************************************************************************
*/

/*
 * R397 non-compliant — MISRA C++:2023 Rule 10.3.1 through a macro. The namespace is
 * opened by a macro and the macro is expanded in the header, so the header contains
 * an unnamed namespace however indirectly it was written.
 *
 * The finding is reported where the macro is used, not where it is defined: the
 * question the rule asks is which file the construct ends up in, and the answer for
 * a macro is its expansion. The companion compliant fixture expands the same shape
 * of macro in a .cpp and must stay silent.
 */
#ifndef ENVY_AST_CORPUS_NC_CPP_UNNAMED_NAMESPACE_MACRO_HPP
#define ENVY_AST_CORPUS_NC_CPP_UNNAMED_NAMESPACE_MACRO_HPP

#include <cstdint>

#define ENVY_AST_CORPUS_ANONYMOUS_BLOCK \
    namespace                         \
    {                                 \
        inline std::int32_t from_macro() { return 5; } \
    }

ENVY_AST_CORPUS_ANONYMOUS_BLOCK   //@ R397

#endif
