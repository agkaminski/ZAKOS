; ZAKOS user space startup code

.module crt0

.globl _main
.globl _exit

.z180

; User space memory layout:
; 0x0000 -> 0x0FFF kernel entry point
; 0x1000 -> 0xEFFF code, data and heap
; 0xF000 -> 0xFFFF stack

; The kernel jumps to 0x1000. There is space for 0x20 bytes, _CODE is linked
; at 0x1020.
.area _HEADER (ABS)
.org 0x1000

			; The kernel leaves argc and argv on the stack
			call init
			pop hl ; argc
			pop de ; argv
			call _main
			ex de, hl ; exit(main())
			call _exit
loop:		halt
			jr loop

; Order of the areas
.area _HOME
.area _CODE
.area _INITIALIZER
.area _GSINIT
.area _GSFINAL

.area _DATA
.area _INITIALIZED
.area _BSEG
.area _BSS
.area _HEAP

.globl l__DATA
.globl s__DATA
.globl l__INITIALIZER
.globl s__INITIALIZER
.globl s__INITIALIZED

.area _GSINIT
init:
			; Zero .bss. The last byte is the one after _DATA: first byte of
			; _INITIALIZED or of the heap, both get their value later
			ld hl, #s__DATA
			ld d, h
			ld e, l
			inc de
			ld (hl), #0
			ld bc, #l__DATA
			ld a, b
			or a, c
			jr z, 1$
			ldir
1$:
			; Copy .data
			ld bc, #l__INITIALIZER
			ld a, b
			or a, c
			jr z, 2$
			ld de, #s__INITIALIZED
			ld hl, #s__INITIALIZER
			ldir
2$:
			; Compiler generated initialization follows

.area _GSFINAL
			ret

; End of .bss, the heap starts here
.area _CODE
___heap_start::
			.dw s__HEAP
