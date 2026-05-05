#pragma once
#include <string.h>
#include <cassert>
#include <cmath>
#include <stdio.h>
#include <stdlib.h>
#include <string>

// 2024-04-22

// my second algorithm idea
int string_to_integer(const char* s) {
    int last_index = strlen(s) - 1;
    int res = 0;
    for (int i = last_index; i >= 0; i--) {
        if (s[i] == '-') {
            assert(i == 0);
            res *= -1;
        } else {
            res += (s[i] - '0') * std::pow(10, last_index - i);
        }
    }
    return res;
}

// my first algorithm idea
int string_to_integer2(const char* s) {
    bool negative = false;
    int res = 0;
    for (int i = 0; i < strlen(s); i++) {
        if (s[i] == '-') {
            assert(i == 0);
            negative = true;
        } else {
            res *= 10;
            res += s[i] - '0';
        }
    }
    if (negative) res *= -1;
    return res;
}

void signed_integer_to_string(int n) {
    size_t num_digits = 0;
    bool negative = false;
    if (n < 0) {
        n = (n == INT_MIN) ? INT_MAX : -n;
        negative = true;
    }
    if (n < 10) num_digits = 1;
    else if (n < 100) num_digits = 2;
    else if (n < 1000) num_digits = 3;
    else if (n < 10000) num_digits = 4;
    else if (n < 100000) num_digits = 5;
    else if (n < 1000000) num_digits = 6;
    else if (n < 10000000) num_digits = 7;
    else if (n < 100000000) num_digits = 8;
    else if (n < 1000000000) num_digits = 9;
    else num_digits = 10;
    size_t buffer_size = negative ? num_digits + 2 : num_digits + 1;
    char* res = (char*)malloc(buffer_size);
    snprintf(res, buffer_size, negative ? "-%d" : "%d", n);
    printf("%s", res);
    /*if (negative) res[0] = '-';
    res[num_digits] = '\0';
    size_t index, digit;
    for (size_t i = num_digits - 1; i >= negative ? 1 : 0; i--) {
        n /= std::pow(10, num_digits - 1 - i);
        res[i] = ?
    }*/
}

void signed_integer_to_string2(int n) {
    bool negative = false;
    if (n < 0) {
        negative = true;
        n *= -1;
    }
    size_t size = snprintf(NULL, 0, "%d", n);
    size = negative ? size + 2 : size + 1;
    char* res = (char*)malloc(size);
    snprintf(res, size, negative ? "-%d" : "%d", n);
    printf("%s", res);
}

void signed_integer_to_string3(int n) {
    size_t num_digits = 0;
    bool negative = false;
    if (n < 0) {
        n = (n == INT_MIN) ? INT_MAX : -n;
        negative = true;
    }
    if (n < 10) num_digits = 1;
    else if (n < 100) num_digits = 2;
    else if (n < 1000) num_digits = 3;
    else if (n < 10000) num_digits = 4;
    else if (n < 100000) num_digits = 5;
    else if (n < 1000000) num_digits = 6;
    else if (n < 10000000) num_digits = 7;
    else if (n < 100000000) num_digits = 8;
    else if (n < 1000000000) num_digits = 9;
    else num_digits = 10;
    size_t buffer_size = negative ? num_digits + 2 : num_digits + 1;
    char* res = (char*)malloc(buffer_size);
    if (negative) res[0] = '-';
    res[buffer_size - 1] = '\0';
    size_t digit, power;
    for (int i = num_digits - 1; i >= 0; i--) {
        power = std::pow(10, i);
        digit = n / power;
        n -= digit * power;
        res[buffer_size - 2 - i] = digit + '0';
    }
    printf("%s", res);
}

// translated book solution
int strToInt(std::string s) {
    int i = 0, num = 0;
    bool isNeg = false;
    int len = s.length();

    if (s.at(0) == '-') {
        isNeg = true;
        i = 1;
    }
    while (i < len) {
        num *= 10;
        num += s.at(i++) - '0';
    }
    if (isNeg) num = -num;
    return num;
}

// translated book solution
int MAX_DIGITS = 10;
std::string intToStr(int num) {
    int i = 0;
    bool isNeg = false;
    /* Buffer big enough for largest int and - sign */
    char* temp = (char*)malloc(MAX_DIGITS + 1);
    /* Check to see if the number is negative */
    if (num < 0) {
        /* Special case to avoid overflow on negation */
        if (num == INT_MIN) return "-2147483648";
        num = -num;
        isNeg = true;
    }

    /* Fill buffer with digit characters in reverse order */
    do {
        temp[i++] = char((num % 10) + '0');
        num /= 10;
    } while (num != 0);
    // printf("%s\n", temp); // here temporarily just for debugging

    auto s = std::string();
    if (isNeg) s.append(1, '-');
    while (i > 0) s.append(1, temp[--i]);
    return s;
}
