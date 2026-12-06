#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <limits.h>

unsigned int makeNBOC( unsigned int value, int override);
unsigned int toBinary(unsigned int value, char *buffer, size_t bufferSize);

int main (int argc, char *argv[]) {
    if ( argc == 1 || argc > 3){
        printf("Program requires this structure:\nProgram Call\nValue: Unsigned Int (required)\nOverride System Endian: 0 or 1\n");
        exit(0);
    }
    unsigned int result = 0;
    char resultString[sizeof(unsigned int) * CHAR_BIT + 1];

    if ( argc == 3 && atol(argv[2]) ) {
        printf("Reminder: This option is for Little-Endian machines to test Big-Endian and vice versa\n");
        result = makeNBOC((unsigned int)strtoul(argv[1], NULL, 10), 1);
    } else {
        result = makeNBOC((unsigned int)strtoul(argv[1], NULL, 10), 0);
    }

    if (toBinary((unsigned int)result, resultString, sizeof(resultString)) < 0) {
        fprintf(stderr, "Could not format result as binary.\n");
        return EXIT_FAILURE;
    }

    printf("Result: %s\n", resultString);
    return 0;
}

unsigned int toBinary(unsigned int value, char *buffer, size_t bufferSize) {
    size_t bitCount = sizeof(value) * CHAR_BIT;
    if (buffer == NULL || bufferSize < bitCount + 1) {
        return -1;
    }

    size_t position = bitCount;
    buffer[position] = '\0';
    do {
        buffer[--position] = (value & 1U) ? '1' : '0';
        value >>= 1;
    } while (value != 0);

    memmove(buffer, buffer + position, bitCount - position + 1);
    return (int)(bitCount - position);
}