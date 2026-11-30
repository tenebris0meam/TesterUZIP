\page quick_start Быстрый старт

Этот раздел поможет собрать прошивку, прошить плату и выполнить первый запуск тестера УЗИП с нуля. Ориентирован на разработчика, который впервые работает с проектом.

## 1. Требования

Перед началом убедитесь, что установлены:

| Инструмент | Назначение | Проверка |
|---|---|---|
| ARM GNU Toolchain | Компиляция прошивки | `arm-none-eabi-gcc --version` |
| CMake ≥ 3.20 | Система сборки | `cmake --version` |
| Git | Клонирование репозитория | `git --version` |
| OpenOCD | Прошивка и отладка | `openocd --version` |
| Doxygen | Сборка документации | `doxygen --version` |

> **Примечание:** Настройка окружения подробно не рассматривается — предполагается, что инструменты уже в `PATH`.

## 2. Клонирование репозитория

```powershell
git clone http://gitlab.tah.local/firmware/stm/tester-uzip.git
cd .\tester-uzip
```

## 3. Сборка прошивки

Проект использует CMake-пресеты. Посмотреть доступные конфигурации можно командой:

```powershell
cmake --list-presets
```

Выберите нужный пресет (например, `debug` из `CMakePresets.json`) и соберите:

```powershell
cmake --preset debug
cmake --build .\build
```

В результате в директории `build` появятся артефакты: `.elf`, `.hex`, `.bin`.

**Проверка успешной сборки:** команда должна завершиться без ошибок, а в конце вывода — сообщение о размере прошивки (text/data/bss). Если оно появилось — прошивка собралась корректно.

## 4. Прошивка платы

Подключите ST-Link к разъёму SWD платы (STM32F103C8T6), затем выполните прошивку одним из способов.

> Параметры подключения SWD (пины, скорость) описаны в разделе \ref hardware "Аппаратная часть".

**Вариант A — вручную через OpenOCD:**
```powershell
openocd -f interface/stlink.cfg -f target/stm32f1x.cfg \
        -c "program build/tester-uzip.elf verify reset exit"
```

**Вариант Б - с помощью VSCode:**

Создайте директорию `.vscode` (если ещё не создана). 

```powershell
mkdir .\.vscode
```

В этой директории создайте файл `tasks.json`. 

```powershell
New-Item -Path ".\.vscode\tasks.json" -ItemType File
```

В файл `tasks.json` скопируйте данный блок. 

```json
{
    "version": "2.0.0", 
    "tasks": [
        {
            "label": "build", 
            "type": "shell", 
            "command": "cmake",
            "args": [
                "--build",
                "build"
            ], 
            "group": {
                "kind": "build",
                "isDefault": true
            },
            "problemMatcher": [
                "$gcc"
            ]
        },
        {
            "label": "run", 
            "command": "arm-none-eabi-gdb", 
            "args": [
                "--batch",
                "-x", 
                "${workspaceFolder}/tools/commands.gdb", 
                "${workspaceFolder}/build/tester-uzip.elf"
            ], 
            "problemMatcher": "$gcc"
        },
        {
            "label": "erase",
            "command": "arm-none-eabi-gdb",
            "args": [
                "--batch",
                "--eval-command=target extended-remote localhost:3333",
                "--eval-command=monitor stm32f1x mass_erase 0",
                "--eval-command=detach",
                "--eval-command=quit"
            ],
            "problemMatcher": "$gcc"
        }
    ]
}
```

Откройте ещё один терминал в VSCode. Из него вызовите OpenOCD с кастомным файлом конфигурации. 

```powershell
openocd -f .\tools\my_f103.cfg
```

Затем прошейте устройство с помощью task в VSCode. Для этого необходимо нажать следующую комбинацию горячих клавиш: **ALT**, **T**, **R** (нажать по очереди), либо с помощью вкладок в левой части программы: **Terminal**->**Run Task**. Откроется список доступных task. Выберете run.


## 5. Быстрая проверка функциональности

Минимальный сценарий для проверки, что всё работает:

1. Тест исправного УЗЛ-ЕП/ПЗЛ-ЕП/БЗЛ-ЕП;
2. Тест исправного УЗП-220;
3. Тест исправного УЗЛ-Т2-150;
4. На экране результатов убедиться, что все проверки действительно выполнены успешно и устройство исправно.

## 6. Сборка документации

```powershell
cmake --build build --target docs
```

Готовая HTML-документация появится в `build/doxygen/html`. Откройте `index.html` в браузере.

## 7. Решение проблем

| Симптом | Вероятная причина | Что делать |
|---|---|---|
| `arm-none-eabi-gcc: command not found` | Тулчейн не в `PATH` | Добавьте `bin/` тулчейна в `PATH`, перезапустите терминал |
| CMake не находит пресет | Неверное имя или устаревший `CMakePresets.json` | `cmake --list-presets`, проверьте имя |
| ST-Link не определяется | Драйвер/кабель/питание | Проверьте USB-кабель, установите драйвер ST-Link, попробуйте другой порт |
| Doxygen падает с предупреждениями | Битая ссылка `\ref`/`\subpage` | Смотрите лог, исправьте идентификатор страницы |

## 8. Что дальше

- \ref architecture "Архитектура проекта" — как устроена прошивка
- \ref modules "Модули" — описание ключевых модулей (`calc`, `ina239`, `proccessor` и др.)
- \ref hardware "Аппаратная часть" — схема, пины, периферия
- \ref reference "Справочник" — API и конфигурация