#ifndef LCD_I2C_H
#define LCD_I2C_H

#include <stdint.h>
#include "global.h"
#include "uart_log.h"
#include "software_i2c.h"

/* LCD 1602 (HD44780) qua mach chuyen I2C PCF8574, noi I2C1: PB8 = SCL (D15), PB9 = SDA (D14)
 * Bit cua PCF8574: P0 = RS, P1 = RW, P2 = EN, P3 = den nen, P4..P7 = D4..D7 (LCD che do 4 bit)
 */
#define LCD_COLS	16
#define LCD_ROWS	2

void    LCD_Init(void);										// goi sau MX_I2C1_Init, tu do dia chi 0x20-0x27 / 0x39-0x3F
uint8_t LCD_IsReady(void);									// 1 neu tim thay LCD
void    LCD_SetCursor(uint8_t row, uint8_t col);
void    LCD_Print(const char *s);
void    LCD_WriteLine(uint8_t row, const char *text);		// ghi ca dong, chi gui cac ky tu da thay doi
void    LCD_Clear(void);									// xoa man hinh (khong blocking)

#endif /* LCD_I2C_H */
