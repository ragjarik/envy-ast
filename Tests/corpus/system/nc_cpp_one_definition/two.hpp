/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: two.hpp
* Description: Header of the whole-program case nc_cpp_one_definition.
********************************************************************************
*/

/* A second copy of the first header's contents. No unit includes both — that
   would simply fail to compile, and the reason the one-definition rule needs a
   whole-program view is precisely that no single unit can see the pair. */
#ifndef ENVY_AST_NC_CPP_ONE_DEFINITION_TWO_H
#define ENVY_AST_NC_CPP_ONE_DEFINITION_TWO_H

#include <cstdint>

namespace corpus
{
    inline std::int16_t shared = 10;   //@ R332 R340

    struct Sample   //@ R330 R332
    {
        std::int32_t second;
        std::int32_t first;
    };

    std::int32_t use_two();
    std::int32_t helper();
} // namespace corpus

#endif /* ENVY_AST_NC_CPP_ONE_DEFINITION_TWO_H */
