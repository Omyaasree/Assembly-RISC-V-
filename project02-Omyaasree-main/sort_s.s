.global swap_s
.global sort_s

# sort_s sorts an array of 32-bit integers in-place,
# in asceding order
#
# a0 - int arr[]
# a1 - int len
#
# t0 - int i;
# t1 - int j;

sort_s:
    addi sp, sp, -48
    sd   ra, 40(sp)
    sd   s0, 32(sp)
    sd   s1, 24(sp)
    sd   s2, 16(sp)
    sd   s3, 8(sp)

    mv s0, a0
    mv s1, a1

    li s2, 1

outer_loop_start:
    bge s2, s1, done

    mv s3, s2

inner_loop_start:
    blez s3, inner_loop_end

    addi t0, s3, -1
    slli t0, t0, 2
    add t0, s0, t0
    lw t2, 0(t0)

    slli t1, s3, 2
    add t1, s0, t1
    lw t3, 0(t1)

    bge t3, t2, inner_loop_end

    mv a0, s0
    mv a1, s3
    addi a2, s3, -1
    jal ra, swap_s

    addi s3, s3, -1
    j inner_loop_start

inner_loop_end:
    addi s2, s2, 1
    j outer_loop_start

done:
    ld   s3, 8(sp)
    ld   s2, 16(sp)
    ld   s1, 24(sp)
    ld   s0, 32(sp)
    ld   ra, 40(sp)
    addi sp, sp, 48
    ret
