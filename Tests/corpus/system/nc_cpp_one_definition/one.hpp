/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: one.hpp
* Description: Header of the whole-program case nc_cpp_one_definition.
********************************************************************************
*/

/* R330 (6.2.1) and R332 (6.2.3): one entity implemented in two places.

   The two guidelines read the same fact differently. 6.2.3 objects to the
   repetition itself — two copies of one implementation have to be kept identical
   by hand and nothing checks that they are. 6.2.1 objects to the undefined
   behaviour, which needs one condition more: either the entity is not inline, so
   two definitions break the one-definition rule outright, or it is a type whose
   two definitions are not the same.

   The struct below is the standard's headline example: one name, two definitions
   whose members are in a different order. Nothing is required to diagnose it, and
   the program reads one function's field out of another's. */
#ifndef ENVY_AST_NC_CPP_ONE_DEFINITION_ONE_H
#define ENVY_AST_NC_CPP_ONE_DEFINITION_ONE_H

#include <cstdint>

namespace corpus
{
    inline std::int16_t shared = 10;   //@ R340

    struct Sample
    {
        std::int32_t first;
        std::int32_t second;
    };

    std::int32_t use_one();

    std::int32_t use_two();
    std::int32_t helper();
} // namespace corpus

#endif /* ENVY_AST_NC_CPP_ONE_DEFINITION_ONE_H */
