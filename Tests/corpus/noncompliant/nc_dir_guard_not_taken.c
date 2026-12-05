/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_dir_guard_not_taken.c
* Description: Non-compliant case for MISRA C:2025 Dir 4.10 (R210).
********************************************************************************
*/

/* R210 (Dir 4.10) non-compliant: four headers with no include guard, each of which opens
   with a false conditional on a macro another file defined -- and none of which has had a
   guard taken from it. Two are configuration defaults: one closes its conditional before
   declarations that follow, one wraps the whole file around a value pp_cfg_values.h sets. One
   wraps itself around a value the main file sets, and one is an X-macro list. Each is
   reported as having nothing to stop it being included twice; until the review of 2026-10-17
   each drew the message for a header whose guard another header took, which is false of all
   four. The #include inside the initializer is Rule 20.1's (R135). */
#define ENVY_AST_CORPUS_QUEUE_LEN 16U
#define ENVY_AST_CORPUS_ENTRY( n ) ( n ),

#include "ppdir/pp_cfg_values.h"
#include "ppdir/pp_cfg_defaults.h"         //@ R210
#include "ppdir/pp_cfg_whole_default.h"    //@ R210
#include "ppdir/pp_cfg_main_default.h"     //@ R210

static const uint32_t entries[] = {
#include "ppdir/pp_xmacro_list.h"          //@ R210 R135
};

uint32_t defaults_version(void)
{
    return ENVY_AST_CORPUS_RETRY_COUNT + ENVY_AST_CORPUS_TIMEOUT + ENVY_AST_CORPUS_FEATURE +
           ENVY_AST_CORPUS_QUEUE_LEN + entries[0] + entries[1] + entries[2];
}
