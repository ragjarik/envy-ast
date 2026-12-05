/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_pp_header_scope.h
* Description: Companion header of nc_pp_header_scope.c.
********************************************************************************
*/

/* Companion header for nc_pp_header_scope.c, and the subject of it: a project header,
   so every rule the preprocessor layer carries is asked of it as of the main file.

   A marker sits after its comment has closed, or before a line comment's backslash: a
   marker inside a block comment would be a finding of its own. */
#ifndef NC_PP_HEADER_SCOPE_H
#define NC_PP_HEADER_SCOPE_H

#include <stdint.h>

typedef int32_t scope_count_t;

#include <stddef.h>                                     //@ R135

/* A block comment holding a second /* opener */        //@ R059
// A line comment that swallows the line below      //@ R060 \
   because it ends in a backslash

/* A trigraph in a comment: ??= */                      //@ R062

#define while(E) for (; (E);)                           //@ R138
/* Rule 20.15 asked the main file only until 2026-10-17, and a project header as well
   since, the user's decision. */
#define _SCOPE_RESERVED 1                               //@ R149
#undef SCOPE_NEVER_DEFINED                              //@ R139
#define SCOPE_JOIN(a, b) a ## b                         //@ R144
#define SCOPE_TEXT(x) #x ## _text                       //@ R144 R145
#define SCOPE_PRODUCT(a, b) ((a) * b)                   //@ R114
/* Rule 20.7 is judged at an expansion, and this one is written here, in the header. */
#define SCOPE_AREA(w, h) SCOPE_PRODUCT(w, h + 1)        //@ R141

#define SCOPE_TWO_MACRO_NAMES_THAT_AGREE_FOR_THE_FIRST_SIXTY_THREE_CHAR_A 1
#define SCOPE_TWO_MACRO_NAMES_THAT_AGREE_FOR_THE_FIRST_SIXTY_THREE_CHAR_B 2   //@ R066

#if 2                                                   //@ R142
#endif

#if SCOPE_UNSET                                         //@ R143
#endif

#if 0
#elsif SCOPE_TYPO                                       //@ R147
#endif

#if UINT32_C(-1) > 5U                                   //@ R080
#endif

#if UINT8_C(1) == 1                                     //@ R081
#endif

#define SCOPE_PICK(a, b) ((a) + (b))

static inline scope_count_t scope_picked(void)
{
    return SCOPE_PICK(1,
#ifdef SCOPE_WIDE                                       //@ R140
                      2
#else
                      3
#endif
    );
}

#endif
