/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: header.h
* Description: Header of the whole-program case c_cond_balanced.
********************************************************************************
*/

/* R148 compliant: every conditional opened here is closed here, include guard
 * included. Nothing crosses the file boundary. */
#ifndef ENVY_AST_C_COND_BALANCED_H
#define ENVY_AST_C_COND_BALANCED_H

#if defined(FEATURE_A)
#define FEATURE_A_READY 1
#else
#define FEATURE_A_READY 0
#endif

#ifdef BUILD_DEBUG
#define TRACE_ON 1
#endif

#endif /* ENVY_AST_C_COND_BALANCED_H */
