/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_for_first_clause_stepped.c
* Description: Non-compliant case for MISRA C:2025 Rule 14.2 (R028).
********************************************************************************
*/

/* R028 (Rule 14.2) non-compliant: a loop whose update clause also moves an object the
   condition does not test and the first clause does not set -- the pointer a character
   is read through, a reader handed on by its address, a position a macro steps -- so
   the loop counter is settled, and its first clause sets something else. The first cut
   of the first-clause facet stood down wherever the update clause changed more than the
   counter. Reading a byte and stepping past it in one expression is Rule 13.3's (R118),
   reported where the macro spells it. */
#include <stdint.h>

struct reader
{
    const uint8_t *at;
    const uint8_t *end;
};

static uint8_t next_byte(struct reader *r);
static uint8_t next_byte(struct reader *r)
{
    uint8_t c = 0U;

    if (r->at < r->end)
    {
        c = *r->at;
        r->at++;
    }

    return c;
}

#define READ_BYTE(r) (((r)->at < (r)->end) ? *(r)->at++ : 0U)

static uint32_t through_pointer(const uint8_t *p);
static uint32_t through_pointer(const uint8_t *p)
{
    uint32_t       count = 0U;
    uint8_t        c     = 1U;
    const uint8_t *q     = p;

    for (count = 0U; c != 0U; c = *q++)                               //@ R028 R118
    {
        count++;
    }

    return count;
}

static uint32_t by_address(struct reader r);
static uint32_t by_address(struct reader r)
{
    uint32_t count = 0U;
    uint8_t  c     = 1U;

    for (count = 0U; c != 0U; c = next_byte(&r))                      //@ R028
    {
        count++;
    }

    return count;
}

static uint32_t by_macro(struct reader *r);
static uint32_t by_macro(struct reader *r)
{
    uint32_t count = 0U;
    uint8_t  c     = 1U;

    /* READ_BYTE's increment beside its read is R118's (13.3), reported here, where
       the macro forms that full expression -- once per use, the definition beside it. */
    for (count = 0U; c != 0U; c = READ_BYTE(r))                       //@ R028 R118
    {
        count++;
    }

    return count;
}
