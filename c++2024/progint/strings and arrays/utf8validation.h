#pragma once
#include <cassert>

/*
███╗   ███╗██╗███╗   ██╗███████╗
████╗ ████║██║████╗  ██║██╔════╝
██╔████╔██║██║██╔██╗ ██║█████╗  
██║╚██╔╝██║██║██║╚██╗██║██╔══╝  
██║ ╚═╝ ██║██║██║ ╚████║███████╗
╚═╝     ╚═╝╚═╝╚═╝  ╚═══╝╚══════╝
*/
bool is_valid_utf8(const char* s, size_t num_bytes) {
    int count = -1, next_count = -1, bit = -1;
    for (size_t i = 0; i < num_bytes; i++) {
        for (size_t j = 7; j > 0; j--) {
            bit = (*s & (1 << j)) >> j;
            assert(bit == 0 || bit == 1);
            if (bit == 0) {
                // invalid for the first byte of a character to begin with 10
                if (j == 1 && count <= 0 && next_count == 0) return false;
                break;
            } else if (bit == 1) {
                // starting with too many 1s
                if (count == 0) return false;
                else if (count > 0) {
                    if (j == 7) count--;
                    // starting with too many 1s
                    else return false;
                }
                next_count++;
            }
        }
        // if not waiting on any more bytes starting with 10
        if (count <= 0) count = next_count;
        // reset next_count
        next_count = -1;
        // go to next byte
        s++;
    }
    // not enough bytes starting with 10 in last character
    if (count > 0) return false;
    return true;
}

/*
██████╗  ██████╗  ██████╗ ██╗  ██╗
██╔══██╗██╔═══██╗██╔═══██╗██║ ██╔╝
██████╔╝██║   ██║██║   ██║█████╔╝ 
██╔══██╗██║   ██║██║   ██║██╔═██╗ 
██████╔╝╚██████╔╝╚██████╔╝██║  ██╗
╚═════╝  ╚═════╝  ╚═════╝ ╚═╝  ╚═╝
*/
// Byte is 10xxxxxx
bool IsTrailing(unsigned char b) {
    return (b & 0xC0) == 0x80; // 0xC0=0b11000000 and 0x80=0b10000000
}
// Byte is 0xxxxxxx
bool IsLeading1(unsigned char b) {
    return (b & 0x80) == 0;
}
// Byte is 110xxxxx
bool IsLeading2(unsigned char b) {
    return (b & 0xE0) == 0xC0; // 0xE0=0b11100000
}
// Byte is 1110xxxx
bool IsLeading3(unsigned char b) {
    return (b & 0xF0) == 0xE0; // 0xF0=0b11110000
}
// Byte is 11110xxx
bool IsLeading4(unsigned char b) {
    return (b & 0xF8) == 0xF0; // 0xF8=0b11111000
}
bool ValidateUTF8(const unsigned char* buffer, size_t len) {
    int expected = 0; // Expected number of trailing bytes left
    for (size_t i = 0; i < len; ++i) {
        unsigned char b = buffer[i];
        if (IsTrailing(b)) {
            if (expected-- > 0) continue;
            return false;
        } else if (expected > 0) {
            return false;
        }

        if (IsLeading1(b)) {
            expected = 0;
        } else if (IsLeading2(b)) {
            expected = 1;
        } else if (IsLeading3(b)) {
            expected = 2;
        } else if (IsLeading4(b)) {
            expected = 3;
        } else {
            return false;
        }
    }
    return (expected == 0);
}

/*
 █████╗ ██████╗  █████╗ ██████╗ ████████╗███████╗██████╗ 
██╔══██╗██╔══██╗██╔══██╗██╔══██╗╚══██╔══╝██╔════╝██╔══██╗
███████║██║  ██║███████║██████╔╝   ██║   █████╗  ██║  ██║
██╔══██║██║  ██║██╔══██║██╔═══╝    ██║   ██╔══╝  ██║  ██║
██║  ██║██████╔╝██║  ██║██║        ██║   ███████╗██████╔╝
╚═╝  ╚═╝╚═════╝ ╚═╝  ╚═╝╚═╝        ╚═╝   ╚══════╝╚═════╝ 
*/
int Leading1s(const unsigned char* b) {
    int ones = 0;
    for (size_t i = 7; i > 0; i--) {
        if ((*b & (1 << i)) >> i == 1) ones++;
        else return ones;
    }
}
bool ValidateUTF8_2(const unsigned char* buffer, size_t len) {
    int leading = 0;  // Number of 1s at the start of the byte
    int expected = 0; // Expected number of trailing bytes left
    for (size_t i = 0; i < len; ++i) {
        unsigned char b = buffer[i];
        leading = Leading1s(&b);
        if (leading == 1) { // trailing
            if (expected-- > 0) continue;
            return false;
        } else if (expected > 0) {
            return false;
        }

        if (leading == 0) { // ascii
            expected = 0;
        } else if (leading < 5) { // 2, 3, 4
            expected = leading - 1;
        } else return false;
    }
    return (expected == 0);
}