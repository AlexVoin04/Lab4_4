#include "task3.h"
#include "common.h"

#include <stdio.h>

#define TASK3_LLONG_MAX 9223372036854775807LL

int task3_char_to_digit(char c) {
    if (c >= '0' && c <= '9') {
        return c - '0';
    }
    if (c >= 'A' && c <= 'F') {
        return c - 'A' + 10;
    }
    if (c >= 'a' && c <= 'f') {
        return c - 'a' + 10;
    }
    return -1;
}

char task3_digit_to_char(int d) {
    if (d >= 0 && d <= 9) {
        return (char)(d + '0');
    }
    if (d >= 10 && d <= 15) {
        return (char)(d - 10 + 'A');
    }
    return '?';
}

int task3_min_base(const char str[]) {
    if (str[0] == '\0') {
        return -1;
    }

    int max_digit = -1;
    for (int i = 0; str[i] != '\0'; i++) {
        int d = task3_char_to_digit(str[i]);
        if (d < 0) {
            return -1;
        }
        if (d > max_digit) {
            max_digit = d;
        }
    }

    int min_base = max_digit + 1;
    if (min_base < TASK3_MIN_BASE) {
        min_base = TASK3_MIN_BASE;
    }
    return min_base;
}

bool task3_parse_in_base(const char str[], int base, long long *result) {
    if (str[0] == '\0' || base < TASK3_MIN_BASE || base > TASK3_MAX_BASE || result == NULL) {
        return false;
    }

    long long value = 0;
    for (int i = 0; str[i] != '\0'; i++) {
        int digit = task3_char_to_digit(str[i]);
        if (digit < 0 || digit >= base) {
            return false;
        }
        if (value > (TASK3_LLONG_MAX - digit) / base) {
            return false; /* Защита от переполнения long long */
        }
        value = value * base + digit;
    }

    *result = value;
    return true;
}

int task3_find_common_bases(const char num1[], const char num2[],
                            Task3Pair pairs[], int max_pairs,
                            int *min_base1_out, int *min_base2_out) {
    int min_b1 = task3_min_base(num1);
    int min_b2 = task3_min_base(num2);

    if (min_base1_out != NULL) {
        *min_base1_out = min_b1;
    }
    if (min_base2_out != NULL) {
        *min_base2_out = min_b2;
    }

    if (min_b1 < 0 || min_b2 < 0) {
        return -1;
    }

    int count = 0;
    for (int b1 = min_b1; b1 <= TASK3_MAX_BASE; b1++) {
        long long v1 = 0;
        if (!task3_parse_in_base(num1, b1, &v1)) {
            continue;
        }
        for (int b2 = min_b2; b2 <= TASK3_MAX_BASE; b2++) {
            long long v2 = 0;
            if (!task3_parse_in_base(num2, b2, &v2)) {
                continue;
            }
            if (v1 == v2) {
                if (pairs != NULL && count < max_pairs) {
                    pairs[count].base1 = b1;
                    pairs[count].base2 = b2;
                    pairs[count].value = v1;
                }
                count++;
            }
        }
    }

    return count;
}

static void read_trimmed_token(char buf[], int max_len) {
    char raw[MAX_STR_LEN];
    if (fgets(raw, MAX_STR_LEN, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }

    /* Сброс остатка длинной строки, если она не поместилась в буфер */
    int len = str_length(raw);
    if (len > 0 && raw[len - 1] != '\n') {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* пропуск */
        }
    }

    int start = 0;
    while (raw[start] == ' ' || raw[start] == '\t') {
        start++;
    }

    int end = len;
    while (end > start &&
           (raw[end - 1] == '\n' || raw[end - 1] == '\r' ||
            raw[end - 1] == ' '  || raw[end - 1] == '\t')) {
        end--;
    }

    int j = 0;
    for (int i = start; i < end && j < max_len - 1; i++) {
        buf[j++] = raw[i];
    }
    buf[j] = '\0';
}

void task3_interactive(void) {
    char num1[MAX_STR_LEN];
    char num2[MAX_STR_LEN];
    Task3Pair pairs[TASK3_MAX_PAIRS];
    int min_b1 = 0;
    int min_b2 = 0;

    printf("\n--- Задача № 3: Поиск общих систем счисления (2..16) ---\n");
    printf("Введите первое число (цифры 0-9, A-F, a-f): ");
    read_trimmed_token(num1, MAX_STR_LEN);
    printf("Введите второе число (цифры 0-9, A-F, a-f): ");
    read_trimmed_token(num2, MAX_STR_LEN);

    int count = task3_find_common_bases(num1, num2, pairs, TASK3_MAX_PAIRS, &min_b1, &min_b2);
    if (count < 0) {
        printf("Ошибка: некорректный ввод (допустимы только непустые строки из 0-9, A-F, a-f).\n");
        return;
    }

    printf("Минимальные основания: для \"%s\" -> %d, для \"%s\" -> %d.\n",
           num1, min_b1, num2, min_b2);

    if (count == 0) {
        printf("Совпадающих пар систем счисления в диапазоне [2..16] не найдено.\n");
        return;
    }

    printf("Найдено совпадений: %d\n", count);
    int limit = count < TASK3_MAX_PAIRS ? count : TASK3_MAX_PAIRS;
    for (int i = 0; i < limit; i++) {
        printf("  %s_(%d) == %s_(%d) == %lld_(10)\n",
               num1, pairs[i].base1, num2, pairs[i].base2, pairs[i].value);
    }
}
