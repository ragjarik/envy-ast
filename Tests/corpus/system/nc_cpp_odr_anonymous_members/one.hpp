/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: one.hpp
* Description: Header of the whole-program case nc_cpp_odr_anonymous_members.
********************************************************************************
*/

/* R330 (6.2.1): four types defined differently in two files, where the difference
   is inside a member of a type that has no name.

   A member of an unnamed type has no name to compare, so its type's own members are
   compared in its place: the anonymous union of Cell holds another member in two.hpp,
   the unnamed structure of Span another type, the array of Ranges another bound, and
   the unnamed enumeration of Level another enumerator -- which the review of the batch
   added, the enumerators having been left out when the place was taken out of the
   spelling. Each is reported with the repetition (R332). */
#ifndef ENVY_AST_NC_CPP_ODR_ANONYMOUS_MEMBERS_ONE_H
#define ENVY_AST_NC_CPP_ODR_ANONYMOUS_MEMBERS_ONE_H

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

#endif /* ENVY_AST_NC_CPP_ODR_ANONYMOUS_MEMBERS_ONE_H */
