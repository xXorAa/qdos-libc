;
; Locate the screen driver data through the extended screen operation.
; The driver callback receives the channel block in a0 and the result
; pointer in a1. The screen data begins 24 bytes into the channel block.
;
    .text
    .even
    .globl __Getsddata

screen_data:
    lea     24(a0),a0
    move.l  a0,(a1)
    moveq   #0,d0
    rts

__Getsddata:
    movem.l d2-d4/a2-a4,-(a7)
    moveq   #9,d0
    move.l  28(a7),a0
    move.l  32(a7),a1
    lea     screen_data(pc),a2
    moveq   #-1,d3
    trap    #3
    movem.l (a7)+,d2-d4/a2-a4
    rts
