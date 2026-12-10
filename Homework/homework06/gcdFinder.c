#include <stdio.h>
#include <assert.h>

unsigned long findGCD(unsigned long a, unsigned long b);

int main(void)
{
    assert(findGCD(3113041662UL, 11570925UL) == 462837UL);
    assert(findGCD(12UL, 18UL) == 6UL);
    assert(findGCD(17UL, 5UL) == 1UL);
    assert(findGCD(7UL, 0UL) == 7UL);
    assert(findGCD(0UL, 9UL) == 9UL);

    printf("All tests passed\n");
    return 0;
}