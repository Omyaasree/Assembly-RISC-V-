.global rstr_s
.global strlen

#include <stdio.h>
#include <string.h>

# void rstr_c(char *dst, char *src) {
#     int src_len = strlen(src);
#     int i, j;

#     for (i = 0, j = src_len - 1; i < src_len; i++, j--) {
#         dst[i] = src[j];
#     }
    
#     dst[src_len] = '\0';
# }

rstr_s:
# allocate stack space
    addi sp, sp, -64
    sd   ra, 56(sp)
    sd   s0, 48(sp)
    sd   s1, 40(sp)
    sd   s2, 32(sp)
    sd   s3, 24(sp)
    sd   s4, 16(sp)
    sd   s5, 8(sp)
    sd   s6, 0(sp)

    mv s0, a0      # destination
    mv s1, a1      # source

    mv a0, s1
    jal ra, strlen # calling string length from global package?

    mv s2, a0      # src_len
    beqz s2, reverse_empty   # if len == 0, skip ; brach if equal to zero

    add s3, s1, s2
    addi s3, s3, -1

    mv s4, s0      # write to destination
    mv s5, s3      # read sournce end after pointer shifts
    mv s6, s2      # counter = length

reverse_loop:
    lbu t0, 0(s5)      # load from src
    sb  t0, 0(s4)      # store into dst

    addi s5, s5, -1    # move src backwards
    addi s4, s4, 1     # move dst forwards
    addi s6, s6, -1    # decrement interator

    bnez s6, reverse_loop

    sb x0, 0(s4) # terminatee the string 
    j reverse_done

reverse_empty:
    sb x0, 0(s0)   # dst[0] = '\0'

reverse_done:
    # restore
    ld s6, 0(sp)
    ld s5, 8(sp)
    ld s4, 16(sp)
    ld s3, 24(sp)
    ld s2, 32(sp)
    ld s1, 40(sp)
    ld s0, 48(sp)
    ld ra, 56(sp)
    addi sp, sp, 64
    ret
