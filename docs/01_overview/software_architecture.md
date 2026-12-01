\page soft_arch Программная архитектура

## Назначение документа

Этот раздел описывает **программную архитектуру Тестера УЗИП**: конечный автомат состояний, разделение кода по слоям и механизм взаимодействия главного цикла с прерываниями.

Смежные разделы:
- \ref platform "Аппаратная платформа" — из чего состоит прибор.
- \ref modules "Модули" — детали реализации отдельных модулей.
- \ref algorithms "Процесс измерения" — методика проверки.

## Конечный автомат состояний

Ядро программной логики — **табличный конечный автомат**. Каждое состояние описывается четырьмя обработчиками (функциями) с именами: `on_enter`, `on_exit`, `proccess`, `handle_event`. Главный цикл вызывает `proccess()` для текущего состояния и передаёт ему события через `handle_event()`, если событие произошло. Выглядит это приблизительно так: 

```c
    // Код инициализации МК
    State current_state = Idle_Setting;
    while (true) {

        // атомарный доступ к текущему событию
        Event current_event = proccessor_take_event();

        // если события не было, то current_event = Event_Count
        if (current_event != Event_Count) {

            // новое событие обрабатывает текущее состояние автомата
            State new_state = proccessor[current_state].handle_event(current_event);
            if (new_state != current_state) {

                // выходим из текущего состояния
                proccessor[current_state].on_exit();

                /* внутри этой функции изменяется 
                   внутренняя переменная модуля 
                   proccessor.c, хранящая текущее 
                   состояние устройства */
                proccessor_change_state(new_state);
                current_state = new_state;

                // входим в новое состояние
                proccessor[current_state].on_enter();
            }
        }

        // функция рутины в текущем состоянии
        proccessor[current_state].proccess();

        // остальной код рантайма
    }
    // Сюда МК не дойдёт никогда
```

### Перечень состояний

| ID | Состояние | Назначение |
|---|---|---|
| 1 | `Idle_Setting` | Простой. Сбор настроек теста от пользователя, выбор прибора и последовательности. |
| 2 | `Commutation` | Управление оптореле: выставление линий очередной проверки и замыкание коммутации. |
| 3 | `Generation` | Слежение за напряжением и током. Подъём уставки, определение вердикта по току. |
| 4 | `TestPassed` | Обработка пройденной проверки. Запись результата, переход к следующей или завершению. |
| 5 | `TestFailed` | Обработка проваленной проверки. Аналогично, но с отрицательным вердиктом. |
| 6 | `TestSequenceComplete` | Последовательность проверок завершена. Вывод итога, возврат в `Idle_Setting`. |
| 7 | `HardwareFail` | Аппаратная ошибка (срабатывание ALERT от INA239). Аварийная остановка. |
| 8 | `MultiPoleWaitAlert` | Ожидание подтверждения готовности оператора. Запускается минимальная генерация. |
| 9 | `MultiPoleCountdown` | Обратный отсчёт после подтверждения. Даёт время оператору разомкнуть щупы и поставить их на нужные выводы проверяемого устройства |

### Диаграмма переходов

```mermaid
stateDiagram-v2
    [*] --> Idle_Setting

    Idle_Setting --> Commutation : Enter на экране подтверждения теста
    Commutation --> Generation : Линии выставлены, коммутация замкнута
    Commutation --> MultiPoleWaitAlert : запуск проверки замыкания

    Generation --> TestPassed : Ток в норме
    Generation --> TestFailed : Ток велик
    Generation --> HardwareFail : AlertActive

    TestPassed --> Commutation : Проверки ещё остались
    TestPassed --> TestSequenceComplete : Проверок больше нет

    TestFailed --> Commutation : Проверки ещё остались
    TestFailed --> TestSequenceComplete : Проверок больше нет

    TestSequenceComplete --> Idle_Setting : Enter на экране завершения

    MultiPoleWaitAlert --> MultiPoleCountdown : AlertActive (подтверждение готовности)
    MultiPoleWaitAlert --> HardwareFail : ошибка инициализации INA239 / линии

    MultiPoleCountdown --> Generation : обратный отсчёт завершён
    MultiPoleCountdown --> HardwareFail : AlertActive

    HardwareFail --> Idle_Setting : оператор подтвердил, что увидел ошибку

    note right of Generation
        Из любого состояния по AlertActive
        (аппаратная авария от ALERT INA239,
        приходит из TIM1_BRK_IRQHandler)
        уходим в HardwareFail.
    end note
```

### Ключевые переходы и их логика

**`Idle_Setting → Commutation`.** Пользователь нажимает Enter на экране подтверждения теста. Начинается очередная проверка.

**`Commutation → Generation`.** Коммутатор подтвердил, что принял обе линии. Только после этого разрешена генерация — это мера безопасности, зафиксированная в комментариях в коде к `proccessor.c`.

**`Generation`.** Уставка начинается с минимального напряжения теста из конфига. Регулятор (интегратор) выходит на неё, и только после этого модуль вычислений судит о токе:
- ток мал → уставка +10 % ширины диапазона, остаёмся в `Generation`;
- ток в норме → `TestPassed`;
- ток велик → `TestFailed`.

У каждого шага уставки есть сторожевой таймер: если регулятор не может выйти на уставку, вердикт по току не выносится, и без сторожа напряжение осталось бы на выходе.

**`TestPassed` / `TestFailed` → `Commutation` или `TestSequenceComplete`.** После записи результата автомат проверяет, остались ли ещё проверки в последовательности. Если да — возврат в `Commutation` для следующей; если нет — в `TestSequenceComplete`.

**`MultiPoleWaitAlert`.** На входе запускается минимальная генерация (макрос `CCR_VAL_MULTIPOLE` в коде), чтобы замыкание щупов вызвало ALERT. Ожидание выполняется исключительно через событие `AlertActive` — в `process()` ничего не делается.

**`MultiPoleWaitAlert → MultiPoleCountdown`.** После подтверждения ALERT:
1. Останавливается PWM, CCR сбрасывается в 0.
2. Полностью переинициализируется INA239 (снимается защёлка ALERT).
3. Восстанавливается коммутация текущей штатной последовательности.
4. Запускается обратный отсчёт (`MultiPoleCountdown`), который даёт оператору время на размыкание и установку щупов

**`MultiPoleCountdown → Generation`.** По завершении отсчёта (`CountdownComplete`) автомат переходит к штатной генерации. Повторный `AlertActive` здесь уже считается неожиданным и ведёт в `HardwareFail`.

**`AlertActive` из любого состояния.** Аппаратная авария от ALERT INA239 приходит из `TIM1_BRK_IRQHandler` и принудительно переводит автомат в `HardwareFail`. Это глобальный переход безопасности.

## Основные структуры данных

### Конфигурация и состояние теста

| Структура | Где определена | Назначение |
|---|---|---|
| `TestConfig_TypeDef` | `model.c` (глобальная `test_config`) | Выбранный прибор, группа, режим (`CheckDevice` и др.). |
| `TestConfig_TypeDef test_config_dirty` | `model.c` | Буфер для неподтверждённых оператором изменений конфигурации. |
| `TestRuntime_TypeDef` | `model.c` (глобальная `test_runtime`) | Текущее состояние выполнения: `current_device`, `current_type`, `current_sequence`, `passed_cnt`, `failed_cnt`, `done_mask`. |
| `TestResult_TypeDef *test_results` | `model.c` | Динамический массив результатов проверок (выделяется через `model_alloc_test_results`). |

### Параметры из конфигурации

| Структура | Назначение |
|---|---|
| `Params_Device_TypeDef` | Описание прибора: количество последовательностей каждого типа (`num_seqs_type0/1/2` — TVS, VAR, GDT). |
| `Params_TestSequence_TypeDef` | Описание последовательности: `seq_idx` для доступа к параметрам. |
| `Params_TestParam_TypeDef` | Параметры конкретной проверки (напряжение, ток и т.д.). |

### Автомат

| Структура | Назначение |
|---|---|
| `FiniteStateMachine` | Четыре указателя на обработчики: `on_enter`, `on_exit`, `proccess`, `handle_event`. |
| `State` (enum) | `Idle_Setting`, `Commutation`, `Generation`, `TestPassed`, `TestFailed`, `TestSequenceComplete`, `HardwareFail`, `MultiPoleWaitAlert`, `MultiPoleCountdown`, `State_Count`. |
| `Event` (enum) | `AlertActive`, `CountdownComplete`, `TestDeniedByUser`, `ReturnToIdle` и др. |

### Переменные, общие для прерываний и главного цикла

| Переменная | Тип | Назначение |
|---|---|---|
| `current_event` | `volatile Event` | Событие, которое главный цикл забирает через `proccessor_take_event()`. |
| `have_new_data` | флаг (в `spi2ctrl`) | Устанавливается в `TIM3_IRQHandler`, сигнализирует о новых данных INA239. |
| `typefail` | `volatile TypeFail` | Тип аппаратной ошибки. |

## Разделение кода по слоям

Код организован в четыре слоя, от бизнес-логики к аппаратуре. Такое разделение упрощает тестирование и замену компонентов.

```mermaid
flowchart TB
    subgraph L1["Слой 1: Бизнес-логика (FSM)"]
        direction LR
        PROC["proccessor.c/.h"] ~~~
        STATES["states/*.c"]
    end

    subgraph L2["Слой 2: Сервисы и модули"]
        direction TB
        subgraph L2A["Процессорные сервисы"]
            direction LR
            MODEL["model.c"] ~~~
            RESOLVER["resolver.c"] ~~~
            MULTI["multi_pole_test.c"]
        end
        subgraph L2B["Пользовательский интерфейс"]
            direction LR
            DISPLAY["display.c"] ~~~
            KEYB["keyboard.c"] ~~~
            BUZZ["buzzer.c"] 
        end
        CALC["calc.c"] ~~~
        CONFIG["configurator.c"] ~~~
        COMMUT["commutator.c"]
    end

    subgraph L3["Слой 3: Драйверы и интерфейсы"]
        direction LR
        INA_USER["ina239_user.c"] ~~~
        SPI["spi.c"] ~~~
        DMA["dma.c"] ~~~
        TIM["tim.c"] ~~~
        GPIO["gpio.c"] ~~~
        LCD["lcd/"]
    end

    subgraph L4["Слой 4: Аппаратура"]
        direction LR
        CORE["core/<br/>CMSIS, LL, startup,<br/>stm32f1xx_it.c"]
    end

    L2A ~~~ L2B
    L1 ~~~ L2 ~~~ L3 ~~~ L4
```

### Соответствие модулей слоям

| Слой | Модули | Ответственность |
|---|---|---|
| **1. Бизнес-логика** | `proccessor.c`, `states/*.c` | Конечный автомат, переходы, порядок действий при проверке. |
| **2. Сервисы и модули** | `model.c`, `calc.c`, `resolver.c`, `configurator.c`, `display.c`, `commutator.c`, `keyboard.c`, `buzzer.c`, `multi_pole_test.c` | Бизнес-независимая логика: работа с конфигурацией, вычисления, отображение, коммутация, таймер обратного отсчёта. |
| **3. Драйверы и интерфейсы** | `ina239_user.c`, `spi.c`, `dma.c`, `tim.c`, `gpio.c`, `lcd/` | Логика конкретных физических компонентов: INA239, SPI, DMA, таймеры, GPIO, дисплей. |
| **4. Аппаратура** | `core/` (CMSIS, LL, `startup_stm32f103xb.s`, `stm32f1xx_it.c`) | Регистры, векторы прерываний, инициализация тактирования, низкоуровневый доступ. |

> **Примечание.** Деление в некоторой степени условно: например, `commutator.c` управляет реле через GPIO, но содержит и логику безопасности (запрет коммутации при генерации), поэтому отнесён к слою 2. `lcd/` — драйвер дисплея, но в нём есть и слой отрисовки экранов, что размывает границу с `display.c`.

## Прерывания и взаимодействие с главным циклом

Главный цикл (`main.c`) не работает с аппаратурой напрямую. Все асинхронные события приходят через прерывания и флаги, а главный цикл забирает их через `proccessor_take_event()`.

### Обработчики прерываний

| Обработчик | Источник | Что делает |
|---|---|---|
| `TIM1_BRK_IRQHandler` | Аппаратная авария (ALERT INA239) | Запрещает собственное прерывание, принудительно размыкает коммутацию (`commutator_forcedeny_commutation`), вызывает `proccessor_force_raise_event(AlertActive)`. |
| `TIM3_IRQHandler` | Переполнение TIM3 (каждые 100 мкс) | Сбрасывает флаг, проверяет занятость SPI. Если шина свободна — инициирует SPI DMA для чтения INA239, устанавливает флаг `have_new_data`. |
| `DMA1_Channel4_IRQHandler` | Завершение приёма SPI (RX) | Сбрасывает флаг, вызывает `spi2ctrl.complete()`. |
| `DMA1_Channel5_IRQHandler` | Завершение передачи SPI (TX) | Аналогично. |
| `TIM4_IRQHandler` | Переполнение TIM4 | Сбрасывает флаг, вызывает `keyboard_routine()` (сканирование кнопок). |

### Как главный цикл получает данные

**События.** `proccessor_force_raise_event()` и `proccessor_raise_event()` записывают событие в `volatile Event current_event`. Главный цикл вызывает `proccessor_take_event()`, который атомарно забирает событие и сбрасывает `current_event` в `Event_Count`. Это классическая модель «прерывание выставляет флаг — главный цикл обрабатывает».

**Данные INA239.** `TIM3_IRQHandler` инициирует DMA-транзакцию, результат которой складывается в буфер `answer_vbus_and_current`. Флаг `have_new_data` сигнализирует, что буфер обновлён. Модули `calc` и `model` читают этот буфер в основном цикле (через `spi2ctrl`), а не в прерывании. Это снижает время нахождения в прерывании и упрощает отладку.

**Клавиатура.** `TIM4_IRQHandler` вызывает `keyboard_routine()`, который обновляет состояние кнопок. Главный цикл забирает нажатия через очередь событий `input_events` (см. \ref modules "Модули").

### Схема потока данных

```mermaid
sequenceDiagram
    participant HW as Аппаратура
    participant ISR as Прерывания
    participant Main as Главный цикл (FSM)
    participant Model as model / calc

    HW->>ISR: TIM3 (каждые 100 мкс)
    ISR->>HW: SPI DMA запрос к INA239
    HW-->>ISR: DMA1 завершён
    ISR->>Model: have_new_data = true
    ISR->>Main: current_event = ...
    Main->>Model: proccessor_take_event()
    Main->>Model: proccess() читает answer_vbus_and_current
    Model->>Main: вердикт (TestPassed / TestFailed)
```

## Что дальше

- \ref modules "Модули" — детали реализации `model`, `calc`, `ina239`, `lcd` и других.
- \ref algorithms "Процесс измерения" — методика и критерии годности.
- \ref platform "Аппаратная платформа" — из чего состоит прибор.