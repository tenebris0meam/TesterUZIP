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
 * @addtogroup STATE_GENERATION
 * @{
 */
extern int32_t voltage_max_uV;  ///< Максимум напряжения текущего пуска разрядника, мкВ.
extern int32_t voltage_max_buf[MAX_TESTS_FOR_ONE_GDT];  ///< Максимумы напряжения по пускам разрядника, мкВ.
extern volatile uint8_t test_id;  ///< Номер текущего пуска разрядника.

/** @brief Подготовка генерации для проверки: регулятор, режим calc (для разрядника - порог шунта 2 мА), окно напряжений, развёртка, INA239, TIM3 и ШИМ. При любой ошибке обесточивает генерацию и поднимает ::ReturnToIdle. */
void proccessor_generation_on_enter_checkdevice (void);
/** @brief Выход из Generation: запоминает результат, обесточивает генерацию, переводит INA239 в shutdown, размыкает коммутацию и сбрасывает регулятор. */
void proccessor_generation_on_exit_checkdevice_default (void);
/** @brief Обработка кадра INA239: шаг регулятора, обновление CCR1 по скважности (не выше ::CALC_DUTY_MAX_PPM) и вердикт calc_control(). Если кадры перестали приходить, обесточивает генерацию и поднимает ::ReturnToIdle. */
void proccessor_generation_proccess_checkdevice_default (void);
/**
 * @brief ::DeviceCurrentWithinTheRange ведёт в TestPassed; перенапряжение, перегрузка, исчерпание уставок и таймаут - в TestFailed; недотяг - остаёмся в Generation; ::AlertActive - в HardwareFail; ::TestDeniedByUser - в Idle_Setting; ::ReturnToIdle - в TestSequenceComplete.
 * @return следующее состояние; текущее, если переход не нужен
 */
State proccessor_generation_handle_event_checkdevice_default (Event);

/** @brief Как для обычной проверки, но дополнительно запоминает максимальное напряжение пуска (::voltage_max_uV). */
void proccessor_generation_proccess_checkdevice_for_GDT (void);
/**
 * @brief Недотяг оставляет в Generation. По таймауту, превышению или исчерпанию уставок сохраняет максимум пуска в ::voltage_max_buf и ведёт на следующий пуск (Commutation); после ::MAX_TESTS_FOR_ONE_GDT пусков записывает среднее и ведёт в TestFailed (срабатывание разрядника фиксируется в HardwareFail по ALERT). ::AlertActive - в HardwareFail, ::TestDeniedByUser - в Idle_Setting, ::ReturnToIdle - в TestSequenceComplete.
 * @return следующее состояние; текущее, если переход не нужен
 */
State proccessor_generation_handle_event_checkdevice_for_GDT (Event);
/** @brief Выход из Generation для разрядника: обесточивает генерацию, переводит INA239 в shutdown, размыкает коммутацию, сбрасывает регулятор. */
void proccessor_generation_on_exit_checkdevice_for_GDT (void);

/** @brief Статус измерения омметра. */
typedef enum {
    Ommeter_Invalid,
    Ommeter_Valid,
    Ommeter_Error
} OmmeterStatus;

/** @brief Запуск вольтметра (TESTER_MODES): ШИМ не включается, INA239 переводится в непрерывный режим, запускается TIM3. */
void proccessor_generation_on_enter_voltmeter (void);
/** @brief Остановка вольтметра: обесточивает генерацию, INA239 в shutdown, размыкает коммутацию. */
void proccessor_generation_on_exit_voltmeter (void);
/** @brief Ждёт кадр INA239, обновляет метрики и поднимает ::OutputData; при потере кадров поднимает ::ReturnToIdle. */
void proccessor_generation_proccess_voltmeter (void);
/**
 * @brief ::OutputData разрешает отрисовку и останавливает измерение, ::DataOutputed запрещает отрисовку и запускает следующее; ::ReturnToIdle ведёт в Idle_Setting, ::AlertActive - в HardwareFail.
 * @return следующее состояние; текущее, если переход не нужен
 */
State proccessor_generation_handle_event_voltmeter (Event);

/** @brief Запуск омметра (TESTER_MODES): окно отсчётов тока, регулятор, порог шунта, INA239, TIM3 и ШИМ. */
void proccessor_generation_on_enter_ommeter (void);
/** @brief Остановка омметра: обесточивает генерацию, INA239 в shutdown, размыкает коммутацию, сбрасывает окно и регулятор. */
void proccessor_generation_on_exit_ommeter (void);
/** @brief Накапливает отсчёты тока в окне после выхода регулятора на уставку и вычисляет сопротивление (алгоритм описан в docs/markdown/manual_modes.md); по результату выставляет статус и поднимает ::OutputData. */
void proccessor_generation_proccess_ommeter (void);
/**
 * @brief Как в вольтметре: ::OutputData, ::DataOutputed, ::ReturnToIdle и ::AlertActive.
 * @return следующее состояние; текущее, если переход не нужен
 */
State proccessor_generation_handle_event_ommeter (Event);
/**
 * @brief Статус последнего измерения омметра.
 * @return ::Ommeter_Valid, ::Ommeter_Invalid или ::Ommeter_Error
 */
OmmeterStatus proccessor_ommeter_get_status (void);
/**
 * @brief Результат последнего измерения омметра.
 * @return сопротивление, Ом; имеет смысл при ::Ommeter_Valid
 */
int32_t proccessor_ommeter_get_resistance_ohm (void);

/**
 * @brief Задать уставку ручного генератора с ограничением до 1...::HV_FEEDBACK_MAX_TEST_V.
 * @param volts напряжение, В
 */
void proccessor_set_manual_target_voltage (uint16_t volts);
/**
 * @brief Уставка ручного генератора.
 * @return напряжение, В
 */
uint16_t proccessor_get_manual_target_voltage (void);
/** @brief Запуск ручного генератора (TESTER_MODES): порог шунта 1 мА, INA239, TIM3 и ШИМ. */
void proccessor_generation_on_enter_generator (void);
/** @brief Остановка генератора: обесточивает генерацию, INA239 в shutdown, размыкает коммутацию. Порог 1 мА остаётся до чтения защёлки ALERT в HardwareFail. */
void proccessor_generation_on_exit_generator (void);
/** @brief Шаг регулятора; при токе не ниже 1 мА или потере кадров останавливает генерацию и поднимает ::ReturnToIdle. */
void proccessor_generation_proccess_generator (void);
/**
 * @brief ::ReturnToIdle ведёт в Idle_Setting, ::AlertActive - в HardwareFail.
 * @return следующее состояние; текущее, если переход не нужен
 */
State proccessor_generation_handle_event_generator (Event);

/** @} */
#endif /* GENERATION_H_ */