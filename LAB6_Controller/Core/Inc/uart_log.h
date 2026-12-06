#ifndef UART_LOG_H
#define UART_LOG_H

#include "global.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

/* Queue log qua USART2 (ST-Link Virtual COM Port, 115200 8N1), khong blocking. */
void Log_Printf(const char *fmt, ...) __attribute__((format(printf, 1, 2)));

#endif /* UART_LOG_H */
