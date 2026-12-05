/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: two.hpp
* Description: Header of the whole-program case nc_cpp_odr_anonymous_members.
********************************************************************************
*/

/* The second copy, written apart from the first: no unit includes both. Each
   definition differs inside its unnamed member. */
#ifndef ENVY_AST_NC_CPP_ODR_ANONYMOUS_MEMBERS_TWO_H
#define ENVY_AST_NC_CPP_ODR_ANONYMOUS_MEMBERS_TWO_H

#include <cstdint>

namespace corpus
{
    struct Cell //@ R330 R332
    {
        union //@ R407
        {
            std::int32_t whole;
            std::int64_t wide;
        };
        std::int32_t tag;
    };

    struct Span //@ R330 R332
    {
        struct
        {
            std::int32_t low;
            std::int64_t high;
        } bounds;
    };

    struct Ranges //@ R330 R332
    {
        struct
        {
            std::int32_t first;
            std::int32_t last;
        } entries[3];
    };

    struct Level //@ R330 R332
    {
        enum : std::int32_t
        {
            low,
            middle,
            high
        } grade;
    };

    std::int32_t use_one();
    std::int32_t use_two();
} // namespace corpus

#endif /* ENVY_AST_NC_CPP_ODR_ANONYMOUS_MEMBERS_TWO_H */
