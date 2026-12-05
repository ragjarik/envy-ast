/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: exempt.hpp
* Description: Header of the whole-program case c_cpp_recursion_exempt.
********************************************************************************
*/

// R368 compliant (C++ Rule 8.2.10): overloads that call one another are different
// functions and no cycle; a lambda that names the function enclosing it is a function of its
// own, never invoked here; and a pair of constexpr functions evaluated only during
// translation is the rule's own exception.
#ifndef ENVY_AST_CORPUS_EXEMPT_HPP
#define ENVY_AST_CORPUS_EXEMPT_HPP

#include <cstdint>

namespace corpus
{
    std::int32_t widen(std::int32_t v);
    std::int32_t widen(std::int16_t v);

    std::int32_t outer(std::int32_t v);
    std::int32_t inner(std::int32_t v);

    constexpr std::int32_t fold_odd(std::int32_t v);
    constexpr std::int32_t fold_even(std::int32_t v)
    {
        return (v == 0) ? 1 : fold_odd(v - 1);
    }
    constexpr std::int32_t fold_odd(std::int32_t v)
    {
        return (v == 0) ? 0 : fold_even(v - 1);
    }
} // namespace corpus

#endif
