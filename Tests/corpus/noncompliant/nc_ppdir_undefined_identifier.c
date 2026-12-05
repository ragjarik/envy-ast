/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_ppdir_undefined_identifier.c
* Description: Non-compliant case for MISRA C:2025 Rule 20.9 (R143).
********************************************************************************
*/

/* R143 non-compliant: an identifier in the controlling expression of a
   conditional-inclusion directive that is not defined where the condition is
   evaluated. The preprocessor quietly takes it as zero, so a misspelled or missing
   configuration name never fails the build — it silently selects the other branch,
   and the code that was meant to be compiled simply is not. */
#define ENVY_AST_FEATURE_ENABLED 1

#if ENVY_AST_FEATURE_ENABLD   //@ R143
static int misspelled(void);
#endif

#if ENVY_AST_FEATURE_ENABLED && ENVY_AST_MISSING_LIMIT   //@ R143
static int partly_known(void);
#endif

#if 0
static int excluded(void);
#elif ENVY_AST_NOT_SET   //@ R143
static int chosen_by_accident(void);
#endif

static int present(void);                   //@ R207
static int present(void)                    //@ R207
{
    return ENVY_AST_FEATURE_ENABLED;
}
