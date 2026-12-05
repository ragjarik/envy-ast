/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: shared.h
* Description: Header of the whole-program case nc_tentative_in_header.
********************************************************************************
*/

/* R087: this header *defines* the object rather than declaring it — a file-scope
   object with neither an initializer nor 'extern' is a tentative definition, so
   every source file that includes the header creates its own copy. The program
   either fails to link or, under a toolchain that merges them, silently shares
   state that was never meant to be shared.

   The finding is reported once, at the header, however many units include it. */
#ifndef ENVY_AST_CORPUS_TENTATIVE_H
#define ENVY_AST_CORPUS_TENTATIVE_H

int shared_counter;   //@ R042 R087 R207

extern int read_counter(void);   //@ R207

#endif
