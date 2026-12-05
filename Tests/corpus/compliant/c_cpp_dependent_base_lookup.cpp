/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_dependent_base_lookup.cpp
* Description: Compliant case for MISRA C++:2023 Rule 6.4.3 (R336).
********************************************************************************
*/

/*
 * R336 compliant — MISRA C++:2023 Rule 6.4.3, the compliant forms the standard's own
 * example gives, in envy-ast's code: the namespace's names written qualified, the base's
 * named through its own name or through this->, and a base name a using-declaration
 * brings into the class. Then a dependent base that declares none of the names used,
 * and a base that is not dependent, whose members lookup does find where the template
 * is defined.
 */
#include <cstdint>

namespace corpus
{
using Item = std::int32_t;

inline std::int32_t count()
{
    return 1;
}

template <typename T>
struct Store
{
    using Item = T;

    std::int32_t count() const
    {
        return 2;
    }

    std::int32_t size() const
    {
        return 3;
    }
};

template <typename T>
struct Reader : Store<T>
{
    using Store<T>::size;

    std::int32_t read_qualified() const
    {
        const corpus::Item            outer = 0;
        const typename Store<T>::Item inner = 0;

        return outer + static_cast<std::int32_t>(inner) + corpus::count() + this->count() +
               size();
    }
};

template <typename T>
struct Plain
{
    std::int32_t other() const
    {
        return 4;
    }
};

template <typename T>
struct Unrelated : Plain<T>
{
    std::int32_t f() const
    {
        const Item value = 0;

        return value + count();
    }
};

struct Concrete
{
    using Item = std::int64_t;

    std::int32_t count() const
    {
        return 5;
    }
};

template <typename T>
struct Fixed : Concrete
{
    std::int64_t f() const
    {
        const Item value = 0;

        return value + count();
    }
};

template struct Reader<std::int32_t>;
template struct Unrelated<std::int32_t>;
template struct Fixed<std::int32_t>;
} // namespace corpus
