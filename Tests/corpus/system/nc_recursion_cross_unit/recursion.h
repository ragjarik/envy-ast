/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: recursion.h
* Description: Header of the whole-program case nc_recursion_cross_unit.
********************************************************************************
*/

/* R016 non-compliant (Rule 17.2): two functions in two translation units that call each
   other. Neither unit sees a call back to the function it defines, so this was reported by
   nothing until 2026-10-17 -- and the whole-program phase is where it is seen. */
#ifndef ENVY_AST_CORPUS_RECURSION_H
#define ENVY_AST_CORPUS_RECURSION_H

#include <stdint.h>

uint32_t walk_tree(uint32_t depth);
uint32_t walk_leaf(uint32_t depth);

#endif
