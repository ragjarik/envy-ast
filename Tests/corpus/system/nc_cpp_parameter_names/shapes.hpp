/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: shapes.hpp
* Description: Header of the whole-program case nc_cpp_parameter_names.
********************************************************************************
*/

/* R412 (13.3.3): a parameter given two different names across the declarations
   of one function, or renamed on the way down a hierarchy.

   A parameter's name is the only place the source says what the argument is for.
   Two names for one argument leave a reader to work out which of them describes
   it — and in an override a new name suggests a meaning the base never gave it,
   which is the case the fact set records an override link for. */
#ifndef ENVY_AST_NC_CPP_PARAMETER_NAMES_SHAPES_H
#define ENVY_AST_NC_CPP_PARAMETER_NAMES_SHAPES_H

#include <cstdint>

namespace corpus
{
    void create_rectangle(std::uint32_t height, std::uint32_t width);

    void create_rectangle(std::uint32_t width, std::uint32_t height); //@ R412 R412

    // Compliant — the second declaration leaves the parameter unnamed, which the
    // standard permits alongside naming it identically.
    void measure(std::int32_t depth);

    void measure(std::int32_t);

    class Canvas;

    class Shape
    {
    public:
        virtual ~Shape() = default;

        virtual void draw(const Canvas& destination) = 0;
    };

    class Rectangle : public Shape
    {
    public:
        void draw(const Canvas& canvas) override; //@ R412
    };
} // namespace corpus

#endif /* ENVY_AST_NC_CPP_PARAMETER_NAMES_SHAPES_H */
