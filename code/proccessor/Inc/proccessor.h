/**
 * @file proccessor.h
 * @brief Модуль процессора
 */
#ifndef PROCCESSOR_H_
#define PROCCESSOR_H_

#include "commutator.h"
#include "critical_section.h"

#include <stdbool.h>

/**
 * @defgroup PROCCESSOR Автомат проверки
 * @brief Конечный автомат проверки прибора и модель данных.
 * @see @ref proccessor
 */

/**
 * @defgroup PROC_FSM Автомат: состояния и события
 * @brief Таблица состояний, события, очередь событий и общие шаги проверки.
 * @ingroup PROCCESSOR
 */

/**
 * @defgroup PROC_STATES Состояния автомата
 * @brief Обработчики состояний on_enter, on_exit, proccess и handle_event.
 * @ingroup PROCCESSOR
 */

/**
 * @addtogroup PROC_FSM
 * @{
 */

/** @brief Сколько шагов укладывается в диапазон MiV..MaV. */
#define GENERATION_MAX_STEPS (10U)

/** @brief Состояния автомата проверки. */
typedef enum {
    Idle_Setting, /**< Состояние простоя/настройки оператором */
    Commutation, /**< Состояние коммутации */
    MultiPoleWaitAlert, /**< Состояние ожидания замыкания щупов */
    MultiPoleCountdown, /**< Состояние обратного отсчёта перед генерацией */
    Generation, /**< Состояние генерации */
    TestPassed, /**< Состояние обработки пройденной проверки */
    TestFailed, /**< Состояние обработки проваленной проверки */
    TestSequenceComplete, /**< Состояние обработки завершения тестовой последовательности */
    HardwareFail, /**< Состояние аппаратной ошибки */
    State_Count /**< Служебное значение: количество состояний */
} State;

/**
 * @brief События, по которым автомат меняет состояние.
 * @details Кто поднимает:
 *          EnterAccepted               - экраны (screens.c) по нажатию Enter;
 *          CommutationComplete         - сам процессор после коммутации;
 *          DeviceCurrent*              - модуль вычислений (calc.c), и только
 *                                        после выхода регулятора на уставку;
 *          TestResultRecorded,
 *          TestSequenceFinished,
 *          ReturnToIdle                - сам процессор;
 *          AlertActive                 - обработчик TIM1_BRK по аппаратной
 *                                        аварии от ALERT INA239.
 */
typedef enum {
    EnterAccepted, /**< Событие нажатия на "Ввод" */
    TestConfirmedByUser, /**< Событие подтверждения теста оператором */
    CommutationComplete, /**< Событие завершения коммутации */
    DeviceVoltageUnderVoltage, /**< Событие арбитра метрик: низкое напряжение  */
    DeviceVoltageOverVoltage, /**< Событие арбитра метрик: высокое напряжение */
    DeviceCurrentWithinTheRange, /**< Событие арбитра метрик: ток находится в диапазоне */
    DeviceCurrentUnderCurrent, /**< Событие арбитра метрик: низкий ток */
    DeviceCurrentOverCurrent, /**< Событие арбитра метрик: большой ток */
    DeviceSetpointExhausted, /**< Событие интегратора: исчерпаны шаги сканирования диапазона */
    DeviceVoltageSettleTimeout, /**< Событие интегратора: уставка не была достигнута за установленное время */
    TestResultRecorded, /**< Событие завершения записи результатов очередного теста */
    TestSequenceFinished, /**< Событие завершения выполнения тестовой последовательности */
    ReturnToIdle, /**< Событие возврата в состояние ::Idle_Setting */
    TestDeniedByUser, /**< Событие отмены теста оператором */
    OutputData, /**< Событие начала обновления экрана */
    DataOutputed, /**< Событие завершения обновления экрана */
    AlertActive, /**< Событие активного ALERT */
    CountdownComplete, /**< Событие завершения обратного отсчёта перед генерацией */
    Event_Count /**< Служебное значение: количество событий. Обозначает отсутствие события */
} Event;

/**
 * @brief Причины аппаратной аварии (битовая маска).
 * @ingroup FAULT_HANDLING
 */
typedef enum {
    NoFail, /**< Аппаратной аварии не было */
    UnderCurrent = (1UL << 0), /**< Ток меньше минимального порога  */
    UnderVoltage = (1UL << 1), /**< Напряжение меньше минимального порога */
    OverCurrent = (1UL << 2), /**< Ток больше максимального порога */
    OverVoltage = (1UL << 3), /**< Напряжение больше максимального порога */
    MathOverflow = (1UL << 4), /**< Математическая ошибка: переполнение внутреннего регистра */
    MemoryError = (1UL << 5), /**< Ошибка памяти */
    TypeFail_Count = 7 /**< Служебное значение: количество причин аппаратной аварии */
} TypeFail;

/** @brief Обработчики одного состояния автомата. */
typedef struct {
    void (*on_enter) (void);  /**< Вызывается при входе в состояние */
    void (*on_exit) (void);  /**< Вызывается при выходе из состояния */
    void (*proccess) (void);  /**< Вызывается на каждом проходе главного цикла */
    State (*handle_event) (Event);  /**< Разбирает событие, возвращает следующее состояние */
} FiniteStateMachine;

/** @brief Таблица состояний автомата, индекс - @ref State */
extern FiniteStateMachine proccessor[State_Count];

/** @brief Событие, ожидающее разбора; ::Event_Count - события нет. */
extern volatile Event current_event;

/**
 * @brief Причины аппаратной аварии (маска @ref TypeFail).
 * @ingroup FAULT_HANDLING
 */
extern volatile TypeFail typefail;

/** @brief Сбросить сторону вычислений и перевести автомат в ::Idle_Setting. */
void proccessor_init_state (void);

/** 
 * @brief Получить текущее состояние автомата
 * @return State текущее состояние
 */
State proccessor_get_state (void);

/** 
 * @brief Записать новое состояние
 * @details Функция фиксирует уже изменённое состояние во внутренней переменной ::current_state
 * @param new_state Новое состояние
 * @note До вызова этой функции должна вызываться FiniteStateMachine::on_exit старого состояния, 
 *       а после вызова этой функции должна вызываться FiniteStateMachine::on_enter нового состояния
 */
void proccessor_change_state (State new_state);

/**
 * @brief Номер вывода конфигурации (с нуля) в линию коммутатора.
 * @param pin номер вывода в конфигурации 
 * @return Commutator_ActiveLine линия коммутатора
 * @retval ::ActiveLine_None если вывод вне диапазона
 */
Commutator_ActiveLine proccessor_line_from_pin (uint8_t pin);

/**
 * @brief Остались ли невыполненные проверки у выбранного прибора.
 * @retval false если проверок не осталось
 * @retval true если остались
 */
bool proccessor_more_tests_left (void);

/**
 * @brief Подготовить коммутацию под очередную проверку
 * @note Если проверку выполнить нельзя (нет данных, неверное окно напряжений, вывод вне диапазона, одинаковые линии), напряжение не подаётся
 * @return true, если коммутатор принял обе линии
 */
bool proccessor_setup_lines (void);

/** @brief После записи результата поднять ::TestResultRecorded или, если проверок больше нет, ::TestSequenceFinished. */
void proccessor_raise_after_result (void);

/** 
 * @brief Обесточить генерацию
 * @details Остановить ШИМ, обнулить скважность, дождаться разряда конденсатора, остановить TIM3. 
 * @warning Содержит ожидание (до 1 с), из прерывания не вызывать
 */
void proccessor_shutdown_generation (void);

/**
 * @brief Остановить ШИМ и обнулить скважность без ожидания разряда (для аварийного пути).
 * @ingroup FAULT_HANDLING
 */
void proccessor_force_shutdown_generation (void);

/** @brief Ждать (до 1 с), пока напряжение на входе INA239 не упадёт ниже 0.5 В, а ток - ниже 20 мкА. */
void proccessor_wait_cap_discharge (void);

/**
 * @brief Поднять событие, если ни одно ещё не ждёт разбора.
 * @param event событие для регистрации
 * @retval true если событие принято
 * @retval false если событие отклонено
 *
 * @details Проверка и запись неделимы относительно прерываний. Иначе
 *          TIM1_BRK_IRQHandler(), поднимающий ::AlertActive, мог вклиниться между
 *          ними, и главный цикл затёр бы аварию своим событием. Это защитный
 *          контур установки с высоким напряжением, терять его сообщения
 *          нельзя. Запрет прерываний здесь - это порядка десятка тактов.
 */
static inline bool proccessor_raise_event (Event event) {
    enter_critsec();
    if (current_event == Event_Count) {
        current_event = event;
        exit_critsec();
        return true;
    } else {
        exit_critsec();
        return false;
    }
}

/**
 * @brief Поднять событие, вытеснив то, что ждало разбора. Для аварии.
 * @param event вытесняющее событие ::AlertActive
 * @ingroup FAULT_HANDLING
 */
static inline void proccessor_force_raise_event (Event event) {
    enter_critsec();
    current_event = event;
    exit_critsec();
    return;
}

/** @brief Запрос выхода из ручного режима, не вытесняя аппаратную аварию. */
static inline void proccessor_request_mode_exit (void) {
    enter_critsec();
    if (current_event != AlertActive) {
        current_event = ReturnToIdle;
    }
    exit_critsec();
    return;
}

/**
 * @brief Забрать событие на разбор, освободив место для следующего.
 * @return Event забранное для разбора событие
 * @retval ::Event_Count, если разбирать нечего.
 *
 * @details Главный цикл обязан пользоваться именно этим, а не читать
 *          current_event и гасить его после разбора. 
 *          FiniteStateMachine::on_exit и FiniteStateMachine::on_enter
 *          идут миллисекунды (реле), и авария, поднятая за это время,
 *          при отложенном гашении была бы стёрта не глядя.
 */
static inline Event proccessor_take_event (void) {
    enter_critsec();
    Event event = current_event;
    current_event = Event_Count;
    exit_critsec();
    return event;
}

/** @} */

#endif /* PROCCESSOR_H_ */