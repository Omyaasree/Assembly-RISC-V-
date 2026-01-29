#include <stdio.h>
#include <stdbool.h>
#include <string.h>

bool is_dec_digit(char c){
	// condition : the chars of a decimal number range from 0 to 9
	return (c >= '0' && c <= '9');
}

bool is_bin_digit(char c){
	// condition : the chars of a binary number is either 0 or 1 
	return (c == '0' || c == '1');
}

bool is_hex_digit(char c){
	// condition : the chars of a hex is either 0- 9 or a-f, ignoring the cases
	return (is_dec_digit(c)) || 
	(c >= 'A' && c <= 'F') || 
	(c >= 'a' && c <= 'f');
}

// reason behind size_t in the for loops 
// warning: comparison of integer expressions of different signedness: 'int' and 'size_t'
// the data type of a strlen() output is an unsigned size_t
bool is_dec_str(char *s){
	for (size_t i = 0 ; i < strlen(s); i ++){
		if(!is_dec_digit(s[i])){
			return false;
		}
	}
	return true;
}

bool is_bin_str(char *s){
	for(size_t i = 0 ; i < strlen(s); i ++){
		if(!is_bin_digit(s[i])){
			return false;
		}
	}
	return true;
}

bool is_hex_str(char *s){
	for(size_t i = 0 ; i < strlen(s); i ++){
		if(!is_hex_digit(s[i])){
			return false;
		}
	}
	return true;
}

int print_output(int argc, char *value){
	if (argc < 2){
		printf("Usage: numinfo <value>\n");
		return 1;
	}
	
    printf("int: %s\n", is_dec_str(value) ? "true" : "false");
    printf("bin: %s\n", is_bin_str(value) ? "true" : "false");
    printf("hex: %s\n", is_hex_str(value) ? "true" : "false");

	return 0;
}

int main(int argc, char *argv[]){
	// the print_output fucntion handles the printing of the output
	print_output(argc, argv[1]);
}
