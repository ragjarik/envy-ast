/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: api2.h
* Description: Header of the whole-program case c_decl_in_def_file.
********************************************************************************
*/

/* R041 compliant: calc is declared once here, for the files that use it. The file
   that defines it does not include this header but carries its own copy of the
   prototype next to the definition -- the shape an amalgamation has, which inlines
   the declarations beside the definitions in one file. The defining file is left
   out of the count of declaring files for exactly that case, which the user kept on
   2026-10-17 (73.1). */
#ifndef ENVY_AST_CORPUS_API2_H
#define ENVY_AST_CORPUS_API2_H

int calc(int x);   //@ R207 R207

#endif
