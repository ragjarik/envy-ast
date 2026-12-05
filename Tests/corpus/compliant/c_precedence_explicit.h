/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_precedence_explicit.h
* Description: Companion header of c_precedence_explicit.c.
********************************************************************************
*/

/* Declarations for c_precedence_explicit.c.

   Rule 8.19 says a non-defining external declaration belongs in a header, not
   written into the source file that uses it -- a local copy of an interface can
   drift from the real definition with nothing to notice. Rule 8.4 still wants the
   declaration visible, and including this file is how both are satisfied. */
#ifndef ENVY_AST_CORPUS_C_PRECEDENCE_EXPLICIT_H
#define ENVY_AST_CORPUS_C_PRECEDENCE_EXPLICIT_H

extern int f(int x, int y);   //@ R207 R207 R207

#endif
