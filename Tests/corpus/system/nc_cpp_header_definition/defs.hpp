/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: defs.hpp
* Description: Header of the whole-program case nc_cpp_header_definition.
********************************************************************************
*/

/* R333 (6.2.4): a header that implements a non-inline entity with external
   linkage. Include it in two translation units and every such definition is
   duplicated — the one-definition rule is broken, and the behaviour is undefined.

   The exemptions all say the same thing in different words: the language already
   requires every definition of this entity to be identical, so duplicating it is
   safe. 'inline' says so outright, a member function written in its class body
   and a constexpr object say it implicitly, and a template is meant to be seen
   wherever it is instantiated. */
#ifndef ENVY_AST_NC_CPP_HEADER_DEFINITION_DEFS_H
#define ENVY_AST_NC_CPP_HEADER_DEFINITION_DEFS_H

#include <cstdint>

namespace corpus
{
    void f1(); // a declaration, not a definition — outside the rule

    void f2()   //@ R333
    {
    }

    inline void f3() // compliant — inline
    {
    }

    template<typename T>
    void f4(T) // compliant — a template is implicitly inline
    {
    }

    std::int32_t a;   //@ R333 R340

    constexpr auto ans{ 42 }; // compliant — constexpr, so no external linkage

    struct X
    {
        std::int32_t             value; // compliant — a data member has no linkage
        inline static const auto b{ 2 }; // compliant — external linkage, but inline

        void inside() // compliant — defined in the class body, so implicitly inline
        {
        }

        void outside();
    };

    void X::outside()   //@ R333
    {
    }

    void use_them();
} // namespace corpus

#endif /* ENVY_AST_NC_CPP_HEADER_DEFINITION_DEFS_H */
