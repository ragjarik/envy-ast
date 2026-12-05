/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_shared_library_buffer.c
* Description: Non-compliant case for MISRA C:2025 Rule 21.20 (R167).
********************************************************************************
*/

/* R167 (21.20) — a pointer into storage the library owns, used after a later call that is
   entitled to overwrite it. An implementation may serve every such call from a single
   static buffer, so what an earlier call returned is no longer the earlier call's answer.

   The functions are grouped as the standard groups them: asctime counts as ctime, and
   gmtime as localtime, each pair being one function for this purpose. That grouping is
   what the last case is here to show.

   R157 (21.10) rides along on it and cannot be avoided — that rule forbids the date and
   time functions outright, and the header along with them. */

#include <locale.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>                           //@ R157

static void consume(const char* text);
static void consume(const char* text)
{
    (void)text;
}

static void consume_time(const struct tm* when);
static void consume_time(const struct tm* when)
{
    (void)when;
}

static void consume_lconv(const struct lconv* data);
static void consume_lconv(const struct lconv* data)
{
    (void)data;
}

static void two_environment_values(void);
static void two_environment_values(void)
{
    const char* first  = getenv("ENVY_AST_FIRST");
    const char* second = getenv("ENVY_AST_SECOND");

    consume(first);                         //@ R167
    consume(second);
}

/* The overwriting call need not be stored anywhere: making it is what invalidates the
   earlier result. */
static void a_message_and_another(int first_code, int second_code); //@ R207 R207
static void a_message_and_another(int first_code, int second_code) //@ R207 R207
{
    const char* message = strerror(first_code);

    consume(message);
    consume(strerror(second_code));
    consume(message);                       //@ R167
}

static void two_locales(void);
static void two_locales(void)
{
    const char* previous = setlocale(LC_ALL, NULL);

    (void)setlocale(LC_NUMERIC, "C");
    consume(previous);                      //@ R167
}

static void a_local_time_and_a_utc_one(const time_t* first, const time_t* second);
static void a_local_time_and_a_utc_one(const time_t* first, const time_t* second)
{
    const struct tm* early = localtime(first);      //@ R157
    const struct tm* late  = gmtime(second);        //@ R157

    consume_time(early);                    //@ R167
    consume_time(late);
}

/* The amplification's fourth clause, and the only one that is not a group: a call to
   setlocale following a call to localeconv counts as a call to the same function,
   because setlocale may change the very locale data localeconv handed back a pointer
   into. Stated one way round in both standards, and implemented one way round. */
static void locale_data_then_a_locale_change(void);
static void locale_data_then_a_locale_change(void)
{
    const struct lconv* data = localeconv();

    (void)setlocale(LC_MONETARY, "C");
    consume_lconv(data);                    //@ R167
}

/* And the other way round, which the standard does not say and this must not report:
   nothing suggests localeconv disturbs what setlocale returned. */
static void a_locale_change_then_locale_data(void);
static void a_locale_change_then_locale_data(void)
{
    const char* previous = setlocale(LC_ALL, NULL);

    (void)localeconv();
    consume(previous);
}
