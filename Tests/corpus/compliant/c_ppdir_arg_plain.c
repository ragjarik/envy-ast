/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_ppdir_arg_plain.c
* Description: Compliant case for MISRA C:2025 Rule 20.6 (R140).
********************************************************************************
*/

/* R140 compliant: the conditional is resolved before the macro is invoked, so every
   argument is a plain sequence of tokens and the preprocessor has nothing undefined
   to do with it. This is the rewrite the rule asks for. */
#define ENVY_AST_WIDE 1
#define SELECT(a, b) ((a) + (b))

#if ENVY_AST_WIDE
#define ENVY_AST_STEP 32
#else
#define ENVY_AST_STEP 16
#endif

static int choose(void);                    //@ R207
static int choose(void)                     //@ R207
{
    return SELECT(1, ENVY_AST_STEP);
}

/* An argument spanning several lines is fine as long as no line in it begins with a
   hash — it is the directive that is undefined here, not the line break. */
static int spread(void);                    //@ R207
static int spread(void)                     //@ R207
{
    return SELECT(1,
                  ENVY_AST_STEP
                      + 2);
}
