\mainpage Тестер УЗИП  
 
Прошивка настольного тестера устройств защиты от импульсных перенапряжений (УЗИП) на микроконтроллере **STM32F103C8T6**. Тестер подаёт на испытуемый прибор регулируемое высокое напряжение (до 550 В), измеряет напряжение и ток через прецизионный монитор **INA239** и выносит вердикт «исправно / неисправно» по каждой проверке. Результаты отображаются на графическом дисплее **MT-12864B** (контроллер NT75451).

1. \subpage overview  
2. \subpage architecture 
3. \subpage modules  
4. \subpage algorithms 
5. \subpage hardware 
6. \subpage config  
7. \subpage development  
8. \subpage reference  

## Структура проекта

Исходники разложены по модулям `code/<модуль>/{Inc,Src}`:

| Модуль | Файлы | Назначение |
|--------|-------|------------|
| `core` | `main.c`, `gpio.c`, `spi.c`, `dma.c`, `tim.c`, `delay.c`, `flash.c`, `stm32f1xx_it.c`, `critical_section.c` | инициализация, периферия, прерывания |
| `proccessor` | `proccessor.c`, `resolver.c`, `model.c`, `states/*.c` | конечный автомат проверки и модель данных |
| `calc` | `calc.c`, `hv_feedback.h` | регулятор напряжения, классификация измерений |
| `ina239` | `ina239.c`, `ina239_user.c` | драйвер INA239 и обмен кадрами по DMA |
| `commutator` | `commutator.c`, `mux.c`, `relay.c` | коммутация линий |
| `lcd` | `lcd.c`, `framebuffer.c`, `display.c`, `screens.c`, `cursor.c`, `fonts.c`, `screens/*.c` | драйвер NT75451, построчная отрисовка, экраны |
| `keyboard` | `keyboard.c`, `input_events.c` | опрос кнопок, события ввода |
| `buzzer` | `buzzer.c` | звуковой сигнал |
| `configurator` | `configurator.c`, `params.h` | проверка блока конфигурации во Flash |
| `utils` | `utils.c`, `strbuf.c`, `window.c` | вспомогательные функции |

Прочее:

- `config/new_config.json` — каталог приборов и параметров тестов;
- `tools/minify_json.py` — генератор C-структур конфигурации;
- `STM32F103XB_FLASH.ld` — скрипт линковщика (регион `.config` под конфигурацию);
- `firmware_stm32f103c8t6.ps1`, `erase_stm32f103c8t6.ps1`, `my_f103.cfg` — прошивка/стирание через OpenOCD + ST-Link;
- `CMakeLists.txt`, `CMakePresets.json` — сборка.