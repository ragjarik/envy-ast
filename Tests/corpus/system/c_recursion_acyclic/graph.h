/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: graph.h
* Description: Header of the whole-program case c_recursion_acyclic.
********************************************************************************
*/

/* R016 compliant (Rule 17.2): calls that join and part again without ever returning to
   where they started, across two units. */
#ifndef ENVY_AST_CORPUS_GRAPH_H
#define ENVY_AST_CORPUS_GRAPH_H

#include <stdint.h>

uint32_t graph_leaf(uint32_t n);
uint32_t graph_left(uint32_t n);
uint32_t graph_right(uint32_t n);
uint32_t graph_top(uint32_t n);

#endif
