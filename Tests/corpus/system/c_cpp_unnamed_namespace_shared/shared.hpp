/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: shared.hpp
* Description: Header of the whole-program case c_cpp_unnamed_namespace_shared.
********************************************************************************
*/

/*
 * R397 — MISRA C++:2023 Rule 10.3.1, the whole-program half of the case.
 *
 * One unnamed namespace in one header, included by two translation units. Both units
 * see it and both report it, and the run must still show ONE finding: the collapse
 * across units is keyed on the rule, the canonical path, the line, the column and the
 * message, so a header included thirteen times is reported once.
 *
 * That is also why the detector's message may hold nothing derived from the including
 * unit — the message is part of the key. This group is what would fail if it ever did.
 */
#ifndef ENVY_AST_CORPUS_C_CPP_UNNAMED_NAMESPACE_SHARED_HPP
#define ENVY_AST_CORPUS_C_CPP_UNNAMED_NAMESPACE_SHARED_HPP

#include <cstdint>

namespace   //@ R397
{
    inline std::int32_t shared_helper()
    {
        return 8;
    }
}

namespace corpus_shared
{
    std::int32_t first();
    std::int32_t second();
}

#endif
