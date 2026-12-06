#ifndef FSM_MODE_H
#define FSM_MODE_H

#include "global.h"
#include "fsm_state.h"
#include "traffic_light.h"
#include "software_timer.h"
#include "button.h"
#include "fsm_automatic.h"
#include "fsm_manual.h"
#include "fsm_tuning.h"
#include "led_status.h"
#include "uart_log.h"

/* May trang thai muc cao: INIT -> AUTO -> MANUAL -> TUNING -> AUTO ...
 * FsmMode_Run la 1 task 10 ms cua scheduler, goi lan luot 3 may trang thai con. */
void FsmMode_Init(void);
void FsmMode_Run(void);

#endif /* FSM_MODE_H */
