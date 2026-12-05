/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: pp_xmacro_list.h
* Description: Header included by nc_dir_guard_not_taken.c.
********************************************************************************
*/

/* Support file for nc_dir_guard_not_taken.c: an X-macro list, read once per use with
   the entry macro defined by the file that includes it. The opening test only refuses
   a use with no entry macro. */
#ifndef ENVY_AST_CORPUS_ENTRY
#error "define ENVY_AST_CORPUS_ENTRY before including pp_xmacro_list.h"
#endif
ENVY_AST_CORPUS_ENTRY( 1U )
ENVY_AST_CORPUS_ENTRY( 2U )
ENVY_AST_CORPUS_ENTRY( 3U )
