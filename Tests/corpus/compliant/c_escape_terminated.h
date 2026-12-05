/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_escape_terminated.h
* Description: Companion header of c_escape_terminated.c.
********************************************************************************
*/

/* Declarations for c_escape_terminated.c.

   Rule 8.19 says a non-defining external declaration belongs in a header, not
   written into the source file that uses it -- a local copy of an interface can
   drift from the real definition with nothing to notice. Rule 8.4 still wants the
   declaration visible, and including this file is how both are satisfied. */
#ifndef ENVY_AST_CORPUS_C_ESCAPE_TERMINATED_H
#define ENVY_AST_CORPUS_C_ESCAPE_TERMINATED_H

extern void take(const char *text);
/* A character parameter, because the arguments are character constants: passing
   one to an int changes essential type category, which is Rule 10.3 and not what
   this fixture is about. A MULTI-character constant is a different matter -- its
   essential type is its standard type -- and the caller casts it. */
extern void take_char(char value);

#endif
