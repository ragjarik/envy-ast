/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: shapes.hpp
* Description: Header of the whole-program case c_cpp_parameter_names.
********************************************************************************
*/

/* R412 (13.3.3) compliant: every declaration either names a parameter the same
   way as the others or leaves it unnamed, and the override keeps the base's
   names. */
#ifndef ENVY_AST_C_CPP_PARAMETER_NAMES_SHAPES_H
#define ENVY_AST_C_CPP_PARAMETER_NAMES_SHAPES_H

#include <cstdint>

namespace corpus
{
    void create_rectangle(std::uint32_t height, std::uint32_t width);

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
        void draw(const Canvas& destination) override;
    };
} // namespace corpus

#endif /* ENVY_AST_C_CPP_PARAMETER_NAMES_SHAPES_H */
