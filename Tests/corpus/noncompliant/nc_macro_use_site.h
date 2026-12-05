/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_macro_use_site.h
* Description: Companion header of nc_macro_use_site.c: the macros it uses.
********************************************************************************
*/

#ifndef NC_MACRO_USE_SITE_H
#define NC_MACRO_USE_SITE_H

struct item
{
    void        *owner;
    struct item *next;
};

struct list
{
    struct item end;
};

/* FreeRTOS's listGET_OWNER_OF_HEAD_ENTRY, in shape: it yields the head item's owner,
   a void *. Nothing here converts it; each use that assigns it to a typed pointer does,
   and is reported there (R108, Rule 11.5), naming this line. */
#define LIST_HEAD_OWNER( l ) ( ( &( ( l )->end ) )->next->owner )

/* An unsigned constant written without its U (R077, Rule 7.2). The violation is in the
   token as written, so it is reported once, here, however often the macro is used --
   and names the first use beside it. */
#define CTRL_REG_ADDRESS ( 0xE000ED04 )   //@ R077 relates:R077=nc_macro_use_site.c:42

/* A conversion the macro's own tokens form whole: the same constant becomes the same
   pointer at every use, and nothing a use passes in reaches the cast. One violation of
   Rule 11.4 (R107), reported here, naming the first use. */
#define STATUS_REG ( *( ( volatile uint32_t * ) 0x40021000U ) )   //@ R107 relates:R107=nc_macro_use_site.c:49

/* The same cast with the address passed in: each use converts its own integer, so each
   use is a violation of its own, reported there. */
#define REG_AT( a ) ( *( ( volatile uint32_t * ) ( a ) ) )

#endif
