/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_ppdir_defined_identifier.c
* Description: Compliant case for MISRA C:2025 Rule 20.9 (R143).
********************************************************************************
*/

/* R143 compliant: every identifier in a controlling expression is defined where the
   condition is evaluated, or is the operand of 'defined', which cannot require the
   name to exist — that is what the operator is for.

   #ifdef and #ifndef take an identifier rather than a controlling expression, so
   Rule 20.9 does not reach them either. */
#define ENVY_AST_FEATURE_ENABLED 1
#define ENVY_AST_LIMIT           16

#if ENVY_AST_FEATURE_ENABLED
static int enabled(void);                   //@ R207
#endif

#if ENVY_AST_FEATURE_ENABLED && (ENVY_AST_LIMIT > 8)
static int within_limit(void);              //@ R207
#endif

/* 'defined' in both spellings: the operand need not exist. */
#if defined(ENVY_AST_ABSENT)
static int never(void);
#elif defined ENVY_AST_ALSO_ABSENT
static int also_never(void);
#endif

/* The guard idiom the standard shows as compliant: the bare use is reached only
   when the name is known to be defined. */
#if defined(ENVY_AST_ABSENT) && (ENVY_AST_ABSENT == 0)
static int guarded_bare_use(void);
#endif

/* The same thing spelled with a nested directive: inside the outer conditional the
   name really is defined, so nothing is assumed. */
#if defined(ENVY_AST_LIMIT)
#if ENVY_AST_LIMIT > 8
static int nested_known(void);              //@ R207
#endif
#endif

#ifdef ENVY_AST_UNSET
static int not_compiled(void);
#endif

#ifndef ENVY_AST_UNSET
static int compiled(void);                  //@ R207
#endif

static int compiled(void)                   //@ R207
{
    return ENVY_AST_LIMIT;
}
