/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: beta.hpp
* Description: Header of the whole-program case c_cpp_local_entities.
********************************************************************************
*/

/* The other half of the pair. Same names as alpha.hpp, different members.
 *
 * Differing members are what separates the two rules: R332 asked only that one
 * entity's implementation appear in two files, while R330 wanted the definitions
 * to disagree as well. So the shape below is the one that used to draw BOTH, and
 * a fixture whose two classes were identical would pin only half of the defect.
 */
#ifndef ENVY_AST_C_CPP_LOCAL_ENTITIES_BETA_H
#define ENVY_AST_C_CPP_LOCAL_ENTITIES_BETA_H

#include <cstdint>

namespace corpus
{
    inline std::int32_t beta(std::int32_t given)
    {
        struct Guard
        {
            std::int32_t held;
            std::int32_t spare;
        };

        enum class Phase : std::int32_t
        {
            phase_exit,
            phase_done
        };

        const Guard kept{ given, given };

        return (kept.held + kept.spare) + static_cast<std::int32_t>(Phase::phase_done);
    }
} // namespace corpus

#endif /* ENVY_AST_C_CPP_LOCAL_ENTITIES_BETA_H */
