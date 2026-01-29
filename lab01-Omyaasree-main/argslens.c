#include <stdio.h>
#include <string.h>

int main(int argc, char *argv[]) {
    // Print all the available command line arguments.
    // argv[0] is the path to this executable.
    
    for (int i = 0; i < argc; i++) {
        printf("argv[%d] = %s (%zu)\n", i, argv[i] , strlen(argv[i]));
    }

    return 0;
}
