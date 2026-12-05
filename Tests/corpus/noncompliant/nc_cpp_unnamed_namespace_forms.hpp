/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_unnamed_namespace_forms.hpp
* Description: Companion header of nc_cpp_unnamed_namespace_forms.cpp.
********************************************************************************
*/

/*
 * R397 non-compliant — MISRA C++:2023 Rule 10.3.1, the two forms a detector is most
 * likely to let through.
 *
 * An *inline* unnamed namespace is still unnamed, so filtering on isInline() would
 * lose it. It is written inside a named namespace because the language refuses to
 * re-open a plain unnamed namespace as inline at the same scope.
 *
 * An unnamed namespace nested inside another is two written namespaces and is
 * reported twice: each is a namespace the header contains, and complying means
 * removing both. The guideline names no scope, so there is no basis for excusing the
 * inner one.
 */
#ifndef ENVY_AST_CORPUS_NC_CPP_UNNAMED_NAMESPACE_FORMS_HPP
#define ENVY_AST_CORPUS_NC_CPP_UNNAMED_NAMESPACE_FORMS_HPP

#include <cstdint>

namespace corpus_forms
{
    inline namespace   //@ R397
    {
        inline std::int32_t inline_helper()
        {
            return 3;
        }
    }
}

namespace   //@ R397
{
    namespace   //@ R397
    {
        inline std::int32_t doubly_hidden()
        {
            return 4;
        }
    }
}

#endif
