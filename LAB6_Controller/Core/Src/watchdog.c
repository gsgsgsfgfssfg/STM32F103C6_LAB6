#include "watchdog.h"

#define WATCHDOG_BLINK_COUNT   5
#define WATCHDOG_BLINK_MS      50

extern IWDG_HandleTypeDef hiwdg;

/* Bao hieu vua bi reset do watchdog. Chi chay luc khoi dong -> duoc phep HAL_Delay,
 * van refresh IWDG trong luc nhay de khong bi reset tiep. */
static void watchdog_blink_led(void){
	for (uint8_t i = 0; i < WATCHDOG_BLINK_COUNT; i++){
		LED_Set(LED_1, 1);
		HAL_Delay(WATCHDOG_BLINK_MS);
		LED_Set(LED_1, 0);
		HAL_Delay(WATCHDOG_BLINK_MS);
		HAL_IWDG_Refresh(&hiwdg);
	}
}

uint8_t Watchdog_WasReset(void){
	if (__HAL_RCC_GET_FLAG(RCC_FLAG_IWDGRST) != RESET){
		__HAL_RCC_CLEAR_RESET_FLAGS();
		return 1;
	}
	return 0;
}

void Watchdog_Init(void){
	if (Watchdog_WasReset()) watchdog_blink_led();
	/* Khong de LED sang sau khi nhay: LED_1 thuoc ve hien thi che do (FsmMode_Init) */
}

void Watchdog_Refresh(void){
	HAL_IWDG_Refresh(&hiwdg);
}
