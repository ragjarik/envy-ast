/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: shared.hpp
* Description: Header of the whole-program case c_cpp_odr_units_template.
********************************************************************************
*/

/* R330 (6.2.1) silent: templates two units use differently and compile alike.

   one.cpp makes Slot<std::int32_t> and calls its member template as<>(); two.cpp
   makes Slot<std::int64_t> and never calls as<>(), so on the MSVC target its body is
   not even parsed there. Each specialization is an entity of its own, and an
   instantiation is the compiler's rather than a definition anyone wrote; a template's
   pattern is the same in both units. Nothing here is a second definition of
   anything. */
#ifndef ENVY_AST_C_CPP_ODR_UNITS_TEMPLATE_SHARED_H
#define ENVY_AST_C_CPP_ODR_UNITS_TEMPLATE_SHARED_H

#include <cstdint>

namespace corpus
{
    template <typename T>
    struct Slot
    {
        T value;

        template <typename U>
        U as() const
        {
            return static_cast<U>(value);
        }

        T twice() const
        {
            return value + value;
        }
    };

    template <typename T>
    T larger(T left, T right)
    {
        return (left < right) ? right : left;
    }

    std::int32_t use_one();
    std::int64_t use_two();
} // namespace corpus

#endif /* ENVY_AST_C_CPP_ODR_UNITS_TEMPLATE_SHARED_H */
