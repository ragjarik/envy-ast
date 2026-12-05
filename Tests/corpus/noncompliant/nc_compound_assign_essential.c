/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_compound_assign_essential.c
* Description: Non-compliant case for MISRA C:2025 Rule 10.3 (R098).
********************************************************************************
*/

/* R098 (Rule 10.3) — compound assignment. MISRA reads `x op= y` as `x = x op y`, so the
   value stored is the notional `x op y` and the rule applies to it exactly as it does to
   the written-out form.

   This whole syntactic form went unjudged until 2026-09-16, which left one chapter
   disagreeing with itself: R096, R097 and R099 all list the compound opcodes and only
   R098's gate did not. The change routes a new syntactic form into an existing judgement
   rather than adding a new one, which is why it moved +226 on the reference set without a
   single new class of finding — every one is a shape envy-ast already reported for
   `x = x op y`.

   c_compound_assign_essential.c holds the half that must stay silent, and `cha += 1`
   there is the line that tells a correct implementation from a naive one: reading the
   RIGHT OPERAND alone makes it look like a signed value assigned to a character object,
   and MISRA marks it compliant. */

#include <stdint.h>

extern void sink(int32_t value);            //@ R088

void compound_assignments(void);            //@ R088
void compound_assignments(void)
{
    uint8_t  narrow  = 0U;
    uint16_t middle  = 0U;
    char     letter  = 'a';
    int32_t  counter = 0;

    /* Character assigned to unsigned: MISRA's own non-compliant example. */
    narrow += 'a';                          //@ R098

    /* An unsuffixed mask is essentially signed, so this mixes categories -- and MISRA
       says in as many words what follows from that, giving `s8a += u8a` as violating
       Rule 10.4 "and also Rule 10.3". Appendix D.7.9's fifth clause is why: a mixed pair
       yields the STANDARD type, so the value stored is a signed int and the object is
       unsigned. This file expected 10.4 alone until 2026-09-17, on the strength of a
       model that absorbed the mixed pair into the destination's own category and
       therefore could never see the assignment change one. */
    narrow &= 0x0F;                         //@ R096 R098 R099

    /* 32 bits into 16. */
    middle += counter;                      //@ R098 R099

    /* Character assigned to signed. */
    counter += letter;                      //@ R098

    sink((int32_t) narrow + (int32_t) middle + counter + (int32_t) letter);
}
