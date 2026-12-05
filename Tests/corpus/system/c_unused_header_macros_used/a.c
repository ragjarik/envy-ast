/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: a.c
* Description: Source file of the whole-program case c_unused_header_macros_used.
********************************************************************************
*/

/* R055 (2.5) compliant, asked of the program's headers -- the directive below asks for
   it, as 'envy-ast analyse --unused-header-macros' does.

   Every macro cfg.h, other.h and the vendor header define is used somewhere in the
   program, in each of the senses the rule counts and matched by name across the units:
   expanded in the other unit; tested by #ifdef there, or by defined() here; expanded
   only from inside another macro's expansion; a default its own #ifndef tests; an
   include guard; and other.h's, tested by b.c, which never includes other.h. The vendor
   header defines a macro nothing uses after a pragma that makes it a system header,
   whose macros are never asked. */
//@unused-header-macros
#include "cfg.h"
#include "other.h"
#include "vendor_sys.h"

#if defined(CFG_TESTED_DEFINED)
static int32_t c_uhm_a(void);
static int32_t c_uhm_a(void)
{
    return (int32_t)(CFG_OUTER + CFG_DEFAULTED + OTHER_EXPANDED_HERE);
}
#endif
