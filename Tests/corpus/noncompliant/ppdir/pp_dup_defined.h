/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: pp_dup_defined.h
* Description: Header included by nc_dir_duplicate_guard_forms.c.
********************************************************************************
*/

#if !defined ( ENVY_AST_CORPUS_PP_SHARED_GUARD )
#define ENVY_AST_CORPUS_PP_SHARED_GUARD

/* Support file for nc_dir_duplicate_guard_forms.c: the second form of a guard, reusing
   the identifier pp_dup_first.h guards itself with. */
#include <stdint.h>

typedef int32_t DefinedType;

#endif
