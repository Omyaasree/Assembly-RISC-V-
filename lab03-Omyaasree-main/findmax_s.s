.global findmax_s

# int findmax_c(int arr[], int len);
#
# a0 - int arr[]
# a1 - int len
#
# t0 - int i;
# t1 - int v;
# t2 - int max

findmax_s:
	lw t2, 0(a0) #max = arr[0]
	li t0, 1 # i = 0 

loop: 
	bge t0, a1, done # if i >= len of the arr exit : branch of greater than or equal
	
	slli t3, t0, 2 # t3 = i * 4 (left shift offset by 4)
	add t3, a0, t3 # t3 = &arr[i]
	lw t1, 0(t3) # v = arr[i]

	ble t1, t2, skip # v <= max skip : branch is less than or equal
	mv t2, t1 # max = v

skip: 
	addi t0, t0, 1 # i++
	j loop

done:
	mv a0, t2 # return max in a0 register
	ret
	
