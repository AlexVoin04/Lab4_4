#ifndef TASK7_H
#define TASK7_H

#include <stdbool.h>

/* Проверка сбалансированности фигурных скобок '{' и '}' */
bool task7_braces_balanced(const char str[]);

/*
 * Поиск первой самой внутренней пары скобок '{...}'.
 * Записывает индексы открывающей и закрывающей скобок и возвращает true,
 * либо возвращает false, если парных скобок не найдено.
 */
bool task7_find_innermost_pair(const char str[], int *open_idx, int *close_idx);

/* Удаление фрагмента str[start..end] включительно со сдвигом хвоста влево */
void task7_remove_fragment(char str[], int start, int end);

/*
 * Извлечение содержимого вложенных пар '{...}' (без самих скобок) с удалением
 * каждого найденного фрагмента из рабочей копии входной строки и дописыванием остатка.
 * Если had_unmatched_out != NULL, записывает true при наличии непарных скобок.
 * Возвращает true, если результат полностью поместился в output[max_len].
 */
bool task7_extract_braces(const char input[], char output[], int max_len,
                          bool *had_unmatched_out);

/* Интерактивный запуск задачи № 7 */
void task7_interactive(void);

#endif /* TASK7_H */
