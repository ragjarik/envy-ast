/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: extra.hpp
* Description: Header of the whole-program case c_cpp_odr_units_alike.
********************************************************************************
*/

/* Declarations only one unit of this group reads before shared.hpp. Nothing in
   shared.hpp names them, so they change none of its definitions. */
#ifndef ENVY_AST_C_CPP_ODR_UNITS_ALIKE_EXTRA_H
#define ENVY_AST_C_CPP_ODR_UNITS_ALIKE_EXTRA_H

#include <cstdint>

namespace corpus
{
    void record_extra(std::int64_t value);
} // namespace corpus

#endif /* ENVY_AST_C_CPP_ODR_UNITS_ALIKE_EXTRA_H */
