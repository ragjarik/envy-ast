/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_unnamed_namespace_alternatives.hpp
* Description: Companion header of c_cpp_unnamed_namespace_alternatives.cpp.
********************************************************************************
*/

/*
 * R397 compliant — what a header may hold instead. A named namespace, an inline
 * function, a function template and a class with its members written in the body all
 * give every including translation unit the same entity, which is exactly what an
 * unnamed namespace does not.
 *
 * Note what is absent and why: static at namespace scope would comply with this rule
 * and violate Rule 6.5.2, which asks for an unnamed namespace instead — and Rule
 * 10.3.1 forbids that here. The two together say the same thing: a header is not the
 * place to give anything internal linkage.
 */
#ifndef ENVY_AST_CORPUS_C_CPP_UNNAMED_NAMESPACE_ALTERNATIVES_HPP
#define ENVY_AST_CORPUS_C_CPP_UNNAMED_NAMESPACE_ALTERNATIVES_HPP

#include <cstdint>

namespace corpus_alternatives
{
    inline std::int32_t doubled(std::int32_t given)
    {
        return given + given;
    }

    template<typename T>
    T largest(T left, T right)
    {
        return (left < right) ? right : left;
    }

    class Counter
    {
    public:
        Counter() = default;

    public:
        std::int32_t next()
        {
            count = count + 1;
            return count;
        }

    private:
        std::int32_t count{ 0 };
    };
}

#endif
