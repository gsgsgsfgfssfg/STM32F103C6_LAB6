#ifndef FSM_AUTOMATIC_H
#define FSM_AUTOMATIC_H

#include "global.h"
#include "fsm_state.h"
#include "timing.h"
#include "traffic_light.h"
#include "software_timer.h"
#include "button.h"
#include "uart_log.h"

/* Dong 2 LCD o che do auto */
typedef enum {
	VIEW_CLIMATE = 0,   /* "T:28.5^C H:65.2%" */
	VIEW_TIMES          /* "R:05 Y:02 G:03" - thoi gian da cai dat */
} AutoView;

/* Che do tu dong: RED1_GREEN2 -> RED1_AMBER2 -> GREEN1_RED2 -> AMBER1_RED2 -> ...
 * Trang thai INIT (man hinh khoi dong). BTN_MODE -> MAN_INIT. */
void     FsmAuto_Run(void);
AutoView FsmAuto_GetView(void);   /* giu nguyen khi doi che do: quay lai auto van hien dung kieu da chon */

#endif /* FSM_AUTOMATIC_H */
