
#include <bur/plctypes.h>
#ifdef __cplusplus
	extern "C"
	{
#endif
#include "DriveLib.h"
#ifdef __cplusplus
	};
#endif
/* TODO: Add your comment here */
void DoorStateMachine(struct DoorStateMachine* inst)
{
	switch(inst->currentState){
		case ST_INIT:
			inst->currentState = ST_UNKNOWN;
			break;
		case ST_UNKNOWN:
			inst->speed = -100;
			if((inst->direction) && (inst->sw4))
				inst->currentState = ST_CLOSE;
			if(!(inst->direction) && (inst->sw1))
				inst->currentState = ST_OPEN;
			break;
		
		case ST_CLOSE:
			inst->speed = 0;
			if (!inst->direction)
				inst ->currentState = ST_ACC_POS;
			break;
		
		case ST_ACC_NEG:
			inst->speed = -200;
			if (inst->sw2 && inst->direction)
				inst->currentState = ST_NEG;
			if (!(inst->direction))
				inst->currentState = ST_DEC_POS; 
			break;
		
		case ST_NEG:
			inst->speed = -400;
			if(inst->sw3 && inst->direction)
				inst->currentState = ST_DEC_NEG;
			if(!(inst->direction))
				inst->currentState = ST_POS;
			break;
		
		case ST_DEC_NEG:
			inst->speed = -200;
			if(inst->sw4 )
				inst->currentState = ST_CLOSE;
			if(!(inst->direction))
				inst->currentState= ST_ACC_POS;
			break;
		
		case ST_OPEN:
			inst->speed = 0;
			if (inst->direction)
				inst->currentState = ST_ACC_NEG;
			break;
		
		case ST_ACC_POS:
			inst->speed = 200;
			if((inst->sw3) && !(inst->direction) )
				inst->currentState = ST_POS;
			if(inst->direction)
				inst->currentState = ST_DEC_NEG;
			break;
		
		case ST_POS:
			inst->speed = 400;
			if((inst->sw2) && !(inst->direction) )
				inst->currentState = ST_DEC_POS;
			if(inst->direction)
				inst->currentState = ST_NEG;
			break;
		
		case ST_DEC_POS:
			inst->speed = 200;
			if(inst->sw1)
				inst->currentState = ST_OPEN;
			if(inst->direction)
				inst->currentState= ST_ACC_NEG;
			break;
	}
}
