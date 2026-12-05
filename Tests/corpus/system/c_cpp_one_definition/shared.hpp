/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: shared.hpp
* Description: Header of the whole-program case c_cpp_one_definition.
********************************************************************************
*/

/* R330 (6.2.1) and R332 (6.2.3) compliant: every entity is implemented in one
   place, and that one place is included by both units.

   This is the case the rules must not confuse with a repetition, and the reason
   the whole-program facts are deduplicated by physical location before anything
   counts them: a header included by two translation units yields one definition,
   not two. */
#ifndef ENVY_AST_C_CPP_ONE_DEFINITION_SHARED_H
#define ENVY_AST_C_CPP_ONE_DEFINITION_SHARED_H

#include <cstdint>

namespace corpus
{
    inline std::int16_t shared = 10;   //@ R340

    struct Sample
    {
        std::int32_t first;
        std::int32_t second;
    };

    inline std::int32_t scaled(std::int32_t given)
    {
        return given * 2;
    }

    template<typename T>
    T twice(T given)
    {
        return static_cast<T>(given + given);
    }

    /* The three template shapes the rules must not read as one entity defined
       several times. Trait's primary template is here; an explicit specialization
       of it is here too; a partial specialization is written in one.cpp; and
       two.cpp asks for Box<std::int32_t> to be instantiated explicitly.

       None of that is a second definition of anything. A specialization is a
       different entity from the template it specializes and from every other
       specialization, and an explicit instantiation is a request that the
       compiler produce the members rather than a place where somebody wrote
       them. */
    template<typename T>
    struct Trait
    {
        static constexpr std::int32_t weight = 0;
    };

    template<>
    struct Trait<double>
    {
        static constexpr std::int32_t weight = 2;
    };

    template<typename T>
    class Box
    {
    public:
        explicit Box(T given) : held(given)
        {
        }

        T get() const
        {
            return held;
        }

    private:
        T held;
    };

    std::int32_t use_one();

    std::int32_t use_two();
} // namespace corpus

#endif /* ENVY_AST_C_CPP_ONE_DEFINITION_SHARED_H */
