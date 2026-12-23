/**
 * @file screen_checkdevice_devices.h
 * @brief Заголовочный файл функций экрана ::ScreenCheckdeviceDevices
 */

#ifndef SCREEN_CHECKDEVICE_DEVICES_H_
#define SCREEN_CHECKDEVICE_DEVICES_H_

#include "input_events.h"
#include "screens.h"

/**
 * @addtogroup SCREENS_SELECTION
 * @{
 */

/** @brief Установить курсор на выбранный прибор группы. */
void screen_checkdevice_devices_on_enter (void);

/** @brief Вызывается при уходе с экрана ::ScreenCheckdeviceDevices. */
void screen_checkdevice_devices_on_exit (void);

/** @brief Рисует экран ::ScreenCheckdeviceDevices; вызывается для каждой полосы кадра. */
void screen_checkdevice_devices_render (void);

/**
 * @brief Разбирает событие ввода на экране ::ScreenCheckdeviceDevices. 
 * @details Prev/Next двигают курсор. 
 *          Enter применяет выбор через model_select_device() и открывает главный экран
 *          Cancel возвращает к выбору группы.
 * @param event текущее событие для разбора
 * @return ScreenID следующий экран; текущий, если переход не нужен
 */
ScreenID screen_checkdevice_devices_handle_event (InputEvent event);

/** @} */

#endif /* SCREEN_CHECKDEVICE_DEVICES_H_ */