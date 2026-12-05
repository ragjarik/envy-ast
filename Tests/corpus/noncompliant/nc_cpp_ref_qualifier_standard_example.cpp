/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_ref_qualifier_standard_example.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 6.8.4 (R344).
********************************************************************************
*/

/*
 * R344 non-compliant — MISRA C++:2023 Rule 6.8.4, the standard's example written
 * afresh in envy-ast's words.
 *
 * One class with every case the standard's example covers: an lvalue-qualified
 * accessor of a subobject; a const-qualified one with its rvalue overload; an
 * accessor of a reference member, to which the rule does not apply, since the
 * referent belongs to another object; a const-qualified function returning 'this'
 * with a deleted rvalue overload of the same parameters; and the one that is
 * reported, returning '*this' with no qualifier at all — call it on a temporary and
 * the reference dangles at once. Then the standard's member template: qualified
 * 'const &' with a deleted rvalue overload for one parameter type only, so the
 * instantiation for that type is compliant and the one for another is not. Until
 * 2026-10-18 the reference member's accessor was reported too.
 */
#include <cstdint>

namespace corpus
{
struct Meter
{
    explicit Meter(std::int32_t& outside) : count(0), linked(outside)
    {
    }

    std::int32_t& count_of() &
    {
        return count;
    }

    const std::int32_t& count_of_const() const&
    {
        return count;
    }

    std::int32_t count_of_const() &&
    {
        return count;
    }

    std::int32_t& linked_of()
    {
        return linked;
    }

    const Meter* self() const&
    {
        return this;
    }

    void self() const&& = delete;

    Meter& chain()                                      //@ R344
    {
        return *this;
    }

    std::int32_t  count;
    std::int32_t& linked;
};

struct Picker
{
    template <typename T>
    const Picker* pick(T) const&                        //@ R344
    {
        return this;
    }

    void pick(std::int32_t) const&& = delete;
};

bool picks(const Picker& picker)
{
    return (picker.pick(std::int32_t{1}) != nullptr) && (picker.pick(std::int64_t{2}) != nullptr);
}
} // namespace corpus
