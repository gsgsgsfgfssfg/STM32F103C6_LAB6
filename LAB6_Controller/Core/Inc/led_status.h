#ifndef LED_STATUS_H
#define LED_STATUS_H

#include <stdint.h>
#include "global.h"

/* 2 LED tren mach. Moi LED chi co 1 chu:
 *   - Luc khoi dong: watchdog nhay LED_1 neu vua bi reset do IWDG (truoc khi FSM chay)
 *   - Sau do: FSM hien che do lon dang nhi phan, LD1 (PC9) = bit 0, LD2 (PA5) = bit 1
 * Chan GPIO chi xuat hien trong led_status.c. */
#define LED_1       0       /* LD1, PC9 */
#define LED_2       1       /* LD2, PA5 */
#define LED_COUNT   2

void LED_Set(uint8_t led, uint8_t on);   /* on: 1 = sang, 0 = tat */
void LED_ShowValue(uint8_t value);       /* hien gia tri 2 bit len LD2 LD1 */

#endif /* LED_STATUS_H */
