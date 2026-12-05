/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_returned_local_unknown_offset.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 6.8.2 (R342).
********************************************************************************
*/

/*
 * R342 non-compliant — MISRA C++:2023 Rule 6.8.2, the address of a local array moved by an
 * amount envy-ast cannot compute, read as the subscript it spells: 'a + i' is '&a[ i ]' and
 * 'a - i' is '&a[ -i ]', which R342 has always reported, so the caller is handed a pointer
 * into the frame's array on every execution where the amount keeps it there (until then
 * neither rule reported it). Moved forward and back, the integer first, after a constant
 * move that stays within the array, a row of a two-dimensional array, a by-value
 * parameter's array member, through a qualification conversion, a scalar's address, as
 * bytes, and in a returned lambda's init-capture.
 *
 * Unmarked beside them, read as their subscript spellings are: an unknown amount after a
 * constant move -- '( a + i) + 1', as '&a[ i ] + 1' is not asked -- and an unknown amount
 * from a constant move past the end, 'a + 5 + i' of four elements.
 */
#include <cstdint>

namespace corpus
{
    struct Buffer
    {
        std::int32_t cells[4] = {};
    };

    std::int32_t* moved_forward(std::int32_t step)
    {
        std::int32_t numbers[4] = { 0, 1, 2, 3 }; //@ R399

        return numbers + step; //@ R342
    }

    std::int32_t* moved_back(std::int32_t step)
    {
        std::int32_t numbers[4] = { 0, 1, 2, 3 }; //@ R399

        return numbers - step; //@ R342
    }

    std::int32_t* the_integer_first(std::int32_t step)
    {
        std::int32_t numbers[4] = { 0, 1, 2, 3 }; //@ R399

        return step + numbers; //@ R342
    }

    std::int32_t* after_a_constant_move_within(std::int32_t step)
    {
        std::int32_t numbers[4] = { 0, 1, 2, 3 }; //@ R399

        return numbers + 1 + step; //@ R342
    }

    std::int32_t* a_row_moved(std::int32_t step)
    {
        std::int32_t rows[2][3] = {}; //@ R399

        return rows[1] + step; //@ R342
    }

    std::int32_t* a_by_value_parameters_member(Buffer given, std::int32_t step)
    {
        return given.cells + step; //@ R342
    }

    const std::int32_t* through_a_qualification_conversion(std::int32_t step)
    {
        std::int32_t numbers[4] = { 0, 1, 2, 3 }; //@ R399

        return static_cast<const std::int32_t*>(numbers) + step; //@ R342
    }

    std::int32_t* a_scalars_address(std::int32_t step)
    {
        std::int32_t number = 0;

        return &number + step; //@ R342
    }

    char* as_bytes(std::int32_t step)
    {
        std::int32_t number = 0;

        return reinterpret_cast<char*>(&number) + step; //@ R342
    }

    auto captured(std::int32_t step)
    {
        std::int32_t numbers[4] = { 0, 1, 2, 3 }; //@ R399

        return [where = numbers + step]() { return *where; }; //@ R342
    }

    std::int32_t* after_a_constant_move(std::int32_t step)
    {
        std::int32_t numbers[4] = { 0, 1, 2, 3 }; //@ R399

        return (numbers + step) + 1;
    }

    std::int32_t* from_past_the_end(std::int32_t step)
    {
        std::int32_t numbers[4] = { 0, 1, 2, 3 }; //@ R399

        return numbers + 5 + step; //@ R372
    }
} // namespace corpus
