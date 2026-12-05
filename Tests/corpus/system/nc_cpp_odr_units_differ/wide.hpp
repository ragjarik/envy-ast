/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: wide.hpp
* Description: Header of the whole-program case nc_cpp_odr_units_differ.
********************************************************************************
*/

/* The other declaration: a unit that includes this header first resolves the same
   call to a different function. */
#ifndef ENVY_AST_NC_CPP_ODR_UNITS_DIFFER_WIDE_H
#define ENVY_AST_NC_CPP_ODR_UNITS_DIFFER_WIDE_H

#include <cstdint>

namespace corpus
{
    void record_value(std::int64_t value);
} // namespace corpus

#endif /* ENVY_AST_NC_CPP_ODR_UNITS_DIFFER_WIDE_H */
