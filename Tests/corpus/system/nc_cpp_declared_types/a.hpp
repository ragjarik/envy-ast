/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: a.hpp
* Description: Header of the whole-program case nc_cpp_declared_types.
********************************************************************************
*/

/* R331 (6.2.2): declarations of one entity that give it different types.

   Each translation unit compiles against the type it can see and the linker
   joins them without looking, so a mismatch is undefined behaviour that nothing
   has to diagnose — and nothing can, since no single unit sees both spellings.
   That is why each unit has its own header here, exactly as the standard's own
   example puts the conflicting declarations in separate files.

   Two things that are not part of a type must still agree: the standard names
   [[noreturn]], and an exception specification that differs across units is the
   same kind of trap. */
#ifndef ENVY_AST_NC_CPP_DECLARED_TYPES_A_H
#define ENVY_AST_NC_CPP_DECLARED_TYPES_A_H

#include <cstdint>

namespace corpus
{
    extern std::int32_t width;

    extern std::int32_t depth[]; // an unknown bound is the same type as a known one   //@ R327 R399

    std::int32_t measure();

    std::int32_t sized(std::int32_t);

    void halt();

    std::int32_t guarded();
} // namespace corpus

#endif /* ENVY_AST_NC_CPP_DECLARED_TYPES_A_H */
