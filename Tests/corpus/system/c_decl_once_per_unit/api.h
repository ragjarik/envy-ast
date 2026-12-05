/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: api.h
* Description: Header of the whole-program case c_decl_once_per_unit.
********************************************************************************
*/

/* R041 (8.5) compliant: each external identifier declared once, in the header, and the
   file that defines it including that header without repeating anything. A conditional
   that declares one of two alternatives is still one declaration per unit, and a
   block-scope declaration is Rule 8.19's business rather than this one's. */
#ifndef ENVY_AST_CORPUS_API_ONCE_H
#define ENVY_AST_CORPUS_API_ONCE_H

#include <stdint.h>

extern int32_t g_once;
int32_t        once_function(int32_t value);

#ifdef ENVY_AST_CORPUS_WIDE
extern int64_t g_alternative;
#else
extern int32_t g_alternative;
#endif

#endif
