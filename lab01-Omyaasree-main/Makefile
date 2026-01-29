.PHONY: all clean
CC      := gcc
CFLAGS  := -g -O2 -Wall -Wextra
LDFLAGS := -g

PROGS := hello argslens
HELLO_OBJS := hello.o
ARGSLENS_OBJS := argslens.o
OBJS := ${HELLO_OBJS} ${ARGSLENS_OBJS}

%.o: %.c
	${CC} -c ${CFLAGS} -o $@ $<

all: ${PROGS}

hello: ${HELLO_OBJS}
	${CC} ${LDFLAGS} -o $@ $^

argslens: ${ARGSLENS_OBJS}
	${CC} ${LDFLAGS} -o $@ $^

clean:
	rm -rf ${PROGS} ${OBJS}
