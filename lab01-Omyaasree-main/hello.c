#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main(int argc, char *argv[]){

    if(argc < 2 ){
        printf("Please enter an argument");
    }else{
        printf("Hello, %s!", argv[1]);
    }
    return 0;
}
