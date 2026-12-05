/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: shared.hpp
* Description: Header of the whole-program case c_cpp_odr_units_class_key.
********************************************************************************
*/

/* R330 (6.2.1) silent: types in a header that two units compile alike, one of the
   units having declared one of them first with the other class-key.

   A canonical class type is printed with the keyword of the class's first
   declaration, so a member pointing at Node, an array of them and a base were spelled
   'class corpus::Node' in one.cpp and 'struct corpus::Node' in two.cpp, and Holder,
   Pair and Branch read as defined differently until the review of the batch printed
   types as C++ prints them, with no keyword. */
#ifndef ENVY_AST_C_CPP_ODR_UNITS_CLASS_KEY_SHARED_H
#define ENVY_AST_C_CPP_ODR_UNITS_CLASS_KEY_SHARED_H

#include <cstdint>

namespace corpus
{
    struct Node
    {
        std::int32_t value;
    };

    struct Holder
    {
        Node*        next;
        std::int32_t count;
    };

    struct Pair
    {
        Node nodes[2];
    };

    struct Branch : Node
    {
        std::int32_t depth;
    };

    inline std::int32_t value_of(const Holder& holder)
    {
        const Node* node = holder.next;

        return node->value + holder.count;
    }

    std::int32_t use_one();
    std::int32_t use_two();
} // namespace corpus

#endif /* ENVY_AST_C_CPP_ODR_UNITS_CLASS_KEY_SHARED_H */
