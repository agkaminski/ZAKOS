# Rules for programs for ZAKOS. A Makefile needs only:
#
#	TARGET = hello
#	SRC = main.c
#	include /path/to/sdk/share/zakos.mk
#
# Optional: ZCFLAGS for the compiler (-DNAME, -Idir, --fast),
# ZLDFLAGS for linking (--nofloat, --map file), LIBS for .lib files.

ZAKOS_SDK := $(patsubst %/share/,%,$(dir $(abspath $(lastword $(MAKEFILE_LIST)))))
ZCC = $(ZAKOS_SDK)/bin/zcc
ZOBJ = $(addsuffix .rel, $(basename $(SRC)))

.PHONY: all clean

all: $(TARGET).ZEX

$(TARGET).ZEX: $(ZOBJ) $(LIBS) $(wildcard $(ZAKOS_SDK)/lib/*)
	@$(ZCC) $(ZLDFLAGS) -o $@ $(ZOBJ) $(LIBS)

%.rel: %.c $(wildcard *.h) Makefile
	$(ZCC) $(ZCFLAGS) -c -o $@ $<

%.rel: %.s Makefile
	$(ZCC) -c -o $@ $<

clean:
	rm -f $(TARGET).ZEX $(ZOBJ)
