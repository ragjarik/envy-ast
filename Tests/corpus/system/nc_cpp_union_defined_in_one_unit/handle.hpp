/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: handle.hpp
* Description: Header of the whole-program case nc_cpp_union_defined_in_one_unit.
********************************************************************************
*/

// R407 (C++ 12.3.1): the project's header declares a union that one source file defines
// and the other only uses, writing the keyword each time. The program defines the
// union, so it is reported once, at the definition in owner.cpp -- not at the keywords
// written here or in user.cpp, although neither of those can see the definition, and
// not where the name is written without the keyword. Until 2026-10-16 each unit
// decided this from its own code alone, and every keyword was reported.
#ifndef ENVY_AST_NC_CPP_UNION_DEFINED_IN_ONE_UNIT_HANDLE_H
#define ENVY_AST_NC_CPP_UNION_DEFINED_IN_ONE_UNIT_HANDLE_H

#include <cstdint>

namespace corpus
{
    union Handle;

    std::int32_t handle_read(const union Handle* value);
    std::int32_t handle_use(const union Handle* value);
} // namespace corpus

#endif
