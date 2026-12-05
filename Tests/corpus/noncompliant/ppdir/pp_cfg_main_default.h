/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: pp_cfg_main_default.h
* Description: Header included by nc_dir_guard_not_taken.c.
********************************************************************************
*/

/* Support file for nc_dir_guard_not_taken.c: a default wrapping the whole file in the
   second form, for a value the main file sets before including it. A main file is
   never included, so it takes no header's guard. */
#if !defined ( ENVY_AST_CORPUS_QUEUE_LEN )
#define ENVY_AST_CORPUS_QUEUE_LEN 8U
#endif
