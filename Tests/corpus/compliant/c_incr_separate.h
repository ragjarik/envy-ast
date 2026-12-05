/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_incr_separate.h
* Description: Companion header of c_incr_separate.c.
********************************************************************************
*/

/* Declarations for c_incr_separate.c.

   Rule 8.19 says a non-defining external declaration belongs in a header, not
   written into the source file that uses it -- a local copy of an interface can
   drift from the real definition with nothing to notice. Rule 8.4 still wants the
   declaration visible, and including this file is how both are satisfied. */
#ifndef ENVY_AST_CORPUS_C_INCR_SEPARATE_H
#define ENVY_AST_CORPUS_C_INCR_SEPARATE_H

extern int probe(void);   //@ R207

#endif
