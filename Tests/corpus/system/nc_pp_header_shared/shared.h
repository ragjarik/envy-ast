/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: shared.h
* Description: Header of the whole-program case nc_pp_header_shared.
********************************************************************************
*/

/* The header both units of the group read. */
#ifndef SHARED_H
#define SHARED_H

#include <stdint.h>

#define SHARED_LIMIT 4
#define register auto                                   //@ R138
#undef SHARED_NEVER_DEFINED                             //@ R139
#define SHARED_TWICE(x) x + x
/* Rule 20.7 is judged at an expansion; this one is written here, read by both units. */
#define SHARED_FOUR(x) SHARED_TWICE(x + x)              //@ R141
#define SHARED_NAME(x) shared_ ## x                     //@ R144

extern int32_t shared_first(void);
extern int32_t shared_second(void);

#endif
