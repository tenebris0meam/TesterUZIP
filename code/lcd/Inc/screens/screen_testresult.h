#ifndef SCREEN_TESTRESULT_H_
#define SCREEN_TESTRESULT_H_

#include "input_events.h"
#include "screens.h"

/**
 * @addtogroup SCREENS_TEST
 * @{
 */
/** @brief Установить курсор на ранее выбранную проверку. */
void screen_testresult_on_enter (void);
/** @brief Вызывается при уходе с экрана «Итоги». */
void screen_testresult_on_exit (void);
/** @brief Рисует экран «Итоги»; вызывается для каждой полосы кадра. */
void screen_testresult_render (void);
/**
 * @brief Разбирает событие ввода на экране «Итоги». Первый Enter включает курсор, Prev/Next листают проверки, Enter открывает данные проверки; Cancel выключает курсор, повторный возвращает в главный экран.
 * @return следующий экран; текущий, если переход не нужен
 */
ScreenID screen_testresult_handle_event (InputEvent);

/** @} */
#endif /* SCREEN_TESTRESULT_H_ */