#include "uart_log.h"

extern UART_HandleTypeDef huart2;

#define LOG_QUEUE_DEPTH 8U
#define LOG_MESSAGE_SIZE 128U

static uint8_t log_queue[LOG_QUEUE_DEPTH][LOG_MESSAGE_SIZE];
static uint8_t log_lengths[LOG_QUEUE_DEPTH];
static volatile uint8_t log_head;
static volatile uint8_t log_tail;
static volatile uint8_t log_count;
static volatile uint8_t tx_active;

static uint32_t Log_EnterCritical(void)
{
	uint32_t primask = __get_PRIMASK();
	__disable_irq();
	return primask;
}

static void Log_ExitCritical(uint32_t primask)
{
	if (primask == 0U) {
		__enable_irq();
	}
}

static void Log_StartNext(void)
{
	if ((tx_active != 0U) || (log_count == 0U)) {
		return;
	}

	tx_active = 1U;
	HAL_NVIC_SetPriority(USART2_IRQn, 1U, 0U);
	HAL_NVIC_EnableIRQ(USART2_IRQn);
	if (HAL_UART_Transmit_IT(&huart2, log_queue[log_tail], log_lengths[log_tail]) != HAL_OK) {
		tx_active = 0U;
	}
}

void Log_Printf(const char *fmt, ...)
{
	char message[LOG_MESSAGE_SIZE];
	va_list args;
	va_start(args, fmt);
	int len = vsnprintf(message, sizeof(message), fmt, args);
	va_end(args);
	if (len <= 0) {
		return;
	}
	if (len >= (int)sizeof(message)) {
		len = sizeof(message) - 1;
	}

	uint32_t primask = Log_EnterCritical();
	if (log_count < LOG_QUEUE_DEPTH) {
		memcpy(log_queue[log_head], message, (size_t)len);
		log_lengths[log_head] = (uint8_t)len;
		log_head = (uint8_t)((log_head + 1U) % LOG_QUEUE_DEPTH);
		log_count++;
		Log_StartNext();
	}
	Log_ExitCritical(primask);
}

void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
	if (huart->Instance != USART2) {
		return;
	}

	uint32_t primask = Log_EnterCritical();
	if (log_count > 0U) {
		log_tail = (uint8_t)((log_tail + 1U) % LOG_QUEUE_DEPTH);
		log_count--;
	}
	tx_active = 0U;
	Log_StartNext();
	Log_ExitCritical(primask);
}
