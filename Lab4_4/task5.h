#ifndef TASK5_H
#define TASK5_H

#include <stdbool.h>

/*
 * Преобразование выражения из синтаксиса Си в синтаксис Паскаль:
 *   == -> =
 *   != -> #
 *   =  -> :=
 *   <id> += -> <id> := <id> +
 *   <id> -= -> <id> := <id> -
 * Возвращает true, если результат полностью поместился в буфер output[max_len].
 */
bool task5_c_to_pascal(const char input[], char output[], int max_len);

/* Интерактивный запуск задачи № 5 */
void task5_interactive(void);

#endif /* TASK5_H */
