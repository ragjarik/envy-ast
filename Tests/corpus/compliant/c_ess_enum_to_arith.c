/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_ess_enum_to_arith.c
* Description: Compliant case for MISRA C:2025 Rule 10.5 (R100).
********************************************************************************
*/

/* R100 compliant: reading an enumerated value as a number. Rule 10.5 names the cast's
   *destination* -- a cast to an enumeration can produce a value the enumeration does not
   name -- so the reverse direction is permitted, and the standard gives a cast of an
   enumerated value to a signed integer, and to a character, as compliant.

   The register shapes below come from a reviewer's rejection in a vendor serial-bus
   driver: an enumerated baud rate written into an unsigned bit-field. The cast is
   not merely permitted there, it is required -- dropping it converts between essential
   type categories on assignment, which is Rule 10.3, a Required rule. A detector that
   flagged both directions left that code with no compliant form to move to. */

typedef enum
{
    baud_low  = 0,
    baud_high = 1
} baud_t;

typedef enum
{
    channel_a = 0,
    channel_b = 1
} channel_t;

typedef struct
{
    unsigned int freq : 4;
    unsigned int mode : 4;
} config_bits_t;

static unsigned int width_of(baud_t rate);  //@ R207
static unsigned int width_of(baud_t rate)   //@ R207
{
    config_bits_t  bits;
    unsigned int   raw    = 0U;             //@ R207
    int            offset = 0;              //@ R207
    char           tag    = '\0';
    channel_t      same   = channel_a;

    /* Enumeration to unsigned -- the shape the reviewer rejected.

       The cast names unsigned char, not unsigned int, and that is Appendix D.4 rather than a
       stylistic choice: a 4-bit field's essential type is the lowest-rank type able to
       represent it, so the destination here is essentially 8 bits wide however it was
       declared. Casting to unsigned int would hand it a 32-bit value, which is Rule 10.3 -- a
       narrowing assignment envy-ast was once blind to, because the destination reached the
       check as its declared type. */
    bits.freq = (unsigned char)rate;
    bits.mode = 0U;

    /* Enumeration to signed, and to character: the standard's own compliant examples. */
    offset = (int)rate;
    tag    = (char)rate;

    /* An enumeration cast to its own type is redundant, not inappropriate. */
    same = (channel_t)channel_b;

    raw = (unsigned int)bits.freq + (unsigned int)offset;
    raw = raw + (unsigned int)tag + (unsigned int)same;

    return raw;
}
