#ifndef SHT21_H
#define SHT21_H

#include <stdint.h>
#include "global.h"
#include "uart_log.h"
#include "software_i2c.h"

#define SHT21_I2C_ADDR             0x40 << 1
#define SHT21_TEMP_MEASURE_MS      100
#define SHT21_HUMI_MEASURE_MS      40

void    SHT21_Init(void);
uint8_t SHT21_StartTemperature(void);
uint8_t SHT21_ReadTemperature(void);
uint8_t SHT21_StartHumidity(void);
uint8_t SHT21_ReadHumidity(void);
uint8_t SHT21_Get(int16_t *temp_x10, uint16_t *humi_x10);

#endif /* SHT21_H */