#include "./strings and arrays/utf8validation.h"
#include <stdio.h>

int main() {
    //int n = 0xC080;
    //const char* s = (const char*)&n;
    const unsigned char s[5] = {0x0, 0xA0, 0xA0, 0x8A, 0x80};
    printf("%s\n", ValidateUTF8_2(s, 1) ? "valid" : "invalid");
    // printf("%d\n", ;
    return 0;
}