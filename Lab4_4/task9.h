#ifndef TASK9_H
#define TASK9_H

#include <stdbool.h>

/* Длина UTF-8 символа в байтах (1..4) начиная с позиции pos */
int task9_utf8_char_len(const char str[], int pos);

/* Реверс всех слов в строке на месте (с сохранением UTF-8 символов и пробелов) */
void task9_reverse_words(char str[]);

/* Проверка слова str[start..end-1] на палиндром (UTF-8, регистронезависимо для латиницы и кириллицы) */
bool task9_is_word_palindrome(const char str[], int start, int end);

/*
 * Удаление всех слов-палиндромов из строки на месте с уплотнением пробелов
 * (без двойных, ведущих и хвостовых пробелов). Возвращает число удаленных слов.
 */
int task9_remove_palindromes(char str[]);

/*
 * Полная обработка задачи № 9:
 *   1) reversed_out — промежуточная строка после реверса всех слов;
 *   2) final_out    — итоговая строка после удаления слов-палиндромов.
 */
void task9_process(const char input[], char reversed_out[], char final_out[],
                   int max_len, int *removed_count_out);

/* Интерактивный запуск задачи № 9 */
void task9_interactive(void);

#endif /* TASK9_H */
