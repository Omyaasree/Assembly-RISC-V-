.global fibrec_s

# int fib_rec_c(int n) {
#     if (n <= 1) {
#         return n;
#     }
#     return fib_rec_c(n - 1) + fib_rec_c(n - 2);
# }


fibrec_s:
    addi sp, sp, -32        
    sd ra, 0(sp)             # Save return address
    sd a0, 8(sp)             # Save argument n

    li t0, 1
    ble a0, t0, base_case    # if (n <= 1) goto base_case

    ld a0, 8(sp)             # original n
    addi a0, a0, -1          # n - 1
    call fibrec_s            # fib(n-1)
    sd a0, 16(sp)            # Save fib(n-1)

    ld a0, 8(sp)             # original n
    addi a0, a0, -2          # n - 2
    call fibrec_s            # fib(n-2)

    ld t1, 16(sp)            # Load fib(n-1)
    add a0, a0, t1           # fib(n) = fib(n-1) + fib(n-2)
    j end_case

base_case:
    ld a0, 8(sp)             # Return n

end_case:
    ld ra, 0(sp)             # return address
    addi sp, sp, 32          # Free stack frame
    ret
