/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_file_dereference.c
* Description: Compliant case for MISRA C:2025 Rule 22.5 (R178).
********************************************************************************
*/

/* R178 compliant: a stream pointer is passed around and handed on, never dereferenced.
   Copying the *pointer* is the standard's own compliant line, and the distinction
   between copying the pointer and copying the object is the whole of the rule.

   The fixture declares its own FILE to have a stream type without the library, and that
   is a name the library declares at file scope: Rule 5.10 reports it. */

typedef struct envy_ast_stream
{
    int handle;                             //@ R207
} FILE;   //@ R072

/* Where a handed-on stream pointer ends up; zero-initialised by the language. */
static const FILE* g_last_seen;

static FILE* obtain(void);
static FILE* obtain(void)
{
    static FILE stream = { 0 };

    return &stream;
}

static void consume(const FILE* pf);
static void consume(const FILE* pf)
{
    /* The pointer is passed on rather than followed. */
    g_last_seen = pf;
}

static void hold_and_hand_over(void);
static void hold_and_hand_over(void)
{
    const FILE* pf1 = obtain();
    const FILE* pf2;

    /* Copying the pointer, not the object. */
    pf2 = pf1;

    consume(pf2);
}

static int compare_pointers(const FILE* a, const FILE* b); //@ R207
static int compare_pointers(const FILE* a, const FILE* b) //@ R207
{
    int same = 0;                           //@ R207

    /* Comparing the pointers reaches through neither. */
    if (a == b)
    {
        same = 1;
    }

    return same;
}
