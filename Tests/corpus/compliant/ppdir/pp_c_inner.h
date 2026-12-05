/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: pp_c_inner.h
* Description: Header included by c_dir_guard_reincluded.c.
********************************************************************************
*/

/* Support file for c_pp_computed_include.c. Not a test case itself -- only .c and .cpp
   files are registered as cases. Its C++ neighbour pp_inner.h declares the same name
   with a using-declaration, which a C translation unit cannot read. Guarded with an
   identifier of its own, which is what Dir 4.10 asks for. */
#ifndef ENVY_AST_CORPUS_COMPLIANT_PP_C_INNER_H
#define ENVY_AST_CORPUS_COMPLIANT_PP_C_INNER_H

#include <stdint.h>

typedef int32_t Inner;

#endif
