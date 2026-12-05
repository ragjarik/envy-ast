/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_scope_not_distinct.h
* Description: Companion header of nc_scope_not_distinct.c.
********************************************************************************
*/

/* Declarations for nc_scope_not_distinct.c.

   Rule 8.19 says a non-defining external declaration belongs in a header, not
   written into the source file that uses it -- a local copy of an interface can
   drift from the real definition with nothing to notice. Rule 8.4 still wants the
   declaration visible, and including this file is how both are satisfied. */
#ifndef ENVY_AST_CORPUS_NC_SCOPE_NOT_DISTINCT_H
#define ENVY_AST_CORPUS_NC_SCOPE_NOT_DISTINCT_H

extern int     engine_exhaust_gas_temperature_sensor_reading_for_bank_one_value_raw;   //@ R207

#endif
