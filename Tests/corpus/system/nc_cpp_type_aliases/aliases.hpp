/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: aliases.hpp
* Description: Header of the whole-program case nc_cpp_type_aliases.
********************************************************************************
*/

/* R345 (6.9.1): one entity whose declarations spell its type through different
   aliases.

   Both declarations name the same type — the entity would not be one entity
   otherwise — but nothing on the page says so, and a reader comparing them has
   to resolve each alias first. A top-level qualifier is not part of the
   comparison: it is not part of the type either, and the standard's own example
   calls a pair that differs only by 'const' compliant. */
#ifndef ENVY_AST_NC_CPP_TYPE_ALIASES_ALIASES_H
#define ENVY_AST_NC_CPP_TYPE_ALIASES_ALIASES_H

#include <cstdint>

namespace corpus
{
    using Index = std::int32_t;

    typedef std::int32_t Count;

    extern Count tally;

    extern Index scale;

    void take(std::int32_t given);

    Count measured(Index given);
} // namespace corpus

#endif /* ENVY_AST_NC_CPP_TYPE_ALIASES_ALIASES_H */
