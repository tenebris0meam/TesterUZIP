#ifndef DISPLAY_H_
#define DISPLAY_H_

#include "screens.h"
#include <stdint.h>
#include <stdbool.h>

typedef enum {
    DisplayUpdateEnable,
    DisplayUpdateSuspended
} DisplayUpdatePolicy;

/**
 * @brief Инициализировать LCD, шрифт, рабочую область, строковый буфер и список строк; запускает показ приветствия.
 * @return false, если не хватило памяти
 */
bool display_init (void);
/**
 * @brief Текущий экран.
 * @return идентификатор экрана
 */
ScreenID display_get_current_screen (void);
/** @brief Шаг дисплея в главном цикле: разбор событий ввода, смена экрана и отрисовка всех полос (если обновление не приостановлено). */
void display_routine (void);
/**
 * @brief Разрешить или приостановить отрисовку.
 * @param new_policy политика обновления
 */
void display_set_updatepolicy (const DisplayUpdatePolicy new_policy);

#endif /* DISPLAY_H_ */