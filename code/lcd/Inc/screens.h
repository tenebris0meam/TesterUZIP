/**
 * @file screens.h
 * @brief Экраны дисплея
 */

#ifndef SCREEN_H_
#define SCREEN_H_

#include "input_events.h"
#include "strbuf.h"
#include "params.h"
#include "model.h"

#include <stdbool.h>
#include <stdint.h>

/**
 * @defgroup LCD_SCREENS Экраны
 * @brief Каркас экранов и вспомогательные функции отрисовки.
 * @ingroup LCD
 */

/**
 * @defgroup SCREENS_SYSTEM Системные экраны
 * @brief Приветствие, главный экран и аппаратная ошибка.
 * @ingroup LCD_SCREENS
 */

/**
 * @defgroup SCREENS_SELECTION Экраны выбора
 * @brief Выбор серии, группы, прибора и режима.
 * @ingroup LCD_SCREENS
 */

/**
 * @defgroup SCREENS_TEST Экраны проверки
 * @brief Подтверждение, ход проверки, итоги и данные проверки.
 * @ingroup LCD_SCREENS
 */

/**
 * @defgroup SCREENS_MANUAL Экраны ручных режимов
 * @brief Настройка и работа генератора.
 * @ingroup LCD_SCREENS
 */

/**
 * @addtogroup LCD_SCREENS
 * @{
 */

/** @brief Идентификатор экрана. */
typedef enum {
    ScreenHello, /**< Экран приветствия */
    ScreenMain, /**< Главный экран */
    ScreenTestConfirm, /**< Экран подтверждения теста */
    ScreenTestRunning, /**< Экран запущенного теста */
    ScreenMultiPoleWait, /**< Экран ожидания замыкания щупов */
    ScreenMultiPoleCountdown, /**< Экран обратного отсчёта перед запуском теста */
    ScreenTestDenied, /**< Экран отмены теста */
    ScreenTestResult, /**< Экран результатов теста */
    ScreenTestData, /**< Экран данных конкретного теста */
    ScreenCheckdeviceSeries, /**< Экран выбора серии */
    ScreenCheckdeviceGroups, /**< Экран выбора группы */
    ScreenCheckdeviceDevices, /**< Экран выбора устройства */
    ScreenHardwareFail, /**< Экран аппаратной ошибки */
    ScreenModes, /**< Экран выбора режима */
    ScreenGeneratorSettings, /**< Экран настроек генератора */
    ScreenGeneratorGeneration, /**< Экран запущенного генератора */
    ScreenCount /**< Служебное значение: количество экранов */
} ScreenID;

/** @brief Обработчики одного экрана. */
typedef struct {
    void (*on_enter) (void);  /**< Вызывается при переходе на экран */
    void (*on_exit) (void);  /**< Вызывается при уходе с экрана */
    void (*render) (void);  /**< Рисует экран (вызывается для каждой полосы кадра) */
    ScreenID (*handle_event) (InputEvent);  /**< Разбирает событие ввода, возвращает следующий экран */
} Screen_TypeDef;

/** @brief Какой список имён показывает экран настроек. */
typedef enum {
    NameList_Series, /**< Список имён серий */
    NameList_Groups, /**< Список имён групп */
    NameList_Devices /**< Список имён устройств */
} NameListKind;

extern const Screen_TypeDef screens[ScreenCount];  ///< Таблица экранов, индекс - ::ScreenID.
extern char *linebuffer;  ///< Буфер строки для построителя строк.
extern uint8_t linebuffer_size;  ///< Размер буфера строки, байт.
extern uint8_t workspace_start_x;  ///< Левый край рабочей области, пикселей.
extern uint8_t workspace_start_y;  ///< Верхний край рабочей области, пикселей.
extern uint8_t workspace_width_in_px;  ///< Ширина рабочей области, пикселей.
extern uint8_t workspace_height_in_px;  ///< Высота рабочей области, пикселей.
extern uint8_t workspace_width_in_chars;  ///< Ширина рабочей области, символов.
extern uint8_t workspace_height_in_chars;  ///< Высота рабочей области, строк.

/**
 * @brief Отрисовать список имён с прокруткой, курсором и полосой прокрутки.
 * @param first_word первое слово заголовка
 * @param second_word второе слово заголовка
 * @param kind какой список показывать
 * @param config выбор оператора
 */
void screen_render_name_list (const char *first_word, 
                                const char *second_word, 
                                NameListKind kind,
                                const TestConfig_TypeDef *config);

/**
 * @brief Имя элемента списка.
 * @param kind какой список
 * @param idx индекс внутри списков серий, групп, устройств
 * @param config выбор оператора
 * @return MyString указатель на имя
 * @retval 0 если переданный индекс больше или равен количеству элементов в выбранном списке
 */
const MyString *screen_name_at (NameListKind kind, 
                                uint8_t idx, 
                                const TestConfig_TypeDef *config);

/**
 * @brief Число элементов списка в выбранной серии или группе.
 * @param kind какой список
 * @return uint8_t количество элементов списка
 */
uint8_t screen_name_count (NameListKind kind);

/**
 * @brief Нарисовать центрированный заголовок из одного или двух слов.
 * @param sb построитель строк
 * @param first_word первое слово
 * @param second_word второе слово или 0
 */
void screen_draw_title (StrBuf_TypeDef *sb, 
                        const char *first_word, 
                        const char *second_word);

/**
 * @brief Дописать пару выводов в виде «(вход,выход)»; номера с единицы.
 * @param sb построитель строк
 * @param sequence последовательность; 0 - нули
 */
void screen_append_pins (StrBuf_TypeDef *sb, 
                        const Params_TestSequence_TypeDef *sequence);

/**
 * @brief Координата x начала строки заданной длины, отцентрованной на экране.
 * @param[out] center_x_px координата x
 * @param str_length длина строки в символах
 */
void screen_get_center_from_string (uint8_t *center_x_px, 
                                    uint8_t str_length);

/**
 * @brief Дописать имя выбранного прибора.
 * @param sb построитель строк
 */
void screen_append_device_name (StrBuf_TypeDef *sb);                                    

/**
 * @brief Дописать строку из конфигурации (не завершена нулём).
 * @param sb построитель строк
 * @param name строка или 0
 */
void screen_append_mystring (StrBuf_TypeDef *sb, const MyString *name);

/**
 * @brief Название разъёма.
 * @param interface_id разъём
 * @return литерал во Flash
 */
const char *screen_interface_name (Param_Connector interface_id);

/** @} */

#endif /* SCREEN_H_ */