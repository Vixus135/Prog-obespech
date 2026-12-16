/* Automation Studio generated header file */
/* Do not edit ! */

#ifndef _BUR_1797070988_4_
#define _BUR_1797070988_4_

#include <bur/plctypes.h>

/* Constants */
#ifdef _REPLACE_CONST
#else
#endif


/* Variables */
_BUR_LOCAL plcbit Already_Homed;
_BUR_LOCAL plcbit iNegHwEnd;
_BUR_LOCAL plcbit iPosHwEnd;
_BUR_LOCAL unsigned short pwm_period;
_BUR_LOCAL struct FB_Controller fb_controller;
_BUR_LOCAL signed short coil_pwm_value;
_BUR_LOCAL plcbit realNegHwEnd;
_BUR_LOCAL plcbit realPosHwEnd;
_BUR_LOCAL plcbit extraNegHwEnd;
_BUR_LOCAL plcbit extraPosHwEnd;
_BUR_LOCAL plcbit direction_button;
_BUR_LOCAL plcbit coil_powered;
_BUR_LOCAL_RETAIN struct FB_Axis axis_X;
_BUR_LOCAL signed short k;





__asm__(".section \".plc\"");

/* Used IEC files */
__asm__(".ascii \"iecfile \\\"Logical/SDCAxisCtrl_X/Variables.var\\\" scope \\\"local\\\"\\n\"");
__asm__(".ascii \"iecfile \\\"Logical/Libraries/Library/Library.fun\\\" scope \\\"global\\\"\\n\"");

/* Exported library functions and function blocks */

__asm__(".previous");


#endif /* _BUR_1797070988_4_ */

