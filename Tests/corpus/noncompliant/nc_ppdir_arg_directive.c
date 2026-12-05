/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_ppdir_arg_directive.c
* Description: Non-compliant case for MISRA C:2025 Rule 20.6 (R140).
********************************************************************************
*/

/* R140 non-compliant: a macro argument containing what looks like a preprocessing
   directive. What the preprocessor does with a directive inside an argument list is
   undefined, so the argument that arrives may not be the one written — decide the
   value before the macro is invoked.

   The finding is reported at the directive itself, not at the macro invocation, so
   it points at the line that has to change. */
#define ENVY_AST_WIDE 1
#define SELECT(a, b) ((a) + (b))

static int choose(void);                    //@ R207
static int choose(void)                     //@ R207
{
    return SELECT(1,
#if ENVY_AST_WIDE   //@ R140
                  32
#else
                  16
#endif
    );
}
