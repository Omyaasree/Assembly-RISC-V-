    .global findmaxfc_s

    
# a0 - int arr[]
# a1 - int len
# t0 - index i
# t1 - current array element
# t2 - running max
# t3 - pointer to current element
# t4 - length


max2_s:
    bgt a0, a1, a0bigger
    mv a0, a1
    ret #the max of the 2 nubers
a0bigger:
    ret

findmaxfc_s:
    mv t3, a0       # pointer array
    mv t4, a1       # length
    li t0, 1        # index = 1
    lw t2, 0(t3)    # current max

loop:
    bge t0, t4, done    # if i >= len, exit

    addi t3, t3, 4      # move pointer
    lw t1, 0(t3)        # load word array

    mv a0, t2     # a0 = current max
    mv a1, t1           # a1 = arr[i]

    addi sp, sp, -8
    sd ra, 0(sp) #source_register, offset(base_register)
    call max2_s
    ld ra, 0(sp)
    addi sp, sp, 8

    mv t2, a0           # update running max

    addi t0, t0, 1
    j loop # jump back to loop

done:
    mv a0, t2           # return max
    ret
