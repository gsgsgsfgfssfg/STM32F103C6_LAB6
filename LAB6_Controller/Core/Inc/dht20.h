#ifndef DHT20_H
#define DHT20_H

#include <stdint.h>
#include "global.h"
#include "uart_log.h"

/* Cam bien nhiet do - do am DHT20 (Aosong), I2C1 dung chung bus voi LCD.
 * Dia chi 7 bit co dinh 0x38.
 * Doc 1 lan gom 2 buoc, cach nhau >= 80 ms (datasheet DHT20 muc 7.4):
 *   DHT20_Start() : gui lenh do 0xAC 0x33 0x00
 *   DHT20_Read()  : doc 7 byte (trang thai + 5 byte du lieu + CRC)
 */
#define DHT20_ADDR          0x38
#define DHT20_MEASURE_MS    100      /* >= 80 ms, du phong them 20 ms */

void    DHT20_Init(void);                                   /* goi 1 lan luc khoi dong */
uint8_t DHT20_Start(void);                                  /* 1 = gui lenh thanh cong */
uint8_t DHT20_Read(void);                                   /* 1 = doc duoc du lieu hop le */
uint8_t DHT20_Get(int16_t *temp_x10, uint16_t *humi_x10);   /* 1 = co du lieu moi hop le; don vi 0.1 do C / 0.1 %RH */

#endif /* DHT20_H */
