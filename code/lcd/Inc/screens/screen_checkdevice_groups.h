/**
 * @file screen_checkdevice_groups.h
 * @brief Заголовочный файл функций экрана ::ScreenCheckdeviceGroups
 */

#ifndef SCREEN_CHECKDEVICE_GROUPS_H_
#define SCREEN_CHECKDEVICE_GROUPS_H_

#include "input_events.h"
#include "screens.h"

/**
 * @addtogroup SCREENS_SELECTION
 * @{
 */

/** @brief Установить курсор на выбранную группу серии. */
void screen_checkdevice_groups_on_enter (void);

/** @brief Вызывается при уходе с экрана ::ScreenCheckdeviceGroups. */
void screen_checkdevice_groups_on_exit (void);

/** @brief Рисует экран ::ScreenCheckdeviceGroups; вызывается для каждой полосы кадра. */
void screen_checkdevice_groups_render (void);

/**
 * @brief Разбирает событие ввода на экране ::ScreenCheckdeviceGroups. 
 * @details Prev/Next двигают курсор
 *          Enter открывает выбор прибора (при смене группы прибор сбрасывается)
 *          Cancel возвращает к выбору серии.
 * @param event текущее событие для разбора
 * @return ScreenID следующий экран; текущий, если переход не нужен
 */
ScreenID screen_checkdevice_groups_handle_event (InputEvent event);

/** @} */

#endif /* SCREEN_CHECKDEVICE_GROUPS_H_ */