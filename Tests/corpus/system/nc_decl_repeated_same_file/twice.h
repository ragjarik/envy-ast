/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: twice.h
* Description: Header of the whole-program case nc_decl_repeated_same_file.
********************************************************************************
*/

/* R041 (8.5) non-compliant: one file declaring the same external identifiers twice, on
   two lines. The whole-program count is of FILES, so a single file could never exceed
   it; the unit that includes the header sees both declarations. */
#ifndef ENVY_AST_CORPUS_TWICE_H
#define ENVY_AST_CORPUS_TWICE_H

#include <stdint.h>

extern int32_t g_twice;
extern int32_t g_twice;                             //@ R041

int32_t twice_function(int32_t value);
int32_t twice_function(int32_t value);              //@ R041

#endif
