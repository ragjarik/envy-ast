/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_thread_object_static.h
* Description: Companion header of c_thread_object_static.c.
********************************************************************************
*/

/* Declarations for c_thread_object_static.c.

   Rule 8.19 says a non-defining external declaration belongs in a header, not
   written into the source file that uses it -- a local copy of an interface can
   drift from the real definition with nothing to notice. Rule 8.4 still wants the
   declaration visible, and including this file is how both are satisfied. */
#ifndef ENVY_AST_CORPUS_C_THREAD_OBJECT_STATIC_H
#define ENVY_AST_CORPUS_C_THREAD_OBJECT_STATIC_H

extern int worker(void *arg);   //@ R207

#endif
