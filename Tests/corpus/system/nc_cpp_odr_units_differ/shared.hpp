/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: shared.hpp
* Description: Header of the whole-program case nc_cpp_odr_units_differ.
********************************************************************************
*/

/* R330 (6.2.1): one definition, written once in this header, that the two units of
   the program compile differently.

   Nothing here is written twice. Each definition sits at one place, and the two
   translation units read it after different text of their own: one.cpp includes
   narrow.hpp first, two.cpp includes wide.hpp and defines CORPUS_WIDE_COUNT. The
   program then holds two definitions of one entity -- a call resolved to another
   overload, a member of another type, an enumerator of another value, a body that
   returns another constant -- and may keep either copy for every use.

   Until 2026-10-18 the whole-program phase kept one copy of each place and never set
   the other unit's beside it. Gauge itself is the same in both units; only its
   member function differs, and is reported alone.

   The review of the batch added five more (section 73.7.6): a literal the header
   writes around a macro naming another string, a local constant the macro sets, a
   local declared through a macro that pastes nothing -- each a body the guard against
   the preprocessor's own text must still compare -- a member of an unnamed
   enumeration that holds another enumerator, and a class local to an inline function,
   which is part of that function's one definition and holds a member of another type.
   Holder is reported and local_size itself is not: its body names the class, and the
   class is what differs. */
#ifndef ENVY_AST_NC_CPP_ODR_UNITS_DIFFER_SHARED_H
#define ENVY_AST_NC_CPP_ODR_UNITS_DIFFER_SHARED_H

#include <cstdint>

#ifdef CORPUS_WIDE_COUNT
#define CORPUS_BUSY_CODE 2
#define CORPUS_LABEL "wide"
#else
#define CORPUS_BUSY_CODE 1
#define CORPUS_LABEL "narrow"
#endif

#define CORPUS_LOCAL(name) const std::int32_t name = CORPUS_BUSY_CODE * 10

namespace corpus
{
    // record_value() is narrow.hpp's function in one unit and wide.hpp's in the other.
    inline void pass_on(std::int64_t value) //@ R330
    {
        record_value(value); //@ R352
    }

#ifdef CORPUS_WIDE_COUNT
    using Count = std::int64_t;
#else
    using Count = std::int32_t;
#endif

    struct Tally //@ R330
    {
        Count        total;
        std::int32_t steps;
    };

    enum class Mode : std::int32_t //@ R330
    {
        idle = 0,
        busy = CORPUS_BUSY_CODE
    };

    inline std::int32_t busy_code() //@ R330
    {
        return CORPUS_BUSY_CODE;
    }

    struct Gauge
    {
        std::int32_t level;

        std::int32_t scaled() const //@ R330
        {
            return level * CORPUS_BUSY_CODE;
        }
    };

    // Only the middle piece of the literal comes from a macro, and none of it from the
    // preprocessor's own text.
    inline const char* label() //@ R330
    {
        return "mode " CORPUS_LABEL " set";
    }

    inline std::int32_t scaled_by(std::int32_t value) //@ R330
    {
        const std::int32_t factor = CORPUS_BUSY_CODE;

        return value * factor;
    }

    inline std::int32_t made_local(std::int32_t value) //@ R330
    {
        CORPUS_LOCAL(limit);

        return value + limit;
    }

    struct Grade //@ R330
    {
        enum : std::int32_t
        {
            low,
#ifdef CORPUS_WIDE_COUNT
            mid,
#endif
            high
        } level;
    };

    inline std::int32_t local_size()
    {
        struct Holder //@ R330
        {
            Count value;
        };

        return static_cast<std::int32_t>(sizeof(Holder));
    }

    std::int32_t use_one();
    std::int32_t use_two();
} // namespace corpus

#endif /* ENVY_AST_NC_CPP_ODR_UNITS_DIFFER_SHARED_H */
