#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <netinet/in.h>

int isLittleEndian();
int makeNBO ( unsigned int value );
int makeNBO_WITH_OPPOSITE_ENDIAN ( unsigned int value );


unsigned int makeNBOC( unsigned int value, int override) {

    // System Override case for testing
    if ( override ) {
        unsigned int result = makeNBO_WITH_OPPOSITE_ENDIAN( value );
        return result;
    } 
    // Regular Use case
    else {
        unsigned int result = makeNBO( value );
        return result;
    }
}

int isLittleEndian() {
    unsigned int testNumber = 1;
    u_char *byteOrder = (u_char *)&testNumber;
    return *byteOrder;
}

int makeNBO ( unsigned int value ) {
    if ( isLittleEndian() ) {
        return htonl(value);
    } else {
        return value;
    }
}

// To test Big-endian om Little-endian machines
int makeNBO_WITH_OPPOSITE_ENDIAN ( unsigned int value ) {
    if ( !isLittleEndian() ) {
        return htonl(value);
    } else {
        return value;
    }
}