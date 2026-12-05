/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_file_dereference.c
* Description: Non-compliant case for MISRA C:2025 Rule 22.5 (R178).
********************************************************************************
*/

/* R178 non-compliant: reaching through a pointer to a stream control object. The
   object belongs to the library, which alone knows its layout and where it must live;
   the program may only pass the pointer back to the library's stream functions.

   The two forms below are the standard's own non-compliant examples. FILE is declared
   here rather than included: the rule matches the typedef by name, and a fixture that
   pulled in <stdio.h> would depend on which members the platform's stream object
   happens to have — and would trip Rule 21.6 on the library's own functions. Declaring
   it is itself a Rule 5.10 finding: FILE is a name the library declares. */

typedef struct envy_ast_stream
{
    int handle;                             //@ R207
} FILE;   //@ R072

static FILE* obtain(void);
static FILE* obtain(void)
{
    static FILE stream = { 0 };

    return &stream;
}

static int copy_the_object(void);           //@ R207
static int copy_the_object(void)            //@ R207
{
    const FILE* pf1 = obtain();
    const FILE* pf2 = obtain();
    FILE        f3;

    /* Copying the pointer is what the rule asks for, and is untouched. */
    pf2 = pf1;

    /* Copying the object behind it is not. */
    f3 = *pf2;                          //@ R178

    return f3.handle;
}

static void reach_through_it(FILE* pf);
static void reach_through_it(FILE* pf)
{
    pf->handle = 0;                     //@ R178
}
