#include "led_status.h"

typedef struct {
	GPIO_TypeDef *port;
	uint16_t      pin;
} LedPin;

/* Chan lay tu User Label trong .ioc (main.h) */
static const LedPin led_pins[LED_COUNT] = {
	{ LD1_GPIO_Port, LD1_Pin },   /* LED_1 */
	{ LD2_GPIO_Port, LD2_Pin },   /* LED_2 */
};

void LED_Set(uint8_t led, uint8_t on){
	if (led >= LED_COUNT) return;
	HAL_GPIO_WritePin(led_pins[led].port, led_pins[led].pin, on ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

/* Ham nay chi dung voi muc dich kiem tra che do neu khong co LCD */
void LED_ShowValue(uint8_t value){
	LED_Set(LED_1, value & 0x1);
	LED_Set(LED_2, (value >> 1) & 0x1);
}
