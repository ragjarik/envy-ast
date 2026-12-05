/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_shared_library_buffer.c
* Description: Compliant case for MISRA C:2025 Rule 21.20 (R167).
********************************************************************************
*/

/* R167 (21.20) compliant: each result is finished with before anything calls back into
   the same group.

   Three shapes that must stay silent. Two functions from *different* groups keep separate
   storage, so neither call disturbs what the other returned. Fetching a fresh result into
   the same variable replaces what was there, so the mark the earlier call left is gone.
   And using a result in the very statement that makes the next call is still using it
   before the call — the standard's own way of restoring a locale. */

#include <locale.h>
#include <stdlib.h>
#include <string.h>

static void consume(const char* text);
static void consume(const char* text)
{
    (void)text;
}

static void different_groups(void);
static void different_groups(void)
{
    const char* variable = getenv("ENVY_AST_FIRST");
    const char* message  = strerror(0);

    consume(variable);
    consume(message);
}

static void refetched_before_use(void);
static void refetched_before_use(void)
{
    const char* value = getenv("ENVY_AST_FIRST");

    consume(value);

    value = getenv("ENVY_AST_SECOND");
    consume(value);
}

static void used_before_the_next_call(void);
static void used_before_the_next_call(void)
{
    const char* previous = setlocale(LC_ALL, NULL);

    consume(previous);
    (void)setlocale(LC_ALL, previous);
}

/* Lua's own shape, from loadlib.c and lua.c, and the false positive the first cut of this
   rule produced on both. The second call is inside the branch that stores its result, so
   the variable always holds the newest answer — and a call the block only *might* make
   cannot be ordered against the uses that follow it. */
static void fall_back_to_a_second_name(void);
static void fall_back_to_a_second_name(void)
{
    const char* path = getenv("ENVY_AST_VERSIONED");

    if (path == NULL)
    {
        path = getenv("ENVY_AST_PLAIN");
    }

    consume(path);
}

/* The same fall-back, with the use itself guarded — loadlib.c's arrangement, where the
   result is only read on the paths that found one. */
static void fall_back_then_guard_the_use(void);
static void fall_back_then_guard_the_use(void)
{
    const char* path = getenv("ENVY_AST_VERSIONED");

    if (path == NULL)
    {
        path = getenv("ENVY_AST_PLAIN");
    }

    if (path != NULL)
    {
        consume(path);
    }
}

/* A variable given something that is not a library result stops holding one, so a later
   call has nothing of its to overwrite. */
static void replaced_by_a_default(void);
static void replaced_by_a_default(void)
{
    const char* value = getenv("ENVY_AST_FIRST");

    value = "default";
    consume(strerror(0));
    consume(getenv("ENVY_AST_SECOND"));
    consume(value);
}
