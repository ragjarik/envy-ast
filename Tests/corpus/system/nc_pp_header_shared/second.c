/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: second.c
* Description: Source file of the whole-program case nc_pp_header_shared.
********************************************************************************
*/

/* The second unit reading shared.h; see first.c. */
#include "shared.h"

int32_t shared_second(void)
{
    return SHARED_FOUR(SHARED_LIMIT) + 1;
}
