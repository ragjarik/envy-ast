/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: regs.h
* Description: Header of the whole-program case c_type_used_in_macro.
********************************************************************************
*/

/* R053 / R054 / R058 compliant, and a permanent guard against a false positive found
   on a vendor board-support layer.

   This is the hardware-register idiom: a type describing a peripheral's layout, and
   an accessor macro that casts the peripheral's base address to it. A translation
   unit that never expands the macro produces no reference to the type anywhere in
   its syntax tree — and a detector reading only the tree calls the typedef unused,
   while the name sits in plain sight one line below and deleting it would break the
   macro.

   A name written into a macro's replacement list is written in the program. */
#ifndef ENVY_AST_CORPUS_REGS_H
#define ENVY_AST_CORPUS_REGS_H

#define CAN_MSG_BASE_ADDR 0x40000000U

typedef struct
{
    unsigned int control;   //@ R207
    unsigned int data;   //@ R207
} CAN_MSG_t;

#define CAN_MSG ((CAN_MSG_t*)(CAN_MSG_BASE_ADDR))

/* The same shape for a tag, which Rule 2.4 asks about separately. */
struct dma_regs
{
    unsigned int source;   //@ R207
};

#define DMA0 ((struct dma_regs*)(0x40001000U))

#endif
