#ifndef TASK8_H
#define TASK8_H

#include <stdbool.h>

/*
 * Декомпрессия повторений:
 *   - n1,n2<фрагмент>: повторяет последующие n2 символов n1 раз (сдвиг чтения на n2);
 *   - n1<символ>: повторяет 1 следующий символ n1 раз (сдвиг чтения на 1).
 * Возвращает true, если результат полностью поместился в output[max_len].
 */
bool task8_decompress(const char input[], char output[], int max_len);

/* Интерактивный запуск задачи № 8 */
void task8_interactive(void);

#endif /* TASK8_H */
