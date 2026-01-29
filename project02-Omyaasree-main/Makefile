PROGS = findmaxfc reverse swap sort fibrec
FINDMAXFC_OBJS = findmaxfc.o findmaxfc_c.o findmaxfc_s.o
REVERSE_OBJS = reverse.o reverse_c.o reverse_s.o
SWAP_OBJS = swap.o swap_c.o swap_s.o
SORT_OBJS = sort.o sort_c.o sort_s.o swap_c.o swap_s.o
FIBREC_OBJS = fibrec.o fibrec_c.o fibrec_s.o
OBJS = ${FINDMAXFC_OBJS} ${REVERSE_OBJS} \
       ${SWAP_OBJS} ${SORT_OBJS} ${FIBREC_OBJS}

%.o: %.s
	as -g -o $@ $<

%.o: %.c
	gcc -c -g -o $@ $<

all: ${PROGS}

findmaxfc: ${FINDMAXFC_OBJS}
	gcc -g -o $@ $^

reverse: ${REVERSE_OBJS}
	gcc -g -o $@ $^

swap: ${SWAP_OBJS}
	gcc -g -o $@ $^

sort: ${SORT_OBJS}
	gcc -g -o $@ $^

fibrec: ${FIBREC_OBJS}
	gcc -g -o $@ $^

clean:
	rm -rf ${PROGS} ${OBJS}
