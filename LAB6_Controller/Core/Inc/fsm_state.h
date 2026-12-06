#ifndef FSM_STATE_H
#define FSM_STATE_H

#include <stdint.h>
#include "global.h"
#include "button.h"   /* BTN_* duoi day anh xa sang BUTTON_x */

/* Trang thai dung chung cua 3 may trang thai (fsm_automatic, fsm_manual, fsm_tuning).
 * Module nay so huu bien trang thai; cac module khac doc/ghi qua FsmState_Get/Set.
 * Moi che do lon la 1 nhom trang thai; *_INIT la trang thai vao che do (entry),
 * chi ton tai trong 1 lan goi FsmMode_Run. */
typedef enum {
	INIT = 0,            /* khoi dong: LCD hien de tai, 2 tuyen DO */

	AUTO_INIT,
	AUTO_RED1_GREEN2,
	AUTO_RED1_AMBER2,
	AUTO_GREEN1_RED2,
	AUTO_AMBER1_RED2,

	MAN_INIT,
	MAN_RED1_GREEN2,
	MAN_RED1_AMBER2,     /* dang doi lane: tuyen 2 vang 3 s roi sang MAN_GREEN1_RED2 */
	MAN_GREEN1_RED2,
	MAN_AMBER1_RED2,     /* dang doi lane: tuyen 1 vang 3 s roi sang MAN_RED1_GREEN2 */

	TUNE_INIT,
	TUNE_RED_GREEN,      /* chinh XANH, DO = XANH + VANG tu tinh */
	TUNE_RED_AMBER,      /* chinh VANG, DO = XANH + VANG tu tinh */
	TUNE_SAVED           /* hien SAVED, 2 tuyen DO, het 2 s ve auto */
} SystemState;

/* Che do lon */
typedef enum {
	MODE_BOOT   = 0,
	MODE_AUTO   = 1,
	MODE_MANUAL = 2,
	MODE_TUNING = 3
} SystemMode;

/* ---------------- Vai tro nut ---------------- */
#define BTN_MODE    BUTTON_1    /* D7  : doi che do o moi trang thai */
#define BTN_VIEW    BUTTON_2    /* D8  : auto   - doi noi dung dong 2 LCD */
#define BTN_LANE    BUTTON_2    /* D8  : manual - doi lane */
#define BTN_INC     BUTTON_2    /* D8  : tuning - tang 1 buoc (giu de tang lien tuc) */
#define BTN_DEC     BUTTON_3    /* D9  : tuning - giam 1 buoc (giu de giam lien tuc) */
#define BTN_STEP    BUTTON_4    /* D10 : tuning - doi buoc chinh +-1 <-> +-10 */
#define BTN_SET     BUTTON_5    /* PC13: tuning - chuyen sang chinh vang / luu */

/* ---------------- Software timer (ID < TIMER_COUNT) ---------------- */
#define TIMER_STATE   0         /* thoi gian cua trang thai hien tai */
#define TIMER_BLINK   1         /* nhay den o che do chinh */

/* ---------------- Thoi gian co dinh (ms) ---------------- */
#define SPLASH_MS          3000
#define MANUAL_AMBER_MS    3000
#define SAVED_MS           2000
#define BLINK_MS           500

SystemState FsmState_Get(void);
void        FsmState_Set(SystemState state);
SystemMode  FsmState_GetMode(void);               /* che do lon cua trang thai hien tai */
SystemMode  FsmState_ToMode(SystemState state);   /* trang thai -> che do lon */

#endif /* FSM_STATE_H */
