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
/** @brief Вход в HardwareFail: обесточивает генерацию и коммутацию, читает DIAG_ALRT (до 3 с), снимает флаг Break и заполняет ::typefail; включает дисплей и зуммер. */
void proccessor_hardwarefail_on_enter_default (void);
/** @brief Выход из HardwareFail: сбрасывает причины аварии; при ::MathOverflow и ::MemoryError переинициализирует INA239 (при неудаче вызывает Error_Handler()). */
void proccessor_hardwarefail_on_exit_default (void);
/** @brief Ничего не делает. */
void proccessor_hardwarefail_proccess_default (void);
/**
 * @brief ::EnterAccepted ведёт в Idle_Setting.
 * @return следующее состояние; текущее, если переход не нужен
 */
State proccessor_hardwarefail_handle_event_default (Event);

/** @brief Вход в HardwareFail для разрядника: ALERT здесь - ожидаемое срабатывание. Читает DIAG_ALRT, при ::MathOverflow и ::OverCurrent переинициализирует INA239, дожидается разряда и записывает напряжение пуска; остальные причины - настоящая авария (повторно поднимается ::AlertActive). */
void proccessor_hardwarefail_on_enter_for_GDT (void);
/** @brief Ничего не делает. */
void proccessor_hardwarefail_on_exit_for_GDT (void);
/** @brief После ::MAX_TESTS_FOR_ONE_GDT пусков записывает среднее напряжение и результат, иначе поднимает ::DeviceCurrentWithinTheRange для следующего пуска. */
void proccessor_hardwarefail_proccess_for_GDT (void);
/**
 * @brief ::TestSequenceFinished ведёт в TestSequenceComplete, ::DeviceCurrentWithinTheRange и ::TestResultRecorded - в Commutation.
 * @return следующее состояние; текущее, если переход не нужен
 */
State proccessor_hardwarefail_handle_event_for_GDT (Event);

/** @} */
#endif /* HARDWARE_FAIL_H_ */