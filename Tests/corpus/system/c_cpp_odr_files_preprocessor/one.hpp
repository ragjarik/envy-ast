/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: one.hpp
* Description: Header of the whole-program case c_cpp_odr_files_preprocessor.
********************************************************************************
*/

/* R330 (6.2.1) silent: inline functions written alike in two files whose bodies hold
   text the preprocessor writes differently in each.

   Rule 6.2.3 (R332) reports the repetition. Rule 6.2.1 does not compare a body
   holding a string literal any piece of which the preprocessor made -- the literal
   begins with "compiled from ", which it did not make, and ends with the file name,
   which it did -- or a name it pasted together from '__COUNTER__', which counts the
   uses before it in each unit. The bodies are the same; until 2026-10-18 the two
   string literals were read as a difference. */
#ifndef ENVY_AST_C_CPP_ODR_FILES_PREPROCESSOR_ONE_H
#define ENVY_AST_C_CPP_ODR_FILES_PREPROCESSOR_ONE_H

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

    std::int32_t use_one();
    std::int32_t use_two();
} // namespace corpus

#endif /* ENVY_AST_C_CPP_ODR_FILES_PREPROCESSOR_ONE_H */
