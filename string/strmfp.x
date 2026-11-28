;
; Build a filename from a path and a name.
;
    .text
    .even
    .globl _strmfp

_strmfp:
    link    a5,#-8
    movem.l d3-d4/a2,-(a7)
    move.l  8(a5),d3
    move.l  12(a5),-(a7)
    move.l  d3,-(a7)
    jsr     __StrCpy
    move.l  d3,-(a7)
    jsr     __StrLen
    move.l  d0,d4
    beq.b   append_name
    add.l   d3,d0
    subq.l  #1,d0
    move.l  d0,a2
    move.b  (a2)+,d0
    cmp.b   __SLASH,d0
    beq.b   append_name
    move.b  __SLASH,(a2)+
    clr.b   (a2)
append_name:
    move.l  16(a5),-(a7)
    move.l  d3,-(a7)
    jsr     __StrCat
    movem.l -20(a5),d3-d4/a2
    unlk    a5
    rts
