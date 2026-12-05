/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: shared.hpp
* Description: Header of the whole-program case nc_cpp_numeric_template_units.
********************************************************************************
*/

/* R352 (C++ 7.0.6) and R351 (C++ 7.0.5) across units: one header template that two units
   instantiate with different types. Each unit judges its own instantiation at the
   template's place, and the message an instantiation is reported with names no types --
   only the role of the operand, or what kind of assignment it is -- so the two units'
   findings are one finding per place, as a header's finding always is (the feasibility
   review's amendment 6). The narrowing return is reported once, though one unit narrows
   a signed value and the other an unsigned one; each operand of the sum once, though one
   unit promotes a uint8_t and the other a uint16_t. */
#ifndef ENVY_AST_NC_CPP_NUMERIC_TEMPLATE_UNITS_SHARED_H
#define ENVY_AST_NC_CPP_NUMERIC_TEMPLATE_UNITS_SHARED_H

#include <cstdint>

namespace corpus
{
    template<typename T>
    std::uint8_t narrowed(T value)
    {
        return value; //@ R352
    }

    template<typename T>
    std::int32_t doubled(T value)
    {
        return value + value; //@ R351 R351
    }

    std::int32_t use_one(std::int16_t s16, std::uint8_t u8);
    std::int32_t use_two(std::uint32_t u32, std::uint16_t u16);
} // namespace corpus

#endif
