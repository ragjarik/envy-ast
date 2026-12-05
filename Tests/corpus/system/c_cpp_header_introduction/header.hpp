/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: header.hpp
* Description: Header of the whole-program case c_cpp_header_introduction.
********************************************************************************
*/

/* R337 (6.5.1) compliant: everything with external linkage is introduced in this
   header, and everything that is not wanted outside its own file is given
   internal linkage instead — which is the answer the rule itself prefers. */
#ifndef ENVY_AST_C_CPP_HEADER_INTRODUCTION_HEADER_H
#define ENVY_AST_C_CPP_HEADER_INTRODUCTION_HEADER_H

#include <cstdint>

namespace corpus
{
    std::int32_t bump(std::int32_t count);

    std::int32_t reading(std::int32_t count);
} // namespace corpus

#endif /* ENVY_AST_C_CPP_HEADER_INTRODUCTION_HEADER_H */
