/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: api3.h
* Description: Header of the whole-program case nc_decl_repeated_in_def_file.
********************************************************************************
*/

/* R041 non-compliant: calc is declared here, and the file that defines it
   includes this header and then declares calc again -- MISRA's own example for
   Rule 8.5. One declaration, in one file, is what the rule asks for. */
#ifndef ENVY_AST_CORPUS_API3_H
#define ENVY_AST_CORPUS_API3_H

#include <stdint.h>

int32_t calc3(int32_t x);
extern int32_t g_count3;

#endif
