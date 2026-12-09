#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <limits.h>

unsigned int makeNBOC( unsigned int value, int override);
void printBinary(unsigned int value);

int main (int argc, char *argv[]) {
    if ( argc == 1 || argc > 3){
        printf("Program requires this structure:\nProgram Call\nValue: Unsigned Int (required)\nOverride System Endian (for testing): 0 or 1\n");
        exit(0);
    }
    unsigned int result = 0;

    if ( argc == 3 && atol(argv[2]) ) {
        printf("Reminder: This option is for Little-Endian machines to simulate being a Big-Endian machine and vice versa\n");
        result = makeNBOC((unsigned int)strtoul(argv[1], NULL, 10), 1);
    } else {
        result = makeNBOC((unsigned int)strtoul(argv[1], NULL, 10), 0);
    }

    printBinary( (unsigned int)result );
    return result;
}

void printBinary(unsigned int value) {
    const unsigned char *bytes = (const unsigned char *)&value;

    for (size_t i = 0; i < sizeof(value); i++) {
        for (int bit = CHAR_BIT - 1; bit >= 0; bit--) {
            putchar((bytes[i] >> bit) & 1U ? '1' : '0');
        }
        if (i + 1 < sizeof(value)) {
            putchar(' ');
        }
    }
    putchar('\n');
}