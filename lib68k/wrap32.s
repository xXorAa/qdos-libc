#
;	wrap32.s
;
;	Wrapper routine to help test 32 bit support routines
;
;	Amendmet History:
;	~~~~~~~~~~~~~~~~~
;	25 Aug 00	DJW   - First Version

#include "68kconf.h"

	.text

;	Routines that take two long long parameters and a results pointer

	.globl	_Xlmul
	.globl	_Xulmul
	.globl	_Xldiv
	.globl	_Xuldiv
	.globl	_Xlrem
	.globl	_Xulrem

	.extern	.Xlmul
	.extern	.Xulmul
	.extern	.Xldiv
	.extern	.Xuldiv
	.extern	.Xlrem
	.extern	.Xulrem

_Xlmul:
	lea 	.Xlmul,a0
	bra 	shared

_Xulmul:
	lea 	.Xulmul,a0
	bra 	shared

_Xldiv:
	lea 	.Xldiv,a0
	bra 	shared

_Xuldiv:
	lea 	.Xuldiv,a0
	bra 	shared

_Xlrem:
	lea 	.Xlrem,a0
	bra 	shared

_Xulrem:
	lea 	.Xulrem,a0
	bra 	shared

shared:
	lea 	rtsaddr(pc),a1
	move.l	(a7)+,(a1)			; save return address
	jsr 	(a0)				; call support routine
	move.l	(a7),a0 			; get results area address
	move.l	d0,(a0) 			; move results to results area
	move.l	rtsaddr(pc),a0		; get original return address
	sub.l	#8,a7				; pretend parameters were NOT removed
	jmp 	(a0)				; return to calling point


rtsaddr:
	.dc.l	0


;	Assign op routines

	.globl	_Xaslmul
	.globl	_Xasulmul
	.globl	_Xasldiv
	.globl	_Xasuldiv
	.globl	_Xaslrem
	.globl	_Xasulrem

	.extern	.Xaslmul
	.extern	.Xasulmul
	.extern	.Xasldiv
	.extern	.Xasuldiv
	.extern	.Xaslrem
	.extern	.Xasulrem

_Xaslmul:
	lea 	.Xaslmul,a0
	bra 	shared_as

_Xasulmul:
	lea 	.Xasulmul,a0
	bra 	shared_as

_Xasldiv:
	lea 	.Xasldiv,a0
	bra 	shared_as

_Xasuldiv:
	lea 	.Xasuldiv,a0
	bra 	shared_as

_Xaslrem:
	lea 	.Xaslrem,a0
	bra 	shared_as

_Xasulrem:
	lea 	.Xasulrem,a0

shared_as:
	lea 	rtsaddr(pc),a1
	move.l	(a7)+,(a1)			; save return address

	jsr 	(a0)				; call support routine

	sub.l	#8,a7				; pretend parameters NOT removed
	move.l	rtsaddr(pc),a0		; get original return address
	jmp 	(a0)				; return to calling point

	.end
