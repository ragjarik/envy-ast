/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_for_cached_bound.h
* Description: Companion header of c_for_cached_bound.c.
********************************************************************************
*/

/* Declarations for c_for_cached_bound.c.

   Rule 8.19 says a non-defining external declaration belongs in a header, not
   written into the source file that uses it -- a local copy of an interface can
   drift from the real definition with nothing to notice. Rule 8.4 still wants the
   declaration visible, and including this file is how both are satisfied. */
#ifndef ENVY_AST_CORPUS_C_FOR_CACHED_BOUND_H
#define ENVY_AST_CORPUS_C_FOR_CACHED_BOUND_H

#include <stdint.h>

extern uint32_t row_count(void);

#endif
