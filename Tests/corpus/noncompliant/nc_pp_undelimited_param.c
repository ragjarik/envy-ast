/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_pp_undelimited_param.c
* Description: Non-compliant case for MISRA C:2025 Rule 20.7 (R141).
********************************************************************************
*/

/* R141 non-compliant: arguments that are expressions, passed for parameters the macro
   uses with an operator beside them. An argument arrives as a token sequence rather
   than a value, so the operator binds into the middle of whatever was passed.

   The first is the standard's own example: M1(1 + 2, 3 + 4) expands to
   ( 1 + 2 * 3 + 4 ), which is 11 where 21 was meant. The rule is about the fully
   expanded macro, so it is judged at each expansion, from the argument, and reported
   there: M1( ( 1 + 2 ), ( 3 + 4 ) ) is the standard's compliant call against the same
   definition, and a name or a constant has nothing inside it to bind into.

   UNUSED is never expanded, and so is never judged: a definition alone violates
   nothing. FreeRTOS's crQUEUE_SEND, which the build never expands, was reported at its
   definition until 2026-12-05.

   LABELLED is here rather than among the compliant fixtures for a reason worth
   keeping: it is compliant with *this* rule -- the first x is an operand of ##, which
   pastes text and forms no expression, and the second is parenthesised -- while the
   ## itself is Rule 20.10's defect. Rule 20.12 is NOT expected either: the macro is
   never invoked, and 20.12's condition is about the argument a caller supplies.
   nc_pp_param_mixed_use.c holds the case where one is. The expansions also mix
   operators of different precedence in the definitions' text, which is Rule 12.1's
   (R114), and cast a composite expression, Rule 10.8's (R103). */
#include <stdint.h>

#define M1(x, y)     ( x * y )      //@ R114
#define SHIFTED(v)   v << 2U        //@ R114
#define NEGATE(a)    -a
#define UNUSED(x)    x * 2                //@ R055

#define LABELLED(x)  a ## x = ( x )   //@ R055 R144

static int32_t use(int32_t p, int32_t q);
static int32_t use(int32_t p, int32_t q)
{
    int32_t r = M1(p + 1, q + 2);         //@ R141 relates:R141=nc_pp_undelimited_param.c:34
    r += M1((p + 1), (q + 2));
    r += M1(p, q);
    r += NEGATE(p - q);                   //@ R141
    r += NEGATE(p);

    return r + (int32_t)(SHIFTED((uint32_t)p | 1U));  //@ R141 R103
}
