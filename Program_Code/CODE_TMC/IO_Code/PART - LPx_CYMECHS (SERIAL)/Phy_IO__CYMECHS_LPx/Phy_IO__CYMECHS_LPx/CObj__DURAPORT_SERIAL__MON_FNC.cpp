#include "stdafx.h"

#include "CObj__DURAPORT_SERIAL.h"
#include "CObj__DURAPORT_SERIAL__DEF.h"
#include "CObj__DURAPORT_SERIAL__ALID.h"


// ...
void CObj__DURAPORT_SERIAL::
Mon__STATE_MONITOR(CII_OBJECT__VARIABLE* p_variable,
				   CII_OBJECT__ALARM* p_alarm)
{
	if(iActive__SIM_MODE > 0)
	{
		// BIT STS ...
		sCH__BIT_STS__HOMING_COMPLETE->Set__DATA(STR__ON);
		sCH__BIT_STS__MOTOR_DRIVER_ON->Set__DATA(STR__ON);
		
		sCH__BIT_STS__DOOR_OPENED->Set__DATA(STR__OFF);
		sCH__BIT_STS__DOOR_CLOSED->Set__DATA(STR__ON);

		sCH__BIT_STS__ACTING_CONDITION->Set__DATA(STR__ON);
		sCH__BIT_STS__BACKUP_DATA_CRASH->Set__DATA(STR__OFF);
		sCH__BIT_STS__MAINT_MODE->Set__DATA(STR__OFF);

		sCH__BIT_STS__POD_CLAMPED->Set__DATA(STR__OFF);
		sCH__BIT_STS__POD_UNCLAMPED->Set__DATA(STR__ON);

		sCH__BIT_STS__POD_DOCKED->Set__DATA(STR__OFF);
		sCH__BIT_STS__POD_UNDOCKED->Set__DATA(STR__ON);
		
		sCH__BIT_STS__VACUUM_CONDITION->Set__DATA(STR__OFF);
		
		sCH__BIT_STS__LATCH_CONDITION->Set__DATA(STR__OFF);
		sCH__BIT_STS__UNLATCH_CONDITION->Set__DATA(STR__ON);

		sCH__BIT_STS__ERROR_OCCURRENCE->Set__DATA(STR__OFF);

		sCH__BIT_STS__AMHS_MODE->Set__DATA(STR__OFF);
		sCH__BIT_STS__BCR_USAGE->Set__DATA(STR__OFF);
		sCH__BIT_STS__MAPPING_USAGE->Set__DATA(STR__ON);
		sCH__BIT_STS__AUTO_MODE->Set__DATA(STR__ON);

		sCH__BIT_STS__Load_Unload_SW_USAGE->Set__DATA(STR__ON);
		sCH__BIT_STS__OPEN_CASSETTE_USAGE->Set__DATA(STR__OFF);
		sCH__BIT_STS__LOADPORT_RESERVE->Set__DATA(STR__OFF);

		sCH__BIT_STS__PLACEMENT_SENSOR->Set__DATA(STR__ON);
		sCH__BIT_STS__PRESENCE_SENSOR->Set__DATA(STR__ON);
		sCH__BIT_STS__WAFER_SLIDE_SENSOR->Set__DATA(STR__OFF);
		sCH__BIT_STS__FAN_IO_CONDITION->Set__DATA(STR__ON);

		// BIT INDICATOR ...
		sCH__INDICATOR_STS__LOAD->Set__DATA(STR__OFF);
		sCH__INDICATOR_STS__UNLOAD->Set__DATA(STR__ON);
		sCH__INDICATOR_STS__AUTO->Set__DATA(STR__ON);
		sCH__INDICATOR_STS__MANUAL->Set__DATA(STR__OFF);
		sCH__INDICATOR_STS__RESERVE->Set__DATA(STR__OFF);
		sCH__INDICATOR_STS__BUTTON->Set__DATA(STR__ON);

		//
		sCH__MON_FIRMWARE_VER->Set__DATA("???");
	}

	// ...
	CString ch_data;

	m_nCommSts = ONLINE;


	while(1)
	{
		p_variable->Wait__SINGLE_OBJECT(0.5);


		// ...
		{
			doCH__UPDATE_SYSTEM->Set__DATA(STR__ON);
			doCH__UPDATE_INDICATOR->Set__DATA(STR__ON);
		}

		if(iActive__SIM_MODE > 0)
		{
			m_nCommSts = ONLINE;

			// ...
			{
				ch_data = doCH__OPR_MAINT_MODE_SET->Get__STRING();
				sCH__BIT_STS__MAINT_MODE->Set__DATA(ch_data);
			}

			_Update__SYSTEM_STATUS();
		}

		// ...
		{
			ch_data = sCH__BIT_STS__WAFER_SLIDE_SENSOR->Get__STRING();
			sCH__MON_WFR_SLID_OUT_SNS->Set__DATA(ch_data);

			ch_data = sCH__INDICATOR_STS__LOAD->Get__STRING();
			sCH__MON_LOAD_BTN_SNS->Set__DATA(ch_data);

			ch_data = sCH__INDICATOR_STS__UNLOAD->Get__STRING();
			sCH__MON_UNLOAD_BTN_SNS->Set__DATA(ch_data);
		}

		if(m_nCommSts == ONLINE)				sCH__MON_COMMUNICATION_STATE->Set__DATA(STR__ONLINE);
		else									sCH__MON_COMMUNICATION_STATE->Set__DATA(STR__OFFLINE);

		if(sCH__MON_COMMUNICATION_STATE->Check__DATA(STR__OFFLINE) > 0)
		{
			int alarm_id = ALID__OFFLINE;
			CString r_act;
 				
			p_alarm->Check__ALARM(alarm_id,r_act);
			p_alarm->Post__ALARM(alarm_id);
 		}
	}	
}

void CObj__DURAPORT_SERIAL::
Mon__PROC_RSP_MSG(CII_OBJECT__VARIABLE* p_variable,CII_OBJECT__ALARM* p_alarm)
{
	_Proc__RSP_MSG();
}
