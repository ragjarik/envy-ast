/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_unnamed_namespace_header.hpp
* Description: Companion header of nc_cpp_unnamed_namespace_header.cpp.
********************************************************************************
*/

/*
 * R397 non-compliant — MISRA C++:2023 Rule 10.3.1. A header must not contain an
 * unnamed namespace: every translation unit including it gets one of its own, so a
 * name declared inside is a separate entity per including file.
 *
 * Three shapes, and the second is the one a narrower reading would miss: the rule
 * constrains the *presence* of the namespace, not what it declares, so an empty one
 * violates it too. The third shows that nesting inside a named namespace does not
 * take it out of the rule — the guideline names no scope.
 */
#ifndef ENVY_AST_CORPUS_NC_CPP_UNNAMED_NAMESPACE_HEADER_HPP
#define ENVY_AST_CORPUS_NC_CPP_UNNAMED_NAMESPACE_HEADER_HPP

#include <cstdint>

namespace   //@ R397
{
    inline std::int32_t hidden_helper()
    {
        return 1;
    }
}

namespace   //@ R397
{
}

namespace corpus
{
    namespace   //@ R397
    {
        inline std::int32_t nested_helper()
        {
            return 2;
        }
    }
}

#endif
