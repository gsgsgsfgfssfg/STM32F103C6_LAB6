#include "fsm_mode.h"

static SystemMode last_mode = MODE_BOOT;

static uint8_t is_entry_state(SystemState s) {
	return s == AUTO_INIT || s == MAN_INIT || s == TUNE_INIT;
}

void FsmMode_Init(void) {
	/* Khoi dong: 2 tuyen DO (all-red) trong luc LCD hien ten de tai */
	FsmState_Set(INIT);
	Traffic_SetBoth(TL_RED, TL_RED);
	Timer_Set(TIMER_STATE, SPLASH_MS);
	/* LED_ShowValue(MODE_BOOT); */  /* debug khi khong co LCD */
}

void FsmMode_Run(void){
	/* Moi may chi xu ly khi status thuoc nhom cua no. Neu vua chuyen sang trang thai *_INIT
	 * cua may khac thi chay them 1 vong de vao che do moi ngay trong tick nay
	 * (LCD khong bao gio thay trang thai trung gian). Toi da 3 vong. */
	for (uint8_t round = 0; round < 3; round++){
		FsmAuto_Run();
		FsmManual_Run();
		FsmTuning_Run();
		if (!is_entry_state(FsmState_Get())) break;
	}

	/* Su kien nut khong duoc trang thai hien tai dung thi bo, tranh "de danh"
	 * (vd nhan D8 o auto roi sang manual thi bi doi lane ngay) */
	Button_ClearAll();

	SystemMode mode = FsmState_GetMode();
	if (mode != last_mode){
		static const char *name[] = { "BOOT", "AUTO", "MANUAL", "TUNING" };
		last_mode = mode;
		/* LED_ShowValue(mode); */  /* debug khi khong co LCD */
		Log_Printf("[MODE] %s\r\n", name[mode]);
	}
}