/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_scope_distinct.h
* Description: Companion header of c_scope_distinct.c.
********************************************************************************
*/

/* Declarations for c_scope_distinct.c.

   Rule 8.19 says a non-defining external declaration belongs in a header, not
   written into the source file that uses it -- a local copy of an interface can
   drift from the real definition with nothing to notice. Rule 8.4 still wants the
   declaration visible, and including this file is how both are satisfied. */
#ifndef ENVY_AST_CORPUS_C_SCOPE_DISTINCT_H
#define ENVY_AST_CORPUS_C_SCOPE_DISTINCT_H

extern int     engine_exhaust_gas_temperature_sensor_for_bank_raw;   //@ R207
extern int     total_samples;   //@ R207

#endif
