/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: a.hpp
* Description: Header of the whole-program case c_cpp_declared_types.
********************************************************************************
*/

/* R331 (6.2.2) compliant: every declaration of an entity agrees on its type and
   on the two specifiers that are not part of one but must still match. */
#ifndef ENVY_AST_C_CPP_DECLARED_TYPES_A_H
#define ENVY_AST_C_CPP_DECLARED_TYPES_A_H

#include <cstdint>

namespace corpus
{
    std::int32_t measure();

    std::int32_t sized(std::int32_t);

    [[noreturn]] void halt();

    std::int32_t guarded() noexcept;
} // namespace corpus

#endif /* ENVY_AST_C_CPP_DECLARED_TYPES_A_H */
