.global findmaxllp_s
.global printf

.data
printf_format_str:
    .string "v = %d\n"

.text

findmaxllp_s:
    addi sp, sp, -32   # allocate stack space
    sd   ra, 24(sp)
    sd   s0, 16(sp)
    sd   s1, 8(sp)

    mv s0, a0   # pointer to head

    lw s1, 0(s0)  #initialize max with first node and print it
    la a0, printf_format_str    # load address format string addr
    mv a1, s1
    jal ra, printf  # jump and link and print
    ld s0, 8(s0)   # move to next of head (second node) 

loop_start:
    beq s0, x0, done  # if s0 == NULL, jump to done

    lw t0, 0(s0)   #load current node value, print, and update max if needed
    la a0, printf_format_str
    mv a1, t0
    jal ra, printf   # print value
    lw t0, 0(s0)
    ble t0, s1, loop_continue   # skip update
    mv s1, t0

loop_continue:
    ld s0, 8(s0)  # move the pointer to the next node
    j loop_start

done:
    mv a0, s1   #eturn the maximum value and restore registers 
    ld   s1, 8(sp)
    ld   s0, 16(sp)
    ld   ra, 24(sp)
    addi sp, sp, 32  # lock the stack 
    ret
