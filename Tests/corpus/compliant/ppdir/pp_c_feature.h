/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: pp_c_feature.h
* Description: Header included by c_dir_guard_reincluded.c.
********************************************************************************
*/

/* Support file for c_dir_guard_reincluded.c: guarded with an identifier of its own, and
   asking inside the guard whether a macro another header defined is there -- a
   conditional that is not this header's guard, being not the first thing in it. */
#ifndef ENVY_AST_CORPUS_COMPLIANT_PP_C_FEATURE_H
#define ENVY_AST_CORPUS_COMPLIANT_PP_C_FEATURE_H

#ifndef ENVY_AST_CORPUS_COMPLIANT_PP_C_INNER_H
#define FEATURE_EXTRA 1
#else
#define FEATURE_EXTRA 0
#endif

#endif
