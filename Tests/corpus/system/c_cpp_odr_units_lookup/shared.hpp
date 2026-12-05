/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: shared.hpp
* Description: Header of the whole-program case c_cpp_odr_units_lookup.
********************************************************************************
*/

/* R330 (6.2.1) silent: one definition in a header that two units reach through
   different lookups of the same names.

   one.cpp declares 'using std::size_t;' and 'using std::int64_t;' in namespace corpus
   before the include, so every 'size_t' and 'int64_t' below is found there, through
   the using-declaration; two.cpp declares nothing, and the same names are found as the
   global typedefs. Both name one type, so each unit compiles the same definitions.
   Clang's one-definition hash records how a name was found as well as what it names,
   and read the two copies of every function here as two definitions until the review
   of the batch compared what the names resolve to as well. Record is the control: a
   type was always compared canonically. */
#ifndef ENVY_AST_C_CPP_ODR_UNITS_LOOKUP_SHARED_H
#define ENVY_AST_C_CPP_ODR_UNITS_LOOKUP_SHARED_H

#include <cstddef>
#include <cstdint>

namespace corpus
{
    void sink(int64_t value);

    inline size_t next_index(size_t index)
    {
        return index + 1U;
    }

    inline int64_t widen(std::int32_t value)
    {
        const int64_t copy = value;

        sink(copy);

        return static_cast<int64_t>(copy);
    }

    struct Record
    {
        size_t  length;
        int64_t total;
    };

    std::int32_t use_one();
    std::int32_t use_two();
} // namespace corpus

#endif /* ENVY_AST_C_CPP_ODR_UNITS_LOOKUP_SHARED_H */
