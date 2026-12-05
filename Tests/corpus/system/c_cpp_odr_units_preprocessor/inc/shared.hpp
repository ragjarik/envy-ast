/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: shared.hpp
* Description: Header of the whole-program case c_cpp_odr_units_preprocessor.
********************************************************************************
*/

/* R330 (6.2.1) silent: one definition that two units compile alike, where only the
   preprocessor's own text says which unit compiled it.

   one.cpp includes this header as "inc/shared.hpp" and two.cpp as
   "./inc/../inc/shared.hpp", so '__FILE__' names it two ways; '__BASE_FILE__' names
   the unit's own source; and two.cpp has used '__COUNTER__' one time fewer by the
   time it gets here. Clang's one-definition hash reads each of those as a difference,
   though the code is the same. So a definition whose body holds one is not compared:
   a string literal any piece of which the preprocessor made -- "from " __FILE__
   begins with one it did not -- and a name it pasted together. The anonymous union
   is compared, and no longer by the place its type was written. */
#ifndef ENVY_AST_C_CPP_ODR_UNITS_PREPROCESSOR_SHARED_H
#define ENVY_AST_C_CPP_ODR_UNITS_PREPROCESSOR_SHARED_H

#include <cstdint>

#define CORPUS_JOIN_PARTS(left, right) left##right //@ R445
#define CORPUS_JOIN(left, right) CORPUS_JOIN_PARTS(left, right)

namespace corpus
{
    inline const char* origin()
    {
        return "compiled from " __FILE__;
    }

    inline const char* built_for()
    {
        return "built for " __BASE_FILE__;
    }

    inline std::int32_t here()
    {
        return __LINE__;
    }

    class Tally
    {
    public:
        explicit Tally(std::int32_t* counter) : counter_(counter)
        {
        }

        Tally(const Tally&)            = delete;
        Tally& operator=(const Tally&) = delete;

        ~Tally()
        {
            ++(*counter_);
        }

    private:
        std::int32_t* counter_;
    };

    inline std::int32_t counted(std::int32_t* counter)
    {
        const Tally CORPUS_JOIN(tally_, __COUNTER__)(counter);

        return *counter;
    }

    struct Cell
    {
        union //@ R407
        {
            std::int32_t whole;
            float        part;
        };
        std::int32_t tag;
    };

    std::int32_t use_one();
    std::int32_t use_two();
} // namespace corpus

#endif /* ENVY_AST_C_CPP_ODR_UNITS_PREPROCESSOR_SHARED_H */
