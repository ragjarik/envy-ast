/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: counter.hpp
* Description: Header of the whole-program case c_cpp_odr_units_preprocessor.
********************************************************************************
*/

/* Uses the preprocessor's counter once, so that the unit including this header
   first counts one more by the time it reaches shared.hpp than the other unit. */
#ifndef ENVY_AST_C_CPP_ODR_UNITS_PREPROCESSOR_COUNTER_H
#define ENVY_AST_C_CPP_ODR_UNITS_PREPROCESSOR_COUNTER_H

#include <cstdint>

namespace corpus
{
    constexpr std::int32_t first_slot = __COUNTER__;
} // namespace corpus

#endif /* ENVY_AST_C_CPP_ODR_UNITS_PREPROCESSOR_COUNTER_H */
