/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_ppdir_invalid_skipped.c
* Description: Non-compliant case for MISRA C:2025 Rule 20.13 (R147).
********************************************************************************
*/

/* R147 non-compliant: a line beginning with '#' that is not a valid preprocessing
   directive, inside a region the preprocessor is excluding. In live code the
   compiler rejects such a line outright, so the excluded block is the only place
   one can survive — and that is exactly where the damage is done, because the
   exclusion then swallows more source than was intended.

   This is the standard's own example: the '#else' was mistyped, so everything down
   to the '#endif' is excluded rather than just the first branch. */
#define ENVY_AST_DEFINED 2

static int pick(void);                      //@ R207
static int pick(void)                       //@ R207
{
    int x = 0;                              //@ R207

#ifndef ENVY_AST_DEFINED
    x = 1;
#else1        //@ R147
    x = ENVY_AST_DEFINED;
#endif

    return x;
}
