/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_pp_param_judged_at_expansion.c
* Description: Compliant case for MISRA C:2025 Rule 20.7 (R141), judged at each
*              expansion.
********************************************************************************
*/

/* R141 compliant: the rule is about the fully expanded macro, so a definition alone
   violates nothing.

   QUEUE_SEND is FreeRTOS's crQUEUE_SEND in shape: it writes '*pxResult' with nothing
   delimiting the parameter, and nothing expands it, so nothing is reported -- it was,
   at its definition, until 2026-12-05. LABEL_OF's parameter is an operand of #, which
   spells text and forms no expression, so an expression passed to it is not judged.
   CHECKED delimits its parameter itself, so an expression passed to it is safe. The #
   itself is Rule 20.10's (R144). */
#include <stdint.h>

#define QUEUE_SEND(pxResult)  *pxResult = 1        //@ R055
#define LABEL_OF(x)           #x                   //@ R144
#define CHECKED(x)            ( ( x ) != 0 )

static int32_t judged(int32_t a, int32_t b);
static int32_t judged(int32_t a, int32_t b)
{
    const char *const label = LABEL_OF(a + b);

    return CHECKED(a + b) ? 1 : (int32_t)label[0];
}
