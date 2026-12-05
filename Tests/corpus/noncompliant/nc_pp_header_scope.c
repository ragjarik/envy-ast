/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_pp_header_scope.c
* Description: Non-compliant C case: preprocessor header scope.
********************************************************************************
*/

/* R059 R060 R062 R066 R080 R081 R135 R138 R139 R140 R141 R142 R143 R144 R145 R147 R149
   (and R114, which SCOPE_AREA's expansion draws in SCOPE_PRODUCT's text)
   non-compliant -- and every finding is in the companion header, nc_pp_header_scope.h.

   Until 2026-10-16 the preprocessor layer judged the main file of a translation unit
   alone. Section 17 had opened reporting scope to every file the project owns for the
   syntax tree, and nothing followed it here, so the directives, macros, comments and
   trigraphs of a project header -- where most macros live -- were never checked. The
   same text written in this file was reported; written in the header, none of it was.
   Rule 20.15 followed on 2026-10-17, the user's decision.

   The header redefines 'while', so nothing below it may use one. */
#include "nc_pp_header_scope.h"

static scope_count_t scope_doubled(scope_count_t value);
static scope_count_t scope_doubled(scope_count_t value)
{
    return value + SCOPE_AREA(value, value);
}
