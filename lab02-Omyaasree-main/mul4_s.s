.global mul4_s

# a0 - int a
# a1 - int b
# a2 - int c
# a3 - int d

mul4_s:
    # Your code here
    mul a0, a0, a1  # a0 = a0 * a1
    mul a0, a0, a2  # a0 = a0 * a2
    mul a0, a0, a3  # a0 = a0 * a3
    ret
