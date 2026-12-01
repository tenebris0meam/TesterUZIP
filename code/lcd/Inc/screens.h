#ifndef SCREEN_H_
#define SCREEN_H_

#include "input_events.h"
#include "strbuf.h"
#include "params.h"
#include "model.h"

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    ScreenHello,
    ScreenMain, 
    ScreenTestConfirm,
    ScreenTestRunning,
    ScreenMultiPoleWait,
    ScreenMultiPoleCountdown,
    ScreenTestDenied,
    ScreenTestResult,
    ScreenTestData,
    ScreenCheckdeviceSeries,
    ScreenCheckdeviceGroups,
    ScreenCheckdeviceDevices,
    ScreenHardwareFail,
    ScreenModes,
    ScreenGeneratorSettings,
    ScreenGeneratorGeneration,
    ScreenCount 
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
    NameList_Series,
    NameList_Groups,
    NameList_Devices
} NameListKind;

extern const Screen_TypeDef screens[ScreenCount];
extern char *linebuffer;
extern uint8_t linebuffer_size;

extern uint8_t workspace_start_x;
extern uint8_t workspace_start_y;
extern uint8_t workspace_width_in_px;
extern uint8_t workspace_height_in_px;
extern uint8_t workspace_width_in_chars;
extern uint8_t workspace_height_in_chars;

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
 * @param idx индекс внутри серии или группы
 * @param config выбор оператора
 * @return имя или 0, если индекс вне каталога
 */
const MyString *screen_name_at (NameListKind kind, 
                                uint8_t idx, 
                                const TestConfig_TypeDef *config);
/**
 * @brief Число элементов списка в выбранной серии или группе.
 * @param kind какой список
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
 * @param center_x_px [out] координата x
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

#endif /* SCREEN_H_ */
