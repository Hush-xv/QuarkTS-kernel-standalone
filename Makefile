# QuarkTS standalone kernel
# Targets:
#   make            -> build libquarkts.a + smoke_test
#   make clean
# Works with GNU make / mingw32-make.

CC      ?= gcc
AR      ?= ar
CFLAGS  ?= -std=c99 -Wall -Wextra -O2
INCLUDE := -Iinclude

KSRC := qlists.c qclock.c qstimers.c qcritical.c qkernel.c qtasks.c \
        qcoroutine.c qmemmang.c qqueues.c qfsm.c qatcli.c qtrace.c \
        qioutils.c qedgecheck.c qbsbuffers.c qresponse.c
KOBJ := $(KSRC:.c=.o)

all: libquarkts.a smoke_test

libquarkts.a: $(KOBJ)
	$(AR) rcs $@ $(KOBJ)

%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDE) -c $< -o $@

smoke_test: main.c libquarkts.a
	$(CC) $(CFLAGS) $(INCLUDE) main.c libquarkts.a -o smoke_test

clean:
	$(RM) $(KOBJ) libquarkts.a smoke_test smoke_test.exe

.PHONY: all clean
