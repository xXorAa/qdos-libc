;
; Build a filename from device, directory, base name and extension.
;
    .text
    .even
    .globl _strmfn

_strmfn:
    link    a5,#0
    movem.l d3-d6/a2,-(a7)
    move.l  8(a5),d3
    move.l  24(a5),a2
    move.l  20(a5),d4
    move.l  16(a5),d5
    move.l  12(a5),d6
    move.l  d3,a0
    clr.b   (a0)

    tst.l   d6
    beq.b   check_directory
    move.l  d6,a0
    tst.b   (a0)
    beq.b   check_directory
    move.l  d6,-(a7)
    move.l  d3,-(a7)
    jsr     __StrCpy
    move.l  d3,-(a7)
    bsr.b   append_separator
    lea     12(a7),a7
check_directory:
    tst.l   d5
    beq.b   finish_path
    move.l  d5,a0
    tst.b   (a0)
    beq.b   finish_path
    move.l  d5,-(a7)
    move.l  d3,-(a7)
    jsr     __StrCat
    addq.w  #8,a7
finish_path:
    move.l  d3,-(a7)
    bsr.b   append_separator
    tst.l   d4
    beq.b   check_extension
    move.l  d4,a0
    tst.b   (a0)
    beq.b   check_extension
    move.l  d4,-(a7)
    move.l  d3,-(a7)
    jsr     __StrCat
    addq.w  #8,a7
check_extension:
    move.l  a2,d0
    beq.b   done
    tst.b   (a2)
    beq.b   done
    move.b  __SLASH,d0
    cmp.b   (a2),d0
    beq.b   append_extension
    move.l  d3,-(a7)
    bsr.b   append_separator
    addq.w  #4,a7
append_extension:
    move.l  a2,-(a7)
    move.l  d3,-(a7)
    jsr     __StrCat
done:
    movem.l -20(a5),d3-d6/a2
    unlk    a5
    rts

; Append a separator to a nonempty string unless it already has one.
append_separator:
    link    a5,#-8
    movem.l d3/a2,-(a7)
    move.l  8(a5),-(a7)
    jsr     __StrLen
    move.l  d0,d3
    beq.b   separator_done
    move.l  8(a5),a0
    adda.l  d3,a0
    subq.w  #1,a0
    move.l  a0,a2
    move.b  (a2)+,d0
    cmp.b   __SLASH,d0
    beq.b   separator_done
    move.b  __SLASH,(a2)+
    clr.b   (a2)
separator_done:
    movem.l -16(a5),d3/a2
    unlk    a5
    rts
