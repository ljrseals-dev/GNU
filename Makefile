CC       ?= cc
MYMODULAR?= ./mymodular
CFLAGS   ?= -std=c11 -O1 -g -Wall -Wextra -I. -I$(MYMODULAR)

SENSE_SRCS = senses/senses.c senses/sight.c senses/hearing.c senses/touch.c \
             senses/smell.c senses/taste.c
# IR core from mymodular, needed only for the standalone ./senses binary.
IR_SRCS    = $(MYMODULAR)/ir/util.c $(MYMODULAR)/ir/module.c $(MYMODULAR)/ir/analysis.c \
             $(MYMODULAR)/ir/eval.c $(MYMODULAR)/ir/verify.c $(MYMODULAR)/ir/print.c \
             $(MYMODULAR)/ir/parse.c

SENSE_OBJS = $(SENSE_SRCS:.c=.o)

all: senses libsenses.a

senses: $(SENSE_OBJS) senses/main.o
	$(CC) $(CFLAGS) -o $@ $(SENSE_OBJS) senses/main.o $(IR_SRCS)

libsenses.a: $(SENSE_OBJS)
	ar rcs $@ $(SENSE_OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

test: senses
	sh tests/run_all.sh

fuzz:
	@echo "Run the fuzzer from your mymodular tree: make -C $(MYMODULAR) fuzz"

clean:
	rm -f $(SENSE_OBJS) senses/main.o senses libsenses.a

.PHONY: all test fuzz clean
