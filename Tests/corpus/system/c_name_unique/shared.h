/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: shared.h
* Description: Header of the whole-program case c_name_unique.
********************************************************************************
*/

/* R068 / R069 compliant: the typedef and the tag are declared once, in a header
   that both source files include — which the rules permit explicitly, since there
   is only one declaration of each name in the program.

   'typedef struct Frame { ... } Frame;' is the pair both rules exempt by name: a
   tag and the typedef declared with it may share a spelling.

   The tag is also *used* — by the self-reference below — because Rule 2.4 asks a
   different question of the same declaration: a tag written nowhere but its own
   typedef could be left off, and the standard's example says so outright. Keeping
   the tag exercised is what lets this fixture stay silent. */
#ifndef ENVY_AST_CORPUS_NAME_UNIQUE_H
#define ENVY_AST_CORPUS_NAME_UNIQUE_H

typedef unsigned int Width;   //@ R207

typedef struct Frame
{
    Width         columns;
    Width         rows;
    struct Frame* next;
} Frame;

extern int alpha_area(void);   //@ R207
extern int beta_perimeter(void);   //@ R207

#endif
