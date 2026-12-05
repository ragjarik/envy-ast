/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: aligned.hpp
* Description: Header of the whole-program case c_cpp_odr_units_lookup.
********************************************************************************
*/

/* The C header's max_align_t, which one.cpp has already met through <cstddef>: on
   this target <cstddef> declares 'using std::max_align_t;' at global scope, and the
   C header declares the typedef. Lookup finds the using-declaration in one unit and
   the typedef in the other, and both are one type. */
#ifndef ENVY_AST_C_CPP_ODR_UNITS_LOOKUP_ALIGNED_H
#define ENVY_AST_C_CPP_ODR_UNITS_LOOKUP_ALIGNED_H

#include <stddef.h>

namespace corpus
{
    inline size_t storage_alignment()
    {
        return alignof(max_align_t);
    }
} // namespace corpus

#endif /* ENVY_AST_C_CPP_ODR_UNITS_LOOKUP_ALIGNED_H */
