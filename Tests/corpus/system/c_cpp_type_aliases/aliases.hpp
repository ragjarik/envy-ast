/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: aliases.hpp
* Description: Header of the whole-program case c_cpp_type_aliases.
********************************************************************************
*/

/* R345 (6.9.1) compliant: every declaration of an entity spells its types
   through the same alias, and the one pair that differs differs only by a
   top-level qualifier — which is not part of the type and not part of the rule. */
#ifndef ENVY_AST_C_CPP_TYPE_ALIASES_ALIASES_H
#define ENVY_AST_C_CPP_TYPE_ALIASES_ALIASES_H

#include <cstdint>
#include <type_traits>

namespace corpus
{
    using Index = std::int32_t;

    typedef std::int32_t Count;

    template<typename T>
    using EnableIfIntegral = typename std::enable_if<std::is_integral<T>::value, int>::type;

    template<typename T>
    using EnableIfFloating =
        typename std::enable_if<std::is_floating_point<T>::value, int>::type;

    void take(Index given);

    Count measured(Index given);

    /* Two function templates that agree in name, in enclosing scope and in
       parameter list, and differ only in their template parameter list and their
       return type. The language counts both in a template's signature, so these
       are two entities — the enable_if idiom is built on exactly that. Read as
       one they look like a single entity declared with two different types, and
       with those two types spelled through different aliases. */
    template<typename T, EnableIfIntegral<T> = 0>
    Count picked(const T& given);

    template<typename T, EnableIfFloating<T> = 0>
    double picked(const T& given);

    Count exercise(Index given);
} // namespace corpus

#endif /* ENVY_AST_C_CPP_TYPE_ALIASES_ALIASES_H */
