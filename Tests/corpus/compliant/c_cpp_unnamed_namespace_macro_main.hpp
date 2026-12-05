/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_unnamed_namespace_macro_main.hpp
* Description: Companion header of c_cpp_unnamed_namespace_macro_main.cpp.
********************************************************************************
*/

/*
 * R397 compliant — the header defines a macro that opens an unnamed namespace but
 * does not expand it. Defining such a macro is not containing a namespace: nothing
 * is declared until the macro is used.
 */
#ifndef ENVY_AST_CORPUS_C_CPP_UNNAMED_NAMESPACE_MACRO_MAIN_HPP
#define ENVY_AST_CORPUS_C_CPP_UNNAMED_NAMESPACE_MACRO_MAIN_HPP

#include <cstdint>

#define ENVY_AST_CORPUS_LOCAL_BLOCK     \
    namespace                         \
    {                                 \
        std::int32_t local_value() { return 7; } \
    }

#endif
