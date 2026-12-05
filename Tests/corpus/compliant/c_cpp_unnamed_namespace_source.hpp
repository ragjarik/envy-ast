/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_unnamed_namespace_source.hpp
* Description: Companion header of c_cpp_unnamed_namespace_source.cpp.
********************************************************************************
*/

/*
 * R397 compliant — the header declares through a named namespace and contains no
 * unnamed namespace of any kind.
 */
#ifndef ENVY_AST_CORPUS_C_CPP_UNNAMED_NAMESPACE_SOURCE_HPP
#define ENVY_AST_CORPUS_C_CPP_UNNAMED_NAMESPACE_SOURCE_HPP

#include <cstdint>

namespace corpus_source
{
    std::int32_t published();
}

#endif
