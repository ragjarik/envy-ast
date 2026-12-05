/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: alpha.hpp
* Description: Header of the whole-program case c_cpp_local_entities.
********************************************************************************
*/

/* R330 (6.2.1) and R332 (6.2.3) must say NOTHING here.
 *
 * Two headers of this group each define a block-scope class of the same name,
 * inside a different function, and one translation unit includes both. They are
 * two unrelated types: a class declared at block scope has no linkage, so it is
 * a distinct type from every other one however many share its name, and there is
 * no one-definition question to ask about the pair.
 *
 * Until 2026-09-17 this reported twice -- R332 for both, and R330 as well once
 * the members differed, telling the reader their program has undefined behaviour
 * that cannot arise. It was live in the shipped baseline: fmt's FMT_STRING_IMPL
 * writes exactly this shape and spdlog carried two of them.
 *
 * THE `inline` IS THE POINT OF THE FIXTURE, not decoration. A class local to an
 * inline function answers Clang's VisibleNone rather than None internally, and
 * isExternallyVisible() is true for it -- because the enclosing function may be
 * defined in every unit that includes this header. A fix written against
 * getLinkageInternal() or isExternallyVisible() passes a plain local-class
 * fixture and leaves the real defect exactly where it was. Only
 * getFormalLinkage() folds VisibleNone to None, and only this shape can tell.
 */
#ifndef ENVY_AST_C_CPP_LOCAL_ENTITIES_ALPHA_H
#define ENVY_AST_C_CPP_LOCAL_ENTITIES_ALPHA_H

#include <cstdint>

namespace corpus
{
    inline std::int32_t alpha(std::int32_t given)
    {
        struct Guard
        {
            std::int32_t held;
        };

        enum class Phase : std::int32_t
        {
            phase_entry
        };

        const Guard kept{ given };

        return kept.held + static_cast<std::int32_t>(Phase::phase_entry);
    }
} // namespace corpus

#endif /* ENVY_AST_C_CPP_LOCAL_ENTITIES_ALPHA_H */
