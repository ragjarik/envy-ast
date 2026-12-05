/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: pp_cfg_defaults.h
* Description: Header included by nc_dir_guard_not_taken.c.
********************************************************************************
*/

/* Support file for nc_dir_guard_not_taken.c: defaults for any value the configuration
   does not set, then a declaration -- no guard at all. The first conditional is false,
   pp_cfg_values.h having set the value, but it closes long before the file ends, so the
   header is not skipped in full and nothing of another header's guard is in it. */
#ifndef ENVY_AST_CORPUS_RETRY_COUNT
#define ENVY_AST_CORPUS_RETRY_COUNT 3U
#endif

#ifndef ENVY_AST_CORPUS_TIMEOUT
#define ENVY_AST_CORPUS_TIMEOUT 100U
#endif

#include <stdint.h>

extern uint32_t defaults_version(void);
