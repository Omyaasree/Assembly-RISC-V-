.global sumarr_s

# int sumarr_c(int a[], int len);
#
# a0 - int a[]
# a1 - int len
#
# t0 - int sum
# t1 - int i

sumarr_s:
    # YOUR CODE HERE
    li t0, 0 # load immediate t0 = sum
	li t1, 0 # load immediate t1 = iterator

loop:
	bge t1, a1, done # branch if greater than or equal and done

	slli t2, t1, 2 # shift left logical immediate offset = i << 2  (same as i * 4)
	add t3, a0, t2 # adds the base address to t2, t3 holds memory address of a[i]
	lw t4, 0(t3) # load word a[i] into t4
	add t0, t0, t4 # sum += a[i]
	addi t1, t1, 1 # i++

	j loop 

done:
	mv a0, t0 # return sum in a0
	ret
