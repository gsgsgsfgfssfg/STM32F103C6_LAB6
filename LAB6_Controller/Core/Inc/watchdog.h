#ifndef WATCHDOG_H
#define WATCHDOG_H

#include <stdint.h>
#include "global.h"
#include "led_status.h"

/* Watchdog doc lap (IWDG): LSI 40 kHz / 256, Reload 312 -> timeout ~2 s.
 * hiwdg do CubeMX sinh trong main.c (MX_IWDG_Init); module nay chi dung lai.
 * Watchdog_Refresh la task 100 ms cua scheduler: neu vong while bi treo > 2 s thi MCU reset. */
void    Watchdog_Init(void);       /* goi 1 lan luc khoi dong; neu vua bi IWDG reset thi nhay LED_1 5 lan */
uint8_t Watchdog_WasReset(void);   /* 1 = lan khoi dong nay do IWDG reset (doc 1 lan, xoa co) */
void    Watchdog_Refresh(void);    /* task 100 ms */

#endif /* WATCHDOG_H */
