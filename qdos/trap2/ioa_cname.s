;
; int ioa_cnam(chanid_t channel, char *buffer, short length)
; SMSQ trap #2, function 6. The result in buffer is a QDOS string.
;
    .text
    .even
    .globl _ioa_cnam

_ioa_cnam:
    move.l  d2,-(a7)
    move.l  8(a7),a0
    move.l  12(a7),a1
    move.w  16(a7),d2
    moveq   #6,d0
    trap    #2
    move.l  (a7)+,d2
    rts
