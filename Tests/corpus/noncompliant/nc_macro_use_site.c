/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_macro_use_site.c
* Description: Non-compliant case for where a finding that came out of a macro is
*              reported: at the use for a conversion, at the definition for a
*              constant's spelling.
********************************************************************************
*/

/* A conversion is formed where the macro is used: three statements converting the
   void * LIST_HEAD_OWNER yields into a struct task * are three violations of Rule 11.5
   (R108), one per statement, each naming the macro's definition. Before, they were one
   finding at the definition and nothing named this file -- and a deviation, which is
   argued per instance, had nowhere to anchor. The unsuffixed constant is the other
   kind: one violation, at the definition, whichever lines use it. */
#include <stddef.h>
#include <stdint.h>

#include "nc_macro_use_site.h"

struct task
{
    uint32_t priority;
};

static uint32_t highest(const struct list *ready, const struct list *pending,
                        const struct list *delayed);
static uint32_t highest(const struct list *ready, const struct list *pending,
                        const struct list *delayed)
{
    const struct task *t = NULL;
    uint32_t           best = 0U;

    t = LIST_HEAD_OWNER( ready );     //@ R108 relates:R108=nc_macro_use_site.h:27
    best = t->priority;
    t = LIST_HEAD_OWNER( pending );   //@ R108 relates:R108=nc_macro_use_site.h:27
    best = (t->priority > best) ? t->priority : best;
    t = LIST_HEAD_OWNER( delayed );   //@ R108 relates:R108=nc_macro_use_site.h:27

    return ((t->priority > best) ? t->priority : best) + (uint32_t)(CTRL_REG_ADDRESS & 1U) +
           (uint32_t)(CTRL_REG_ADDRESS >> 31U);
}

static uint32_t registers(uint32_t base);
static uint32_t registers(uint32_t base)
{
    const uint32_t status = STATUS_REG;
    const uint32_t again  = STATUS_REG;
    const uint32_t first  = REG_AT( base );                 //@ R107 relates:R107=nc_macro_use_site.h:41
    const uint32_t second = REG_AT( base + 4U );            //@ R107 relates:R107=nc_macro_use_site.h:41

    return status + again + first + second;
}
