#ifndef SOFTWARE_I2C_H
#define SOFTWARE_I2C_H

#include <stdint.h>
#include "global.h"

#define SOFTWARE_I2C_SCL_GPIO_Port GPIOB
#define SOFTWARE_I2C_SCL_Pin GPIO_PIN_6
#define SOFTWARE_I2C_SDA_GPIO_Port GPIOB
#define SOFTWARE_I2C_SDA_Pin GPIO_PIN_7

typedef enum {
	SOFTWARE_I2C_OK = 0,
	SOFTWARE_I2C_NACK,
	SOFTWARE_I2C_BUSY,
	SOFTWARE_I2C_ERROR
} SoftwareI2C_Status;

/* Uses PB6/PB7; requires external pull-ups on SCL and SDA. */
void SoftwareI2C_Init(void);
SoftwareI2C_Status SoftwareI2C_Start(void);
SoftwareI2C_Status SoftwareI2C_Stop(void);
SoftwareI2C_Status SoftwareI2C_WriteBytes(uint8_t addr,uint8_t *data, uint8_t len);
SoftwareI2C_Status SoftwareI2C_ReadBytes(uint8_t addr,uint8_t *data, uint8_t len);

#endif /* SOFTWARE_I2C_H */