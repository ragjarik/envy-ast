/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: narrow.hpp
* Description: Header of the whole-program case nc_cpp_odr_units_differ.
********************************************************************************
*/

/* One of the two declarations of record_value() the units of this group see: the
   unit that includes this header first resolves the call in shared.hpp to it. */
#ifndef ENVY_AST_NC_CPP_ODR_UNITS_DIFFER_NARROW_H
#define ENVY_AST_NC_CPP_ODR_UNITS_DIFFER_NARROW_H

#include <cstdint>

namespace corpus
{
    void record_value(std::int32_t value);
} // namespace corpus

#endif /* ENVY_AST_NC_CPP_ODR_UNITS_DIFFER_NARROW_H */
