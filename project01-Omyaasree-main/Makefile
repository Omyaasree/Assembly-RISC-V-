.PHONY: all clean
CC      := gcc
CFLAGS  := -g -O2 -Wall -Wextra
LDFLAGS := -g

PROGS := numinfo numconv
NUMINFO_OBJS := numinfo.o
NUMCONV_OBJS := numconv.o
OBJS := ${NUMINFO_OBJS} ${NUMCONV_OBJS}

%.o: %.c
	${CC} -c ${CFLAGS} -o $@ $<

all: ${PROGS}

numinfo: ${NUMINFO_OBJS}
	${CC} ${LDFLAGS} -o $@ $^

numconv: ${NUMCONV_OBJS}
	${CC} ${LDFLAGS} -o $@ $^

clean:
	rm -rf ${PROGS} ${OBJS}
