/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: walker.hpp
* Description: Header of the whole-program case nc_cpp_recursion_members.
********************************************************************************
*/

// R368 non-compliant (C++ Rule 8.2.10): member functions and namespace-scope functions
// that call each other, one of each pair in each unit.
#ifndef ENVY_AST_CORPUS_WALKER_HPP
#define ENVY_AST_CORPUS_WALKER_HPP

#include <cstdint>

namespace corpus
{
    class Walker
    {
    public:
        std::int32_t down(std::int32_t depth);
        std::int32_t up(std::int32_t depth);
    };

    std::int32_t visit_node(std::int32_t depth);
    std::int32_t visit_edge(std::int32_t depth);
} // namespace corpus

#endif
