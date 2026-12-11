#include "task8.h"
#include "common.h"

#include <stdio.h>

/*
 * Считывает неотрицательное целое число посимвольно начиная с input[*pos].
 * Для защиты от переполнения int значение ограничивается сверху cap.
 */
static int parse_decimal_number(const char input[], int *pos, int cap) {
    int n = 0;
    while (is_ascii_digit(input[*pos])) {
        int digit = input[*pos] - '0';
        if (n <= (cap - digit) / 10) {
            n = n * 10 + digit;
        } else {
            n = cap;
        }
        (*pos)++;
    }
    return n;
}

bool task8_decompress(const char input[], char output[], int max_len) {
    if (max_len <= 0) {
        return false;
    }

    int i = 0;
    int j = 0;
    bool ok = true;

    while (input[i] != '\0') {
        if (is_ascii_digit(input[i])) {
            int repeat_count = parse_decimal_number(input, &i, max_len);
            int frag_len = 1;

            /* Проверяем формат n1,n2: запятая должна непосредственно сопровождаться цифрой */
            if (input[i] == ',' && is_ascii_digit(input[i + 1])) {
                i++; /* пропуск ',' */
                frag_len = parse_decimal_number(input, &i, max_len);
            }

            /* Определяем фактически доступную длину фрагмента до конца строки */
            int frag_start = i;
            int avail = 0;
            while (avail < frag_len && input[frag_start + avail] != '\0') {
                avail++;
            }

            /* Повторяем фрагмент repeat_count раз с контролем буфера */
            if (avail > 0) {
                for (int r = 0; r < repeat_count; r++) {
                    for (int k = 0; k < avail; k++) {
                        if (j < max_len - 1) {
                            output[j++] = input[frag_start + k];
                        } else {
                            ok = false;
                            break;
                        }
                    }
                    if (!ok) {
                        break;
                    }
                }
            }

            /* Сдвигаем позицию чтения за обработанный фрагмент */
            i = frag_start + avail;
        } else {
            if (j < max_len - 1) {
                output[j++] = input[i];
            } else {
                ok = false;
            }
            i++;
        }
    }

    output[j] = '\0';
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

void task8_interactive(void) {
    char input[MAX_STR_LEN];
    char output[MAX_STR_LEN * 2];

    printf("\n--- Задача № 8: Декомпрессия повторений (n1,n2 и n1) ---\n");
    printf("Введите сжатую строку: ");
    read_line_local(input, MAX_STR_LEN);

    bool ok = task8_decompress(input, output, MAX_STR_LEN * 2);
    printf("Результат: %s\n", output);
    if (!ok) {
        printf("Предупреждение: результат был усечен из-за переполнения выходного буфера.\n");
    }
}
