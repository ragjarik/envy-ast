/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_pp_conditionals.cpp
* Description: Non-compliant case for R435, R441 and R449.
********************************************************************************
*/

/*
 * R435 / R441 / R449 non-compliant — MISRA C++:2023 Rules 19.0.1, 19.1.3, 19.3.5.
 * An identifier that is not defined where a conditional is evaluated is quietly
 * taken as zero, so a misspelling silently selects the other branch (19.1.3); a
 * line beginning with # that is not a valid directive survives inside an excluded
 * region and swallows more source than intended (19.0.1); and tokens that look
 * like a directive inside a macro argument are undefined behaviour (19.3.5).
 */
#include <cstdint>
#define ENVY_AST_FEATURE_ENABLED 1
#define SELECT(a, b) ((a) + (b))         //@ R436

namespace corpus
{
#if ENVY_AST_FEATURE_ENABLD                   //@ R441
std::int32_t misspelled();
#endif

#if ENVY_AST_FEATURE_ENABLED && ENVY_AST_MISSING_LIMIT      //@ R441
std::int32_t partly_known();
#endif

std::int32_t pick()
{
    std::int32_t x = 0;

#ifndef ENVY_AST_FEATURE_ENABLED
    x = 1;
#else1                                      //@ R435
    x = ENVY_AST_FEATURE_ENABLED;
#endif

    return x;
}

std::int32_t choose()
{
    return SELECT(1,
#if ENVY_AST_FEATURE_ENABLED                  //@ R449
                  32
#else
                  16
#endif
    );
}

} // namespace corpus