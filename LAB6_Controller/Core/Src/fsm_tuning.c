#include "fsm_tuning.h"

static uint8_t blink_on;
static uint8_t tune_green;                  
static uint8_t tune_amber;
static uint8_t tune_step = TUNE_STEP_FINE;    /* buoc chinh hien tai: 1 hoac 10 */

uint8_t FsmTuning_GetGreen(void) { 
	return tune_green; 
}

uint8_t FsmTuning_GetAmber(void) { 
	return tune_amber; 
}

uint8_t FsmTuning_GetStep(void) { 
	return tune_step;  
}

/* Nhay cap den dang chinh
 * Pha tat: ca 2 tuyen tat. Khong co pha nao 2 tuyen cung duoc di */
static void blink_start(TrafficColor lane2) {
	blink_on = 1;
	Traffic_SetBoth(TL_RED, lane2);
	Timer_Set(TIMER_BLINK, BLINK_MS);
}

static void blink_update(TrafficColor lane2) {
	if (!Timer_IsExpired(TIMER_BLINK)) return;
	Timer_Set(TIMER_BLINK, BLINK_MS);
	blink_on = !blink_on;
	Traffic_SetBoth(blink_on ? TL_RED : TL_OFF, blink_on ? lane2 : TL_OFF);
}

/* Nhan 1 lan hoac dang giu (lap moi 200 ms). Doc ca 2 co de khong co nao bi bo sot */
static uint8_t pressed_or_held(uint8_t btn) {
	uint8_t pressed = Button_IsPressed(btn);
	uint8_t repeat  = Button_IsRepeat(btn);
	return pressed || repeat;
}

/* Tang/giam 'value' theo tune_step sao cho value >= TIME_MIN va value + other <= TIME_RED_MAX
 * Gioi han ngay luc nhap -> khong bao gio tao ra bo thoi gian khong hop le
 * Buoc 10 ma vuot bien thi dung o bien, khong quay vong
 * Tinh bang int de khong tran uint8_t */
static void adjust(uint8_t *value, uint8_t other) {
	int max = TIME_RED_MAX - other;            /* gia tri lon nhat cho phep cua 'value' */
	int v   = *value;
	if (pressed_or_held(BTN_INC)) 
		v = (v + tune_step > max) ? max : v + tune_step;
	if (pressed_or_held(BTN_DEC)) 
		v = (v - tune_step < TIME_MIN) ? TIME_MIN : v - tune_step;
	*value = (uint8_t)v;
}

/* D10: doi buoc +-1 <-> +-10 (giu nguyen khi chuyen tu cap XANH sang cap VANG) */
static void toggle_step(void) {
	if (!Button_IsPressed(BTN_STEP)) return;
	tune_step = (tune_step == TUNE_STEP_FINE) ? TUNE_STEP_COARSE : TUNE_STEP_FINE;
	Log_Printf("[TUNE] buoc chinh +-%u\r\n", tune_step);
}

void FsmTuning_Run(void) {
	switch (FsmState_Get()) {
	case TUNE_INIT:
		/* Chep gia tri dang dung ra ban nhap. Auto van giu gia tri cu cho toi khi luu */
		tune_green = Timing_GetGreen();
		tune_amber = Timing_GetAmber();
		tune_step  = TUNE_STEP_FINE;           /* moi lan vao che do chinh: mac dinh +-1 */
		FsmState_Set(TUNE_RED_GREEN);
		blink_start(TL_GREEN);
		break;

	case TUNE_RED_GREEN:
		toggle_step();                         /* doi buoc truoc -> nhan D10 + D8 cung tick dung buoc moi */
		adjust(&tune_green, tune_amber);
		if (Button_IsPressed(BTN_SET)) {
			FsmState_Set(TUNE_RED_AMBER);
			blink_start(TL_AMBER);
		} else {
			blink_update(TL_GREEN);
		}
		break;

	case TUNE_RED_AMBER:
		toggle_step();
		adjust(&tune_amber, tune_green);
		if (Button_IsPressed(BTN_SET)) {
			/* Timing_Set kiem tra lai rang buoc */
			if (Timing_Set(tune_green, tune_amber))
				Log_Printf("[TUNE] luu: R=%u G=%u A=%u\r\n", Timing_GetRed(), Timing_GetGreen(), Timing_GetAmber());
			/* 2 tuyen DO trong luc hien SAVED (all-red) roi auto bat dau lai tu dau */
			FsmState_Set(TUNE_SAVED);
			Traffic_SetBoth(TL_RED, TL_RED);
			Timer_Set(TIMER_STATE, SAVED_MS);
		} else {
			blink_update(TL_AMBER);
		}
		break;

	case TUNE_SAVED:
		if (Timer_IsExpired(TIMER_STATE)) FsmState_Set(AUTO_INIT);
		return;          /* sap ve auto, bo qua BTN_MODE */

	default:
		return;          /* khong phai trang thai cua che do tuning */
	}

	if (Button_IsPressed(BTN_MODE)) FsmState_Set(AUTO_INIT);   /* thoat, khong luu */
}
