/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: b.hpp
* Description: Header of the whole-program case nc_cpp_declared_types.
********************************************************************************
*/

/* The second unit's view of the same entities — and it does not agree. */
#ifndef ENVY_AST_NC_CPP_DECLARED_TYPES_B_H
#define ENVY_AST_NC_CPP_DECLARED_TYPES_B_H

#include <cstdint>

namespace corpus
{
    extern std::int64_t width;   //@ R331 R345

    extern std::int32_t depth[5]; // compliant — the bound is not part of the question   //@ R399

    char measure();   //@ R331 R345

    char sized(char); // compliant — different parameters, so a different function

    [[noreturn]] void halt();   //@ R331

    std::int32_t guarded() noexcept;   //@ R331
    std::int32_t reads();
} // namespace corpus

#endif /* ENVY_AST_NC_CPP_DECLARED_TYPES_B_H */
