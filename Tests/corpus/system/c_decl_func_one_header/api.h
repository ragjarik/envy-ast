/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: api.h
* Description: Header of the whole-program case c_decl_func_one_header.
********************************************************************************
*/

/* R041 compliant: process is declared once, here, and this header is included by
   both its definition and its caller. */
#ifndef ENVY_AST_CORPUS_API_H
#define ENVY_AST_CORPUS_API_H

int process(int x);   //@ R207 R207

#endif
