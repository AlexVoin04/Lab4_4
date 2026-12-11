#include "task5.h"
#include "common.h"

#include <stdio.h>

static bool is_ident_char(char c) {
    return is_ascii_alpha(c) || is_ascii_digit(c) || c == '_';
}

static bool is_ident_start(char c) {
    return is_ascii_alpha(c) || c == '_';
}

static bool append_char(char out[], int *j, int max_len, char c) {
    if (*j < max_len - 1) {
        out[(*j)++] = c;
        return true;
    }
    return false;
}

static bool append_slice(char out[], int *j, int max_len,
                         const char src[], int start, int end) {
    bool ok = true;
    for (int k = start; k < end; k++) {
        if (!append_char(out, j, max_len, src[k])) {
            ok = false;
        }
    }
    return ok;
}

/*
 * Поиск идентификатора [A-Za-z_][A-Za-z0-9_]* непосредственно перед позицией op_pos
 * (с возможными пробелами/табуляциями между идентификатором и оператором).
 */
static bool find_prev_identifier(const char input[], int op_pos,
                                 int *id_start, int *id_end, bool *had_spaces) {
    int p = op_pos - 1;
    *had_spaces = false;

    while (p >= 0 && is_space_char(input[p])) {
        *had_spaces = true;
        p--;
    }

    int end = p + 1;
    while (p >= 0 && is_ident_char(input[p])) {
        p--;
    }
    int start = p + 1;

    if (start >= end || !is_ident_start(input[start])) {
        return false;
    }

    *id_start = start;
    *id_end = end;
    return true;
}

bool task5_c_to_pascal(const char input[], char output[], int max_len) {
    if (max_len <= 0) {
        return false;
    }

    int j = 0;
    bool ok = true;

    for (int i = 0; input[i] != '\0'; ) {
        /* Многосимвольные операторы проверяются строго до одиночного '=' */
        if (input[i] == '=' && input[i + 1] == '=') {
            ok = append_char(output, &j, max_len, '=') && ok;
            i += 2;
        } else if (input[i] == '!' && input[i + 1] == '=') {
            ok = append_char(output, &j, max_len, '#') && ok;
            i += 2;
        } else if ((input[i] == '+' || input[i] == '-') && input[i + 1] == '=') {
            char arith = input[i];
            int id_start = 0;
            int id_end = 0;
            bool had_spaces = false;

            if (find_prev_identifier(input, i, &id_start, &id_end, &had_spaces)) {
                ok = append_char(output, &j, max_len, ':') && ok;
                ok = append_char(output, &j, max_len, '=') && ok;
                if (had_spaces) {
                    ok = append_char(output, &j, max_len, ' ') && ok;
                }
                ok = append_slice(output, &j, max_len, input, id_start, id_end) && ok;
                if (had_spaces) {
                    ok = append_char(output, &j, max_len, ' ') && ok;
                }
                ok = append_char(output, &j, max_len, arith) && ok;
            } else {
                /* Нет валидного идентификатора перед +=/-= — оставляем оператор как есть */
                ok = append_char(output, &j, max_len, arith) && ok;
                ok = append_char(output, &j, max_len, '=') && ok;
            }
            i += 2;
        } else if ((input[i] == '<' || input[i] == '>') && input[i + 1] == '=') {
            /* Сохраняем <= и >= без искажения в <:= / >:= */
            ok = append_char(output, &j, max_len, input[i]) && ok;
            ok = append_char(output, &j, max_len, '=') && ok;
            i += 2;
        } else if (input[i] == '=') {
            ok = append_char(output, &j, max_len, ':') && ok;
            ok = append_char(output, &j, max_len, '=') && ok;
            i += 1;
        } else {
            ok = append_char(output, &j, max_len, input[i]) && ok;
            i += 1;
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

void task5_interactive(void) {
    char input[MAX_STR_LEN];
    char output[MAX_STR_LEN * 2];

    printf("\n--- Задача № 5: Трансляция выражений Си -> Паскаль ---\n");
    printf("Введите выражение на Си: ");
    read_line_local(input, MAX_STR_LEN);

    bool ok = task5_c_to_pascal(input, output, MAX_STR_LEN * 2);
    printf("Результат (Паскаль): %s\n", output);
    if (!ok) {
        printf("Предупреждение: результат был усечен из-за переполнения выходного буфера.\n");
    }
}
