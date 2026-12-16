#include <bur/plctypes.h>
#include <string.h>

#ifdef _DEFAULT_INCLUDES
#include <AsDefault.h>
#endif

void _INIT ProgramInit(void)
{
	AxisX_HW.EncIf1_Typ = ncSDC_ENC16;
	AxisX_HW.DiDoIf_Typ = ncSDC_DIDO;
	AxisX_HW.DrvIf_Typ = ncSDC_DRVSERVO16;

	strcpy(AxisX_HW.EncIf1_Name, "AxisX_EncIf");
	strcpy(AxisX_HW.DrvIf_Name, "AxisX_DrvIf");
	strcpy(AxisX_HW.DiDoIf_Name, "AxisX_DiDoIf");

	AxisX_EncIf.iEncOK = 1;
	AxisX_DrvIf.iDrvOK = 1;
	AxisX_DrvIf.iStatusEnable = 1;
	AxisX_DiDoIf.iDriveReady = 1;

	fb_regulator.dt = 0.002;
	fb_regulator.k_i = 0.16;
	fb_regulator.k_p = 0.0064;
	fb_regulator.max_abs_value = 24.0;

	pwm_period = 200;
	Already_Homed = 1;
	coil_powered = 0;
	AxisX_DrvIf.oSetPos = 0;
}

void _CYCLIC ProgramCyclic(void)
{
	AxisX_EncIf.iLifeCnt++;
	AxisX_DrvIf.iLifeCnt++;
	AxisX_DiDoIf.iLifeCntDriveEnable++;
	AxisX_DiDoIf.iLifeCntDriveReady++;
	AxisX_DiDoIf.iLifeCntNegHwEnd++;
	AxisX_DiDoIf.iLifeCntPosHwEnd++;
	AxisX_DiDoIf.iLifeCntReference++;

	AxisX_EncIf.iActTime = (INT)AsIOTimeCyclicStart();

	/* объединяем реальные и дополнительные концевики */
	iPosHwEnd = realPosHwEnd || extraPosHwEnd;
	iNegHwEnd = realNegHwEnd || extraNegHwEnd;

	axis_X.endswitch_a_reached = iPosHwEnd;
	axis_X.endswitch_b_reached = iNegHwEnd;
	AxisX_DiDoIf.iPosHwEnd = iPosHwEnd;
	AxisX_DiDoIf.iNegHwEnd = iNegHwEnd;

	if (coil_powered)
	{
		coil_pwm_value = 32767;

		/* кнопка 4 меняет направление движения */
		if (direction_button)
		{
			AxisX_DrvIf.oSetPos = 10000;
		}
		else
		{		
			AxisX_DrvIf.oSetPos = -10000;
		}

		fb_regulator.e = (AxisX_DrvIf.oSetPos * 10.0) - axis_X.speed;
		

		FB_Regulator(&fb_regulator);
		axis_X.u = fb_regulator.u;
		axis_X.reset_counter = 0;
		FB_Axis(&axis_X);
	}
	else
	{
		/* питание выключено, ось остановлена */
		coil_pwm_value = 0;
		AxisX_DrvIf.oSetPos = 0;
		fb_regulator.e = 0;
		FB_Regulator(&fb_regulator);
		axis_X.u = 0;
		axis_X.reset_counter = 0;
		FB_Axis(&axis_X);

		/* homing остаётся отключённым после отпускания кнопки 1 */
		Already_Homed = 1;
		k = 0;
	}
}

void _EXIT ProgramExit(void)
{
}