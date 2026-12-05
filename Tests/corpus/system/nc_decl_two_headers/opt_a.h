/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: opt_a.h
* Description: Header of the whole-program case nc_decl_two_headers.
********************************************************************************
*/

/* R041: cfg is declared here and again in opt_b.h — one identifier declared in
   two header files. */
#ifndef ENVY_AST_CORPUS_OPT_A_H
#define ENVY_AST_CORPUS_OPT_A_H

extern int cfg;   //@ R041 R207

#endif
