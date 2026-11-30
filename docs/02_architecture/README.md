\page architecture Архитектура

## Содержание

1. \subpage startup  
2. \subpage main_loop  
3. \subpage interrupts  
4. \subpage fsm  
5. \subpage events_arch  
6. \subpage module_deps  

## Архитектура прошивки

Прошивка — главный цикл (`main.c`) плюс три прерывания, обслуживающие измерения. Операционной системы нет.

```
main loop
 ├─ proccessor_take_event() → proccessor[state].handle_event()  → смена состояния (on_exit/on_enter)
 ├─ proccessor[state].proccess()
 ├─ buzzer_routine()
 └─ display_routine()   (если отрисовка разрешена)
```

### Приоритеты прерываний

| Прерывание | Приоритет | Роль |
|------------|-----------|------|
| `TIM1_BRK` | 0 (высший) | аппаратная авария по ALERT INA239: отключает ШИМ и коммутацию |
| `DMA1_Channel4/5` | 1 | завершение обмена SPI2 (RX/TX) |
| `TIM3` | 2 | периодический запрос измерений у INA239 (10 кГц при 50 мкс на канал) |
| `TIM4` | 15 | опрос клавиатуры каждые 10 мс |

### Конечный автомат проверки (`proccessor.c`)

```
Idle_Setting ──Enter──► Commutation ──► Generation ──► TestPassed / TestFailed
     ▲                      ▲                                  │
     │                      └──── есть ещё проверки ───────────┤
     │                                                         ▼
     └──────────────── TestSequenceComplete ◄── проверок больше нет
              (из любого состояния по AlertActive ──► HardwareFail)
```

| Состояние | Что делает |
|-----------|------------|
| `Idle_Setting` | ожидание команды оператора; восстанавливает штатные пороги INA239 |
| `Commutation` | выставляет линии очередной последовательности, замыкает коммутацию |
| `Generation` | регулятор выводит напряжение на уставку, модуль `calc` классифицирует результат |
| `TestPassed` / `TestFailed` | фиксируют результат в модели и поднимают событие перехода |
| `TestSequenceComplete` | сигнал оператору, экран итогов |
| `HardwareFail` | обесточивание, чтение причины из `DIAG_ALRT`, экран ошибки |

Обработчики состояний `Generation` и `HardwareFail` подменяются через `resolver.c` в зависимости от типа компонента (TVS/варистор или GDT).

События (`Event`) поднимаются потокобезопасно (`proccessor_raise_event`, `proccessor_force_raise_event`); аварийное событие `AlertActive` вытесняет любое другое.