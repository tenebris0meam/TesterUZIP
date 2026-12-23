/**
 * @file generation.h
 * @brief Заголовочный файл функций состояния ::Generation
 */
#ifndef GENERATION_H_
#define GENERATION_H_

#include "proccessor.h"
#include "model.h"

/**
 * @defgroup STATE_GENERATION Generation
 * @brief Генерация напряжения: проверка TVS, варисторов, разрядников и ручные режимы.
 * @ingroup PROC_STATES
 * @see @ref generation
 */

/**
 * @defgroup STATE_GENERATION_CHECKDEVICE Generation_CheckDevice
 * @brief Генерация напряжения для проверки устройства
 * @ingroup STATE_GENERATION
 */

/**
 * @addtogroup STATE_GENERATION
 * @{
 */

/**
 * @addtogroup STATE_GENERATION_CHECKDEVICE 
 * @{
 */

extern int32_t voltage_max_uV;  ///< Максимум напряжения текущего пуска разрядника, мкВ.
extern int32_t voltage_max_buf[MAX_TESTS_FOR_ONE_GDT];  ///< Максимумы напряжения по пускам разрядника, мкВ.
extern volatile uint8_t test_id;  ///< Номер текущего пуска разрядника.

/** 
 * @brief Вход в ::Generation для проверки прибора
 * @details регулятор, режим calc (для разрядника - порог шунта 2 мА), окно напряжений, развёртка, INA239, TIM3 и ШИМ
 * @note При любой ошибке обесточивает генерацию и поднимает ::ReturnToIdle 
 */
void proccessor_generation_on_enter_checkdevice (void);

/** 
 * @brief Выход из ::Generation для проверки прибора
 * @details Запоминает результат, обесточивает генерацию, переводит INA239 в shutdown, размыкает коммутацию и сбрасывает регулятор
 */
void proccessor_generation_on_exit_checkdevice_default (void);

/** 
 * @brief Рутина состояния ::Generation для проверки прибора
 * @details Шаг регулятора, обновление CCR1 по скважности (не выше ::CALC_DUTY_MAX_PPM) и вердикт calc_control(). 
 *          Если кадры перестали приходить, обесточивает генерацию и поднимает ::ReturnToIdle
 */
void proccessor_generation_proccess_checkdevice_default (void);

/**
 * @brief Разобрать очередное событие в состоянии ::Generation для проверки прибора
 * @details ::DeviceCurrentWithinTheRange ведёт в ::TestPassed; 
 *          перенапряжение, перегрузка, исчерпание уставок и таймаут - в ::TestFailed; 
 *          недотяг - остаёмся в ::Generation; 
 *          ::AlertActive - в ::HardwareFail; 
 *          ::TestDeniedByUser - в ::Idle_Setting; 
 *          ::ReturnToIdle - в ::TestSequenceComplete.
 * @param event текущее событе для разбора
 * @return State следующее состояние; текущее, если переход не нужен
 */
State proccessor_generation_handle_event_checkdevice_default (Event event);

/** 
 * @brief Рутина состояния ::Generation для типа проверки ::GasDischargeTube
 * @details Как для обычной проверки, но дополнительно запоминает максимальное напряжение пуска (::voltage_max_uV)
 */
void proccessor_generation_proccess_checkdevice_for_GDT (void);

/**
 * @brief Разобарть очередное событие в состоянии ::Generation для типа проверки ::GasDischargeTube
 * @details Недотяг оставляет в ::Generation;
 *          По таймауту, превышению или исчерпанию уставок сохраняет максимум пуска в voltage_max_buf и ведёт на следующий пуск (::Commutation); 
 *          после ::MAX_TESTS_FOR_ONE_GDT пусков записывает среднее и ведёт в ::TestFailed/::TestPassed (срабатывание разрядника фиксируется в ::HardwareFail по ALERT);
 *          ::AlertActive - в ::HardwareFail;
 *          ::TestDeniedByUser - в ::Idle_Setting;
 *          ::ReturnToIdle - в ::TestSequenceComplete.
 * @param event текущее событие для разбора
 * @return State следующее состояние; текущее, если переход не нужен
 */
State proccessor_generation_handle_event_checkdevice_for_GDT (Event event);

/** 
 * @brief Выход из ::Generation для типа проверки ::GasDischargeTube
 * @details Обесточивает генерацию, переводит INA239 в shutdown, размыкает коммутацию, сбрасывает регулятор
 */
void proccessor_generation_on_exit_checkdevice_for_GDT (void);

/** @} */

#if defined TESTER_MODES

/**
 * @defgroup STATE_GENERATION_VOLTMETER Generation_Voltmeter
 * @brief Ручной режим: вольтметр
 * @ingroup STATE_GENERATION
 */

/**
 * @addtogroup STATE_GENERATION_VOLTMETER 
 * @{
 */

/** 
 * @brief Вход в ::Generation для режима вольтметра
 * @details ШИМ не включается, INA239 переводится в непрерывный режим, запускается TIM3
 */
void proccessor_generation_on_enter_voltmeter (void);

/** 
 * @brief Выход из ::Generation для режима вольтметра
 * @details INA239 в shutdown, размыкает коммутацию, останавливает TIM3
 */
void proccessor_generation_on_exit_voltmeter (void);

/**
 * @brief Рутина состояния ::Generation для режима вольтметра
 * @details Ждёт кадр INA239, обновляет метрики и поднимает ::OutputData; при потере кадров поднимает ::ReturnToIdle
 */
void proccessor_generation_proccess_voltmeter (void);

/**
 * @brief Разобрать очередное событие в состоянии ::Generation в режиме вольтметра
 * @details ::OutputData разрешает отрисовку и останавливает измерение
 *          ::DataOutputed запрещает отрисовку и запускает следующее
 *          ::ReturnToIdle ведёт в ::Idle_Setting
 *          ::AlertActive - в ::HardwareFail.
 * @param event текущее событие для разбора
 * @return State следующее состояние; текущее, если переход не нужен
 */
State proccessor_generation_handle_event_voltmeter (Event event);

/** @} */

/**
 * @defgroup STATE_GENERATION_OMMETER Generation_Ommeter
 * @brief Ручной режим: омметр
 * @ingroup STATE_GENERATION
 */

/**
 * @addtogroup STATE_GENERATION_OMMETER
 * @{
 */

/** @brief Статус измерения омметра. */
typedef enum {
    Ommeter_Invalid, /**< Измерение невалидно */
    Ommeter_Valid, /**< Измерение валидно */
    Ommeter_Error /**< Ошибка омметра */
} OmmeterStatus;

/** 
 * @brief Вход в ::Generation для режима омметра
 * @details Окно отсчётов тока, регулятор, порог шунта, INA239, TIM3 и ШИМ
 */
void proccessor_generation_on_enter_ommeter (void);

/** 
 * @brief Выход из ::Generation для режима омметра
 * @details Обесточивает генерацию, INA239 в shutdown, размыкает коммутацию, сбрасывает окно и регулятор
 */
void proccessor_generation_on_exit_ommeter (void);

/** 
 * @brief Рутина состояния ::Generation для режима омметра
 * @details Накапливает отсчёты тока в окне после выхода регулятора на уставку и вычисляет сопротивление (алгоритм описан в docs/markdown/manual_modes.md); 
 *          по результату выставляет статус и поднимает ::OutputData. */
void proccessor_generation_proccess_ommeter (void);

/**
 * @brief Разобрать очередное событие в состоянии ::Generation в режиме омметра
 * @details ::OutputData разрешает отрисовку и останавливает измерение
 *          ::DataOutputed запрещает отрисовку и запускает следующее
 *          ::ReturnToIdle ведёт в ::Idle_Setting
 *          ::AlertActive - в ::HardwareFail.
 * @param event текущее событие для разбора
 * @return State следующее состояние; текущее, если переход не нужен
 */
State proccessor_generation_handle_event_ommeter (Event event);

/**
 * @brief Получить статус последнего измерения омметра.
 * @return OmmeterStatus статус измерения
 */
OmmeterStatus proccessor_ommeter_get_status (void);

/**
 * @brief Результат последнего измерения омметра.
 * @return int32_t сопротивление, Ом
 * @note сопротивление имеет смысл при ::Ommeter_Valid
 */
int32_t proccessor_ommeter_get_resistance_ohm (void);

/** @} */

/**
 * @defgroup STATE_GENERATION_GENERATOR Generation_Generator
 * @brief Ручной режим: генератор
 * @ingroup STATE_GENERATION
 */

/**
 * @addtogroup STATE_GENERATION_GENERATOR 
 * @{
 */

/**
 * @brief Задать уставку ручного генератора с ограничением до 1...::HV_FEEDBACK_MAX_TEST_V.
 * @param volts напряжение, В
 */
void proccessor_set_manual_target_voltage (uint16_t volts);

/**
 * @brief Уставка ручного генератора.
 * @return uint16_t напряжение уставки, В
 */
uint16_t proccessor_get_manual_target_voltage (void);

/** 
 * @brief Вход в состояние ::Generation для режима генератора 
 * @note порог шунта 1 мА, INA239, TIM3 и ШИМ
 */
void proccessor_generation_on_enter_generator (void);

/** 
 * @brief Выход из состояния ::Generation для режима генератора
 * @details Обесточивает генерацию, INA239 в shutdown, размыкает коммутацию. Порог 1 мА остаётся до чтения защёлки ALERT в ::HardwareFail
 */
void proccessor_generation_on_exit_generator (void);

/** 
 * @brief Рутина состояния ::Generation для режима генератора
 * @details Шаг регулятора; при токе не ниже 1 мА или потере кадров останавливает генерацию и поднимает ::ReturnToIdle
 */
void proccessor_generation_proccess_generator (void);

/**
 * @brief Разобрать очередное событие в состоянии ::Generation в режиме генератора
 * @details ::ReturnToIdle ведёт в ::Idle_Setting
 *          ::AlertActive - в ::HardwareFail.
 * @param event текущее событие для разбора
 * @return State следующее состояние; текущее, если переход не нужен
 */
State proccessor_generation_handle_event_generator (Event event);

/** @} */

#endif /* TESTER_MODES */

/** @} */

#endif /* GENERATION_H_ */