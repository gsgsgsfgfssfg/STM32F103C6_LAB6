#ifndef DISPLAY_H
#define DISPLAY_H

#include "global.h"
#include "fsm_state.h"
#include "fsm_automatic.h"
#include "fsm_tuning.h"
#include "timing.h"
#include "traffic_light.h"
#include "software_timer.h"
#include "lcd_i2c.h"
#include "dht20.h"
#include <stdio.h>
#include <stdlib.h>

/* Lop hien thi: doc trang thai he thong (trang thai FSM, den, timer, DHT20) va ve len LCD.
 * FSM chi doi trang thai, khong goi LCD -> doi LCD sang man hinh khac chi sua file nay.
 * Task 50 ms, moi lan ve 1 dong (xen ke) -> moi dong cap nhat 100 ms,
 * moi lan goi chiem bus I2C toi da ~6 ms (< 1 tick 10 ms). */
void Display_Run(void);

#endif /* DISPLAY_H */
