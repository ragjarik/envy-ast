/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: two.hpp
* Description: Header of the whole-program case c_cpp_odr_files_preprocessor.
********************************************************************************
*/

/* The second copy of each definition in one.hpp, written apart from it. two.cpp
   uses '__COUNTER__' once before it gets here. */
#ifndef ENVY_AST_C_CPP_ODR_FILES_PREPROCESSOR_TWO_H
#define ENVY_AST_C_CPP_ODR_FILES_PREPROCESSOR_TWO_H

#include <cstdint>

#define CORPUS_JOIN_PARTS(left, right) left##right //@ R445
#define CORPUS_JOIN(left, right) CORPUS_JOIN_PARTS(left, right)

namespace corpus
{
    constexpr std::int32_t first_slot = __COUNTER__;
} // namespace corpus

namespace corpus
{
    inline const char* origin() //@ R332
    {
        return "compiled from " __FILE__;
    }

    inline const char* built_for() //@ R332
    {
        return "built for " __BASE_FILE__;
    }

    class Tally //@ R332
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

    inline std::int32_t counted(std::int32_t* counter) //@ R332
    {
        const Tally CORPUS_JOIN(tally_, __COUNTER__)(counter);

        return *counter;
    }

    std::int32_t use_one();
    std::int32_t use_two();
} // namespace corpus

#endif /* ENVY_AST_C_CPP_ODR_FILES_PREPROCESSOR_TWO_H */
