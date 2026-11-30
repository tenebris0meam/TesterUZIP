\page soft_arch Программная архитектура

## Архитектура

Операционной системы нет: главный цикл (main.c) плюс прерывания.

```c
while (true) {
    Event event = proccessor_take_event();
    if (event != Event_Count) { 
        ...handle_event(), on_exit(), on_enter()... 
    }
    proccessor[state].proccess();
    buzzer_routine();
    display_routine();
}
```

| Прерывание           | Приоритет | Роль                                                  |
|----------------------|:---------:|-------------------------------------------------------|
| `TIM1_BRK`           | 0         | аппаратная авария по ALERT INA239: гасит ШИМ и реле   |
| `DMA1_Channel4/5`    | 1         | завершение обмена SPI2                                |
| `TIM3`               | 2         | периодический запрос измерений у INA239               |
| `TIM4`               | 15        | опрос клавиатуры каждые 10 мс                         |