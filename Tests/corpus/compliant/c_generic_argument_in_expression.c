/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_generic_argument_in_expression.c
* Description: Compliant case for MISRA C:2025 Rules 23.1 and 23.2 (R194, R195).
********************************************************************************
*/

/* R194 / R195 compliant: the macro's argument is expanded *into* the controlling
   expression rather than being the whole of it.

   Rule 23.1's amplification asks for one of the macro's arguments to be expanded
   into the controlling expression, which is not the same as its being all of it —
   and Rule 23.5's own recommended shape combines a pointer argument with a generic
   pointer through a conditional operator, so that the selection sees the type the
   language would convert to. In both macros below the outermost node of the
   controlling expression is written in the macro body and only its operands come
   from the argument.

   Rule 23.2 is likewise not engaged: where the argument reaches the controlling
   expression, how many times it is evaluated is Rule 23.7's question, not this
   one's. */
#define KIND(x) _Generic((x) + 0, int: 1, long: 2, default: 0)

/* The constant 1 as the controlling operand is R096's (10.1): it is essentially
   signed where the rule's table asks for a Boolean. The idiom is the standard way
   to tell a const-qualified pointer from a plain one in a _Generic, and the
   compliant spelling writes the test out. The 1 and the ? are both this definition's
   own tokens, nothing a use passes in reaches them, so the finding is the definition's,
   reported once, here -- not at each use, as it would be if the operand came from the
   argument. */
#define POINTS_TO(p) _Generic(1 ? (p) : (const void *)(p), const void *: 1, default: 0) //@ R096

static int describe(int count, long span, int *writable, const int *readable); //@ R207 R207 R207 R207 R207
static int describe(int count, long span, int *writable, const int *readable) //@ R207 R207 R207 R207 R207
{
    /* 'writable' has to stay unqualified: telling it from 'readable' is what the
       generic selections are here to do, and Rule 8.13 asks for the qualifier only
       where nothing writes through the pointer. */
    *writable = count;

    return KIND(count) + KIND(span) + POINTS_TO(writable) + POINTS_TO(readable); //@ R029 R029
}
