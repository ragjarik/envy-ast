/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_incr_with_call.h
* Description: Companion header of nc_incr_with_call.c.
********************************************************************************
*/

/* Declarations for nc_incr_with_call.c.

   Rule 8.19 says a non-defining external declaration belongs in a header, not
   written into the source file that uses it -- a local copy of an interface can
   drift from the real definition with nothing to notice. Rule 8.4 still wants the
   declaration visible, and including this file is how both are satisfied. */
#ifndef ENVY_AST_CORPUS_NC_INCR_WITH_CALL_H
#define ENVY_AST_CORPUS_NC_INCR_WITH_CALL_H

extern int probe(void);   //@ R207
extern void consume(int v);   //@ R207

#endif
