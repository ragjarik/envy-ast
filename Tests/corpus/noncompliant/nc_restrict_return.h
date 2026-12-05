/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_restrict_return.h
* Description: Companion header of nc_restrict_return.c.
********************************************************************************
*/

/* Declarations for nc_restrict_return.c.

   Rule 8.19 says a non-defining external declaration belongs in a header, not
   written into the source file that uses it -- a local copy of an interface can
   drift from the real definition with nothing to notice. Rule 8.4 still wants the
   declaration visible, and including this file is how both are satisfied. */
#ifndef ENVY_AST_CORPUS_NC_RESTRICT_RETURN_H
#define ENVY_AST_CORPUS_NC_RESTRICT_RETURN_H

extern int g_pool[4];   //@ R207

#endif
