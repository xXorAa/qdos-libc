;
; Replace the filename extension. The last QDOS separator found in
; the destination is the extension delimiter.
;
    .text
    .even
    .globl _strmfe

_strmfe:
    link    a5,#-4
    movem.l d3/a2-a3,-(a7)
    move.l  8(a5),d3
    lea     __SLASH,a3
    move.l  12(a5),-(a7)
    move.l  d3,-(a7)
    jsr     __StrCpy
    bra.b   check_leading_separator
skip_leading_separator:
    addq.l  #1,d3
check_leading_separator:
    move.l  d3,a0
    move.b  (a0),d0
    cmp.b   (a3),d0
    beq.b   skip_leading_separator
    move.b  (a3),d0
    ext.w   d0
    ext.l   d0
    move.l  d0,-(a7)
    move.l  d3,-(a7)
    jsr     _strrchr
    move.l  d0,a2
    tst.l   d0
    beq.b   check_extension
    clr.b   (a2)
check_extension:
    move.l  16(a5),a0
    move.b  (a0),d0
    cmp.b   (a3),d0
    beq.b   append_extension
    move.l  d3,-(a7)
    jsr     __StrLen
    add.l   d3,d0
    move.l  d0,a2
    move.b  (a3),(a2)+
    clr.b   (a2)
    addq.w  #4,a7
append_extension:
    move.l  16(a5),-(a7)
    move.l  d3,-(a7)
    jsr     __StrCat
    movem.l -16(a5),d3/a2-a3
    unlk    a5
    rts
