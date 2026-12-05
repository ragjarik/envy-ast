/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: two.hpp
* Description: Header of the whole-program case c_cpp_odr_inline_alike.
********************************************************************************
*/

/* The second copy of each definition in one.hpp, written apart from it: no unit
   includes both. Every definition is the same; only where it was compiled
   differs, which is what the preprocessor's literals say. */
#ifndef ENVY_AST_C_CPP_ODR_INLINE_ALIKE_TWO_H
#define ENVY_AST_C_CPP_ODR_INLINE_ALIKE_TWO_H

#include <cassert>
#include <cstdint>

namespace corpus
{
    inline std::int32_t doubled(std::int32_t given) //@ R332
    {
        return given * 2;
    }

    inline std::int32_t checked(std::int32_t given) //@ R332
    {
        assert(given > 0);

        return given;
    }

    // One line further down than in one.hpp, so '__LINE__' says something else.
    inline std::int32_t where() //@ R332
    {
        return __LINE__;
    }

    inline std::int32_t through_lambda(std::int32_t given) //@ R332
    {
        const auto step = [](std::int32_t value) { return value + 1; };

        return step(given);
    }

    struct Holder //@ R332
    {
        std::int32_t raw;

        template <typename T>
        T as() const //@ R332
        {
            return static_cast<T>(raw);
        }

        std::int32_t plain() const //@ R332
        {
            return raw;
        }
    };

    std::int32_t use_one();
    std::int32_t use_two();
} // namespace corpus

#endif /* ENVY_AST_C_CPP_ODR_INLINE_ALIKE_TWO_H */
