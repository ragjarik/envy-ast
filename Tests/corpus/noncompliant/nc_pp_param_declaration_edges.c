/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_pp_param_declaration_edges.c
* Description: Non-compliant case for MISRA C:2025 Rule 20.7 (R141).
********************************************************************************
*/

/* R141 non-compliant: parameters beside the declaration shapes c_pp_param_declarations.h
   holds, that ARE expressions or may be -- where each new exception ends -- each given
   an expression by a call, which is where the rule is judged.

   A qualifier makes the parameter before it a type and nothing else: the operand of
   the cast is still asked. A name after a "*" is a declarator only where a keyword of
   a declaration opens the type before it; after a ")", an "=", a "return" or a
   "sizeof" it is an operand. An attribute's own arguments are expressions. A
   bit-field's width is an expression, and a ":" does not delimit it.

   And three shapes the definition alone cannot tell: `T *name` is `a * b`, `T
   (*name)[4]` is a call through `T`, and `name,` is an item of an initializer as
   readily as an enumerator -- fmt's FMT_POWERS_OF_10 and musl's strerror table are
   those very shapes as expressions. The call tells: given a name, as a declaration
   gives it, there is nothing to bind into and nothing is reported; given an
   expression, as below, there is. Only the replacement list's own delimiters are
   read: `name,` is not taken as delimited by the brace around the call.

   DE_CALL_THROUGH is not expanded: a callable can be an expression only as `c ? f :
   g`, and the '*' then binds to `c`, which no longer compiles. The expansions draw
   other guidelines as well: Rule 12.1 (R114) where an argument's operator meets the
   definition's, Rules 18.4 and 11.8 (R125, R110) on the pointer arguments, Dir 1.2
   (R202) on the attribute. */
#include <stdint.h>

#define DE_CAST_OPERAND(T, p)    ((T const *) p)
#define DE_DEREF_CAST(T, p)      (*(T volatile *) p)
#define DE_SUM_AFTER(T, a, b)    ((T const) a + b)

#define DE_SCALED(factor, p)     uint32_t de_scaled = (factor) * p  //@ R114
#define DE_INDEX(N, M)           int32_t de_table[(N) * M]    //@ R114
#define DE_DEREF(p)              sizeof (*p)

#define DE_CALL_THROUGH(fp)      (*fp)(0)               //@ R055
#define DE_RETURN_DEREF(p)       return (*p);
#define DE_ASSIGN_DEREF(v, p)    v = (*p)

#define DE_ALIGNED(N)            __attribute__((aligned(N * 2)))  //@ R114 R202
#define DE_ALIGNAS(N, T, name)   _Alignas(N + 1) T name
#define DE_VECTOR(N)             __attribute__((vector_size(N * 4)))

#define DE_FIELD_WIDTH(T, name, n) T name : n;
#define DE_FIELD_SUM(name, n)    uint32_t name : n + 1U;
#define DE_FIELD_SHIFT(name, n)  uint32_t name : 1U << n;

#define DE_PRODUCT(T, name)      T *name                      //@ R114
#define DE_ROWS(T, name)         T (*name)[4]
#define DE_ITEM(name)            name,

typedef uint32_t de_pair DE_VECTOR(4 + 0);                    //@ R141

struct de_fields
{
    DE_FIELD_WIDTH(uint32_t, width, 1U + 1U)                  //@ R141
    DE_FIELD_SUM(sum, 1U + 1U)                                //@ R141
    DE_FIELD_SHIFT(shift, 1U + 0U)                            //@ R141 R114
};

static const uint32_t *de_row(uint32_t index);

static uint32_t declaration_edges(const uint32_t *base, uint32_t offset);
static uint32_t declaration_edges(const uint32_t *base, uint32_t offset)
{
    const uint32_t *first  = DE_CAST_OPERAND(uint32_t, base + offset);  //@ R141 R125
    uint32_t        second = DE_DEREF_CAST(uint32_t, base + offset);  //@ R141 R110
    uint32_t        third  = DE_SUM_AFTER(uint32_t, offset + 1U, 2U);  //@ R141
    DE_SCALED(2U, offset + 1U);                               //@ R141
    DE_INDEX(2, 1 + 1);                                       //@ R141
    DE_ALIGNAS(4 - 1, uint32_t, aligned);                     //@ R141
    const uint32_t items[] = { DE_ITEM(offset + 1U) 0U };     //@ R141
    uint32_t buffer[4] DE_ALIGNED(16 - 4) = { 0U, 0U, 0U, 0U };  //@ R141

    aligned = (uint32_t)DE_DEREF(base + offset);              //@ R141
    DE_ASSIGN_DEREF(second, base + offset);                   //@ R141
    third += DE_PRODUCT(offset, offset + 1U);                 //@ R141
    third += DE_ROWS(de_row, base + offset);                  //@ R141
    de_table[0] = (int32_t)de_scaled;

    if (first == base)
    {
        DE_RETURN_DEREF(base + offset)                        //@ R141
    }

    return second + third + items[0] + aligned + buffer[0] + (uint32_t)de_table[1];
}
