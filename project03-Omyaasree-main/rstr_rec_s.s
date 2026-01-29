.global rstr_rec_s
.global strlen

#include <stdio.h>
#include <string.h>
# void rstr_rec_func_c(char *dst, int dst_idx, char *src, int src_idx) {
#     if (src[src_idx] == '\0') {
#         dst[dst_idx] = '\0';
#         return;
#     }

#     // Copy the current character from the end of src to the start of dst
#     dst[dst_idx] = src[src_idx];

#     rstr_rec_func_c(dst, dst_idx + 1, src, src_idx - 1);
# }

# void rstr_rec_c(char *dst, char *src) {
#     int src_len = strlen(src);
#     rstr_rec_func_c(dst, 0, src, src_len - 1);
# }

# Entry: strt
# Calls strlen, then jumps into recursive outer/inner process

rstr_rec_s:
    addi sp, sp, -64
    sd   ra, 56(sp)
    sd   s0, 48(sp)     # dst
    sd   s1, 40(sp)     # src
    sd   s2, 32(sp)     # save for len
    sd   s3, 24(sp)     # scratch

    mv s0, a0           # dst
    mv s1, a1           # src

    mv a0, s1
    jal ra, strlen

    mv s2, a0           # save src_len
    addi s3, s2, -1     # src_len - 1

    mv a0, s0           # dst
    li a1, 0            # dst_idx = 0
    mv a2, s1           # src
    mv a3, s3           # src_idx = len - 1

    jal ra, outer

    ld   s3, 24(sp)
    ld   s2, 32(sp)
    ld   s1, 40(sp)
    ld   s0, 48(sp)
    ld   ra, 56(sp)
    addi sp, sp, 64
    ret


#
# outer = the recursive core
#
# Args:
#   a0 = dst
#   a1 = dst_idx
#   a2 = src
#   a3 = src_idx
#
outer:
    addi sp, sp, -64
    sd   ra, 56(sp)
    sd   s0, 48(sp)
    sd   s1, 40(sp)
    sd   s2, 32(sp)
    sd   s3, 24(sp)

    mv s0, a0       # dst
    mv s1, a1       # dst_idx
    mv s2, a2       # src
    mv s3, a3       # src_idx

    bltz s3, inner

    add t0, s0, s1      # t0 = dst + dst_idx
    add t1, s2, s3      # t1 = src + src_idx
    lbu t2, 0(t1)       # load src[src_idx]
    sb  t2, 0(t0)       # store into dst[dst_idx]

    addi a0, s0, 0      # dst
    addi a1, s1, 1      # dst_idx + 1
    addi a2, s2, 0      # src
    addi a3, s3, -1     # src_idx - 1
    jal ra, outer       # JUMP AND LINK
    j finish

inner:
    # Null terminate
    add t3, s0, s1
    sb x0, 0(t3)

finish:
    ld   s3, 24(sp)
    ld   s2, 32(sp)
    ld   s1, 40(sp)
    ld   s0, 48(sp)
    ld   ra, 56(sp)
    addi sp, sp, 64
    ret
