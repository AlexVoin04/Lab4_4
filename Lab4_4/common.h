#ifndef COMMON_H
#define COMMON_H

#include <stdbool.h>

#define MAX_STR_LEN 1024

/* Ручные базовые операции со строками (без <string.h> и <ctype.h>) */

static inline int str_length(const char s[]) {
    int i = 0;
    while (s[i] != '\0') {
        i++;
    }
    return i;
}

static inline bool str_equals(const char a[], const char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) {
            return false;
        }
        i++;
    }
    return a[i] == '\0' && b[i] == '\0';
}

static inline bool str_copy_safe(char dst[], int max_len, const char src[]) {
    if (max_len <= 0) {
        return false;
    }
    int i = 0;
    while (src[i] != '\0' && i < max_len - 1) {
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';
    return src[i] == '\0';
}

static inline bool is_ascii_digit(char c) {
    return c >= '0' && c <= '9';
}

static inline bool is_ascii_alpha(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

static inline bool is_space_char(char c) {
    return c == ' ' || c == '\t';
}

#endif /* COMMON_H */
