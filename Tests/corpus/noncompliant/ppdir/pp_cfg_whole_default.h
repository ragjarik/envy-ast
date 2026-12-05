/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: pp_cfg_whole_default.h
* Description: Header included by nc_dir_guard_not_taken.c.
********************************************************************************
*/

/* Support file for nc_dir_guard_not_taken.c: a default wrapping the whole file, for a
   value pp_cfg_values.h sets. The file is skipped, but the identifier is a value of that
   header's, not its guard, so nothing here takes a guard another header uses. */
#ifndef ENVY_AST_CORPUS_FEATURE
#define ENVY_AST_CORPUS_FEATURE 0U
#endif
