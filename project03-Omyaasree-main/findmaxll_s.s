.global findmaxll_s

#include <stddef.h>
#include "linkedlist.h"

# int findmaxll_c(struct node_st *np) {
#     int v;
#     int max;

#     max = np->value;
#     np = np->next_p;

#     while (np != NULL) {
#         v = np->value;
#         if (v > max) {
#             max = v;
#         }
#         np = np->next_p;
#     }        

#     return max;
# }

findmaxll_s:

    lw t1, 0(a0)  # first node np -> value
    ld t0, 8(a0)  # starting loop from teh second node

loop_start:

    beqz t0, done       # branch if equal to zero
    lw t2, 0(t0)
    ble t2, t1, loop_continue      # branch if less than or equal
    mv t1, t2

loop_continue:
    ld t0, 8(t0)
    j loop_start

done:
    mv a0, t1      # return teh max to a0 the returnable register

    ret
