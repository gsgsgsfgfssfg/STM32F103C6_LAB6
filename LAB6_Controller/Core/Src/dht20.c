#include "dht20.h"

#define I2C_TIMEOUT     10      /* ms */
#define MAX_FAIL        3       /* sai 3 lan lien tiep -> bao mat du lieu */

extern I2C_HandleTypeDef hi2c1;

static int16_t  temp_x10;
static uint16_t humi_x10;
static uint8_t  has_data;       /* da tung doc duoc it nhat 1 lan */
static uint8_t  fail_count;     /* so lan loi lien tiep */

/* CRC-8 cua DHT20: da thuc 0x31 (x^8 + x^5 + x^4 + 1), gia tri dau 0xFF */
static uint8_t crc8(const uint8_t *data, uint8_t len){
	uint8_t crc = 0xFF;
	for (uint8_t i = 0; i < len; i++){
		crc ^= data[i];
		for (uint8_t b = 0; b < 8; b++)
			crc = (crc & 0x80) ? (uint8_t)((crc << 1) ^ 0x31) : (uint8_t)(crc << 1);
	}
	return crc;
}

static void count_fail(void){
	if (fail_count < MAX_FAIL) fail_count++;
}

/* Khoi tao lai thanh ghi noi (theo code mau cua Aosong), chi can khi
 * byte trang thai khong co bit 0x18. Chi goi luc khoi dong -> duoc phep HAL_Delay. */
static void reset_register(uint8_t reg){
	uint8_t buf[3] = { reg, 0x00, 0x00 };
	HAL_I2C_Master_Transmit(&hi2c1, DHT20_ADDR << 1, buf, 3, I2C_TIMEOUT);
	HAL_Delay(5);
	HAL_I2C_Master_Receive(&hi2c1, DHT20_ADDR << 1, buf, 3, I2C_TIMEOUT);
	HAL_Delay(10);
	buf[0] = 0xB0 | reg;            /* ghi lai 2 byte vua doc */
	HAL_I2C_Master_Transmit(&hi2c1, DHT20_ADDR << 1, buf, 3, I2C_TIMEOUT);
}

/* ---------------- Public ---------------- */

void DHT20_Init(void){
	/* Datasheet: sau khi cap nguon cho >= 100 ms moi duoc giao tiep */
	while (HAL_GetTick() < 100) {}

	uint8_t status;
	if (HAL_I2C_Master_Receive(&hi2c1, DHT20_ADDR << 1, &status, 1, I2C_TIMEOUT) != HAL_OK){
		Log_Printf("DHT20: khong tim thay o 0x%02X\r\n", DHT20_ADDR);
		return;   /* van tiep tuc thu doc o cac lan sau, phong khi cam lai */
	}
	if ((status & 0x18) != 0x18){
		reset_register(0x1B);
		reset_register(0x1C);
		reset_register(0x1E);
		HAL_Delay(10);
	}
	Log_Printf("DHT20: tim thay o 0x%02X, trang thai 0x%02X\r\n", DHT20_ADDR, status);
}

uint8_t DHT20_Start(void){
	uint8_t cmd[3] = { 0xAC, 0x33, 0x00 };
	if (HAL_I2C_Master_Transmit(&hi2c1, DHT20_ADDR << 1, cmd, 3, I2C_TIMEOUT) != HAL_OK){
		count_fail();
		return 0;
	}
	return 1;
}

uint8_t DHT20_Read(void){
	uint8_t d[7];
	if (HAL_I2C_Master_Receive(&hi2c1, DHT20_ADDR << 1, d, 7, I2C_TIMEOUT) != HAL_OK
	    || (d[0] & 0x80)                  /* bit 7 = 1: cam bien van dang do */
	    || crc8(d, 6) != d[6]){           /* sai CRC: nhieu tren day */
		count_fail();
		return 0;
	}

	/* 20 bit do am: d1[7:0] d2[7:0] d3[7:4]; 20 bit nhiet do: d3[3:0] d4[7:0] d5[7:0] */
	uint32_t raw_h = ((uint32_t)d[1] << 12) | ((uint32_t)d[2] << 4) | (d[3] >> 4);
	uint32_t raw_t = ((uint32_t)(d[3] & 0x0F) << 16) | ((uint32_t)d[4] << 8) | d[5];

	/* RH = raw / 2^20 * 100 %, T = raw / 2^20 * 200 - 50 do C. Tinh x10 bang so nguyen
	 * (raw < 2^20 nen raw * 2000 < 2^31: khong tran uint32), cong 2^19 de lam tron */
	humi_x10 = (uint16_t)((raw_h * 1000u + (1u << 19)) >> 20);
	temp_x10 = (int16_t)((int32_t)((raw_t * 2000u + (1u << 19)) >> 20) - 500);

	has_data   = 1;
	fail_count = 0;
	return 1;
}

uint8_t DHT20_Get(int16_t *t_x10, uint16_t *h_x10){
	if (!has_data || fail_count >= MAX_FAIL) return 0;
	if (t_x10) *t_x10 = temp_x10;
	if (h_x10) *h_x10 = humi_x10;
	return 1;
}
