/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: one.hpp
* Description: Header of the whole-program case c_cpp_odr_anonymous_members.
********************************************************************************
*/

/* R330 (6.2.1) silent: four types defined alike in two files, each with a member of
   a type that has no name -- an anonymous union, a member of an unnamed structure
   type, an array of one, and a member of an unnamed enumeration.

   Rule 6.2.3 (R332) reports the repetition, as it always has. Rule 6.2.1 compares
   the two definitions member by member, and until 2026-10-18 a member of an unnamed
   type was spelled with the place that type was written, so the two copies of each
   definition were "defined differently" for having been written in two files. The
   unnamed type's own members are compared now. */
#ifndef ENVY_AST_C_CPP_ODR_ANONYMOUS_MEMBERS_ONE_H
#define ENVY_AST_C_CPP_ODR_ANONYMOUS_MEMBERS_ONE_H

#include <cstdint>

namespace corpus
{
    struct Cell
    {
        union //@ R407
        {
            std::int32_t whole;
            float        part;
        };
        std::int32_t tag;
    };

    struct Span
    {
        struct
        {
            std::int32_t low;
            std::int32_t high;
        } bounds;
    };

    struct Ranges
    {
        struct
        {
            std::int32_t first;
            std::int32_t last;
        } entries[2];
    };

    struct Level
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

#endif /* ENVY_AST_C_CPP_ODR_ANONYMOUS_MEMBERS_ONE_H */
