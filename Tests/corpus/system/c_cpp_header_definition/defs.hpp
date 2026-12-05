/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: defs.hpp
* Description: Header of the whole-program case c_cpp_header_definition.
********************************************************************************
*/

/* R333 (6.2.4) compliant: the header declares, and implements only what the
   language guarantees will be identical in every translation unit that includes
   it — an inline function, a member function written in its class body, a
   template, and a constexpr object with no external linkage. */
#ifndef ENVY_AST_C_CPP_HEADER_DEFINITION_DEFS_H
#define ENVY_AST_C_CPP_HEADER_DEFINITION_DEFS_H

#include <cstdint>

namespace corpus
{
    void declared_only();

    inline void implemented_inline()
    {
    }

    template<typename T>
    T twice(T given)
    {
        return given + given;
    }

    constexpr auto limit{ 42 };

    struct Gauge
    {
        std::int32_t reading;

        void reset()
        {
            reading = 0;
        }

        std::int32_t doubled() const;
    };

    inline std::int32_t Gauge::doubled() const
    {
        return twice(reading);
    }

    std::int32_t use_them();
} // namespace corpus

#endif /* ENVY_AST_C_CPP_HEADER_DEFINITION_DEFS_H */
