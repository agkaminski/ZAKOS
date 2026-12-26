# ZAKOS libc, based on the MINIX 2 library
#
# make			build the SDK in build/sdk
# make test		run the tests in ucsim_z80
# make clean
#
# STACK_ARGS=0		do not carry data for system calls through the stack, and
#			do not check that in the tests. For a kernel which can read
#			the memory of the process (copy_from_user), see
#			src/sys/bounce.h

CC := $(shell if command -v sdcc-sdcc > /dev/null 2>&1; then echo "sdcc-sdcc"; else echo "sdcc"; fi)
AS := $(shell if command -v sdcc-sdasz80 > /dev/null 2>&1; then echo "sdcc-sdasz80"; else echo "sdasz80"; fi)
AR := $(shell if command -v sdcc-sdar > /dev/null 2>&1; then echo "sdcc-sdar"; else echo "sdar"; fi)

STACK_ARGS ?= 1

# --nogenconstprop: this optimization of sdcc 4.6.0 loses the sign extension
# of an int passed as a long
CFLAGS = -mz180 --std-sdcc99 --opt-code-size --max-allocs-per-node 3000 \
  --nogenconstprop --disable-warning 93 -I include -DSTACK_ARGS=$(STACK_ARGS)

# Objects of the two STACK_ARGS variants do not mix
OBJ = build/obj$(STACK_ARGS)
SDK = build/sdk

SRC = $(filter-out src/regex/engine.c, $(wildcard src/*/*.c))
RELS = $(patsubst src/%.c, $(OBJ)/%.rel, $(filter-out src/stdio/doprnt.c src/stdio/doscan.c, $(SRC)))
SYSCALLS := $(shell awk 'NF == 2 && $$2 ~ /^([0-9]+|-)$$/ { print $$1 }' src/sys/syscalls.tbl)
RELS += $(patsubst %, $(OBJ)/gen/sys_%.rel, $(SYSCALLS))
HDR = $(shell find include src -name '*.h')
SDKFILES = $(shell find include sdk -type f)

# The core of printf() and scanf() is not in libc.lib: a program is linked with
# float.lib or with nofloat.lib
FLOAT = $(OBJ)/stdio/doprnt.rel $(OBJ)/stdio/doscan.rel
NOFLOAT = $(OBJ)/nofloat/doprnt.rel $(OBJ)/nofloat/doscan.rel
LIBS = $(OBJ)/libc.lib $(OBJ)/float.lib $(OBJ)/nofloat.lib

# From the library of sdcc: support for the generated code, and functions which
# are there in assembler. Everything else is left out, so that a function
# missing in libc is an error and not a silent use of an incompatible one.
SDCCRT = ^(div|mod|mul)|^_+(div|mod|mul)|^_fs|2fs\.rel$$|^__sdcc|^crtenter|^(memcpy|memmove|strcpy|strlen|abs|setjmp)\.rel$$

.PHONY: all clean test
.DELETE_ON_ERROR:
.SECONDARY:

all: $(SDK)/lib/.variant$(STACK_ARGS)

$(SDK)/lib/.variant$(STACK_ARGS): $(LIBS) $(OBJ)/crt0.rel $(SDKFILES) LICENSE src/regex/COPYRIGHT
	@mkdir -p $(SDK)/lib
	@cp -r include sdk/. $(SDK)
	@cp $(LIBS) $(OBJ)/crt0.rel $(SDK)/lib
	@cp LICENSE $(SDK)/LICENSE
	@cp src/regex/COPYRIGHT $(SDK)/LICENSE.regex
	@rm -f $(SDK)/lib/.variant0 $(SDK)/lib/.variant1
	@touch $@
	@echo "The SDK is in $(SDK)"

$(OBJ)/libc.lib: $(RELS)
	@mkdir -p $(OBJ)/sdcc
	@lib=$$(sh src/sys/sdcclib.sh $(CC)) && cd $(OBJ)/sdcc && \
	  $(AR) x "$$lib" $$($(AR) t "$$lib" | grep -E '$(SDCCRT)')
	@echo "AR $@"
	@rm -f $@
	@$(AR) rcs $@ $(RELS) $(OBJ)/sdcc/*.rel

$(OBJ)/float.lib: $(FLOAT)
$(OBJ)/nofloat.lib: $(NOFLOAT)
$(OBJ)/float.lib $(OBJ)/nofloat.lib:
	@echo "AR $@"
	@rm -f $@
	@$(AR) rcs $@ $^

$(OBJ)/crt0.rel: src/sys/crt0.s
	@mkdir -p $(@D)
	@echo "AS $@"
	@$(AS) -g -o $@ $<

$(OBJ)/%.rel: src/%.c $(HDR) Makefile
	@mkdir -p $(@D)
	@echo "CC $@"
	@$(CC) $(CFLAGS) -c -o $@ $<
	@awk -f sdk/share/check.awk $(@:.rel=.asm)

$(OBJ)/regex/regexec.rel: src/regex/engine.c

$(OBJ)/nofloat/%.rel: src/stdio/%.c $(HDR) Makefile
	@mkdir -p $(@D)
	@echo "CC $@"
	@$(CC) $(CFLAGS) -DNOFLOAT -c -o $@ $<
	@awk -f sdk/share/check.awk $(@:.rel=.asm)

$(OBJ)/gen/%.rel: $(OBJ)/gen/%.s
	@echo "AS $@"
	@$(AS) -g -o $@ $<

$(OBJ)/gen/%.s: src/sys/syscalls.tbl src/sys/mksyscall.sh
	@mkdir -p $(@D)
	@sh src/sys/mksyscall.sh $< $* > $@

test: all
	STACK_ARGS=$(STACK_ARGS) CC=$(CC) AS=$(AS) python3 -B test/run.py $(TESTS)

clean:
	@rm -rf build
