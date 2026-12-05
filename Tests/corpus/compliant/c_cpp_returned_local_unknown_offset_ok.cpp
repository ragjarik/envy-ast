/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_returned_local_unknown_offset_ok.cpp
* Description: Compliant case for MISRA C++:2023 Rule 6.8.2 (R342).
********************************************************************************
*/

/*
 * R342 compliant — MISRA C++:2023 Rule 6.8.2, an address moved by an amount envy-ast cannot
 * compute where the address is not the frame's: a pointer parameter, a static array, a
 * static local array, a local pointer variable's value, a member array of the object a
 * member function is called on, an array a pointer parameter reaches, a reference to the
 * caller's array, and a local array's moved address compared, which hands back a truth
 * value.
 */
#include <cstdint>

namespace corpus
{
    std::int32_t g_numbers[4] = {}; //@ R340 R399

    std::int32_t* a_pointer_parameter(std::int32_t* given, std::int32_t step)
    {
        return given + step;
    }

    std::int32_t* a_static_array(std::int32_t step)
    {
        return g_numbers + step;
    }

    const std::int32_t* a_static_local_array(std::int32_t step)
    {
        static const std::int32_t numbers[4] = { 0, 1, 2, 3 }; //@ R399

        return numbers + step;
    }

    std::int32_t* a_pointer_variables_value(std::int32_t step)
    {
        std::int32_t* held = g_numbers;

        return held + step;
    }

    struct Buffer
    {
        std::int32_t cells[4] = {};

        std::int32_t* cell(std::int32_t step)
        {
            return cells + step;
        }
    };

    std::int32_t* reached_through_a_pointer(Buffer* given, std::int32_t step)
    {
        return given->cells + step;
    }

    std::int32_t* the_callers_array(std::int32_t (&given)[4], std::int32_t step)
    {
        return given + step;
    }

    bool compared(std::int32_t step)
    {
        std::int32_t numbers[4] = { 0, 1, 2, 3 }; //@ R399

        return (numbers + step) != &numbers[3];
    }
} // namespace corpus
