; Sprite f7
;
;       Mode 4
;       +|-------+
;       -ggg gggg-
;       |g   g  g|
;       |g      g|
;       |gg    g |
;       |g     g |
;       |g    g  |
;       |g    g  |
;       +|-------+
;
; AMENDMENT HISTORY
; ~~~~~~~~~~~~~~~~~
;   First Version       Tony Tebby
;
;   01 Nov 93   DJW   - Added underscore to Entry point name
;                     - Changed entry point name (replacing mes by sprite)
;                     - Changed section name to text
;
        .text
        .globl    _wm_sprite_f7
        .extern    _wm_sprite_zero
_wm_sprite_f7:
        .dc.w    $0100,$0000
        .dc.w    8,7,0,0
        .dc.l    sc4_f7-*
        .dc.l    _wm_sprite_zero-*
        .dc.l    0
sc4_f7:
        .dc.w    $EF00,$0000
        .dc.w    $8900,$0000
        .dc.w    $8100,$0000
        .dc.w    $C200,$0000
        .dc.w    $8200,$0000
        .dc.w    $8400,$0000
        .dc.w    $8400,$0000
;
        .end
