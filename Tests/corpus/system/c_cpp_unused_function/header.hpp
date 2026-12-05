/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: header.hpp
* Description: Header of the whole-program case c_cpp_unused_function.
********************************************************************************
*/

/* Declares what the unit means other translation units to reach, so that Rule
   6.5.1 has nothing to say and the group tests Rule 0.2.4 alone. */
#ifndef ENVY_AST_C_CPP_UNUSED_FUNCTION_HEADER_H
#define ENVY_AST_C_CPP_UNUSED_FUNCTION_HEADER_H

#include <cstdint>

namespace corpus
{
    struct Probe
    {
        std::int32_t published() const;

    private:
        std::int32_t scaled() const;

        std::int32_t befriended() const;

        friend std::int32_t peek(const Probe& probe);
    };

    std::int32_t peek(const Probe& probe);

    std::int32_t drive(const Probe& probe);
} // namespace corpus

#endif /* ENVY_AST_C_CPP_UNUSED_FUNCTION_HEADER_H */
