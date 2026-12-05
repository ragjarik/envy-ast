/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: one.hpp
* Description: Header of the whole-program case c_cpp_odr_inline_alike.
********************************************************************************
*/

/* R330 (6.2.1) silent: inline definitions written twice that are the same.

   Rule 6.2.3 (R332) reports every repetition, as it always has. Rule 6.2.1 reports
   two copies only where Clang's one-definition hash says they differ, and is told
   not to compare where the hash would say more than the source does:

     - a body holding a literal the preprocessor made -- an assert's file name, a
       '__LINE__' -- which names where the copy was compiled, not what it does;
     - a body holding a lambda, whose closure type is new in each copy;
     - a member template, whose body the MSVC target parses only in a unit that
       needs it: one unit instantiates 'as' below and the other does not, and the
       class's other members are compared as usual.

   Each of these is written the same in both files and must not be called
   different. */
#ifndef ENVY_AST_C_CPP_ODR_INLINE_ALIKE_ONE_H
#define ENVY_AST_C_CPP_ODR_INLINE_ALIKE_ONE_H

#include <cassert>
#include <cstdint>

namespace corpus
{
    inline std::int32_t doubled(std::int32_t given)
    {
        return given * 2;
    }

    inline std::int32_t checked(std::int32_t given)
    {
        assert(given > 0);

        return given;
    }

    inline std::int32_t where()
    {
        return __LINE__;
    }

    inline std::int32_t through_lambda(std::int32_t given)
    {
        const auto step = [](std::int32_t value) { return value + 1; };

        return step(given);
    }

    struct Holder
    {
        std::int32_t raw;

        template <typename T>
        T as() const
        {
            return static_cast<T>(raw);
        }

        std::int32_t plain() const
        {
            return raw;
        }
    };

    std::int32_t use_one();
    std::int32_t use_two();
} // namespace corpus

#endif /* ENVY_AST_C_CPP_ODR_INLINE_ALIKE_ONE_H */
