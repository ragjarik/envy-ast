/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: header.hpp
* Description: Header of the whole-program case nc_cpp_header_introduction.
********************************************************************************
*/

/* R337 (6.5.1): an entity with external linkage that no header introduces.

   The point is not tidiness. External linkage says another translation unit may
   reach this entity; a header declaration is what lets the compiler compare that
   unit's idea of the interface against this definition. Without one, nothing is
   checked and Rule 6.2.2's undefined behaviour becomes reachable. Where no other
   unit needs it, the answer is the other direction — an unnamed namespace. */
#ifndef ENVY_AST_NC_CPP_HEADER_INTRODUCTION_HEADER_H
#define ENVY_AST_NC_CPP_HEADER_INTRODUCTION_HEADER_H

#include <cstdint>

namespace corpus
{
    extern std::int32_t declared_here; // compliant — introduced in a header

    void published(); // compliant — introduced in a header
} // namespace corpus

#endif /* ENVY_AST_NC_CPP_HEADER_INTRODUCTION_HEADER_H */
