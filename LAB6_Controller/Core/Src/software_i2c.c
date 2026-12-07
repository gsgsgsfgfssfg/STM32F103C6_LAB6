#include "software_i2c.h"

static void SoftwareI2C_Delay(void){
	/*uint16_t i;
	for (i = 0; i < 90; i++) {
		__NOP();
	}*/
}
void SoftwareI2C_Init(void)
{
	GPIO_InitTypeDef gpio = {0};

	__HAL_RCC_GPIOB_CLK_ENABLE();
	HAL_GPIO_WritePin(SOFTWARE_I2C_SCL_GPIO_Port, SOFTWARE_I2C_SCL_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(SOFTWARE_I2C_SDA_GPIO_Port, SOFTWARE_I2C_SDA_Pin, GPIO_PIN_SET);

	gpio.Pin = SOFTWARE_I2C_SCL_Pin | SOFTWARE_I2C_SDA_Pin;
	gpio.Mode = GPIO_MODE_OUTPUT_OD;
	gpio.Pull = GPIO_NOPULL;
	gpio.Speed = GPIO_SPEED_FREQ_HIGH;
	HAL_GPIO_Init(GPIOB, &gpio);
}

SoftwareI2C_Status SoftwareI2C_Start(void){
	/* TODO: Wait for bus idle, then generate START while SCL is high. */
	HAL_GPIO_WritePin(SOFTWARE_I2C_SDA_GPIO_Port, SOFTWARE_I2C_SDA_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(SOFTWARE_I2C_SCL_GPIO_Port, SOFTWARE_I2C_SCL_Pin, GPIO_PIN_SET);
	SoftwareI2C_Delay();
	HAL_GPIO_WritePin(SOFTWARE_I2C_SDA_GPIO_Port, SOFTWARE_I2C_SDA_Pin, GPIO_PIN_RESET);
	SoftwareI2C_Delay();
	HAL_GPIO_WritePin(SOFTWARE_I2C_SCL_GPIO_Port, SOFTWARE_I2C_SCL_Pin, GPIO_PIN_RESET);
	return SOFTWARE_I2C_OK;
}

SoftwareI2C_Status SoftwareI2C_Stop(void)
{
	/* TODO: Generate STOP and verify that SDA is released high. */
	HAL_GPIO_WritePin(SOFTWARE_I2C_SDA_GPIO_Port, SOFTWARE_I2C_SDA_Pin, GPIO_PIN_RESET);
	SoftwareI2C_Delay();
	HAL_GPIO_WritePin(SOFTWARE_I2C_SCL_GPIO_Port, SOFTWARE_I2C_SCL_Pin, GPIO_PIN_SET);
	SoftwareI2C_Delay();
	HAL_GPIO_WritePin(SOFTWARE_I2C_SDA_GPIO_Port, SOFTWARE_I2C_SDA_Pin, GPIO_PIN_SET);
	SoftwareI2C_Delay();
	return SOFTWARE_I2C_OK;
}

static SoftwareI2C_Status SoftwareI2C_WriteByte(uint8_t data){
	for(int i=0;i<8;i++){
		HAL_GPIO_WritePin(SOFTWARE_I2C_SDA_GPIO_Port, SOFTWARE_I2C_SDA_Pin, (data & 0x80) ? GPIO_PIN_SET:GPIO_PIN_RESET);
		data = data << 1;
		HAL_GPIO_WritePin(SOFTWARE_I2C_SCL_GPIO_Port, SOFTWARE_I2C_SCL_Pin, GPIO_PIN_SET);
		SoftwareI2C_Delay();
		HAL_GPIO_WritePin(SOFTWARE_I2C_SCL_GPIO_Port, SOFTWARE_I2C_SCL_Pin, GPIO_PIN_RESET);
		SoftwareI2C_Delay();
	}

	HAL_GPIO_WritePin(SOFTWARE_I2C_SDA_GPIO_Port, SOFTWARE_I2C_SDA_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(SOFTWARE_I2C_SCL_GPIO_Port, SOFTWARE_I2C_SCL_Pin, GPIO_PIN_SET);
	SoftwareI2C_Delay();
	uint8_t ack = HAL_GPIO_ReadPin(SOFTWARE_I2C_SDA_GPIO_Port, SOFTWARE_I2C_SDA_Pin);
	HAL_GPIO_WritePin(SOFTWARE_I2C_SCL_GPIO_Port, SOFTWARE_I2C_SCL_Pin, GPIO_PIN_RESET);
	SoftwareI2C_Delay();
	if (ack == GPIO_PIN_SET) {
		return SOFTWARE_I2C_NACK;
	} else {
		return SOFTWARE_I2C_OK;
	}
}
SoftwareI2C_Status SoftwareI2C_WriteBytes(uint8_t addr, uint8_t *data, uint8_t len){
	SoftwareI2C_Status status = SoftwareI2C_Start();
	if (status != SOFTWARE_I2C_OK) {
		return status;
	}
	status = SoftwareI2C_WriteByte(addr);
	if (status != SOFTWARE_I2C_OK) {
		SoftwareI2C_Stop();
		return status;
	}
	for (uint8_t i = 0; i < len; i++) {
		status = SoftwareI2C_WriteByte(data[i]);
		if (status != SOFTWARE_I2C_OK) {
			SoftwareI2C_Stop();
			return status;
		}
	}
	status = SoftwareI2C_Stop();
	if (status != SOFTWARE_I2C_OK) {
		return status;
	}
	return SOFTWARE_I2C_OK;
}

static SoftwareI2C_Status SoftwareI2C_ReadByte(uint8_t *data, uint8_t ack)
{
    *data = 0;
    /* Kết thúc read bit trước bằng trạng thái SCL thấp. */
    HAL_GPIO_WritePin(SOFTWARE_I2C_SCL_GPIO_Port, SOFTWARE_I2C_SCL_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(SOFTWARE_I2C_SDA_GPIO_Port, SOFTWARE_I2C_SDA_Pin, GPIO_PIN_SET);
    SoftwareI2C_Delay();

    for (int i = 0; i < 8; i++) {
        /* Mỗi data bit được đọc khi SCL đang lên cao. */
        HAL_GPIO_WritePin(SOFTWARE_I2C_SCL_GPIO_Port, SOFTWARE_I2C_SCL_Pin, GPIO_PIN_SET);
        SoftwareI2C_Delay();

        *data <<= 1;
        if (HAL_GPIO_ReadPin(SOFTWARE_I2C_SDA_GPIO_Port, SOFTWARE_I2C_SDA_Pin) == GPIO_PIN_SET) {
            *data |= 0x01;
        }

        HAL_GPIO_WritePin(SOFTWARE_I2C_SCL_GPIO_Port, SOFTWARE_I2C_SCL_Pin, GPIO_PIN_RESET);
        SoftwareI2C_Delay();
    }

    /* ACK/NACK của master cho byte vừa đọc. */
    HAL_GPIO_WritePin(SOFTWARE_I2C_SDA_GPIO_Port, SOFTWARE_I2C_SDA_Pin, ack ? GPIO_PIN_RESET : GPIO_PIN_SET);
    SoftwareI2C_Delay();

    HAL_GPIO_WritePin(SOFTWARE_I2C_SCL_GPIO_Port, SOFTWARE_I2C_SCL_Pin, GPIO_PIN_SET);
    SoftwareI2C_Delay();

    HAL_GPIO_WritePin(SOFTWARE_I2C_SCL_GPIO_Port, SOFTWARE_I2C_SCL_Pin, GPIO_PIN_RESET);
    SoftwareI2C_Delay();

    HAL_GPIO_WritePin(SOFTWARE_I2C_SDA_GPIO_Port, SOFTWARE_I2C_SDA_Pin, GPIO_PIN_SET);

    return SOFTWARE_I2C_OK;
}

SoftwareI2C_Status SoftwareI2C_ReadBytes(uint8_t addr,uint8_t *data, uint8_t len){
	SoftwareI2C_Status status = SoftwareI2C_Start();
	if (status != SOFTWARE_I2C_OK) {
		return status;
	}
	status = SoftwareI2C_WriteByte(addr | 0x01);
	if (status != SOFTWARE_I2C_OK) {
		SoftwareI2C_Stop();
		return status;
	}
	for (uint8_t i = 0; i < len; i++) {
		status = SoftwareI2C_ReadByte(&data[i], (i < len - 1) ? 1 : 0);
		if (status != SOFTWARE_I2C_OK) {
			SoftwareI2C_Stop();
			return status;
		}
	}
	status = SoftwareI2C_Stop();
	if (status != SOFTWARE_I2C_OK) {
		return status;
	}
	return SOFTWARE_I2C_OK;
}