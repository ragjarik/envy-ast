/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: b.hpp
* Description: Header of the whole-program case c_cpp_declared_types.
********************************************************************************
*/

/* The second unit's view, and it agrees — including the overload, which is a
   different function rather than a second opinion about this one. */
#ifndef ENVY_AST_C_CPP_DECLARED_TYPES_B_H
#define ENVY_AST_C_CPP_DECLARED_TYPES_B_H

#include <cstdint>

namespace corpus
{
    std::int32_t measure();

    char sized(char);

    [[noreturn]] void halt();

    std::int32_t guarded() noexcept;
    std::int32_t reads();
} // namespace corpus

#endif /* ENVY_AST_C_CPP_DECLARED_TYPES_B_H */
