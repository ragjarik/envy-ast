/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: one.hpp
* Description: Header of the whole-program case nc_cpp_odr_inline_bodies.
********************************************************************************
*/

/* R330 (6.2.1): an inline function defined in two files with two different bodies.

   An inline function may be defined in every unit that uses it, provided every
   definition is the same; the program may then keep any one copy for every call,
   and nothing is required to check that the copies agree. Each pair below differs
   in its body -- a member function defined in its class, a free function, and one in
   a nested namespace -- so a unit that compiled one body can run the other.

   Rule 6.2.3 (R332) reports the repetition whatever the bodies say. Rule 6.2.1 had
   no fingerprint for an inline function until 2026-10-17, so two copies that
   differed were never told from two that agree; the comparison is Clang's own
   one-definition hash of each definition. */
#ifndef ENVY_AST_NC_CPP_ODR_INLINE_BODIES_ONE_H
#define ENVY_AST_NC_CPP_ODR_INLINE_BODIES_ONE_H

#include <cstdint>

namespace corpus
{
    struct Meter
    {
        std::int32_t value;

        std::int32_t scaled() const
        {
            return value * 2;
        }
    };

    inline std::int32_t clamp_low(std::int32_t given)
    {
        return (given < 0) ? 0 : given;
    }

    namespace detail
    {
        inline std::int32_t offset(std::int32_t given)
        {
            return given + 1;
        }
    } // namespace detail

    std::int32_t use_one();
    std::int32_t use_two();
} // namespace corpus

#endif /* ENVY_AST_NC_CPP_ODR_INLINE_BODIES_ONE_H */
