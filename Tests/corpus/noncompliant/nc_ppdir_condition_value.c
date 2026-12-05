/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_ppdir_condition_value.c
* Description: Non-compliant case for MISRA C:2025 Rule 20.8 (R142).
********************************************************************************
*/

/* R142 non-compliant: a controlling expression that comes out as a value other than
   0 or 1. The preprocessor has no Boolean type and takes anything non-zero as true,
   so an arithmetic value pressed into service as a condition tells a reader less
   than it appears to — nothing in it separates a genuine test from a count that
   happens not to be zero. */
#define ENVY_AST_LEVEL   2
#define ENVY_AST_ALIAS   ENVY_AST_LEVEL
#define ENVY_AST_WRAPPED (ENVY_AST_ALIAS)

/* A literal written straight into the directive. */
#if 10 //@ R142
/* The condition is the subject here, not what it guards. */
#endif

/* An object-like macro whose replacement list is that constant. */
#if ENVY_AST_LEVEL //@ R142
#endif

/* The same value, reached through a second macro and a pair of parentheses. */
#if ENVY_AST_WRAPPED //@ R142
#endif

/* #elif carries a controlling expression too, and this one is evaluated: the group
   above it was not selected, so the preprocessor has to ask. */
#if 0
#elif 7 //@ R142
#endif

static int settled(void);                   //@ R207

static int settled(void)                    //@ R207
{
    return 0;
}
