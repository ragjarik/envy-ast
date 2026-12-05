/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_escape_unterminated.h
* Description: Companion header of nc_escape_unterminated.c.
********************************************************************************
*/

/* Declarations for nc_escape_unterminated.c.

   Rule 8.19 says a non-defining external declaration belongs in a header, not
   written into the source file that uses it -- a local copy of an interface can
   drift from the real definition with nothing to notice. Rule 8.4 still wants the
   declaration visible, and including this file is how both are satisfied. */
#ifndef ENVY_AST_CORPUS_NC_ESCAPE_UNTERMINATED_H
#define ENVY_AST_CORPUS_NC_ESCAPE_UNTERMINATED_H

extern void take(const char *text);
/* A character parameter, because the arguments are character constants: passing
   one to an int changes essential type category, which is Rule 10.3 and not what
   this fixture is about. A MULTI-character constant is a different matter -- its
   essential type is its standard type -- and the caller casts it. */
extern void take_char(char value);

#endif
