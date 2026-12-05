/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: api.h
* Description: Header of the whole-program case c_recursion_static_helpers.
********************************************************************************
*/

/* R016 compliant (Rule 17.2): each unit has an internal-linkage helper of the same name. A
   function with internal linkage is an entity of its own unit, so 'helper' in one unit
   calling the external function, and that function calling 'helper' in its own unit, is no
   cycle -- reading the two helpers as one would make one up. */
#ifndef ENVY_AST_CORPUS_API_H
#define ENVY_AST_CORPUS_API_H

#include <stdint.h>

uint32_t api_front(uint32_t n);
uint32_t api_back(uint32_t n);

#endif
