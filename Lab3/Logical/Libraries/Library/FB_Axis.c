
#include <bur/plctypes.h>
#ifdef __cplusplus
	extern "C"
	{
#endif
	#include "Library.h"
#ifdef __cplusplus
	};
#endif
/* TODO: Add your comment here */
void FB_Axis(struct FB_Axis* inst)
{
	INT diff;
	REAL koef;
	REAL pwm_temp;
	// 1. Ñáðîñ ñ÷åò÷èêà
	if (inst->reset_counter)
	{
		inst->reset_counter = 1;
		inst->last_counter = inst->counter;
	}
	else
	{
		inst->reset_counter = 0;
	}
	// 2. Ðàñ÷åò ñêîðîñòè ýíêîäåðà
	diff = inst->counter - inst->last_counter;
	inst->last_counter = inst->counter;
	inst->speed = (REAL)diff * (3000.0 / 24.0) / 0.002;
    
	// 3. Ïðîâåðêà êîíöåâûõ âûêëþ÷àòåëåé
	if ((inst->endswitch_b_reached && inst->u < 0.0) ||
		(inst->endswitch_a_reached && inst->u > 0.0))
	{
		inst->pwm_value = 0;
	}
	else
	{
		// 4. Ïåðåâîä óïðàâëÿþùåãî íàïðÿæåíèÿ â ØÈÌ
		koef = 32767.0 / 24.0;
		pwm_temp = inst->u * koef;

		// Îãðàíè÷åíèå ØÈÌ
		if (pwm_temp > 32767.0)
			pwm_temp = 32767.0;

		if (pwm_temp < -32767.0)
			pwm_temp = -32767.0;

		inst->pwm_value = (INT)pwm_temp;
	}

}
