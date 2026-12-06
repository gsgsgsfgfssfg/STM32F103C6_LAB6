#include "display.h"

#define LINE_SIZE   (LCD_COLS + 8)     /* du cho snprintf, LCD chi lay 16 ky tu dau */

/* Lam tron len: con 2.3 s hien 3 -> dem 3, 2, 1 roi doi mau */
static unsigned remaining_s_of(uint8_t timer_id){
	return (unsigned)((Timer_GetRemainingMs(timer_id) + 999) / 1000);
}

static unsigned remaining_s(void){
	return remaining_s_of(TIMER_STATE);
}

static char color_letter(TrafficColor c){
	switch (c){
	case TL_RED:   return 'R';
	case TL_GREEN: return 'G';
	case TL_AMBER: return 'Y';
	default:       return '-';
	}
}

/* Auto, dong 1: "L1:R 07  L2:G 05" - mau va so giay con lai cua moi tuyen */
static void render_auto_lanes(char *buf){
	SystemState state = FsmState_Get();
	unsigned phase = remaining_s();
	unsigned l1 = phase, l2 = phase;
	/* Tuyen dang DO trong luc tuyen kia XANH: con lai = phan xanh con lai + toan bo vang */
	if (state == AUTO_RED1_GREEN2) l1 = phase + Timing_GetAmber();
	if (state == AUTO_GREEN1_RED2) l2 = phase + Timing_GetAmber();
	if (l1 > 99) l1 = 99;                       /* luon 2 chu so (time_red <= 99 nen thuc te khong xay ra) */
	if (l2 > 99) l2 = 99;
	snprintf(buf, LINE_SIZE, "L1:%c %02u  L2:%c %02u",
	         color_letter(Traffic_Get(LANE_1)), l1, color_letter(Traffic_Get(LANE_2)), l2);
}

/* Auto, dong 2: "T:28.5^C H:65.2%" (^ = ky tu do 0xDF trong ROM HD44780) */
static void render_climate(char *buf){
	int16_t  t;
	uint16_t h;
	if (!DHT20_Get(&t, &h)){
		snprintf(buf, LINE_SIZE, "T:--.-" "\xDF" "C H:--.-%%");
		return;
	}
	int at = abs(t);
	snprintf(buf, LINE_SIZE, "T:%s%d.%d" "\xDF" "C H:%u.%u%%",
	         t < 0 ? "-" : "", at / 10, at % 10, h / 10u, h % 10u);
}

/* Auto, dong 2 (sau khi nhan D8): "R:05 Y:02 G:03" - thoi gian dang dung */
static void render_times(char *buf){
	snprintf(buf, LINE_SIZE, "R:%02u Y:%02u G:%02u", Timing_GetRed(), Timing_GetAmber(), Timing_GetGreen());
}

/* Tuning, dong 2: "R:05  Y:02 >G:03" - dau '>' danh dau gia tri dang chinh, DO tu tinh */
static void render_tune_values(char *buf, uint8_t editing_amber){
	uint8_t green = FsmTuning_GetGreen();
	uint8_t amber = FsmTuning_GetAmber();
	snprintf(buf, LINE_SIZE, "R:%02u %cY:%02u %cG:%02u",
	         green + amber,
	         editing_amber ? '>' : ' ', amber,
	         editing_amber ? ' ' : '>', green);
}

static void render(uint8_t row, char *buf){
	switch (FsmState_Get()){
	case INIT:
		snprintf(buf, LINE_SIZE, row == 0 ? "MCU Assignment" : "Traffic Light");
		break;

	case AUTO_INIT:
	case AUTO_RED1_GREEN2:
	case AUTO_RED1_AMBER2:
	case AUTO_GREEN1_RED2:
	case AUTO_AMBER1_RED2:
		if (row == 0)                       render_auto_lanes(buf);
		else if (FsmAuto_GetView() == VIEW_TIMES)   render_times(buf);
		else                                render_climate(buf);
		break;

	case MAN_INIT:
	case MAN_RED1_GREEN2:
	case MAN_GREEN1_RED2:
		if (row == 0) snprintf(buf, LINE_SIZE, "MODE: MANUAL");
		else          snprintf(buf, LINE_SIZE, "L1:%s  L2:%s",
		                       Traffic_Get(LANE_1) == TL_GREEN ? "GRN" : "RED",
		                       Traffic_Get(LANE_2) == TL_GREEN ? "GRN" : "RED");
		break;

	case MAN_RED1_AMBER2:
	case MAN_AMBER1_RED2:
		if (row == 0) snprintf(buf, LINE_SIZE, "SWITCHING LANE");
		else          snprintf(buf, LINE_SIZE, "YELLOW WAIT %us", remaining_s());
		break;

	/* Dong 1: buoc +-1 -> ten cap dang chinh, buoc +-10 -> "CONFIG +-10 UNIT".
	 * Cap dang chinh van thay duoc nho dau '>' o dong 2 va den nhay */
	case TUNE_INIT:
	case TUNE_RED_GREEN:
		if (row == 0) snprintf(buf, LINE_SIZE, FsmTuning_GetStep() == TUNE_STEP_COARSE ? "CONFIG +-10 UNIT" : "TUNE RED-GREEN");
		else          render_tune_values(buf, 0);
		break;

	case TUNE_RED_AMBER:
		if (row == 0) snprintf(buf, LINE_SIZE, FsmTuning_GetStep() == TUNE_STEP_COARSE ? "CONFIG +-10 UNIT" : "TUNE RED-AMBER");
		else          render_tune_values(buf, 1);
		break;

	case TUNE_SAVED:
		if (row == 0) snprintf(buf, LINE_SIZE, "SAVED!");
		else          snprintf(buf, LINE_SIZE, "R%02u G%02u Y%02u", Timing_GetRed(), Timing_GetGreen(), Timing_GetAmber());
		break;

	default:
		buf[0] = '\0';
		break;
	}
}

void Display_Run(void){
	static uint8_t row = 0;
	char line[LINE_SIZE];
	render(row, line);
	LCD_WriteLine(row, line);
	row ^= 1;
}
