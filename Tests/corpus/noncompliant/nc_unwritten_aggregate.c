/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_unwritten_aggregate.c
* Description: Non-compliant case for MISRA C:2025 Rule 9.1 (R089).
********************************************************************************
*/

/*
 * R089 - MISRA C:2025 Rule 9.1, the element-and-member clause.
 *
 * The rule's amplification is normative and counts each array element and each
 * structure member as an object of its own. Clang's own analysis, which this
 * detector delegates the rest of the rule to, tracks no array at all and treats
 * a record only as a whole object -- so every case below was silent until
 * 2026-09-17 on a MANDATORY guideline whose catalog description, shipped in the
 * SARIF descriptor of every report, asserts the clause.
 *
 * All of these declare an aggregate, write to NOTHING in it anywhere in the
 * function, never let its address leave, and then read a member or an element.
 * There is no path on which the object was set because there is no write at all,
 * so none of this needs value or flow analysis.
 *
 * THE TYPEDEF'D SPELLING IS DELIBERATE and is the dominant one in C. The first
 * measurement of how often this shape occurs in real code was blind to it -- it
 * read the written type name rather than the desugared one -- and would have
 * scored Juliet's own `typedef struct _twoIntsStruct {...} twoIntsStruct` as
 * zero, which is the population that justifies the detector existing.
 */
#include <stdint.h>

typedef struct
{
    int32_t first;
    int32_t second;
} pair_t;

typedef int32_t vector_t[4];

typedef struct
{
    pair_t  inner;
    int32_t tail;
} nested_t;

static int32_t read_member(void)
{
    pair_t held;

    return held.first; //@ R089
}

static int32_t read_element(void)
{
    vector_t held;

    return held[2]; //@ R089
}

static int32_t read_element_of_member(void)
{
    nested_t held;

    return held.inner.second; //@ R089
}

static int32_t read_variable_index(int32_t given)
{
    int32_t held[8];

    return held[given]; //@ R089
}

/* Juliet's CWE-457 struct family, verbatim in shape: the aggregate is declared,
   nothing is written, and a member is handed to a sink. Seventeen of that
   family's twenty-two flow variants are this, and envy-ast reported none of them. */
static void sink(int32_t value)
{
    (void)value;
}

static void juliet_struct_shape(void)
{
    pair_t data;

    sink(data.first); //@ R089
}
