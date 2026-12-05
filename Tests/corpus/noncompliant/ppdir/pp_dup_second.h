/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: pp_dup_second.h
* Description: Header included by 3 corpus files.
********************************************************************************
*/

/* Support file for nc_dir_duplicate_guard.c: reuses the guard identifier of
   pp_dup_first.h, so whichever is included second is skipped in full — SecondType
   never reaches the translation unit at all. */
#ifndef ENVY_AST_CORPUS_PP_SHARED_GUARD
#define ENVY_AST_CORPUS_PP_SHARED_GUARD

typedef int SecondType;

#endif
