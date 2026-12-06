#include <stdbool.h>

bool isPalindrome(int x) {
    // Negative numbers and multiples of 10 (except 0 itself) cannot be palindromes
    if (x < 0 || (x % 10 == 0 && x != 0)) {
        return false;
    }

    int reversedHalf = 0;
    
    // Reverse only the second half of the number to avoid integer overflow
    while (x > reversedHalf) {
        reversedHalf = (reversedHalf * 10) + (x % 10);
        x /= 10;
    }
    return (x == reversedHalf) || (x == reversedHalf / 10);
}