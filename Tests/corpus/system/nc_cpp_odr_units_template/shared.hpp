/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: shared.hpp
* Description: Header of the whole-program case nc_cpp_odr_units_template.
********************************************************************************
*/

/* R330 (6.2.1): a class template whose members two units compile differently.

   two.cpp defines CORPUS_WIDE_EXTENT before the include, so Window's second member
   is of another type there; a template's members are read as written in each unit
   and compared like any other type's.

   scaled() is the same kind of difference in a function template's body, and it is
   NOT reported: on the MSVC target a template's body is parsed only where something
   needs it, and Clang's one-definition hash of one differs between a unit that
   parsed it and one that did not -- so no template's body is compared, in two files
   or in two units. */
#ifndef ENVY_AST_NC_CPP_ODR_UNITS_TEMPLATE_SHARED_H
#define ENVY_AST_NC_CPP_ODR_UNITS_TEMPLATE_SHARED_H

#include <cstdint>

#ifdef CORPUS_WIDE_EXTENT
#define CORPUS_SCALE 4
#else
#define CORPUS_SCALE 2
#endif

namespace corpus
{
#ifdef CORPUS_WIDE_EXTENT
    using Extent = std::int64_t;
#else
    using Extent = std::int32_t;
#endif

    template <typename T>
    struct Window //@ R330
    {
        T      first;
        Extent extent;
    };

    template <typename T>
    T scaled(T value)
    {
        return value * CORPUS_SCALE;
    }

    std::int32_t use_one();
    std::int32_t use_two();
} // namespace corpus

#endif /* ENVY_AST_NC_CPP_ODR_UNITS_TEMPLATE_SHARED_H */
