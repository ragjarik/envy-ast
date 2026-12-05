/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: fwd.hpp
* Description: Header of the whole-program case c_cpp_odr_units_class_key.
********************************************************************************
*/

/* A forward declaration with the other class-key: one.cpp reads it before shared.hpp,
   which defines Node as a struct. The keyword of an elaborated specifier does not
   change the type it names. */
#ifndef ENVY_AST_C_CPP_ODR_UNITS_CLASS_KEY_FWD_H
#define ENVY_AST_C_CPP_ODR_UNITS_CLASS_KEY_FWD_H

namespace corpus
{
    class Node;
} // namespace corpus

#endif /* ENVY_AST_C_CPP_ODR_UNITS_CLASS_KEY_FWD_H */
