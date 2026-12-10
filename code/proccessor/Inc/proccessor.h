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
    Idle_Setting, 
    Commutation, 
    MultiPoleWaitAlert,
    MultiPoleCountdown,
    Generation, 
    TestPassed, 
    TestFailed, 
    TestSequenceComplete,
    HardwareFail,
    State_Count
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
    EnterAccepted, 
    TestConfirmedByUser,
    CommutationComplete, 
    DeviceVoltageUnderVoltage,
    DeviceVoltageOverVoltage,
    DeviceCurrentWithinTheRange, 
    DeviceCurrentUnderCurrent,
    DeviceCurrentOverCurrent,
    DeviceSetpointExhausted,
    DeviceVoltageSettleTimeout,
    TestResultRecorded,
    TestSequenceFinished,
    ReturnToIdle,
    TestDeniedByUser,
    OutputData,
    DataOutputed,
    AlertActive,
    CountdownComplete,
    Event_Count
} Event;

/**
 * @brief Причины аппаратной аварии (битовая маска).
 * @ingroup FAULT_HANDLING
 */
typedef enum {
    NoFail,
    UnderCurrent = (1UL << 0), 
    UnderVoltage = (1UL << 1), 
    OverCurrent = (1UL << 2), 
    OverVoltage = (1UL << 3), 
    MathOverflow = (1UL << 4),
    MemoryError = (1UL << 5),
    TypeFail_Count = 7
} TypeFail;

/** @brief Обработчики одного состояния автомата. */
typedef struct {
    void (*on_enter) (void);  /**< Вызывается при входе в состояние */
    void (*on_exit) (void);  /**< Вызывается при выходе из состояния */
    void (*proccess) (void);  /**< Вызывается на каждом проходе главного цикла */
    State (*handle_event) (Event);  /**< Разбирает событие, возвращает следующее состояние */
} FiniteStateMachine;

/** @brief Таблица состояний автомата, индекс - ::State. */
extern FiniteStateMachine proccessor[State_Count];
/** @brief Событие, ожидающее разбора; ::Event_Count - события нет. */
extern volatile Event current_event;
/**
 * @brief Причины аппаратной аварии (маска ::TypeFail).
 * @ingroup FAULT_HANDLING
 */
extern volatile TypeFail typefail;
// extern uint8_t generation_step;



/** @brief Сбросить сторону вычислений и перевести автомат в Idle_Setting. */
void proccessor_init_state (void);
/** @brief Текущее состояние автомата. */
State proccessor_get_state (void);
/** @brief Записать новое состояние (on_exit/on_enter вызывает main). */
void proccessor_change_state (State);
/**
 * @brief Номер вывода конфигурации (с нуля) в линию коммутатора.
 * @param pin вывод 0...8
 * @return ::ActiveLine_1...::ActiveLine_9 или ::ActiveLine_None, если вывод вне диапазона
 */
Commutator_ActiveLine proccessor_line_from_pin (uint8_t pin);
/**
 * @brief Остались ли невыполненные проверки у выбранного прибора.
 * @return true, если остались
 */
bool proccessor_more_tests_left (void);
/**
 * @brief Подготовить коммутацию под очередную проверку. Если проверку выполнить нельзя (нет данных, неверное окно напряжений, вывод вне диапазона, одинаковые линии), напряжение не подаётся.
 * @return true, если коммутатор принял обе линии
 */
bool proccessor_setup_lines (void);
// bool proccessor_apply_setpoint (void);
/** @brief После записи результата поднять ::TestResultRecorded или, если проверок больше нет, ::TestSequenceFinished. */
void proccessor_raise_after_result (void);
/** @brief Обесточить генерацию: остановить ШИМ, обнулить скважность, дождаться разряда конденсатора, остановить TIM3. Содержит ожидание (до 1 с), из прерывания не вызывать. */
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
 * @return true, если событие принято.
 *
 * @details Проверка и запись неделимы относительно прерываний. Иначе
 *          TIM1_BRK_IRQHandler, поднимающий AlertActive, мог вклиниться между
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
 * @return Event_Count, если разбирать нечего.
 *
 * @details Главный цикл обязан пользоваться именно этим, а не читать
 *          current_event и гасить его после разбора. on_exit и on_enter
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