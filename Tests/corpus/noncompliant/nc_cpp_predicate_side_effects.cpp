/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_predicate_side_effects.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 28.3.1 (R472).
********************************************************************************
*/

/*
 * R472 non-compliant — MISRA C++:2023 Rule 28.3.1, a predicate whose body leaves a
 * persistent side effect: it writes an object that outlives the call, or reads a
 * volatile one. The library may copy a predicate and calls it as often, and in whatever
 * order, it chooses, so such an effect has no settled meaning.
 *
 * The standard's own shape first, in envy-ast's words: a lambda handed to std::any_of
 * that counts, through a capture by reference, the elements it accepts -- reported at
 * the lambda, where the standard marks it. Then the other ways an object outlives the
 * call: a default capture by reference, the lambda's own static, an object of namespace
 * scope, a thread_local, a member reached through a captured this, the pointee of a
 * pointer captured by copy, a lambda held in a variable before it is passed, an
 * overloaded compound assignment and increment on captured objects, a write through a
 * local reference bound to a capture, and a volatile object read. And the positions the
 * library clause names besides the last argument of an algorithm: replace_if's
 * predicate, which is second from last, list::remove_if, condition_variable::wait and
 * an overload taking an execution policy.
 */
#include <algorithm>
#include <condition_variable>
#include <cstdint>
#include <execution>
#include <list>
#include <mutex>
#include <string>
#include <vector>

namespace corpus
{
std::int32_t              accepted_total = 0;   //@ R340
thread_local std::int32_t accepted_here  = 0;   //@ R340
volatile std::int32_t     threshold      = 0;   //@ R340

bool contains_marker(const std::vector<std::int32_t>& values, std::int32_t& seen)
{
    return std::any_of(values.cbegin(), values.cend(), [&seen](std::int32_t value) {   //@ R472
        bool found = false;
        if (value == 3)
        {
            ++seen;
            found = true;
        }
        return found;
    });
}

std::int32_t first_positive(const std::vector<std::int32_t>& values)
{
    std::int32_t tested = 0;
    const auto   found  = std::find_if(values.cbegin(), values.cend(), [&](std::int32_t value) {   //@ R472
        tested += 1;
        return value > 0;
    });
    return (found == values.cend()) ? tested : *found;
}

bool own_static(const std::vector<std::int32_t>& values)
{
    return std::none_of(values.cbegin(), values.cend(), [](std::int32_t value) {   //@ R472
        static std::int32_t calls = 0;   //@ R339
        ++calls;
        return value == calls;
    });
}

bool namespace_object(const std::vector<std::int32_t>& values)
{
    return std::all_of(values.cbegin(), values.cend(), [](std::int32_t value) {   //@ R472
        accepted_total = value;
        return value != 0;
    });
}

bool thread_object(const std::vector<std::int32_t>& values)
{
    return std::all_of(values.cbegin(), values.cend(), [](std::int32_t value) {   //@ R472
        accepted_here = value;
        return value != 0;
    });
}

class Tally
{
public:
    std::int32_t count_large(const std::vector<std::int32_t>& values)
    {
        return static_cast<std::int32_t>(
            std::count_if(values.cbegin(), values.cend(), [this](std::int32_t value) {   //@ R472
                ++visits;
                return value > 100;
            }));
    }

private:
    std::int32_t visits = 0;
};

bool through_pointer(const std::vector<std::int32_t>& values, std::int32_t* last)
{
    return std::any_of(values.cbegin(), values.cend(), [last](std::int32_t value) {   //@ R472
        *last = value;
        return value < 0;
    });
}

bool held_first(const std::vector<std::int32_t>& values, std::int32_t& largest)
{
    const auto test = [&largest](std::int32_t value) {   //@ R472
        largest = value;
        return value > 10;
    };
    return std::any_of(values.cbegin(), values.cend(), test);
}

bool overloaded_writes(const std::vector<std::string>& words, std::string& log,
                       std::vector<std::string>::const_iterator& cursor)
{
    const bool joined = std::any_of(words.cbegin(), words.cend(), [&log](const std::string& word) {   //@ R472
        log += word;
        return word.empty();
    });
    const bool moved = std::any_of(words.cbegin(), words.cend(), [&cursor](const std::string& word) {   //@ R472
        ++cursor;
        return word.empty();
    });
    return joined && moved;
}

bool through_reference(const std::vector<std::int32_t>& values, std::int32_t& count)
{
    return std::any_of(values.cbegin(), values.cend(), [&count](std::int32_t value) {   //@ R472
        std::int32_t& alias = count;
        alias               = value;
        return value > 0;
    });
}

bool volatile_read(const std::vector<std::int32_t>& values)
{
    return std::any_of(values.cbegin(), values.cend(), [](std::int32_t value) { return value > threshold; });   //@ R472
}

void other_positions(std::vector<std::int32_t>& values, std::list<std::int32_t>& items,
                     std::int32_t& replaced, std::int32_t& removed)
{
    std::replace_if(
        values.begin(), values.end(),
        [&replaced](std::int32_t value) {   //@ R472
            ++replaced;
            return value < 0;
        },
        0);
    items.remove_if([&removed](std::int32_t value) {   //@ R472 R476
        ++removed;
        return value == 0;
    });
}

std::mutex              guard;   //@ R340
std::condition_variable ready_signal;   //@ R340
bool                    ready  = false;   //@ R340
std::int32_t            wakeup = 0;   //@ R340

void wait_ready()
{
    std::unique_lock<std::mutex> lock(guard);
    ready_signal.wait(lock, [] {   //@ R472
        ++wakeup;
        return ready;
    });
}

bool with_policy(const std::vector<std::int32_t>& values, std::int32_t& seen)
{
    return std::find_if(std::execution::seq, values.cbegin(), values.cend(), [&seen](std::int32_t value) {   //@ R472
        seen = value;
        return value == 7;
    }) != values.cend();
}
} // namespace corpus
