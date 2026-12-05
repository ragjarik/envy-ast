/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_unnamed_namespace_macro_main.cpp
* Description: Compliant case for MISRA C++:2023 Rule 10.3.1 (R397).
********************************************************************************
*/

/*
 * R397 compliant, and the false positive this rule is most likely to produce. The
 * macro comes from a header, but it is expanded here, in the implementation file, so
 * the unnamed namespace is in the main file and nothing is reported.
 *
 * A detector testing the *spelling* location would see the macro body in the header
 * and report; the expansion location is what the rule is actually asking about.
 */
#include "c_cpp_unnamed_namespace_macro_main.hpp"

#include <cstdint>

ENVY_AST_CORPUS_LOCAL_BLOCK

namespace corpus_macro_main
{
    std::int32_t total()
    {
        return local_value();
    }
}
