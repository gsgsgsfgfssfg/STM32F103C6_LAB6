#include "button.h"

#define SCAN_PERIOD_MS     10
#define DEBOUNCE_COUNT     2                          /* 2 lan doc giong nhau lien tiep = 20 ms */
#define LONG_PRESS_TICKS   (1000 / SCAN_PERIOD_MS)
#define REPEAT_TICKS       (200  / SCAN_PERIOD_MS)
#define PRESSED_LEVEL      GPIO_PIN_RESET

typedef struct {
	GPIO_TypeDef *port;
	uint16_t      pin;
	GPIO_TypeDef *fallback_port;
	uint16_t      fallback_pin;
} ButtonPin;

/* Chan lay tu User Label trong .ioc (main.h) */
static const ButtonPin buttons[BUTTON_COUNT] = {
	{ GPIOB, GPIO_PIN_4, 0, 0 },
	{ GPIOB, GPIO_PIN_5, 0, 0 },
	{ GPIOB, GPIO_PIN_8, 0, 0 },
	{ GPIOB, GPIO_PIN_9, 0, 0 },
	{ GPIOC, GPIO_PIN_13, 0, 0 }
};

/* Chi duoc dung trong cac task cua scheduler (vong while), khong co ISR truy cap
 * -> khong can volatile, khong co race condition. */
static uint8_t  stable_state[BUTTON_COUNT];   /* trang thai da chong doi: 1 = dang nhan */
static uint8_t  change_count[BUTTON_COUNT];   /* so lan doc lien tiep khac stable_state */
static uint16_t hold_count[BUTTON_COUNT];     /* so lan quet ma nut van dang duoc giu */
static uint8_t  pressed_flag[BUTTON_COUNT];   /* su kien nhan xuong */
static uint8_t  repeat_flag[BUTTON_COUNT];    /* su kien lap khi giu */

void Button_Init(void){
	GPIO_InitTypeDef gpio = {0};

	__HAL_RCC_GPIOA_CLK_ENABLE();
	__HAL_RCC_GPIOB_CLK_ENABLE();
	__HAL_RCC_GPIOC_CLK_ENABLE();

	gpio.Pin   = GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_8 | GPIO_PIN_9;
	gpio.Mode  = GPIO_MODE_INPUT;
	gpio.Pull  = GPIO_PULLUP;
	gpio.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(GPIOB, &gpio);

	gpio.Pin = GPIO_PIN_8 | GPIO_PIN_9;
	HAL_GPIO_Init(GPIOA, &gpio);

	gpio.Pin = GPIO_PIN_7 | GPIO_PIN_13;
	HAL_GPIO_Init(GPIOC, &gpio);

	for (uint8_t i = 0; i < BUTTON_COUNT; i++){
		stable_state[i] = 0;
		change_count[i] = 0;
		hold_count[i]   = 0;
		pressed_flag[i] = 0;
		repeat_flag[i]  = 0;
	}
}

void Button_Scan(void){
	for (uint8_t i = 0; i < BUTTON_COUNT; i++){
		uint8_t raw = (HAL_GPIO_ReadPin(buttons[i].port, buttons[i].pin) == PRESSED_LEVEL);
		if (!raw && buttons[i].fallback_port != 0)
			raw = (HAL_GPIO_ReadPin(buttons[i].fallback_port, buttons[i].fallback_pin) == PRESSED_LEVEL);

		/* Chong doi: chi chap nhan trang thai moi khi doc giong nhau DEBOUNCE_COUNT lan lien tiep */
		if (raw == stable_state[i]){
			change_count[i] = 0;
		} else if (++change_count[i] >= DEBOUNCE_COUNT){
			change_count[i] = 0;
			stable_state[i] = raw;
			hold_count[i]   = 0;
			if (raw) pressed_flag[i] = 1;   /* chi bat co o canh nhan xuong */
		}

		/* Nhan giu: sau 1 s thi cu moi 200 ms sinh 1 su kien lap */
		if (stable_state[i]){
			if (++hold_count[i] >= LONG_PRESS_TICKS){
				repeat_flag[i] = 1;
				hold_count[i]  = LONG_PRESS_TICKS - REPEAT_TICKS;
			}
		}
	}
}

uint8_t Button_IsPressed(uint8_t index){
	if (index >= BUTTON_COUNT || !pressed_flag[index]) return 0;
	pressed_flag[index] = 0;
	return 1;
}

uint8_t Button_IsRepeat(uint8_t index){
	if (index >= BUTTON_COUNT || !repeat_flag[index]) return 0;
	repeat_flag[index] = 0;
	return 1;
}

uint8_t Button_IsPressedOrRepeat(uint8_t index){
	uint8_t pressed = Button_IsPressed(index);
	uint8_t repeat = Button_IsRepeat(index);
	return pressed || repeat;
}

void Button_ClearAll(void){
	for (uint8_t i = 0; i < BUTTON_COUNT; i++){
		pressed_flag[i] = 0;
		repeat_flag[i]  = 0;
	}
}
