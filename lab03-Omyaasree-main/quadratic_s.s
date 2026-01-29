.global quadratic_s

# quadratic_s calculates the quadratic equation where
#
# int quadratic_c(int x, int a, int b, int c);
#
# a0 - int x
# a1 - int a
# a2 - int b
# a3 - int c

quadratic_s:
    # YOUR CODE HERE
    
    mul a1, a0, a1 # ax = a * x
    mul a1, a0, a1 # ax ^ 2 = ax * x

    mul a2, a2, a0 # bx = b * x
    
    add a0, a1, a2 # ax ^ 2 + bx = a1 + a2
    add a0, a0, a3 # ax ^ 2 + bx + c = a0 + a3
       
    ret
