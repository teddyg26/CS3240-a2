#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Return a single token from stringp up 
// to the first found char in delim
// Returns NULL if delim not found
char *my_strsep(char **stringp, const char *delim) {
	// Catch case for if input == NULL
	if(*stringp == NULL) {
		return *stringp;
	}
	// Set a new char* to the same value as *stringp.
	// This will allow us to move forward through the
	// input string with a simple increment (++)
	char *pointer = *stringp;

	// Save the original location of stringp to return
	char *original = *stringp;

	// Scan through the input string. Either the delimiter
	// will be found and replaced with a null terminator
	// or the end of the string will be found (pointer == NULL)
	do {
		for(int i = 0; i < strlen(delim); i++) {
			if(pointer[0] == delim[i]) {
				*pointer = '\0';
				pointer++;
				// *stringp gets set to where pointer is
				// so when strsep is run again it can pick
				// up where it left off on its next call
				*stringp = pointer;
				return original;
			}
		}
		pointer++;
	} while(strcmp(pointer, "") != 0);
	// No delim found, set *stringp to NULL
	// at the end of the input string.
	*stringp = NULL;
	return original;
}

