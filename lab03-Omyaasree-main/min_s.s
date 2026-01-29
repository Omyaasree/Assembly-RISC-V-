.global min_s

# min_s returns the smaller of a0 and a1 

# int min(int a, int b);
#
# a0 - int a
# a1 - int b 

min_s:
    # YOUR CODE HERE
    ble a0, a1, done # branch if less than or equal ie if (a0<a1) done
    mv a0, a1 # else a0 = a1
done:
    ret
