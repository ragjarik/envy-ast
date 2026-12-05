/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_pp_param_expression_edges.c
* Description: Non-compliant case for MISRA C:2025 Rule 20.7 (R141).
********************************************************************************
*/

/* R141 non-compliant: parameters beside the shapes c_pp_param_not_expression.c holds,
   that ARE expressions and are not delimited -- the boundary of each exception -- each
   given an expression by a call, which is where the rule is judged.

   An operand of a cast, a function called through a parameter after a cast, an
   operand of sizeof without parentheses, a multiplication (the '*' is followed by an
   operand, not by ')' or ','), and a parameter beside a call's argument list rather
   than between two operands. PE_CALL_CAST is not expanded: the only expression a
   callable can be is `c ? f : g`, and the cast then binds to `c`, which no longer
   compiles -- the hazard itself, too broken to keep in a fixture. Expanding the macros
   also mixes precedence in the definitions' text (R114, Rule 12.1), and the casts and
   the sizeof operand draw Rules 10.4 and 10.5 (R099, R100). */
#include <iso646.h>
#include <stdint.h>

#define PE_CAST(t, v)      ((t)v)
#define PE_CALL_CAST(t, f) ((t) f (0))                  //@ R055
#define PE_SIZE(x)         (sizeof x)                   //@ R114
#define PE_PRODUCT(a, b)   (a * (b))                    //@ R114
#define PE_AFTER_CALL(f, x) (f(0) + x)

/* An identifier beside a parameter that is an operator once expanded: <iso646.h>'s
   names and a project's own. `not x` and `a PE_PLUS b` look like a type and a
   name, and expand to `! x` and `a + b`. The exception for two adjacent
   identifiers ended at none of them on 2026-10-16, which the review of the change
   found; PE_NEGATED names an operator macro defined only after it, and its call is
   judged once the name has become one. */
#define PE_NOT(x)          not x
#define PE_BOTH(a, b)      a and b
#define PE_COMPL(x)        compl x
#define PE_PLUS            +
#define PE_ADD(a, b)       a PE_PLUS b
#define PE_NEGATED(x)      PE_MINUS x
#define PE_MINUS           -

static int32_t pe_zero(int32_t unused);
static int32_t pe_zero(int32_t unused)
{
    return unused - unused;
}

static int32_t expression_edges(int32_t value, uint32_t mask, _Bool on, _Bool off);
static int32_t expression_edges(int32_t value, uint32_t mask, _Bool on, _Bool off)
{
    int32_t total = PE_CAST(int32_t, value + 1);                 //@ R141
    total += (int32_t)PE_SIZE(value + 1);                        //@ R141 R099
    total += PE_PRODUCT(value + 1, value);                       //@ R141
    total += PE_AFTER_CALL(pe_zero, value - 1);                  //@ R141
    total += PE_NEGATED(value - 1);                              //@ R141
    total += PE_ADD(value, value * 2);                           //@ R141 R114

    const _Bool  negated = PE_NOT(on || off);                    //@ R141
    const _Bool  both    = PE_BOTH(on || off, off);              //@ R141
    const uint32_t flipped = PE_COMPL(mask | 1U);                //@ R141

    return total + (int32_t)negated + (int32_t)both + (int32_t)flipped; //@ R100 R100
}
