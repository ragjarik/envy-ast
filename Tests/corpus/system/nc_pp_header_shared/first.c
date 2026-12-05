/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: first.c
* Description: Source file of the whole-program case nc_pp_header_shared.
********************************************************************************
*/

/* R138 R139 R141 R144 non-compliant, in shared.h, which both units of this program
   read. Each unit judges the header and reports what it finds there; the analyser
   collapses the copies, so each place is reported once -- a header included by
   thirteen units is one defect, not thirteen. */
#include "shared.h"

int32_t shared_first(void)
{
    return SHARED_FOUR(SHARED_LIMIT);
}
