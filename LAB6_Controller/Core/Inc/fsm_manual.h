#ifndef FSM_MANUAL_H
#define FSM_MANUAL_H

#include "global.h"
#include "fsm_state.h"
#include "traffic_light.h"
#include "software_timer.h"
#include "button.h"
#include "uart_log.h"

/* Che do manual: BTN_LANE doi lane tu dong, tuyen dang xanh qua vang 3s roi moi doi.
 * BTN_MODE -> TUNE_INIT. */
void FsmManual_Run(void);

#endif /* FSM_MANUAL_H */
