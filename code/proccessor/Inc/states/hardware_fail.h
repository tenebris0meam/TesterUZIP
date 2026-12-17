#ifndef HARDWARE_FAIL_H_
#define HARDWARE_FAIL_H_

#include "proccessor.h"

/**
 * @defgroup FAULT_HANDLING Обработка аварий
 * @brief Объекты аварийного отключения, фиксации и показа причин аварии. Каждый объект входит и в свою модульную группу.
 */

/**
 * @defgroup STATE_HARDWARE_FAIL HardwareFail
 * @brief Обесточивание, чтение причины из DIAG_ALRT и показ ошибки.
 * @ingroup PROC_STATES
 * @ingroup FAULT_HANDLING
 */

/**
 * @addtogroup STATE_HARDWARE_FAIL
 * @{
 */

/** 
 * @brief Вход в состояние State::HardwareFail
 * @details Обесточивает генерацию и коммутацию, читает DIAG_ALRT (до 3 с), снимает флаг Break и заполняет typefail; включает дисплей и зуммер
 */
void proccessor_hardwarefail_on_enter_default (void);

/** 
 * @brief Выход из состояния State::HardwareFail
 * @details Сбрасывает причины аварии; 
 *          при TypeFail::MathOverflow и TypeFail::MemoryError переинициализирует INA239 (при неудаче вызывает Error_Handler())
 */
void proccessor_hardwarefail_on_exit_default (void);

/** 
 * @brief Рутина состояния State::HardwareFail
 * @note функция ничего не делает; управление сразу возвращается вызвавшей функции
 */
void proccessor_hardwarefail_proccess_default (void);

/**
 * @brief Разобрать очередное собфтие в состоянии State::Hardwarefail
 * @details Event::EnterAccepted ведёт в State::Idle_Setting.
 * @param event текущее состояние для разбора
 * @return State следующее состояние; текущее, если переход не нужен
 */
State proccessor_hardwarefail_handle_event_default (Event event);

/** 
 * @brief Вход в состояние State::HardwareFail для разрядника
 * @details ALERT здесь - ожидаемое срабатывание. 
 *          Читает DIAG_ALRT, при TypeFail::MathOverflow и TypeFail::OverCurrent переинициализирует INA239, 
 *          дожидается разряда и записывает напряжение пуска;
 *          остальные причины - настоящая авария (повторно поднимается Event::AlertActive)
 */
void proccessor_hardwarefail_on_enter_for_GDT (void);

/** 
 * @brief Выход из состояния State::HardwareFail для разрядника
 * @note функция ничего не делает; управление сразу возвращается вызвавшей функции
 */
void proccessor_hardwarefail_on_exit_for_GDT (void);

/** 
 * @brief Рутина состояния State::HardwareFail для разрядника
 * @details После MAX_TESTS_FOR_ONE_GDT пусков записывает среднее напряжение и результат; 
 *          иначе поднимает Event::DeviceCurrentWithinTheRange для следующего пуска
 */
void proccessor_hardwarefail_proccess_for_GDT (void);

/**
 * @brief 
 * @details Event::TestSequenceFinished ведёт в State::TestSequenceComplete
 *          Event::DeviceCurrentWithinTheRange и Event::TestResultRecorded - в State::Commutation.
 * @param event текущее событие для разбора
 * @return State следующее состояние; текущее, если переход не нужен
 */
State proccessor_hardwarefail_handle_event_for_GDT (Event event);

/** @} */

#endif /* HARDWARE_FAIL_H_ */