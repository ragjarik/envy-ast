/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: shared.hpp
* Description: Header of the whole-program case nc_cpp_unnecessary_write_units.
********************************************************************************
*/

/* R302 (C++ 0.1.1) across units. A header's inline function that two units compile is
   one finding at its place. A template's code is reported only where every instantiation
   the unit made agrees, and that agreement is the unit's: one.cpp instantiates pick for
   an int32_t alone, and finds the placeholder overwritten on both paths; two.cpp
   instantiates it for a std::string as well, which is not an object this rule tracks, so
   its instantiations disagree and it says nothing. The finding at the template's place
   is one.cpp's -- which units a run holds decides it. */
#ifndef ENVY_AST_NC_CPP_UNNECESSARY_WRITE_UNITS_SHARED_H
#define ENVY_AST_NC_CPP_UNNECESSARY_WRITE_UNITS_SHARED_H

#include <cstdint>

namespace corpus
{
    std::int32_t produce(std::int32_t seed);

    inline std::int32_t refreshed(std::int32_t seed)
    {
        std::int32_t value = produce(seed);
        value = produce(seed + 1); //@ R302
        return value;
    }

    template<typename T>
    T pick(const T& first, const T& second, bool choose)
    {
        T result = first; //@ R302

        if (choose)
        {
            result = second;
        }
        else
        {
            result = first;
        }

        return result;
    }

    std::int32_t use_one(bool choose);
    std::int32_t use_two(bool choose);
} // namespace corpus

#endif
