/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: grid.h
* Description: Header of the whole-program case c_align_header_ok.
********************************************************************************
*/

/* Declares shared_grid with an explicit alignment; the definition matches it. */
#ifndef ENVY_AST_CORPUS_GRID_H
#define ENVY_AST_CORPUS_GRID_H

extern _Alignas(16) int shared_grid[4];   //@ R207

#endif
