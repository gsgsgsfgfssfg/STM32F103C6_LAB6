#include "sht21.h"

/*
 * TODO - complete the SHT21 driver in this order:
 * 1. Confirm the sensor is powered and wired to I2C1; its 7-bit address is
 *    0x40, and STM32 HAL calls require that address shifted left by one.
 * 2. In SHT21_Init, wait for the power-up interval before the first bus access.
 *    Optionally read the user register and configure resolution if needed.
 * 3. In SHT21_StartTemperature, send the no-hold temperature command 0xF3.
 * 4. After SHT21_TEMP_MEASURE_MS, read the 2 data bytes plus CRC byte.
 *    Validate CRC-8 (polynomial 0x31, initial value 0x00) and clear the two
 *    status bits before storing the raw temperature value.
 * 5. Convert raw temperature to tenths of a degree C using
 *    T = -46.85 + 175.72 * raw / 65536, with signed rounding.
 * 6. In SHT21_StartHumidity, send the no-hold humidity command 0xF5.
 * 7. After SHT21_HUMI_MEASURE_MS, read and CRC-check the humidity response;
 *    clear its two status bits and convert using RH = -6 + 125 * raw / 65536.
 * 8. Publish a new pair only after both readings pass CRC and range checks.
 *    Make SHT21_Get return 0 until a complete valid pair exists.
 * 9. On I2C/CRC failure, retain the last valid pair or invalidate it according
 *    to the display policy; count consecutive failures and log sparingly.
 * 10. Verify the command bytes, response CRC, conversion rounding, and failure
 *     paths with known datasheet vectors or a bus capture before enabling it.
 *
 * The stubs below deliberately report failure. This keeps the application
 * buildable without presenting unimplemented measurements as valid data.
 */
#define CRC8_POLYNOMIAL 0x31

extern I2C_HandleTypeDef hi2c1;

uint16_t value_x10[2] = {0, 0};
uint8_t crc = 0x00;
char temp[14],humid[14];

static uint8_t SHT21_CRC8(const uint8_t *data, size_t len){
	for (size_t i = 0; i < len; i++){
		crc ^= data[i];
		for (uint8_t j = 0; j < 8; j++){
			if (crc & 0x80) crc = (crc << 1) ^ CRC8_POLYNOMIAL;
			else crc <<= 1;
		}
	}
	return crc;
}

static uint8_t sht21_address = 0x80;
static uint8_t sht21_detected = 0;

void SHT21_Init(void)
{
    uint8_t reset_command = 0xFE;
    uint8_t found = 0;

    /* SHT21 cần tối thiểu 15 ms sau cấp nguồn. */
    HAL_Delay(15);

    /* SHT21 dùng địa chỉ cố định 7-bit 0x40, địa chỉ I2C 8-bit là 0x80. */
    for (uint8_t addr7 = 0x40; addr7 <= 0x40; addr7++) {
        uint8_t addr8 = addr7 << 1;

        if (SoftwareI2C_WriteBytes(addr8, &reset_command, 1) == SOFTWARE_I2C_OK) {
            sht21_address = addr8;
            sht21_detected = 1;
            found = 1;

            HAL_Delay(15); /* Thời gian soft reset của SHT21. */
            Log_Printf("SHT21: tim thay o dia chi 0x%02X\r\n", addr7);
            break;
        }
    }

    if (!found) {
        sht21_address = 0;
        sht21_detected = 0;
        Log_Printf("SHT21: khong tim thay o dia chi 0x40\r\n");
    }
}

uint8_t SHT21_StartTemperature(void){
	/* TODO 3: send 0xF3 over I2C1 and record whether the transfer succeeded. */
	if (!sht21_detected) return 0;

    uint8_t command = 0xF3;
    SoftwareI2C_Status status = SoftwareI2C_WriteBytes(sht21_address, &command, 1);

    if (status != SOFTWARE_I2C_OK) {
        Log_Printf("SHT21: F3 failed, status=%u\r\n", status);
        return 0;
    }

    return 1;
}

uint8_t SHT21_ReadTemperature(void){
	/* TODO 4-5: read 3 bytes, check CRC/status, then store converted temperature. */
	if (!sht21_detected) return 0;
	uint8_t data[3];
	SoftwareI2C_Status status = SoftwareI2C_ReadBytes(sht21_address,data,3);
	if (status != SOFTWARE_I2C_OK){
		return 0;
	}
	uint8_t calc_crc = SHT21_CRC8(data,2);
	if (calc_crc != data[2]){
		crc = data[2];
		return 0;
	} 
	uint16_t raw = ((uint16_t)data[0] << 8) | data[1];
    raw &= 0xFFFC;
	float temperature_c = -46.85f + 175.72f * ((float)raw / 65536.0f);
	value_x10[0] = (uint16_t)(temperature_c * 10.0f);
	return 1;
}

uint8_t SHT21_StartHumidity(void){
	/* TODO 6: send 0xF5 over I2C1 and record whether the transfer succeeded. */
	if (!sht21_detected) return 0;
	uint8_t command = 0xF5;
	SoftwareI2C_Status status = SoftwareI2C_WriteBytes(sht21_address, &command, 1);
	if (status != SOFTWARE_I2C_OK) {
		// Log error or handle failure
		Log_Printf("F5 status=%u\r\n", status);
		return 0; // Indicate failure
	}
	return 1;
}

uint8_t SHT21_ReadHumidity(void){
	/* TODO 7-8: read 3 bytes, check CRC/status, then publish the valid pair. */
	if (!sht21_detected) return 0;
	uint8_t data[3];
	SoftwareI2C_Status status = SoftwareI2C_ReadBytes(sht21_address,data,3);
	if (status != SOFTWARE_I2C_OK){
		return 0;
	}
	uint8_t calc_crc = SHT21_CRC8(data, 2);
	if (calc_crc != data[2]) {
		crc = data[2];
		return 0;
	}
	uint16_t raw = ((uint16_t)data[0] << 8) | data[1];
    raw &= 0xFFFC;
	float humidity_c = -6.0f + 125.0f * ((float)raw / 65536.0f);
	value_x10[1] = (uint16_t)(humidity_c * 10.0f);
	return 1;
}

uint8_t SHT21_Get(int16_t *temp_x10, uint16_t *humi_x10){
	(void)temp_x10;
	(void)humi_x10;
	if (!sht21_detected) return 0;
	/* TODO 8-9: return the latest complete sample while it remains valid. */
	*temp_x10  = value_x10[0];
	*humi_x10 = value_x10[1];
	return 1;
}