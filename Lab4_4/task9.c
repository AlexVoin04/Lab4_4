#include "task9.h"
#include "common.h"

#include <stdio.h>

static bool is_utf8_continuation(unsigned char b) {
    return (b & 0xC0u) == 0x80u;
}

int task9_utf8_char_len(const char str[], int pos) {
    unsigned char b0 = (unsigned char)str[pos];
    if (b0 == '\0') {
        return 0;
    }
    if ((b0 & 0x80u) == 0x00u) {
        return 1;
    }
    if ((b0 & 0xE0u) == 0xC0u) {
        if (str[pos + 1] != '\0' && is_utf8_continuation((unsigned char)str[pos + 1])) {
            return 2;
        }
        return 1;
    }
    if ((b0 & 0xF0u) == 0xE0u) {
        if (str[pos + 1] != '\0' && is_utf8_continuation((unsigned char)str[pos + 1]) &&
            str[pos + 2] != '\0' && is_utf8_continuation((unsigned char)str[pos + 2])) {
            return 3;
        }
        return 1;
    }
    if ((b0 & 0xF8u) == 0xF0u) {
        if (str[pos + 1] != '\0' && is_utf8_continuation((unsigned char)str[pos + 1]) &&
            str[pos + 2] != '\0' && is_utf8_continuation((unsigned char)str[pos + 2]) &&
            str[pos + 3] != '\0' && is_utf8_continuation((unsigned char)str[pos + 3])) {
            return 4;
        }
        return 1;
    }
    return 1;
}

static unsigned int utf8_decode(const char str[], int pos, int *byte_len) {
    int len = task9_utf8_char_len(str, pos);
    if (byte_len != NULL) {
        *byte_len = len;
    }

    unsigned char b0 = (unsigned char)str[pos];
    if (len == 1) {
        return (unsigned int)b0;
    }
    if (len == 2) {
        unsigned char b1 = (unsigned char)str[pos + 1];
        return (((unsigned int)(b0 & 0x1Fu)) << 6) | (unsigned int)(b1 & 0x3Fu);
    }
    if (len == 3) {
        unsigned char b1 = (unsigned char)str[pos + 1];
        unsigned char b2 = (unsigned char)str[pos + 2];
        return (((unsigned int)(b0 & 0x0Fu)) << 12) |
               (((unsigned int)(b1 & 0x3Fu)) << 6) |
               (unsigned int)(b2 & 0x3Fu);
    }
    if (len == 4) {
        unsigned char b1 = (unsigned char)str[pos + 1];
        unsigned char b2 = (unsigned char)str[pos + 2];
        unsigned char b3 = (unsigned char)str[pos + 3];
        return (((unsigned int)(b0 & 0x07u)) << 18) |
               (((unsigned int)(b1 & 0x3Fu)) << 12) |
               (((unsigned int)(b2 & 0x3Fu)) << 6) |
               (unsigned int)(b3 & 0x3Fu);
    }
    return 0u;
}

/* Приведение кодовой точки Unicode к нижнему регистру (латиница A-Z и кириллица А-Я, Ё) */
static unsigned int to_lower_codepoint(unsigned int cp) {
    /* Латиница 'A'..'Z' (U+0041..U+005A) */
    if (cp >= 0x0041u && cp <= 0x005Au) {
        return cp + 0x0020u;
    }
    /* Кириллица 'А'..'Я' (U+0410..U+042F -> U+0430..U+044F) */
    if (cp >= 0x0410u && cp <= 0x042Fu) {
        return cp + 0x0020u;
    }
    /* Кириллица 'Ё' и расширенный диапазон (U+0400..U+040F -> U+0450..U+045F) */
    if (cp >= 0x0400u && cp <= 0x040Fu) {
        return cp + 0x0050u;
    }
    return cp;
}

/* Классический обмен байтов от краев к центру (аналог F1 из практикума) */
static void reverse_bytes_range(char str[], int left, int right) {
    for (int i = left, j = right - 1; i < j; i++, j--) {
        char tmp = str[i];
        str[i] = str[j];
        str[j] = tmp;
    }
}

/*
 * Реверс UTF-8 слова str[start..end-1] на месте по кодовым точкам:
 *   1) переворачиваем байты внутри каждого многобайтового UTF-8 символа;
 *   2) переворачиваем весь байтовый диапазон слова целиком.
 * В результате порядок UTF-8 символов обращается, а байты каждого символа
 * возвращаются в правильный порядок.
 */
static void reverse_word_utf8(char str[], int start, int end) {
    int p = start;
    while (p < end) {
        int clen = task9_utf8_char_len(str, p);
        if (clen <= 0) {
            break;
        }
        if (p + clen > end) {
            clen = end - p;
        }
        if (clen > 1) {
            reverse_bytes_range(str, p, p + clen);
        }
        p += clen;
    }
    reverse_bytes_range(str, start, end);
}

void task9_reverse_words(char str[]) {
    int i = 0;
    while (str[i] != '\0') {
        while (is_space_char(str[i])) {
            i++;
        }
        if (str[i] == '\0') {
            break;
        }
        int start = i;
        while (str[i] != '\0' && !is_space_char(str[i])) {
            i++;
        }
        int end = i;
        reverse_word_utf8(str, start, end);
    }
}

bool task9_is_word_palindrome(const char str[], int start, int end) {
    int left = start;
    int right = end;

    while (left < right) {
        int len_l = 0;
        unsigned int cp_l = utf8_decode(str, left, &len_l);
        if (len_l <= 0) {
            break;
        }

        /* Ищем начало UTF-8 символа, заканчивающегося на позиции right */
        int r_start = right - 1;
        while (r_start > start && is_utf8_continuation((unsigned char)str[r_start])) {
            r_start--;
        }

        unsigned int cp_r = utf8_decode(str, r_start, NULL);

        if (to_lower_codepoint(cp_l) != to_lower_codepoint(cp_r)) {
            return false;
        }

        left += len_l;
        right = r_start;
    }

    return true;
}

int task9_remove_palindromes(char str[]) {
    int i = 0;
    int j = 0;
    int removed_count = 0;

    while (str[i] != '\0') {
        while (is_space_char(str[i])) {
            i++;
        }
        if (str[i] == '\0') {
            break;
        }

        int start = i;
        while (str[i] != '\0' && !is_space_char(str[i])) {
            i++;
        }
        int end = i;

        if (task9_is_word_palindrome(str, start, end)) {
            removed_count++;
        } else {
            if (j > 0) {
                str[j++] = ' ';
            }
            for (int k = start; k < end; k++) {
                str[j++] = str[k];
            }
        }
    }

    str[j] = '\0';
    return removed_count;
}

void task9_process(const char input[], char reversed_out[], char final_out[],
                   int max_len, int *removed_count_out) {
    str_copy_safe(reversed_out, max_len, input);
    task9_reverse_words(reversed_out);

    str_copy_safe(final_out, max_len, reversed_out);
    int removed = task9_remove_palindromes(final_out);
    if (removed_count_out != NULL) {
        *removed_count_out = removed;
    }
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

void task9_interactive(void) {
    char input[MAX_STR_LEN];
    char reversed[MAX_STR_LEN];
    char final_str[MAX_STR_LEN];
    int removed = 0;

    printf("\n--- Задача № 9: Реверс слов и удаление слов-палиндромов ---\n");
    printf("Введите строку: ");
    read_line_local(input, MAX_STR_LEN);

    task9_process(input, reversed, final_str, MAX_STR_LEN, &removed);
    printf("После реверса слов:        \"%s\"\n", reversed);
    printf("После удаления палиндромов: \"%s\" (удалено слов: %d)\n", final_str, removed);
}
