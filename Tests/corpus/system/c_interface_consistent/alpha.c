/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: alpha.c
* Description: Source file of the whole-program case c_interface_consistent.
********************************************************************************
*/

/* R083 compliant: names and qualifiers match the header, and the two cases the
   exceptions cover would be reported by a stricter reading. */
#include "api.h"

int divide(int num, int den)   //@ R207 R207 R207
{
    return num / den;
}

void clamp(int *const value)   //@ R207
{
    if (*value > 100)
    {
        *value = 100;
    }
}

/* Exception 2 - the header left this parameter unnamed. */
int scaled(int value)   //@ R207 R207
{
    return value * 2;
}

/* Exception 1 - 'int' here, 'signed int' / 'signed' in the header. */
int offset(int value)   //@ R207 R207
{
    return value + 1;
}

/* The definition completes the bound. Nothing about the name or the qualifiers has
   changed, so Rule 8.3 has nothing to say. */
const char ident[] = "envy-ast";

/* Read from two functions, so neither 2.8 (unused) nor 8.9 (used in one place) has
   anything to say about it. */
int  first_char(void);   //@ R088 R207
int  second_char(void);   //@ R088 R207

int first_char(void)   //@ R207
{
    return (int)ident[0];
}

int second_char(void)   //@ R207
{
    return (int)ident[1];
}
