#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>


int isLittleEndian() {
    u_int testNumber = 1;
    u_char *byteOrder = (u_char *)&testNumber;
    return *byteOrder;
}