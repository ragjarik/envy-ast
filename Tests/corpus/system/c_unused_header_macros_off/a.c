/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: a.c
* Description: Source file of the whole-program case c_unused_header_macros_off.
********************************************************************************
*/

/* R055 (2.5) compliant on a run that does not ask the headers' macros, which is every run
   without 'envy-ast analyse --unused-header-macros'. This group carries no directive asking
   for it: unused.h defines macros nothing in the program uses, and none is reported,
   because without the option Rule 2.5 is answered for the macros each unit's main file
   defines -- here, one each, both used. */
#include "unused.h"

#define A_MAIN_USED 1U

static int32_t c_uhm_off_a(void);
static int32_t c_uhm_off_a(void)
{
    return (int32_t)A_MAIN_USED;
}
