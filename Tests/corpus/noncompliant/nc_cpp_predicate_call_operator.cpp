/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_predicate_call_operator.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 28.3.1 (R472).
********************************************************************************
*/

/*
 * R472 non-compliant — MISRA C++:2023 Rule 28.3.1, a function object used as a predicate
 * whose call operator is not const, and one whose const call operator still writes
 * something that outlives the call.
 *
 * The standard's own second shape first, in envy-ast's words: a comparison class with a
 * call operator that is not const, named as the comparison of a std::set and reported at
 * the class, where the standard marks it, not at the set. On this toolchain the library
 * rejects an ordered container that is used with such a comparison, so set, multiset,
 * map and multimap are declared and nothing more here. Then the same shape handed to an
 * algorithm, to a priority_queue, to list::sort, to a searcher and to the deprecated
 * negators; a lambda declared mutable; a call operator that is a member template, and
 * one inherited from a base; const call operators that write a mutable member, through a
 * reference member, through a pointer member and through a const_cast of this; and
 * std::ref of an object whose call operator writes its own member, of a lambda writing a
 * capture by reference and of a mutable lambda counting in a copy -- for each of those
 * the const clause is not the question, the effect is.
 */
#include <algorithm>
#include <cstdint>
#include <functional>
#include <list>
#include <map>
#include <queue>
#include <set>
#include <vector>

namespace corpus
{
struct Descending   //@ R472
{
    bool operator()(std::int32_t left, std::int32_t right)
    {
        return left > right;
    }
};

std::set<std::int32_t, Descending>                    descending_set;   //@ R340
std::multiset<std::int32_t, Descending>               descending_multiset;   //@ R340
std::map<std::int32_t, std::int32_t, Descending>      descending_map;   //@ R340
std::multimap<std::int32_t, std::int32_t, Descending> descending_multimap;   //@ R340

struct Positive   //@ R472
{
    bool operator()(std::int32_t value)
    {
        return value > 0;
    }
};

struct Earlier   //@ R472
{
    bool operator()(std::int32_t left, std::int32_t right)
    {
        return left < right;
    }
};

struct Generic   //@ R472
{
    template <typename Value>
    bool operator()(const Value& left, const Value& right)
    {
        return left < right;
    }
};

struct Base
{
    bool operator()(std::int32_t value)
    {
        return value != 0;
    }
};

struct Derived : Base   //@ R472
{
};

struct CountsMutable   //@ R472
{
    mutable std::int32_t calls = 0;

    bool operator()(std::int32_t value) const
    {
        calls += 1;
        return value > 0;
    }
};

struct CountsThroughReference   //@ R472
{
    std::int32_t& calls;

    bool operator()(std::int32_t value) const
    {
        ++calls;
        return value > 0;
    }
};

struct CountsThroughPointer   //@ R472
{
    std::int32_t* calls;

    bool operator()(std::int32_t value) const
    {
        *calls = value;
        return value > 0;
    }
};

struct CountsCastAway   //@ R472
{
    std::int32_t calls = 0;

    bool operator()(std::int32_t value) const
    {
        const_cast<CountsCastAway*>(this)->calls = value;   //@ R361
        return value > 0;
    }
};

struct Accumulates   //@ R472
{
    std::int32_t total = 0;

    bool operator()(std::int32_t value)
    {
        total += value;
        return total > 100;
    }
};

struct SameElement   //@ R472
{
    bool operator()(std::int32_t left, std::int32_t right)
    {
        return left == right;
    }
};

struct OddOne   //@ R472
{
    typedef std::int32_t argument_type;
    typedef bool         result_type;

    bool operator()(const std::int32_t& value)
    {
        return (value % 2) != 0;
    }
};

std::int32_t use_objects(std::vector<std::int32_t>& values, std::list<std::int32_t>& items,
                         std::int32_t& seen)
{
    std::priority_queue<std::int32_t, std::vector<std::int32_t>, Earlier> queue;
    queue.push(1);
    std::sort(values.begin(), values.end(), Earlier());
    std::sort(values.begin(), values.end(), Generic());
    items.sort(Earlier());

    const std::vector<std::int32_t> pattern = { 1, 2 };
    const std::default_searcher<std::vector<std::int32_t>::const_iterator, SameElement> searcher(
        pattern.cbegin(), pattern.cend(), SameElement());
    static_cast<void>(searcher);
    static_cast<void>(std::not1(OddOne()));

    std::int32_t found = static_cast<std::int32_t>(std::count_if(values.cbegin(), values.cend(), Positive()));
    found += static_cast<std::int32_t>(std::count_if(values.cbegin(), values.cend(), Derived()));
    found += static_cast<std::int32_t>(std::count_if(values.cbegin(), values.cend(), CountsMutable()));
    found += static_cast<std::int32_t>(
        std::count_if(values.cbegin(), values.cend(), CountsThroughReference{ seen }));
    found += static_cast<std::int32_t>(
        std::count_if(values.cbegin(), values.cend(), CountsThroughPointer{ &seen }));
    found += static_cast<std::int32_t>(std::count_if(values.cbegin(), values.cend(), CountsCastAway()));

    const auto rising = [limit = 0](std::int32_t value) mutable {   //@ R472
        ++limit;
        return value > limit;
    };
    found += static_cast<std::int32_t>(std::count_if(values.cbegin(), values.cend(), rising));
    return found + static_cast<std::int32_t>(queue.top());
}

bool use_wrapped(const std::vector<std::int32_t>& values, std::int32_t& hits)
{
    Accumulates running;
    const auto  tally = [&hits](std::int32_t value) {   //@ R472
        ++hits;
        return value > 0;
    };
    std::int32_t step     = 0;
    auto         counting = [step](std::int32_t value) mutable {   //@ R472
        ++step;
        return value > step;
    };
    const bool by_object  = std::any_of(values.cbegin(), values.cend(), std::ref(running));
    const bool by_lambda  = std::any_of(values.cbegin(), values.cend(), std::ref(tally));
    const bool by_counter = std::any_of(values.cbegin(), values.cend(), std::ref(counting));
    return by_object && by_lambda && by_counter;
}
} // namespace corpus
