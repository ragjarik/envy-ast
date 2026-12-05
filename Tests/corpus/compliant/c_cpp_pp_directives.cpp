/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_pp_directives.cpp
* Description: Compliant C++ case: preprocessor directives.
********************************************************************************
*/

/*
 * Compliant for the whole of chapter 19's twin set: every #include is written as
 * a header name, sits above the first declaration, and names a header that guards
 * itself with an identifier of its own; every identifier in a conditional is
 * defined before it is evaluated; no macro uses # or ##; and no macro argument
 * contains anything resembling a directive. What would have been a function-like
 * macro is a constexpr function, which is what Rule 19.0.2 asks for.
 */
#include <cstdint>
#include "ppdir/pp_inner.h"

#define ENVY_AST_FEATURE_ENABLED 1
#define ENVY_AST_WIDTH           32

#if ENVY_AST_FEATURE_ENABLED
namespace corpus
{
using Length = Inner;
#else
using Length = std::int32_t;
#endif

// A constexpr function rather than a function-like macro: Rule 19.0.2 forbids the
// macro, and the function checks its types and evaluates its argument once.
constexpr Length select(Length a, Length b)
{
    return a + b;
}

Length widened(Length value)
{
    return select(value, ENVY_AST_WIDTH);
}

} // namespace corpus