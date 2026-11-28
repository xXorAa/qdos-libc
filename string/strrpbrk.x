;
; Find the last character of the string that occurs in the given set.
;
    .text
    .even
    .globl _strrpbrk

_strrpbrk:
    link    a5,#-8
    movem.l d3-d4,-(a7)
    moveq   #0,d4
    move.l  8(a5),d3
    bra.b   find_match
save_match:
    addq.l  #1,d3
    move.l  d0,d4
find_match:
    move.l  12(a5),-(a7)
    move.l  d3,-(a7)
    jsr     _strpbrk
    move.l  d0,d3
    addq.w  #8,a7
    bne.b   save_match
    move.l  d4,d0
    movem.l -16(a5),d3-d4
    unlk    a5
    rts
