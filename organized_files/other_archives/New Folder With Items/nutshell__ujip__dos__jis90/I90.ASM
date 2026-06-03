;-------------------------------------------------------
text	segment word public 'CODE'
CGROUP	group	text
;-------------------------------------------------------
	extrn FontTable:byte
	extrn CvTable:word
	extrn AddKTab:word
	extrn UskXtab:word
	extrn int29trap:near
	extrn RsectionEnd:near
	extrn org29vect:dword
;-------------------------------------------------------

	assume cs:text, ds:text, es:text

_PSP		dw	?
UsCode		dw	767Eh
UskBuf		db	34 dup (?)
IamThere	db	?
do_env_free	db	?
myname		db	'jis90',0

msg0	proc near
	pop	bx
	mov	al, cs:[bx]
	inc	bx
	push	bx
	or	al, al
	jnz	msg010
	ret
msg010:	mov	dl, al
	mov	ax, 0200h
	int	21h
	jmp short msg0
msg0	endp

OldCheck proc near
	push	es
	xor	ax, ax			;mov	ax, 0000h
	mov	es, ax
	mov	al, es:[500h]
	and	al, 1
	mov	ax, 767Eh		;old type usk last
	jz	OC010
	mov	al, es:[501h]		;
	and	al, 30h			;
	cmp	al, 30h			;U ?
	mov	ax, 767Eh		;old type usk last
	jz	OC010
	mov	ax, 777Eh		;new type usk last
OC010:	mov	UsCode, ax
	pop	es
	ret
OldCheck endp

Rcheck	proc near
	push	es
	les	di, org29vect
	mov	si, offset CGROUP:int29trap
	mov	cx, offset CGROUP:RsectionEnd
	sub	cx, si			;
	rep cmpsb			;
	mov	al, 0			;
	jnz	thereis			;
	mov	al, 1			;
thereis:
	mov	IamThere, al		;
	pop	es			;
	ret
Rcheck	endp

initialize proc near

	mov	ax, ds
	mov	cs:_PSP, ax
	mov	ax, cs
	mov	ds, ax

	mov	ax, 3529h		;get vect
	int	21h			;
	mov	word ptr org29vect, bx	;
	mov	word ptr org29vect + 2, es

	call	OldCheck
	call	Rcheck
	mov	ax, _PSP
	mov	es, ax
	mov	si, 0080h
	mov	cl, byte ptr es:[si]
	mov	ch, 0
	inc	si
	inc	cx
argnext:dec	cx
	jcxz	only_usk
arg:	mov	al, es:[si]
	inc	si
	cmp	al, ' '
	jz	argnext
	cmp	al, 9
	jz	argnext
	cmp	al, '-'
	jz	argnext
	cmp	al, '/'
	jz	argnext
	cmp	al, 'R'
	jz	try_remove
	cmp	al, 'r'
	jz	try_remove
	cmp	al, 'S'
	jz	try_reg_env_free
	cmp	al, 's'
	jz	try_reg

	call	msg0
	db	'jis90.exe: view JIS-90 charactors',13,10
	db	'Usage:',13,10
	db	'	jis90 [s|r]',13,10
	db	'		no arg - set user font only',13,10
	db	'		s - stay resident',13,10
	db	'		r - remove me',13,10
	db	0
	jmp	short exit1

try_remove:
	test	IamThere, 0FFh
	jnz	do_remove
	call	msg0
	db	'jis90.exe: not found',13,10,0
exit1:	mov	ax, 4C01h
	int	21h

only_usk:
	call	PutUsK
	mov	ax, 4C00h
	int	21h

do_remove:
	push	ds
	mov	es, word ptr cs:org29vect + 2
	lds	dx, dword ptr es:[org29vect]
	mov	ax, 2529h
	int	21h
	pop	ds
	mov	es, word ptr cs:org29vect + 2
	mov	es, es:[_PSP]
	mov	es, es:[2Ch]
	mov	ax, es			;
	or	ax, ax			;
	jz	neednotfreeenv
	mov	ax, 4900h		;
	int	21h			;
neednotfreeenv:
	mov	es, word ptr cs:org29vect + 2
	mov	es, es:[_PSP]
	mov	ax, 4900h		;
	int	21h			;
	call	msg0			;
	db	'jis90.exe: removed',13,10,0
	mov	ax, 4C00h		;
	int	21h			;

try_reg_env_free:
	mov	byte ptr do_env_free, 1
	jmp short trg010
try_reg:
	mov	byte ptr do_env_free, 0
trg010:
	call	PutUsK
	mov	si, offset CGROUP:CvTable
	mov	di, offset CGROUP:UskXtab

IFDEF XCHGSUPPORT
	add si, 6 * 2
ELSE
	add si, 2 * 2
ENDIF
	mov	cx, 94
	mov	ax, ds
	mov	es, ax
	cld
	rep	movsw

	test	IamThere, 0FFh
	jnz	noreg

	call	msg0			;
	db	'jis90.exe: stay resident',13,10,0

	mov	dx, offset CGROUP:int29trap
	mov	ax, 2529h		;
	int	21h			;

	test	byte ptr do_env_free, 0FFh
	jz	notfreefirst
	mov	ax, cs:[_PSP]
	mov	ds, ax
	mov	es, ax
	mov	si, 00FFh - 5
	mov	di, 00FFh
	mov	cx, 122
	std
	rep movsb
	cld
	mov	ax, cs
	mov	ds, ax
	mov	si, offset CGROUP:myname
	mov	di, 0081h
	mov	cx, 5
	rep movsb
	mov	di, 80h
	add	byte ptr es:[di], 5

	mov	es, cs:[_PSP]
	xor	ax, ax
	xchg	ax, es:[2Ch]
	mov	es, ax			;
	mov	ax, 4900h		;
	int	21h			;
	jmp short notfreefirst		;

notfreefirst:

	mov	dx, offset CGROUP:RsectionEnd
	mov	cl, 4			;
	shr	dx, cl			;
	inc	dx			;for save
	add	dx, 16			;PSP
	mov	ax, 3100h		;
	int 21h

noreg:
	call	msg0			;
	db	'jis90.exe: already exists',13,10,0
	mov	ax, 4C01h
	int	21h
initialize endp

jis2sj	proc near
	add	ax,217Eh
	xor	ah,40h
	stc
	rcr	ah,1
	jc	endjs
	sub	al,0DEh
	sbb	al,80h
endjs:	ret
jis2sj	endp

SetUsk	proc	near
	push	si
	push	di
	cld
	mov	cl, 5		; * 32
	shl	ax, cl
	mov	si , offset CGROUP:FontTable
	add	si, ax
	mov	di, offset CGROUP:UskBuf + 2
	mov	cx, 32/2
	mov	ax, ds
	mov	es, ax
	rep	movsw
	mov	ax, 1A00h		;define user char
	mov	bx, ds
	mov	cx, offset CGROUP:UskBuf
	mov	dx, UsCode
	int	18h
	pop	di
	pop	si
	ret
SetUsk	endp

PutUsk	proc near
	mov	ax, 1B01h		;dot access mode
	int	18h			;

	mov	si, offset CGROUP:CvTable
	mov	di, offset CGROUP:AddKTab
	mov	cx, 6	;the # of added codes
pk2loop:
	push	cx
IFNDEF XCHGSUPPORT
	cmp	word ptr [di], 0
	jnz pk2l2
ENDIF ;XCHGSUPPORT
	mov	ax, [si]
	call	SetUsk
	mov	ax, UsCode
	call	jis2sj
	mov	word ptr [di], ax
	dec	word ptr UsCode
	inc	si
	inc	si
pk2l2:
	inc di
	inc di
	pop	cx
	loop pk2loop

;mov	si, offset CGROUP:CvTable
	mov	di, 819Fh		;
puk000:	mov	ax, word ptr [si]	;
	cmp	ax, 0100h		;
	jnc	puk010
	call	SetUsk
	mov	ax, UsCode		;
	call	jis2sj
	mov	word ptr [si], ax	;
	dec	word ptr UsCode	;
puk010:	inc	si
	inc	si
	inc	di
	cmp	di, 81FCh + 1
	jc	puk000
	mov	ax, 1B00h		;code access mode
	int	18h
	ret
PutUsk	endp

text ends

_STACK		segment stack 'STACK'
	dw 128 dup (?)
_STACK ends

end initialize
