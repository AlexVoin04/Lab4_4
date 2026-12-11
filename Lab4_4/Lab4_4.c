#include "common.h"
#include "task3.h"
#include "task5.h"
#include "task7.h"
#include "task8.h"
#include "task9.h"

#include <stdbool.h>
#include <stdio.h>

#ifdef _WIN32
#include <windows.h>
#endif

static void setup_console_utf8(void) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

static void read_menu_line(char buf[], int max_len) {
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
    while (len > 0 && (buf[len - 1] == '\n' || buf[len - 1] == '\r' ||
                       buf[len - 1] == ' '  || buf[len - 1] == '\t')) {
        buf[--len] = '\0';
    }
}

/* ==================== Встроенные автотесты ==================== */

typedef struct {
    int passed;
    int failed;
} TestStats;

static void check_cond(TestStats *st, bool cond, const char name[]) {
    if (cond) {
        st->passed++;
        printf("  [OK]   %s\n", name);
    } else {
        st->failed++;
        printf("  [FAIL] %s\n", name);
    }
}

static void check_str(TestStats *st, const char actual[], const char expected[],
                      const char name[]) {
    if (str_equals(actual, expected)) {
        st->passed++;
        printf("  [OK]   %s\n", name);
    } else {
        st->failed++;
        printf("  [FAIL] %s\n         ожидалось: \"%s\"\n         получено:  \"%s\"\n",
               name, expected, actual);
    }
}

static bool has_pair(const Task3Pair pairs[], int count, int b1, int b2, long long val) {
    for (int i = 0; i < count; i++) {
        if (pairs[i].base1 == b1 && pairs[i].base2 == b2 && pairs[i].value == val) {
            return true;
        }
    }
    return false;
}

static void test_task3(TestStats *st) {
    printf("\n[Тесты задачи № 3: Общие системы счисления]\n");
    Task3Pair pairs[TASK3_MAX_PAIRS];
    int min1 = 0, min2 = 0;

    int c1 = task3_find_common_bases("121", "30", pairs, TASK3_MAX_PAIRS, &min1, &min2);
    check_cond(st, c1 == 1 && min1 == 3 && min2 == 4 && has_pair(pairs, c1, 5, 12, 36),
               "\"121\" и \"30\" -> (5, 12) = 36");

    int c2 = task3_find_common_bases("134", "38", pairs, TASK3_MAX_PAIRS, &min1, &min2);
    check_cond(st, c2 == 1 && min1 == 5 && min2 == 9 && has_pair(pairs, c2, 5, 12, 44),
               "\"134\" и \"38\" -> (5, 12) = 44");

    int c3 = task3_find_common_bases("134", "30", pairs, TASK3_MAX_PAIRS, &min1, &min2);
    check_cond(st, c3 == 0 && min1 == 5 && min2 == 4,
               "\"134\" и \"30\" -> 0 совпадений (проверка опечатки методички)");

    int c4 = task3_find_common_bases("10", "a", pairs, TASK3_MAX_PAIRS, &min1, &min2);
    check_cond(st, c4 == 6 && min1 == 2 && min2 == 11 &&
                   has_pair(pairs, c4, 10, 11, 10) && has_pair(pairs, c4, 10, 16, 10),
               "\"10\" и \"a\" (нижний регистр hex) -> 6 пар (10, 11..16) = 10");

    int c5 = task3_find_common_bases("FF", "255", pairs, TASK3_MAX_PAIRS, &min1, &min2);
    check_cond(st, c5 >= 1 && min1 == 16 && min2 == 6 && has_pair(pairs, c5, 16, 10, 255),
               "\"FF\" и \"255\" -> включает (16, 10) = 255");

    int c6 = task3_find_common_bases("0", "0", pairs, TASK3_MAX_PAIRS, &min1, &min2);
    check_cond(st, c6 == 225 && min1 == 2 && min2 == 2,
               "\"0\" и \"0\" -> все 225 пар [2..16]x[2..16] = 0");

    int c7 = task3_find_common_bases("", "10", pairs, TASK3_MAX_PAIRS, &min1, &min2);
    check_cond(st, c7 == -1, "Пустая строка -> ошибка (-1)");

    int c8 = task3_find_common_bases("12G", "10", pairs, TASK3_MAX_PAIRS, &min1, &min2);
    check_cond(st, c8 == -1, "Недопустимый символ 'G' -> ошибка (-1)");
}

static void test_task5(TestStats *st) {
    printf("\n[Тесты задачи № 5: Трансляция Си -> Паскаль]\n");
    char out[MAX_STR_LEN * 2];

    task5_c_to_pascal("a=b", out, MAX_STR_LEN * 2);
    check_str(st, out, "a:=b", "Присваивание: a=b -> a:=b");

    task5_c_to_pascal("a==b", out, MAX_STR_LEN * 2);
    check_str(st, out, "a=b", "Равенство: a==b -> a=b");

    task5_c_to_pascal("a!=b", out, MAX_STR_LEN * 2);
    check_str(st, out, "a#b", "Неравенство: a!=b -> a#b");

    task5_c_to_pascal("abc+=1", out, MAX_STR_LEN * 2);
    check_str(st, out, "abc:=abc+1", "Составное += без пробелов: abc+=1 -> abc:=abc+1");

    task5_c_to_pascal("abc-=1", out, MAX_STR_LEN * 2);
    check_str(st, out, "abc:=abc-1", "Составное -= без пробелов: abc-=1 -> abc:=abc-1");

    task5_c_to_pascal("abc += 5", out, MAX_STR_LEN * 2);
    check_str(st, out, "abc := abc + 5", "Составное += с пробелами: abc += 5 -> abc := abc + 5");

    task5_c_to_pascal("var_1 -= x2", out, MAX_STR_LEN * 2);
    check_str(st, out, "var_1 := var_1 - x2", "Идентификатор с '_' и цифрами: var_1 -= x2");

    task5_c_to_pascal("x = y; if (a == b && c != d) { sum += a; cnt -= 1; }", out, MAX_STR_LEN * 2);
    check_str(st, out, "x := y; if (a = b && c # d) { sum := sum + a; cnt := cnt - 1; }",
              "Комбинированное выражение со всеми операторами");

    task5_c_to_pascal("a <= b && c >= d", out, MAX_STR_LEN * 2);
    check_str(st, out, "a <= b && c >= d", "Сохранение <= и >= без искажения");

    task5_c_to_pascal("123 += 5", out, MAX_STR_LEN * 2);
    check_str(st, out, "123 += 5", "Число перед += не считается идентификатором");

    task5_c_to_pascal("", out, MAX_STR_LEN * 2);
    check_str(st, out, "", "Пустая строка");
}

static void test_task7(TestStats *st) {
    printf("\n[Тесты задачи № 7: Извлечение вложенных фрагментов {...}]\n");
    char out[MAX_STR_LEN];
    bool unmatched = false;

    task7_extract_braces("a{b{c}b}a{d{e{g}e}d}a", out, MAX_STR_LEN, &unmatched);
    check_str(st, out, "cbbgeeddaaa",
              "Пример из методички: a{b{c}b}a{d{e{g}e}d}a -> cbbgeeddaaa");
    check_cond(st, !unmatched, "Сбалансированные скобки (unmatched == false)");

    task7_extract_braces("{a{b}c}", out, MAX_STR_LEN, &unmatched);
    check_str(st, out, "bac", "Вложенная пара: {a{b}c} -> bac");

    task7_extract_braces("abcdef", out, MAX_STR_LEN, &unmatched);
    check_str(st, out, "abcdef", "Строка без скобок");

    task7_extract_braces("{}", out, MAX_STR_LEN, &unmatched);
    check_str(st, out, "", "Пустая пара скобок {} -> \"\"");

    task7_extract_braces("a{}b", out, MAX_STR_LEN, &unmatched);
    check_str(st, out, "ab", "Пустые скобки внутри строки: a{}b -> ab");

    task7_extract_braces("", out, MAX_STR_LEN, &unmatched);
    check_str(st, out, "", "Пустая строка");

    task7_extract_braces("a{b", out, MAX_STR_LEN, &unmatched);
    check_cond(st, str_equals(out, "a{b") && unmatched,
               "Непарная '{' (a{b) -> защита от зацикливания");

    task7_extract_braces("a}b", out, MAX_STR_LEN, &unmatched);
    check_cond(st, str_equals(out, "a}b") && unmatched,
               "Непарная '}' (a}b) -> защита от зацикливания");

    task7_extract_braces("a}{b}c", out, MAX_STR_LEN, &unmatched);
    check_cond(st, str_equals(out, "ba}c") && unmatched,
               "Лишняя '}' + валидная пара (a}{b}c -> ba}c)");
}

static void test_task8(TestStats *st) {
    printf("\n[Тесты задачи № 8: Декомпрессия повторений (n1,n2 и n1)]\n");
    char out[MAX_STR_LEN * 2];

    task8_decompress("aaa4,3abcdef", out, MAX_STR_LEN * 2);
    check_str(st, out, "aaaabcabcabcabcdef",
              "Пример из методички: aaa4,3abcdef -> aaaabcabcabcabcdef");

    task8_decompress("x3yz", out, MAX_STR_LEN * 2);
    check_str(st, out, "xyyyz", "Одиночное число: x3yz -> xyyyz");

    task8_decompress("2,5ab", out, MAX_STR_LEN * 2);
    check_str(st, out, "abab", "Остаток короче n2: 2,5ab -> abab");

    task8_decompress("abc5", out, MAX_STR_LEN * 2);
    check_str(st, out, "abc", "Число в конце строки без символов: abc5 -> abc");

    task8_decompress("abc3,2", out, MAX_STR_LEN * 2);
    check_str(st, out, "abc", "Пара n1,n2 в конце строки: abc3,2 -> abc");

    task8_decompress("a0bc", out, MAX_STR_LEN * 2);
    check_str(st, out, "ac", "Нулевое число повторений: a0bc -> ac");

    task8_decompress("a0,2bcd", out, MAX_STR_LEN * 2);
    check_str(st, out, "ad", "Нулевое число повторений фрагмента: a0,2bcd -> ad");

    task8_decompress("a3,0bc", out, MAX_STR_LEN * 2);
    check_str(st, out, "abc", "Нулевая длина фрагмента: a3,0bc -> abc");

    task8_decompress("3,ab", out, MAX_STR_LEN * 2);
    check_str(st, out, ",,,ab", "Запятая без второго числа: 3,ab -> ,,,ab");

    task8_decompress("12a", out, MAX_STR_LEN * 2);
    check_str(st, out, "aaaaaaaaaaaa", "Многозначное число: 12a -> 12 букв 'a'");

    task8_decompress("", out, MAX_STR_LEN * 2);
    check_str(st, out, "", "Пустая строка");

    char small_buf[8];
    bool fit = task8_decompress("50a", small_buf, 8);
    check_cond(st, !fit && str_equals(small_buf, "aaaaaaa"),
               "Защита от переполнения буфера при большом n1");
}

static void test_task9(TestStats *st) {
    printf("\n[Тесты задачи № 9: Реверс слов и удаление палиндромов (UTF-8)]\n");
    char rev[MAX_STR_LEN];
    char fin[MAX_STR_LEN];
    int removed = 0;

    task9_process("Жили были дед и баба", rev, fin, MAX_STR_LEN, &removed);
    check_str(st, rev, "илиЖ илыб дед и абаб",
              "Реверс примера: \"Жили были дед и баба\" -> \"илиЖ илыб дед и абаб\"");
    check_cond(st, str_equals(fin, "илиЖ илыб абаб") && removed == 2,
               "Удаление палиндромов (дед, и) -> \"илиЖ илыб абаб\"");

    task9_process("Дед шалаш Казак мир", rev, fin, MAX_STR_LEN, &removed);
    check_str(st, rev, "деД шалаш казаК рим",
              "Реверс кириллицы с разным регистром");
    check_cond(st, str_equals(fin, "рим") && removed == 3,
               "Регистронезависимые палиндромы кириллицы (Дед, шалаш, Казак) -> \"рим\"");

    task9_process("ЁжЁ Level abc", rev, fin, MAX_STR_LEN, &removed);
    check_cond(st, str_equals(fin, "cba") && removed == 2,
               "Палиндромы с буквой Ё и латиницей (ЁжЁ, Level) -> \"cba\"");

    task9_process("   Привет   мир   ", rev, fin, MAX_STR_LEN, &removed);
    check_str(st, rev, "   тевирП   рим   ", "Сохранение пробелов при реверсе");
    check_cond(st, str_equals(fin, "тевирП рим") && removed == 0,
               "Уплотнение лишних пробелов -> \"тевирП рим\"");

    task9_process("дед и око", rev, fin, MAX_STR_LEN, &removed);
    check_cond(st, str_equals(fin, "") && removed == 3,
               "Все слова — палиндромы -> пустая строка");

    task9_process("     ", rev, fin, MAX_STR_LEN, &removed);
    check_cond(st, str_equals(fin, "") && removed == 0,
               "Строка только из пробелов -> пустая строка");

    task9_process("", rev, fin, MAX_STR_LEN, &removed);
    check_cond(st, str_equals(rev, "") && str_equals(fin, "") && removed == 0,
               "Пустая строка");
}

static int run_all_tests(void) {
    TestStats st = {0, 0};

    printf("============================================================\n");
    printf("   Запуск встроенного набора автотестов (Лаб. 4.4)\n");
    printf("============================================================\n");

    test_task3(&st);
    test_task5(&st);
    test_task7(&st);
    test_task8(&st);
    test_task9(&st);

    printf("\n============================================================\n");
    printf("   ИТОГО: пройдено %d, провалено %d (всего %d)\n",
           st.passed, st.failed, st.passed + st.failed);
    printf("============================================================\n");

    return st.failed == 0 ? 0 : 1;
}

static void print_menu(void) {
    printf("\n============================================================\n");
    printf("   Лабораторный практикум 4.4: Символы. Строки. Текст (C11)\n");
    printf("============================================================\n");
    printf("  [3] Задача № 3 — Поиск общих систем счисления для двух чисел\n");
    printf("  [5] Задача № 5 — Трансляция выражений Си -> Паскаль\n");
    printf("  [7] Задача № 7 — Извлечение вложенных фрагментов {...}\n");
    printf("  [8] Задача № 8 — Декомпрессия повторений (n1,n2 и n1)\n");
    printf("  [9] Задача № 9 — Реверс слов и удаление палиндромов (UTF-8)\n");
    printf("  [1] Запустить встроенный набор автотестов по всем задачам\n");
    printf("  [0] Выход\n");
    printf("------------------------------------------------------------\n");
    printf("Выберите пункт меню: ");
}

int main(int argc, char *argv[]) {
    setup_console_utf8();

    if (argc > 1 && str_equals(argv[1], "--test")) {
        return run_all_tests();
    }

    char choice[MAX_STR_LEN];
    for (;;) {
        print_menu();
        read_menu_line(choice, MAX_STR_LEN);

        if (str_equals(choice, "0") || str_equals(choice, "q") || str_equals(choice, "Q")) {
            printf("Выход из программы.\n");
            break;
        } else if (str_equals(choice, "1") || str_equals(choice, "t") || str_equals(choice, "T")) {
            run_all_tests();
        } else if (str_equals(choice, "3")) {
            task3_interactive();
        } else if (str_equals(choice, "5")) {
            task5_interactive();
        } else if (str_equals(choice, "7")) {
            task7_interactive();
        } else if (str_equals(choice, "8")) {
            task8_interactive();
        } else if (str_equals(choice, "9")) {
            task9_interactive();
        } else if (choice[0] == '\0') {
            if (feof(stdin)) {
                break;
            }
            printf("Пустой ввод. Выберите пункт из меню.\n");
        } else {
            printf("Неизвестный пункт \"%s\". Введите 3, 5, 7, 8, 9, 1 или 0.\n", choice);
        }
    }

    return 0;
}
