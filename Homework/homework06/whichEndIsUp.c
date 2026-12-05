#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>


int main(int argc, char *argv[]) {
    if (argc != 1) {
        printf("This program does not use additional parameters so anything after the program call will be distrguarded.");
    }
    u_int testNumber = 1;
    u_char *byteOrder = (u_char *)&testNumber;
    // Most significant bit is always 0 and the least significant is always 1
    puts(*byteOrder == 1 ? "Little-endian" : "Big-endian");
    return 0;
}