/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_temporary_array.h
* Description: Companion header of nc_temporary_array.c.
********************************************************************************
*/

/* Declarations for nc_temporary_array.c.

   Rule 8.19 says a non-defining external declaration belongs in a header, not
   written into the source file that uses it -- a local copy of an interface can
   drift from the real definition with nothing to notice. Rule 8.4 still wants the
   declaration visible, and including this file is how both are satisfied. */
#ifndef ENVY_AST_CORPUS_NC_TEMPORARY_ARRAY_H
#define ENVY_AST_CORPUS_NC_TEMPORARY_ARRAY_H

extern struct Holder make(void);
extern int           first_of(const int *v);   //@ R207 R207

#endif
