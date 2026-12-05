/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: header.hpp
* Description: Header of the whole-program case c_cpp_limited_visibility.
********************************************************************************
*/

/* Declares the one entity this unit means other translation units to reach, so
   Rule 6.5.1 has nothing to say and the group tests Rules 0.2.1 and 0.2.3 alone. */
#ifndef ENVY_AST_C_CPP_LIMITED_VISIBILITY_HEADER_H
#define ENVY_AST_C_CPP_LIMITED_VISIBILITY_HEADER_H

#include <cstdint>

namespace corpus
{
    std::int32_t accumulate(std::int32_t given);
} // namespace corpus

#endif /* ENVY_AST_C_CPP_LIMITED_VISIBILITY_HEADER_H */
