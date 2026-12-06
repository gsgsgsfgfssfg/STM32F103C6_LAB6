#include "fsm_manual.h"

/* Bat dau doi lane: tuyen dang xanh chuyen vang trong MANUAL_AMBER_MS */
static void enter_switching(SystemState next, TrafficColor lane1, TrafficColor lane2){
	FsmState_Set(next);
	Traffic_SetBoth(lane1, lane2);
	Timer_Set(TIMER_STATE, MANUAL_AMBER_MS);
}

/* Vao trang thai on dinh (1 tuyen XANH): giu nguyen cho den khi nhan D8 doi lane hoac D7 doi che do */
static void enter_stable(SystemState next, TrafficColor lane1, TrafficColor lane2){
	FsmState_Set(next);
	Traffic_SetBoth(lane1, lane2);
}

void FsmManual_Run(void){
	switch (FsmState_Get()){
	case MAN_INIT:
		/* Giu nguyen tuyen dang DO. Tuyen con lai:
		 *   dang XANH -> giu XANH
		 *   dang VANG -> auto dang doi lane do -> tiep tuc doi lane (vang 3s) cho an toan
		 * Ca 2 deu DO (khong xay ra tu auto) -> cho tuyen 2 XANH */
		if (Traffic_Get(LANE_1) == TL_RED){
			if (Traffic_Get(LANE_2) == TL_AMBER) 
				enter_switching(MAN_RED1_AMBER2, TL_RED, TL_AMBER);
			else                                  
				enter_stable(MAN_RED1_GREEN2, TL_RED, TL_GREEN);
		} else {
			if (Traffic_Get(LANE_1) == TL_AMBER) 
				enter_switching(MAN_AMBER1_RED2, TL_AMBER, TL_RED);
			else                                  
				enter_stable(MAN_GREEN1_RED2, TL_GREEN, TL_RED);
		}
		break;

	case MAN_RED1_GREEN2:
		if (Button_IsPressed(BTN_LANE)) 
			enter_switching(MAN_RED1_AMBER2, TL_RED, TL_AMBER);
		break;

	case MAN_RED1_AMBER2:
		/* Dang vang: bo qua BTN_LANE, chi doi khi het 3s */
		if (Timer_IsExpired(TIMER_STATE)) 
			enter_stable(MAN_GREEN1_RED2, TL_GREEN, TL_RED);
		break;

	case MAN_GREEN1_RED2:
		if (Button_IsPressed(BTN_LANE)) 
			enter_switching(MAN_AMBER1_RED2, TL_AMBER, TL_RED);
		break;

	case MAN_AMBER1_RED2:
		if (Timer_IsExpired(TIMER_STATE)) 
			enter_stable(MAN_RED1_GREEN2, TL_RED, TL_GREEN);
		break;

	default:
		return;   /* khong phai trang thai cua che do manual */
	}

	if (Button_IsPressed(BTN_MODE)) 
		FsmState_Set(TUNE_INIT);
}