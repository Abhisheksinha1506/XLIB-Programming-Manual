;-------------------------------------------------------
text	segment word public 'CODE'
CGROUP	group	text
;-------------------------------------------------------
	public UskXtab
	public org29vect
	public RsectionEnd
	public int29trap
	public AddKTab
;-------------------------------------------------------

org29vect	dd	?	;original vector
PendingC	db	0	;kanji 1st byte saved
		db	0	;dummy

UskXtab		dw	94 dup (?)
AddKTab		label word
	dw	08BC4h	;0EA9Fh,ãƒ
	dw	0968Ah	;0EAA0h,ñä
	dw	09779h	;0EAA1h,óy
	dw	0E0F4h	;0EAA2h,‡Ù
	dw	0000h	;0EAA3h,Í£
	dw	0000h	;0EAA4h,Í§

KsXTab		dw	86A2h, 86A4h, 86AEh, 86B2h
		dw	86BAh, 86B6h, 86BEh, 86CEh
		dw	86C6h, 86D6h, 86DEh
		dw	86A3h, 86A5h, 86B1h, 86B5h
		dw	86BDh, 86B9h, 86C5h, 86D5h
		dw	86CDh, 86DDh, 86EDh
		dw	86C2h, 86D1h, 86CAh, 86D9h
		dw	86E1h, 86BFh, 86D2h, 86C7h
		dw	86DAh, 86E4h

IFDEF XCHGSUPPORT
;	translation table
;		MUST BE SORTED BY first word

		even
XlatTable	label word
	dw	088B1h, 0E9CBh	;à±ÈÀ
	dw	089A7h, 0E9F2h	;âßÈÚ
	dw	08A61h, 0E579h	;äaÂy
	dw	08A68h, 09D98h	;ähùò
	dw	08A96h, 0E27Dh	;äñ‚}
	dw	08AC1h, 09FF3h	;ä¡üÛ
	dw	08AD0h, 0E67Ch	;ä–Ê|
	dw	08BC4h, 0EA9Fh	;ãƒÍü
	dw	08C7Ah, 0E8F2h	;åzËÚ
	dw	08D7Bh, 0E1E6h	;ç{·Ê
	dw	08EC7h, 0E541h	;é«ÂA
	dw	09078h, 0E8D5h	;êxË’
	dw	09147h, 0E6CBh	;ëGÊÀ
	dw	092D9h, 09AE2h	;íŸö‚
	dw	09376h, 0E1E8h	;ìv·Ë
	dw	0938Eh, 09E8Dh	;ìéûç
	dw	09393h, 09FB7h	;ììü∑
	dw	093F4h, 0E78Eh	;ìÙÁé
	dw	09488h, 0E5A2h	;îàÂ¢
	dw	0954Fh, 09E77h	;ïOûw
	dw	0968Ah, 0EAA0h	;ñäÍ†
	dw	09699h, 098D4h	;ñôò‘
	dw	096F7h, 0E54Dh	;ñ˜ÂM
	dw	09779h, 0EAA1h	;óyÍ°
	dw	09855h, 0E2C4h	;òU‚ƒ
	dw	098D4h, 09699h	;ò‘ñô
	dw	09AE2h, 092D9h	;ö‚íŸ
	dw	09D98h, 08A68h	;ùòäh
	dw	09E77h, 0954Fh	;ûwïO
	dw	09E8Dh, 0938Eh	;ûçìé
	dw	09FB7h, 09393h	;ü∑ìì
	dw	09FF3h, 08AC1h	;üÛä¡
	dw	0E0F4h, 0EAA2h	;‡ÙÍ¢
	dw	0E1E6h, 08D7Bh	;·Êç{
	dw	0E1E8h, 09376h	;·Ëìv
	dw	0E27Dh, 08A96h	;‚}äñ
	dw	0E2C4h, 09855h	;‚ƒòU
	dw	0E541h, 08EC7h	;ÂAé«
	dw	0E54Dh, 096F7h	;ÂMñ˜
	dw	0E579h, 08A61h	;Âyäa
	dw	0E5A2h, 09488h	;Â¢îà
	dw	0E67Ch, 08AD0h	;Ê|ä–
	dw	0E6CBh, 09147h	;ÊÀëG
	dw	0E78Eh, 093F4h	;ÁéìÙ
	dw	0E8D5h, 09078h	;Ë’êx
	dw	0E8F2h, 08C7Ah	;ËÚåz
	dw	0E9CBh, 088B1h	;ÈÀà±
	dw	0E9F2h, 089A7h	;ÈÚâß
	dw	0EA9Fh, 08BC4h	;Íüãƒ
	dw	0EAA0h, 0968Ah	;Í†ñä
	dw	0EAA1h, 09779h	;Í°óy
	dw	0EAA2h, 0E0F4h	;Í¢‡Ù
XlatTabSize	equ	($ - XlatTable) / 4
ENDIF ;XCHGSUPPORT

	even
	assume cs:text
IFDEF XCHGSUPPORT
Xsearch	proc near
	push	si
	push	di
	push	bx
	push	cx
	push	dx
	mov	cx, 0
	mov	dx, XlatTabSize - 1
	mov	si, offset CGROUP:XlatTable
xsloop:	cmp	dx, cx
	jc	xsnotf
	mov	bx, cx
	add	bx, dx
	shr	bx, 1	; / 2
	mov	di, bx	;
	shl	bx, 1	; * 4
	shl	bx, 1	;
	cmp	ax, cs:[si + bx]
	jnz	xsnext
	mov	ax, cs:[si + bx + 2]
	stc
	jmp short xsend
xsnext:	jc	xsn010
	inc	di
	mov	cx, di
	jmp short xsloop
xsn010:
	dec	di
	mov	dx, di
	jmp short xsloop
xsnotf:	or	ax,ax
xsend:	pop	dx
	pop	cx
	pop	bx
	pop	di
	pop	si
	ret
Xsearch	endp
ENDIF ;XCHGSUPPORT

	even
int29trap proc far
	sti
	cmp	byte ptr cs:PendingC, 0
	jnz	do_second_byte
	cmp	al, 081h
	jc	notj1
	cmp	al, 09Fh + 1
	jc	isj1
	cmp	al, 0E0h
	jc	notj1
	cmp	al, 0EFh + 1
	jnc	notj1
isj1:	mov	byte ptr cs:PendingC, al
	iret
notj1:	jmp	dword ptr cs:org29vect
do_second_byte:
	push	ax
	push	bx
	mov	ah, 0
	xchg	ah, byte ptr cs:PendingC	;ax <- shift jis code
IFDEF XCHGSUPPORT
	call	Xsearch				;
ENDIF ;XCHGSUPPORT
	cmp	ax, 0EA9Fh			;jis:7421
	jc	not2x
	cmp	ax, 0EAA4h + 1			;jis:7426
	jnc	not2x
	mov	bx, offset CGROUP:AddKTab
	sub	ax, 0EA9Fh			;
	jmp short gettab
not2x:	cmp	ax, 849Fh			;keisen: jis:2821
	jc	test2				;
	cmp	ax, 84BEh + 1			;keisen: jis:2840
	jnc	test2				;
	mov	bx, offset CGROUP:KsXTab	;
	sub	ax, 849Fh			;
	jmp short gettab
test2:
	cmp	ax, 819Fh			;jis:2221h
	jc	put2bytes
	cmp	ax, 81FCh + 1			;jis:227Eh
	jnc	put2bytes
	mov	bx, offset CGROUP:UskXtab
	sub	ax, 819Fh
gettab:	add	ax, ax
	add	bx, ax
	mov	ax, cs:[bx]
put2bytes:
	push	ax
	xchg	ah, al
	pushf
	call	dword ptr cs:org29vect
	pop	ax
	pushf
	call	dword ptr cs:org29vect
	pop	bx
	pop	ax
	iret
int29trap endp

RsectionEnd:

text ends
end
