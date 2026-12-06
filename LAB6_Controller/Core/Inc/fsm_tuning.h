#ifndef FSM_TUNING_H
#define FSM_TUNING_H

#include <stdint.h>
#include "global.h"
#include "fsm_state.h"
#include "timing.h"
#include "traffic_light.h"
#include "software_timer.h"
#include "button.h"
#include "uart_log.h"

#define TUNE_STEP_FINE     1
#define TUNE_STEP_COARSE   10

/* Che do chinh thoi gian theo cap:
 *   TUNE_RED_GREEN: BTN_INC/BTN_DEC (D8/D9) chinh XANH (DO tu tinh), BTN_SET (PC13) -> TUNE_RED_AMBER
 *   TUNE_RED_AMBER: BTN_INC/BTN_DEC (D8/D9) chinh VANG (DO tu tinh), BTN_SET (PC13) -> luu, TUNE_SAVED
 *   BTN_STEP (D10) o 2 trang thai tren: doi buoc +-1 <-> +-10, vao che do luon la +-1
 *   TUNE_SAVED    : 2s roi ve AUTO_INIT
 *   BTN_MODE (o 2 trang thai chinh) -> AUTO_INIT, bo gia tri chua luu */
void    FsmTuning_Run(void);

/* Ban nhap dang chinh (chua luu), de Display ve len LCD */
uint8_t FsmTuning_GetGreen(void);
uint8_t FsmTuning_GetAmber(void);
uint8_t FsmTuning_GetStep(void);

#endif /* FSM_TUNING_H */
