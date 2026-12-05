/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: shared.hpp
* Description: Header of the whole-program case c_cpp_odr_units_internal.
********************************************************************************
*/

/* R330 (6.2.1) silent: definitions two units compile differently that are not one
   entity at all.

   two.cpp defines CORPUS_WIDE_STEP before the include. A static function and a class
   in an unnamed namespace have internal linkage, so each unit has an entity of its
   own and nothing requires the two to agree. And widen() takes a parameter of a type
   the macro chooses, so the two units declare two overloads -- two entities, each
   defined once -- not two definitions of one.

   Two more since the review of the batch. stretch() takes a parameter of a type
   declared in the unnamed namespace, so each unit's function takes its own unit's
   type: two functions, each defined once, though Clang gives them a linkage that
   reads as external. And the class local to the static function local_bytes()
   belongs to a function that is another entity in each unit, so the class is too. */
#ifndef ENVY_AST_C_CPP_ODR_UNITS_INTERNAL_SHARED_H
#define ENVY_AST_C_CPP_ODR_UNITS_INTERNAL_SHARED_H

#include <cstdint>

#ifdef CORPUS_WIDE_STEP
#define CORPUS_STEP 8
#else
#define CORPUS_STEP 4
#endif

namespace corpus
{
#ifdef CORPUS_WIDE_STEP
    using Step = std::int64_t;
#else
    using Step = std::int32_t;
#endif

    static inline std::int32_t step_size() //@ R338
    {
        return CORPUS_STEP;
    }

    namespace //@ R397
    {
        struct Stride
        {
            Step amount;
        };
    } // namespace

    inline std::int64_t stretch(Stride stride)
    {
        return static_cast<std::int64_t>(stride.amount) * CORPUS_STEP;
    }

    static inline std::int32_t local_bytes() //@ R338
    {
        struct Holder
        {
            Step value;
        };

        return static_cast<std::int32_t>(sizeof(Holder));
    }

    inline std::int64_t widen(Step value)
    {
        return static_cast<std::int64_t>(value) * CORPUS_STEP;
    }

    std::int64_t use_one();
    std::int64_t use_two();
} // namespace corpus

#endif /* ENVY_AST_C_CPP_ODR_UNITS_INTERNAL_SHARED_H */
