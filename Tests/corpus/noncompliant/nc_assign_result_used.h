/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_assign_result_used.h
* Description: Companion header of nc_assign_result_used.c.
********************************************************************************
*/

/* Declarations for nc_assign_result_used.c.

   Rule 8.19 says a non-defining external declaration belongs in a header, not
   written into the source file that uses it -- a local copy of an interface can
   drift from the real definition with nothing to notice. Rule 8.4 still wants the
   declaration visible, and including this file is how both are satisfied. */
#ifndef ENVY_AST_CORPUS_NC_ASSIGN_RESULT_USED_H
#define ENVY_AST_CORPUS_NC_ASSIGN_RESULT_USED_H

extern int fetch(void);   //@ R207

#endif
