.global swap_s

# void swap_c(int arr[], int i, int j) {
#     int temp;
#     temp = arr[i];
#     arr[i] = arr[j];
#     arr[j] = temp;
# }

    # a0 - int arr[]
    # a1 - int i
    # a2 - int j
    # t0 - address of arr[i]
    # t1 - address of arr[j]
    # t2 - temp storage for arr[i]
    # t3 - temp storage for arr[j]

swap_s:
    # Calculate address of arr[i]
    slli t0, a1, 2        # t0 = i * 4 (word size)
    add  t0, a0, t0       # t0 = &arr[i]

    # Calculate address of arr[j]
    slli t1, a2, 2        # t1 = j * 4
    add  t1, a0, t1       # t1 = &arr[j]

    # Load values of arr[i] and arr[j]
    lw   t2, 0(t0)        # t2 = arr[i]
    lw   t3, 0(t1)        # t3 = arr[j]

    # Swap arr[i] and arr[j]
    sw   t3, 0(t0)        # arr[i] = arr[j]
    sw   t2, 0(t1)        # arr[j] = temp (original arr[i])

    ret
