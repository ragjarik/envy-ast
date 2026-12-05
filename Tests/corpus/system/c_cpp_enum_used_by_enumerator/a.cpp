/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: a.cpp
* Description: Source file of the whole-program case c_cpp_enum_used_by_enumerator.
********************************************************************************
*/

/*
 * Compliant for R306, and a permanent regression case.
 *
 * MISRA C++ Rule 0.2.3 counts an enumeration as used when *any of its enumerators*
 * is — the rule says so, and envy-ast's own catalog entry for R306 said so while the
 * detector did not look at enumerators at all. An enumeration whose constants were
 * used throughout the unit was still reported unused.
 *
 * **A system group, not a single file**, because R306 lives in the whole-program
 * phase: an ordinary fixture never reaches it, and a compliant one would then pass
 * vacuously by producing nothing for the wrong reason.
 *
 * No R306 may appear here. Rule 10.2.2 (R395, "declare it enum class") and 10.2.3
 * (R396, "do not use its numeric value") fire on the unscoped form and are marked —
 * they are correct, and they are what an unscoped enumeration costs.
 *
 * The C statement of the same idea, Rule 2.4 (R054), deliberately has no such
 * exemption: it asks whether the *tag* is ever written, and an enumerator use does not
 * write it.
 */
#include "a.hpp"

namespace
{
    // Named nowhere, but both of its enumerators are used below.
    enum UsedViaEnumerator              //@ R395
    {
        UVE_First,
        UVE_Second
    };

    // A scoped enumeration reaches its enumerators through the type name, so this one
    // is used twice over; it is here so the fix is not specific to the unscoped form.
    enum class ScopedChoice : std::int32_t
    {
        Left,
        Right
    };
}

namespace corpus
{
    std::int32_t pick(std::int32_t which)
    {
        std::int32_t result = 0; //@ R302

        if (which == UVE_First)         //@ R396
        {
            result = 1;
        }
        else if (which == UVE_Second)   //@ R396
        {
            result = 2;
        }
        else
        {
            result = 0;
        }

        if (ScopedChoice::Left == static_cast<ScopedChoice>(which))
        {
            result = -result;
        }

        return result;
    }
}
