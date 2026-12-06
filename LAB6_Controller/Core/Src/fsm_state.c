#include "fsm_state.h"

static SystemState fsm_state = INIT;

SystemState FsmState_Get(void){
	return fsm_state;
}

void FsmState_Set(SystemState state){
	if (state <= TUNE_SAVED) fsm_state = state;
}

SystemMode FsmState_ToMode(SystemState s){
	if (s >= AUTO_INIT && s <= AUTO_AMBER1_RED2) return MODE_AUTO;
	if (s >= MAN_INIT  && s <= MAN_AMBER1_RED2)  return MODE_MANUAL;
	if (s >= TUNE_INIT && s <= TUNE_SAVED)       return MODE_TUNING;
	return MODE_BOOT;
}

SystemMode FsmState_GetMode(void){
	return FsmState_ToMode(fsm_state);
}
