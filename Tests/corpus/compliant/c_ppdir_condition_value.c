/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_ppdir_condition_value.c
* Description: Compliant case for MISRA C:2025 Rule 20.8 (R142).
********************************************************************************
*/

/* R142 compliant: every controlling expression comes out as 0 or 1 — written as a
   literal, reached through a macro that holds one, or produced by an operator that
   can yield nothing else.

   The last two groups hold the rule's own amplification: a directive the
   preprocessor never evaluates is outside the rule, whether it was passed over
   because an earlier group was selected or because it sits in excluded source. */
#define ENVY_AST_OFF     0
#define ENVY_AST_ON      1
#define ENVY_AST_ENABLED (ENVY_AST_ON)
#define ENVY_AST_LIMIT   16

#if 0
#endif

#if 1
#endif

#if ENVY_AST_OFF
#endif

/* A macro reached through another macro, and a pair of parentheses around it. */
#if ENVY_AST_ENABLED
#endif

/* A relational operator yields 0 or 1 whatever it is given. */
#if ENVY_AST_LIMIT > 8
#endif

#if defined(ENVY_AST_ABSENT)
#elif !defined(ENVY_AST_LIMIT)
#endif

/* Not evaluated: the first group was selected, so this condition is never asked. */
#if 1
#elif 3
#endif

/* Not evaluated: this one sits inside a region the preprocessor is excluding. */
#if 0
#if 10
#endif
#endif

static int settled(void);                   //@ R207

static int settled(void)                    //@ R207
{
    return ENVY_AST_LIMIT;
}
