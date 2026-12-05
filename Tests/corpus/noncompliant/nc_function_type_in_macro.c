/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_function_type_in_macro.c
* Description: Non-compliant case for MISRA C:2025 Rule 8.2 (R034).
********************************************************************************
*/

/* R034 (8.2) non-compliant: a function type with no prototype, written in a type name
   that a PROJECT macro spells. The type is one piece of text to change -- in the macro's
   definition -- however many times the macro is expanded, so it is reported once, there,
   the way a macro's comma is. Written out by hand it is reported where it is written.
   The conversion AS_HANDLER makes is R104's (11.1), and a conversion is formed where
   the macro is used: it is reported at each use, this definition beside it. */
#include <stddef.h>
#include <stdint.h>

#define AS_HANDLER(x) ((void (*)())(x))             //@ R034
#define HANDLER_SIZE (sizeof(void (*)()))           //@ R034

static void on_event(int32_t value);
static void on_event(int32_t value)
{
    (void)value;
}

static size_t sizes(void);
static size_t sizes(void)
{
    return HANDLER_SIZE + HANDLER_SIZE + sizeof(void (*)()); //@ R034
}

static void install(void);
static void install(void)
{
    void (*first)(int32_t value)  = (void (*)(int32_t))AS_HANDLER(on_event); //@ R104 R104
    void (*second)(int32_t value) = (void (*)(int32_t))AS_HANDLER(on_event); //@ R104 R104

    first(1);
    second(2);
}
