#include "task7.h"
#include "common.h"

#include <stdio.h>

bool task7_braces_balanced(const char str[]) {
    int depth = 0;
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == '{') {
            depth++;
        } else if (str[i] == '}') {
            depth--;
            if (depth < 0) {
                return false;
            }
        }
    }
    return depth == 0;
}

bool task7_find_innermost_pair(const char str[], int *open_idx, int *close_idx) {
    int last_open = -1;

    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == '{') {
            last_open = i;
        } else if (str[i] == '}') {
            if (last_open != -1) {
                if (open_idx != NULL) {
                    *open_idx = last_open;
                }
                if (close_idx != NULL) {
                    *close_idx = i;
                }
                return true;
            }
        }
    }

    return false;
}

void task7_remove_fragment(char str[], int start, int end) {
    int write_pos = start;
    int read_pos = end + 1;

    while (str[read_pos] != '\0') {
        str[write_pos++] = str[read_pos++];
    }
    str[write_pos] = '\0';
}

bool task7_extract_braces(const char input[], char output[], int max_len,
                          bool *had_unmatched_out) {
    if (max_len <= 0) {
        return false;
    }

    char work[MAX_STR_LEN * 2];
    bool copy_ok = str_copy_safe(work, MAX_STR_LEN * 2, input);

    if (had_unmatched_out != NULL) {
        *had_unmatched_out = !task7_braces_balanced(work);
    }

    int out_idx = 0;
    bool ok = copy_ok;
    int open_idx = -1;
    int close_idx = -1;

    /*
     * На каждой итерации длина work строго уменьшается минимум на 2 символа
     * (удаляются '{' и '}' и все символы между ними), поэтому зацикливание невозможно.
     */
    while (task7_find_innermost_pair(work, &open_idx, &close_idx)) {
        for (int k = open_idx + 1; k < close_idx; k++) {
            if (out_idx < max_len - 1) {
                output[out_idx++] = work[k];
            } else {
                ok = false;
            }
        }
        task7_remove_fragment(work, open_idx, close_idx);
    }

    /* Дописываем остаток рабочей строки в выходную */
    for (int k = 0; work[k] != '\0'; k++) {
        if (out_idx < max_len - 1) {
            output[out_idx++] = work[k];
        } else {
            ok = false;
        }
    }

    output[out_idx] = '\0';
    return ok;
}

static void read_line_local(char buf[], int max_len) {
    if (fgets(buf, max_len, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }
    int len = str_length(buf);
    if (len > 0 && buf[len - 1] != '\n') {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* пропуск */
        }
    }
    while (len > 0 && (buf[len - 1] == '\n' || buf[len - 1] == '\r')) {
        buf[--len] = '\0';
    }
}

void task7_interactive(void) {
    char input[MAX_STR_LEN];
    char output[MAX_STR_LEN];
    bool had_unmatched = false;

    printf("\n--- Задача № 7: Извлечение вложенных фрагментов {...} ---\n");
    printf("Введите строку: ");
    read_line_local(input, MAX_STR_LEN);

    bool ok = task7_extract_braces(input, output, MAX_STR_LEN, &had_unmatched);
    printf("Результат: %s\n", output);
    if (had_unmatched) {
        printf("Примечание: во входной строке обнаружены непарные скобки.\n");
    }
    if (!ok) {
        printf("Предупреждение: результат был усечен из-за размера буфера.\n");
    }
}
