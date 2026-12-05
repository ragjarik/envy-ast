/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: shared.hpp
* Description: Header of the whole-program case c_cpp_odr_units_alike.
********************************************************************************
*/

/* R330 (6.2.1) silent: one definition in a header that two units compile alike.

   The units read this header after different text of their own -- one.cpp includes
   extra.hpp and defines a macro first, two.cpp defines the same macro to another
   value -- and none of it reaches a definition here, so each unit compiles the same
   definitions: a function calling an overload both units see, a structure, a member
   function, an enumeration and a structure holding an anonymous union. Rule 6.2.1
   compares every unit's copy at each place and finds them the same. */
#ifndef ENVY_AST_C_CPP_ODR_UNITS_ALIKE_SHARED_H
#define ENVY_AST_C_CPP_ODR_UNITS_ALIKE_SHARED_H

#include <cstdint>

namespace corpus
{
    void record_value(std::int64_t value);

    inline void pass_on(std::int64_t value)
    {
        record_value(value);
    }

    struct Tally
    {
        std::int32_t total;
        std::int32_t steps;

        std::int32_t mean() const
        {
            return (steps == 0) ? 0 : (total / steps);
        }
    };

    enum class Mode : std::int32_t
    {
        idle = 0,
        busy = 1
    };

    struct Cell
    {
        union //@ R407
        {
            std::int32_t whole;
            float        part;
        };
        std::int32_t tag;
    };

    std::int32_t use_one();
    std::int32_t use_two();
} // namespace corpus

#endif /* ENVY_AST_C_CPP_ODR_UNITS_ALIKE_SHARED_H */
