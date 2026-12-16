
#include <bur/plctypes.h>
#ifdef __cplusplus
	extern "C"
	{
#endif
#include "DriveLib.h"
#ifdef __cplusplus
	};
#endif

// команды управления (управляющее слово CMDD)
#define CMD_SHUTDOWN 6
#define CMD_SWITCH_ON 7
#define CMD_ENABLE 15

// Состояние преобразователя (статусное слово ETAD)
#define STATE_SWITCHED_ON 35
#define STATE_READY 33
#define STATE_DISABLED 64



void DriveStateMachine(struct DriveStateMachine* inst)
{
	UINT mask = inst->state & 0x6f;
	if(inst->enable){
		switch(mask){
			case STATE_DISABLED:
				inst->command = CMD_SHUTDOWN;
				break;
			
			case STATE_SWITCHED_ON:
				inst->command = CMD_SWITCH_ON;
				break;
			
			case STATE_READY:
				inst->command = CMD_ENABLE;
				break;		
		}
	}
	else{
		inst->command = CMD_SHUTDOWN;
	}
}
