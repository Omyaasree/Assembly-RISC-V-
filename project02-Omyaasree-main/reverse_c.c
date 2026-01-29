void reverse_c(int arr[], int len) {
    int i, temp;

    for (i = 0; i < len / 2; i++) {
        temp = arr[i];
        arr[i] = arr[len - i - 1];
        arr[len - i - 1] = temp;
    }
}
