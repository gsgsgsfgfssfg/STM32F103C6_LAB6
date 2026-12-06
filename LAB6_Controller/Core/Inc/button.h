#ifndef BUTTON_H
#define BUTTON_H

#include <stdint.h>
#include "global.h"

/* 5 nut, deu tich cuc muc thap:
 *   BUTTON_1 -> D7  -> PB4 (BTN1)   pull-up
 *   BUTTON_2 -> D8  -> PB5 (BTN2)   pull-up
 *   BUTTON_3 -> D9  -> PB8 (BTN3)   pull-up
 *   BUTTON_4 -> D10 -> PB9 (BTN4)   pull-up
 *   BUTTON_5 -> PC13 (User Button)   pull-up
 */
#define BUTTON_COUNT  5
#define BUTTON_1      0
#define BUTTON_2      1
#define BUTTON_3      2
#define BUTTON_4      3
#define BUTTON_5      4

void    Button_Init(void);
void    Button_Scan(void);                  /* task 10 ms: doc + chong doi */
uint8_t Button_IsPressed(uint8_t index);   /* su kien nhan xuong, tra ve 1 dung 1 lan */
uint8_t Button_IsRepeat(uint8_t index);    /* su kien lap khi giu > 1 s (moi 200 ms), tra ve 1 dung 1 lan */
uint8_t Button_IsPressedOrRepeat(uint8_t index); /* pressed or repeat, consume once */
void    Button_ClearAll(void);             /* bo cac su kien chua duoc xu ly */

#endif /* BUTTON_H */
