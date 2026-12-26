; Test kernel, the part in the simulator
;
; It only carries memory and registers between the program and zsim.py, which
; implements the system calls. Bytes go through the "simif" of ucsim, mapped
; at 0x0FFF. Commands from the host:
;	'R' addr len		send memory
;	'W' addr len data	write memory
;	'F' addr len value	fill memory
;	'G'			load the registers from regs, return to the program

.module kernel
.z180

SIMIF = 0x0FFF
ESC = 0xFD

.area _VECTORS (ABS)

.org 0x0000
			di
			jr start

.org 0x0038
			ld (reg_a), a
			ld (reg_sp), sp
			ld (reg_ix), ix
			ld (reg_iy), iy
start:
			ld sp, #0x0F00
			ld a, #'S
			call put
loop:
			call get
			cp a, #'R
			jr z, cmd_read
			cp a, #'W
			jr z, cmd_write
			cp a, #'F
			jr z, cmd_fill

			; Leave garbage in the registers a call may change
			ld a, #0xA5
			ld b, a
			ld c, a
			ld ix, (reg_ix)
			ld iy, (reg_iy)
			ld hl, (reg_hl)
			ld de, (reg_de)
			ld sp, (reg_sp)
			ret

cmd_read:
			call get_range
1$:			ld a, (hl)
			call put
			inc hl
			dec bc
			ld a, b
			or a, c
			jr nz, 1$
			jr loop

cmd_write:
			call get_range
2$:			call get
			ld (hl), a
			inc hl
			dec bc
			ld a, b
			or a, c
			jr nz, 2$
			jr loop

cmd_fill:
			call get_range
			call get
			ld (hl), a
			ld d, h
			ld e, l
			inc de
			dec bc
			ld a, b
			or a, c
			jr z, loop
			ldir
			jr loop

; hl = address, bc = length (not 0)
get_range:
			call get
			ld l, a
			call get
			ld h, a
			call get
			ld c, a
			call get
			ld b, a
			ret

put:
			push af
			ld a, #'w
			ld (SIMIF), a
			pop af
			ld (SIMIF), a
			ret

; ucsim cannot read 0xFF from a file: bytes from ESC up come as ESC, byte - ESC
get:
			call get_raw
			cp a, #ESC
			ret nz
			call get_raw
			add a, #ESC
			ret

get_raw:
			ld a, #'f
			ld (SIMIF), a
			ld a, (SIMIF)
			or a, a
			jr z, get_raw
			ld a, #'r
			ld (SIMIF), a
			ld a, (SIMIF)
			ret

.org 0x0F80
regs:
reg_sp:		.dw 0
reg_ix:		.dw 0
reg_iy:		.dw 0
reg_hl:		.dw 0
reg_de:		.dw 0
reg_a:		.db 0

.area _DATA
