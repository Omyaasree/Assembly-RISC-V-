#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>

#define MAX_STR_LEN 128
#define MAX_BASES 10

// start of numinfo.c
// used in bool validate_input function to check the validity of the input
bool is_dec_digit( char c){
    return (c >= '0' && c <= '9');
}

bool is_bin_digit( char c){
    return (c == '0' || c == '1');
}

bool is_hex_digit( char c){
    return (is_dec_digit(c)) || 
    (c >= 'A' && c <= 'F') || 
    (c >= 'a' && c <= 'f');
}

bool is_dec_str(const char *s) {
    // Decimal should not have 0x/0b prefixes
    if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X' || s[1] == 'b' || s[1] == 'B')) {
        return false;
    }
    for (size_t i = 0; i < strlen(s); i++) {
        if (!is_dec_digit(s[i])) {
            return false;
        }
    }
    return true;
}

bool is_bin_str(const char *s) {
    if (s[0] == '0' && (s[1] == 'b' || s[1] == 'B')) {
        s += 2; // skip prefix
    }
    for (size_t i = 0; i < strlen(s); i++) {
        if (!is_bin_digit(s[i])) {
            return false;
        }
    }
    return true;
}

bool is_hex_str(const char *s) {
    if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) {
        s += 2; // skip prefix
    }
    for (size_t i = 0; i < strlen(s); i++) {
        if (!is_hex_digit(s[i])) {
            return false;
        }
    }
    return true;
}
// end of numinfo.c

struct value_bucket {
    char input[MAX_STR_LEN]; // string that holds the number input from the command line 
    int bases[MAX_BASES]; // array that stores the output flags :2, 10, 16
    int count; // tracks the current number of bases to store
    uint32_t value; // stores the numeric value after conversion
    bool valid; // boolean flag to check if the input is valid or not 
};

void value_default(struct value_bucket *vb){
    // storing the default values of the variables in te struct
    vb -> input[0] = 0;
    vb -> count = 0;
    vb -> value = 0;
}

uint32_t string_to_int(const char *str) {

    uint32_t retval = 0; // this will store the final value of teh input after conversion
    uint32_t placeval = 1; // the power value : base^0, base^1, base^2
    int base = 10; // default to decimal 

    // checking if the input is a binary
    if (str[0] == '0' && (str[1] == 'b' || str[1] == 'B')) {
        base = 2;
        str += 2; // skip the prefix

    // checking if the input is a hexadecimal
    } else if (str[0] == '0' && (str[1] == 'x' || str[1] == 'X')) {
        base = 16;
        str += 2; // skip the prefix
    }

    int len = strlen(str);

    // reverse for loop to keep incrementing teh placeval as needed
    for (int i = len - 1; i >= 0; i--) {
        char c = str[i];
        int digit = 0;

        if (c >= '0' && c <= '9'){
            digit = c - '0';
        } else if (c >= 'a' && c <= 'f'){
            digit = 10 + (c - 'a');
        } else if (c >= 'A' && c <= 'F'){
            digit = 10 + (c - 'A');
        } else {
            return 0; // invalid character
        }

        retval += digit * placeval; // add digit multiplied with its place value
        placeval *= base; // move to the next place value
    }

    return retval;
}

void int_to_string(uint32_t value, char *str, int base) {
    char buffer[64]; // Temperory storage for teh digits in reverse
    int index = 0; // position in the buffer

    // hadle the 0 cases
    if (value == 0) {
        str[0] = '0';
        str[1] = '\0';
        return;
    }

    // getting the digits one by one
    while (value != 0 ){
        int rem = value % base; // get remainder
        char c ; 

        if(rem < 10){
            c = '0' + rem; // 0-9
        } else {
            c = 'A' + (rem - 10); // A - F
        }

        buffer[index++] = c; // store in buffer
        value /= base; // move to the next place
    }

    // reverse the chars from the buffer to the output string 
    for(int i = 0 ; i < index; i ++){
        str[i] = buffer[index - 1 - i];
    }

    str[index] = '\0'; // null terminate the output because the data type is a string

}

bool base_string_to_int(const char *argument, int *output_base){

    int result = 0;

    // check if the string is empty
    if (!argument || !*argument){
        return false;
    }

    // Make sure the base is a digit 
    for(int i = 0 ; argument[i] != '\0' ; i++){
        if(argument[i] >= '0' && argument[i] <= '9'){
            result = result * 10 + (argument[i] - '0'); // multiply the result by 10 and add a new digit
        } else {
            return false; // if not a digit return false
        }
    }
    
    *output_base = result; // point the output variable to thr  converted result
    return true;
}

void print_output(struct value_bucket *vb){

    uint32_t value = string_to_int(vb -> input); // convert the input string to an integer
    int seen2 = 0, seen10 = 0, seen16 = 0; // flags to check which bases to print
    
    for (int i = 0; i < vb->count; i++) {
        if (vb->bases[i] == 2){
            seen2 = 1;
        } else if (vb->bases[i] == 10){
            seen10 = 1;
        } else if (vb->bases[i] == 16) seen16 = 1;
    }

    char buf[100]; // buffer to store the converted number
    
    if (seen2) {
        int_to_string(value, buf, 2);
        printf("0b%s\n", buf);
    }
    if (seen10) {
        int_to_string(value, buf, 10);
        printf("%s\n", buf);
    }
    if (seen16) {
        int_to_string(value, buf, 16);
        printf("0x%s\n", buf);
    }
     return; // done
}

bool validate_input(struct value_bucket *vb) {

    // check if the input is binary
    if (vb->input[0] == '0' && (vb->input[1] == 'b' || vb->input[1] == 'B')) {
        return is_bin_str(vb->input);
    // check if teh input is hexadecimal
    } else if (vb->input[0] == '0' && (vb->input[1] == 'x' || vb->input[1] == 'X')) {
        return is_hex_str(vb->input);
    } else {
        // last it is a decimal without the prefix
        return is_dec_str(vb->input) || is_hex_str(vb->input);
    }
}


void run_code(int argc, char *argv[], struct value_bucket *vb){

    int index = 1;

    // check minimum argument count
    if(argc < 2){
        printf("Insufficient command line arguments\n");
        return;
    }

    // Handle initial "-o" option if present
    if(strncmp(argv[index], "-o",2) == 0){
        
        if(index + 1 >= argc){
            printf("no base mentioned after -o\n");
            return;
        }

         int b; 
         if(!base_string_to_int(argv[index + 1], &b)){
            printf("Invalid base\n");
            return;
         }
        
        // Store base and update counter
         vb -> bases[vb -> count++] = b;
         if(index + 2 >= argc){
            printf("No input number provided\n");
            return;
         }

        // copy input number
        strncpy(vb->input, argv[index + 2], MAX_STR_LEN - 1);
        vb->input[MAX_STR_LEN - 1] = '\0';
         index += 3;

     } else {
        // First argument is input number (no initial -o)
        strncpy(vb->input, argv[index++], MAX_STR_LEN - 1);
        vb->input[MAX_STR_LEN - 1] = '\0';
     }

    // Process remaining arguments (additional "-o" options)
     while(index < argc) {
        if (strncmp(argv[index], "-o", 2) == 0) {
            if (index + 1 >= argc) {
                printf("Missing base after -o\n");
                return;
            }
            int b;
            if (!base_string_to_int(argv[index + 1], &b)) {
                printf("Invalid base\n");
                return;
            }
            vb -> bases[vb -> count++] = b;
            index += 2;
        } else {
            printf("Unexpected argument: %s\n", argv[index]);
            return;
        }
     }

    // Validate input number
    vb->valid = validate_input(vb);
    
    if (!vb->valid) {
        printf("Bad Input\n");
        return;
    }
}

int main(int argc, char *argv[]){
    struct value_bucket vb;
    run_code(argc, argv, &vb);
    if (vb.valid) {          
        print_output(&vb);
    }
}
