.global reverse_s

# void reverse_c(int arr[], int len) {
#     int i, temp;
#
#     for (i = 0; i < len / 2; i++) {
#         temp = arr[i];
#         arr[i] = arr[len - i - 1];
#         arr[len - i - 1] = temp;
#     }
# }

    # a0 - int arr[]
    # a1 - int len
    # t0 - int i (loop counter)
    # t1 - int j (second index, len - i - 1)
    # t2 - temp (value of arr[i])
    # t3 - address of arr[i]
    # t4 - address of arr[j]

reverse_s:
    li t0, 0

loop_start:
    # Calculate loop condition: i < len / 2
    srli t1, a1, 1 # right shift bit like slli
    bge t0, t1, done

    # j = (len - 1) - i
    addi t1, a1, -1
    sub t1, t1, t0

    # addr of arr[i] = arr + i * 4
    slli t3, t0, 2
    add t3, a0, t3

    # addr of arr[j] = arr + j * 4
    slli t4, t1, 2
    add t4, a0, t4
    
    # tmp == arr[i]
    lw t2, 0(t3)
    
    lw t5, 0(t4)   # arr at j
    sw t5, 0(t3)   # arr at i == arr at j
    
    # arr[j] = temp
    sw t2, 0(t4)
    
    # Increment i
    addi t0, t0, 1

    j loop_start # jump back to loop 

done:
    ret
