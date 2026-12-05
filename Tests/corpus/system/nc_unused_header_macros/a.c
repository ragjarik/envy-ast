/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: a.c
* Description: Source file of the whole-program case nc_unused_header_macros.
********************************************************************************
*/

/* R055 (2.5) non-compliant, asked of the program's headers as well as of each main file
   -- the group asks for it with the directive below, as 'envy-ast analyse
   --unused-header-macros' does.

   A header's macro is reported when no unit of the program expands, tests or removes its
   name: shared.h's four (never used, a function-like one never called, one named only
   inside code b.c excludes, one named only in this comment: SHARED_ONLY_IN_A_COMMENT),
   and only_a.h's one. The main file's own macro is reported by the per-unit check, as on
   any run. shared.h's SHARED_USED_BY_B is used by the other unit, and
   SHARED_REMOVED_BY_B is removed there, which the amplification counts as a use. */
//@unused-header-macros
#include "shared.h"
#include "only_a.h"

#define A_MAIN_NEVER_USED 6U                            //@ R055

static int32_t nc_uhm_a(void);
static int32_t nc_uhm_a(void)
{
    return 0;
}
