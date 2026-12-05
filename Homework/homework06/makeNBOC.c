#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "whichEndIsUp.h"


int main(int argc, char *argv[]) {
    int test = isLittleEndian();
    printf("%d", test);
    return 0;
}