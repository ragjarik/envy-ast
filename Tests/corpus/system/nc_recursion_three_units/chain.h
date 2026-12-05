/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: chain.h
* Description: Header of the whole-program case nc_recursion_three_units.
********************************************************************************
*/

/* R016 non-compliant (Rule 17.2): a cycle of three functions, one in each of three units.
   The function that only enters the cycle is not in it and is not reported. */
#ifndef ENVY_AST_CORPUS_CHAIN_H
#define ENVY_AST_CORPUS_CHAIN_H

#include <stdint.h>

uint32_t chain_first(uint32_t n);
uint32_t chain_second(uint32_t n);
uint32_t chain_third(uint32_t n);
uint32_t chain_entry(uint32_t n);

#endif
