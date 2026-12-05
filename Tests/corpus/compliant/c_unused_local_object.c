/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_unused_local_object.c
* Description: Compliant case for MISRA C:2025 Rule 2.8 (R058).
********************************************************************************
*/

/* R058 (2.8) compliant: every object in a block is referred to -- read, written, passed
   by address, named in sizeof or cast to void, each of which is a reference the
   definition cannot be deleted without breaking. An object with a cleanup function is
   used when it goes out of scope, a block-scope extern defines nothing, and a name
   used in a macro the function expands is used where the macro is. An object marked
   'used' or 'retain', or placed in a named section, matters outside what the program
   writes, as the file-scope half exempts it; and one a system header's macro declares
   is the library's. Each attribute is Dir 1.2's (R202). The extern is Rule 8.5's
   concern (R088) and the object it names Rule 8.4's (R042), which is what keeps them in
   a source file here. */
#include <stddef.h>
#include <stdint.h>
#include "c_unused_local_object.h"

#define USES_LOCAL() (local_in_macro + 1)

int32_t g_elsewhere;   //@ R042

static void release(int32_t *object);
static void release(int32_t *object)
{
    *object = 0;
}

static void fill(int32_t *out);
static void fill(int32_t *out)
{
    *out = 4;
}

static int32_t work(int32_t input);
static int32_t work(int32_t input)
{
    int32_t read_back = input;
    int32_t written;
    int32_t addressed;
    int32_t measured;
    int32_t voided  = input;
    int32_t cleaned __attribute__((cleanup(release))) = input;   //@ R202
    int32_t local_in_macro = input;
    extern int32_t g_elsewhere;   //@ R088
    static int32_t s_pinned __attribute__((used));   //@ R202
    static int32_t s_retained __attribute__((used, retain));   //@ R202 R202
    static int32_t s_placed __attribute__((section(".envy_ast_keep")));   //@ R202
    VENDOR_DECLARE_SCRATCH();

    written = input;
    fill(&addressed);
    (void)voided;

    return read_back + addressed + (int32_t)sizeof(measured) + USES_LOCAL() + g_elsewhere;
}
