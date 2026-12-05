/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_sizeof_vla_side_effect.h
* Description: Companion header of nc_sizeof_vla_side_effect.c.
********************************************************************************
*/

/* Declarations for nc_sizeof_vla_side_effect.c.

   Rule 8.19 says a non-defining external declaration belongs in a header, not
   written into the source file that uses it -- a local copy of an interface can
   drift from the real definition with nothing to notice. Rule 8.4 still wants the
   declaration visible, and including this file is how both are satisfied. */
#ifndef ENVY_AST_CORPUS_NC_SIZEOF_VLA_SIDE_EFFECT_H
#define ENVY_AST_CORPUS_NC_SIZEOF_VLA_SIDE_EFFECT_H

extern unsigned bound(void);   //@ R207

#endif
