/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: two.hpp
* Description: Header of the whole-program case c_cpp_odr_anonymous_members.
********************************************************************************
*/

/* The second copy of each definition in one.hpp, written apart from it: no unit
   includes both. Every definition is the same. */
#ifndef ENVY_AST_C_CPP_ODR_ANONYMOUS_MEMBERS_TWO_H
#define ENVY_AST_C_CPP_ODR_ANONYMOUS_MEMBERS_TWO_H

#include <cstdint>

namespace corpus
{
    struct Cell //@ R332
    {
        union //@ R407
        {
            std::int32_t whole;
            float        part;
        };
        std::int32_t tag;
    };

    struct Span //@ R332
    {
        struct
        {
            std::int32_t low;
            std::int32_t high;
        } bounds;
    };

    struct Ranges //@ R332
    {
        struct
        {
            std::int32_t first;
            std::int32_t last;
        } entries[2];
    };

    struct Level //@ R332
    {
        enum : std::int32_t
        {
            low,
            high
        } grade;
    };

    std::int32_t use_one();
    std::int32_t use_two();
} // namespace corpus

#endif /* ENVY_AST_C_CPP_ODR_ANONYMOUS_MEMBERS_TWO_H */
