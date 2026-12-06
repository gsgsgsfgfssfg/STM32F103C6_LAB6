#include "fsm_automatic.h"

static AutoView auto_view = VIEW_CLIMATE;

AutoView FsmAuto_GetView(void){
	return auto_view;
}

/* Vao 1 pha: dat den 2 tuyen va thoi gian cua pha */
static void enter_phase(SystemState next, TrafficColor lane1, TrafficColor lane2, uint8_t seconds){
	FsmState_Set(next);
	Traffic_SetBoth(lane1, lane2);
	Timer_Set(TIMER_STATE, (uint32_t)seconds * 1000u);
}

void FsmAuto_Run(void){
	switch (FsmState_Get()){
	case INIT:
		/* Man hinh khoi dong (fsm_init da dat 2 tuyen DO va TIMER_STATE = 3 s) */
		if (Timer_IsExpired(TIMER_STATE)) FsmState_Set(AUTO_INIT);
		return;                                     /* chua cho doi che do khi dang khoi dong */

	case AUTO_INIT: {
		/* Noi tiep tu den dang sang de khong bao gio XANH -> DO dot ngot.
		 * Tu INIT / TUNE_SAVED (2 tuyen DO) hoac den dang tat -> bat dau tu tuyen 1 DO, tuyen 2 XANH */
		TrafficColor l1 = Traffic_Get(LANE_1);
		TrafficColor l2 = Traffic_Get(LANE_2);
		if      (l1 == TL_GREEN && l2 == TL_RED)   enter_phase(AUTO_GREEN1_RED2, TL_GREEN, TL_RED,   Timing_GetGreen());
		else if (l1 == TL_AMBER && l2 == TL_RED)   enter_phase(AUTO_AMBER1_RED2, TL_AMBER, TL_RED,   Timing_GetAmber());
		else if (l1 == TL_RED   && l2 == TL_AMBER) enter_phase(AUTO_RED1_AMBER2, TL_RED,   TL_AMBER, Timing_GetAmber());
		else                                       enter_phase(AUTO_RED1_GREEN2, TL_RED,   TL_GREEN, Timing_GetGreen());
		break;
	}

	case AUTO_RED1_GREEN2:
		if (Timer_IsExpired(TIMER_STATE)) enter_phase(AUTO_RED1_AMBER2, TL_RED, TL_AMBER, Timing_GetAmber());
		break;

	case AUTO_RED1_AMBER2:
		if (Timer_IsExpired(TIMER_STATE)) enter_phase(AUTO_GREEN1_RED2, TL_GREEN, TL_RED, Timing_GetGreen());
		break;

	case AUTO_GREEN1_RED2:
		if (Timer_IsExpired(TIMER_STATE)) enter_phase(AUTO_AMBER1_RED2, TL_AMBER, TL_RED, Timing_GetAmber());
		break;

	case AUTO_AMBER1_RED2:
		if (Timer_IsExpired(TIMER_STATE)) enter_phase(AUTO_RED1_GREEN2, TL_RED, TL_GREEN, Timing_GetGreen());
		break;

	default:
		return;                                     /* khong phai trang thai cua che do auto */
	}

	/* D8: doi dong 2 LCD (nhiet do/do am <-> thoi gian cai dat). Khong anh huong den den */
	if (Button_IsPressed(BTN_VIEW)){
		auto_view = (auto_view == VIEW_CLIMATE) ? VIEW_TIMES : VIEW_CLIMATE;
		Log_Printf("[AUTO] LCD dong 2: %s\r\n", auto_view == VIEW_TIMES ? "thoi gian" : "nhiet do");
	}

	/* D9, D10, PC13 khong co chuc nang trong che do auto */
	if (Button_IsPressed(BTN_MODE)) FsmState_Set(MAN_INIT);
}