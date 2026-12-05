/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_dependent_base_lookup.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 6.4.3 (R336).
********************************************************************************
*/

/*
 * R336 non-compliant — MISRA C++:2023 Rule 6.4.3, the shapes and verdicts of the
 * standard's own example in envy-ast's code. Reader<T> derives from Store<T>, which
 * depends on T, so where Reader is defined Store is not searched and an unqualified name
 * Reader does not declare itself binds to the namespace's. The verdict is the
 * specialization's: Store<int32_t> declares Item, count, limit and red, so each of them
 * is found outside the class there; Store<int16_t> declares Item alone, so count is
 * reported once, from Reader<int32_t>. The two specializations -- one instantiated
 * explicitly, one by a call -- reach one written Item, which is one finding. That the
 * namespace's Item and Store<int32_t>::Item are the same type changes nothing: the name
 * was not found in the base. Label's size_type is the case of a library base: the
 * namespace's alias is uint16_t, std::string's member is its own.
 *
 * The namespace's enumeration is unscoped, which Rule 10.2.2 reports; Store's members
 * hide the namespace's of their names, which is Rule 6.4.1's; and Label's public base
 * has no virtual destructor, which is Rule 15.0.1's.
 */
#include <cstdint>
#include <string>

namespace corpus
{
using Item = std::int32_t;

std::int32_t count()
{
    return 1;
}

const std::int32_t limit = 4;

enum Colour : std::uint8_t   //@ R395
{
    red
};

template <typename T>
struct Store;

template <typename T>
struct Reader : Store<T>
{
    using typename Store<T>::ReadOnly;

    std::int32_t read() const
    {
        const Item     first  = 0;    //@ R336
        const ReadOnly second = 0;    // compliant: the using-declaration brings the base's in
        const Colour   shade  = red;  //@ R336
        static_cast<void>(shade);

        return first + second + count() + limit;   //@ R336 R336
    }
};

template <typename T>
struct Store
{
    using Item     = T;
    using ReadOnly = T const;
    std::int32_t count() const;
    static const std::int32_t limit = 8;   //@ R334
    enum : std::uint8_t
    {
        red   //@ R334
    };
};

template <>
struct Store<std::int16_t>
{
    using Item     = std::int16_t;
    using ReadOnly = std::int16_t const;
};

template struct Reader<std::int32_t>;

std::int32_t read_narrow()
{
    const Reader<std::int16_t> narrow{};

    return narrow.read();
}

using size_type = std::uint16_t;

template <typename Chars>
class Label : public Chars   //@ R415
{
public:
    size_type width;   //@ R336
};

std::size_t measure()
{
    const Label<std::string> label{};

    return sizeof(label.width);
}
} // namespace corpus
