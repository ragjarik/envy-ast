/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_implicit_function.c
* Description: Non-compliant case for MISRA C:2025 Rule 17.3 (R017).
********************************************************************************
*/

/* R017 (17.3) — a function called with nothing declaring it.

   The language then invents a declaration returning int and checking no arguments, so the
   call is compared against nothing: a wrong argument count, a wrong argument type and a
   wrong return type all pass silently.

   The rule was filed as undetectable for the whole of this project's life on the grounds
   that C99 makes this a hard error. It does — but Clang recovers, builds the declaration
   the language would have supplied, and carries on producing a tree, and envy-ast already
   analyses a unit whose parse reported errors. **This file therefore does not compile
   cleanly, and that is the point of it.** */

#include <stdint.h>

static int32_t call_something_undeclared(void);
static int32_t call_something_undeclared(void)
{
    return not_declared_anywhere(1);        //@ R017
}

static int32_t call_it_twice(int32_t value);
static int32_t call_it_twice(int32_t value)
{
    return also_missing(value) + also_missing(value);    //@ R017 R017
}

/* A library function used without its header is declared implicitly too, and is the same
   breach — the call is checked against a declaration nothing in this code wrote. */
static uint32_t length_without_the_header(const char* text);
static uint32_t length_without_the_header(const char* text)
{
    return (uint32_t)strlen(text);          //@ R017
}
