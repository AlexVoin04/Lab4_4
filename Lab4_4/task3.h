#ifndef TASK3_H
#define TASK3_H

#include <stdbool.h>

#define TASK3_MIN_BASE 2
#define TASK3_MAX_BASE 16
#define TASK3_MAX_PAIRS 225

typedef struct {
    int base1;
    int base2;
    long long value;
} Task3Pair;

/* Преобразование символа ('0'..'9', 'A'..'F', 'a'..'f') в цифру 0..15; -1 при ошибке */
int task3_char_to_digit(char c);

/* Обратное преобразование цифры 0..15 в символ '0'..'9', 'A'..'F' */
char task3_digit_to_char(int d);

/* Минимально возможное основание системы счисления [2..16]; -1 если строка некорректна */
int task3_min_base(const char str[]);

/* Перевод строки во внутреннее представление (long long) в заданной СС; false при ошибке/переполнении */
bool task3_parse_in_base(const char str[], int base, long long *result);

/*
 * Поиск всех пар оснований (b1, b2) в [2..16], при которых num1 и num2 равны.
 * Возвращает количество найденных пар, либо -1, если одна из входных строк некорректна.
 */
int task3_find_common_bases(const char num1[], const char num2[],
                            Task3Pair pairs[], int max_pairs,
                            int *min_base1_out, int *min_base2_out);

/* Интерактивный запуск задачи № 3 */
void task3_interactive(void);

#endif /* TASK3_H */
