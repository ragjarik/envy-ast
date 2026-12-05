/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_ppdir_includes_first.c
* Description: Compliant case for MISRA C:2025 Rule 20.1 (R135).
********************************************************************************
*/

/* R135 compliant: every #include is preceded only by comments and other
   preprocessing directives, so the file's dependencies are visible in one place.

   Conditional inclusion between the includes is fine — a directive is exactly what
   the rule permits there. */
/* A comment before an include is explicitly allowed. */
#include <stddef.h>

#define ENVY_AST_WANT_LIMITS 1

#if ENVY_AST_WANT_LIMITS
#include <limits.h>
#endif

#include <stdint.h>

typedef struct Node
{
    size_t  length;
    uint8_t flags;
} Node;

static int capacity(void);                  //@ R207
static int capacity(void)                   //@ R207
{
    return CHAR_BIT;
}
