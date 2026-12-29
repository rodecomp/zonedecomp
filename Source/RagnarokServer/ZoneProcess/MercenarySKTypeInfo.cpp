// MercenarySKTypeInfo.obj: the mercenaries' copies of the player skills (base build PDB). Init runs the player skill's
// Init, then sets the skill's own ID and its global post delay; OnMsg builds the use message of the skill.
#include "SkillID.h"
#include "CharacterMgr.h"
#include "Character.h"
#include "MSG_TYPE.h"
#include "ZoneEnums.h"
#include "Skills/SK_MA_DOUBLE.h"
#include "Skills/SK_MA_SHOWER.h"
#include "Skills/SK_MA_CHARGEARROW.h"
#include "Skills/SK_MA_SHARPSHOOTING.h"
#include "Skills/SK_ML_PIERCE.h"
#include "Skills/SK_ML_BRANDISH.h"
#include "Skills/SK_ML_SPIRALPIERCE.h"
#include "Skills/SK_MS_BASH.h"
#include "Skills/SK_MS_MAGNUM.h"
#include "Skills/SK_MS_BOWLINGBASH.h"

// OFFSET: 0x005714AA
// FUNCTION: fn_07695
void SK_MA_DOUBLE::Init()
{
	SK_AC_DOUBLE::Init();
	m_SKID = SKID_MA_DOUBLE;
	for (int i = 0; i < 10; i++)
		m_globalPostDelay[i] = 1000;
}

// OFFSET: 0x005716AA
// FUNCTION: fn_07705
int SK_MA_DOUBLE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 9) * 10;
		data.data2 = 100;
		data.data3 = 2;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATKSKILL_TOCHAR_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GET_POSTDELAY:
		if (skLevel >= 1 && skLevel <= 10)
			return m_globalPostDelay[skLevel - 1];
		return 0;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x005714F0
// FUNCTION: fn_07697
void SK_MA_SHOWER::Init()
{
	SK_AC_SHOWER::Init();
	m_SKID = SKID_MA_SHOWER;
	for (int i = 0; i < 10; i++)
		m_globalPostDelay[i] = 1200;
}

// OFFSET: 0x00571824
// FUNCTION: fn_07707
int SK_MA_SHOWER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = (skLevel + 15) * 10;
		data.data4 = par3;
		data.data5 = targetID;
		data.data6 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_GROUNDTYPE_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GET_POSTDELAY:
		if (skLevel >= 1 && skLevel <= 10)
			return m_globalPostDelay[skLevel - 1];
		return 0;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00571487
// FUNCTION: fn_07694
void SK_MA_CHARGEARROW::Init()
{
	SK_AC_CHARGEARROW::Init();
	m_SKID = SKID_MA_CHARGEARROW;
	for (int i = 0; i < 10; i++)
		m_globalPostDelay[i] = 1000;
}

// OFFSET: 0x005715F9
// FUNCTION: fn_07704
int SK_MA_CHARGEARROW::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 150;
		data.data2 = 6;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTACKSKILL_TOCHARACTER_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GET_POSTDELAY:
		if (skLevel >= 1 && skLevel <= 10)
			return m_globalPostDelay[skLevel - 1];
		return 0;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x005714CD
// FUNCTION: fn_07696
void SK_MA_SHARPSHOOTING::Init()
{
	SK_SN_SHARPSHOOTING::Init();
	m_SKID = SKID_MA_SHARPSHOOTING;
	for (int i = 0; i < 10; i++)
		m_globalPostDelay[i] = 2500;
}

// OFFSET: 0x0057175B
// FUNCTION: fn_07706
int SK_MA_SHARPSHOOTING::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 4) * 50;
		data.data2 = 14;
		data.data3 = skLevel * 200 + 300;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SPATTSKILL_TOCHAR22_2_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GETINFO_SKILL:
		return 200;
	case SM_GET_POSTDELAY:
		if (skLevel >= 1 && skLevel <= 10)
			return m_globalPostDelay[skLevel - 1];
		return 0;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0057156D
// FUNCTION: fn_07700
void SK_ML_PIERCE::Init()
{
	SK_KN_PIERCE::Init();
	m_SKID = SKID_ML_PIERCE;
	for (int i = 0; i < 10; i++)
		m_globalPostDelay[i] = 1000;
}

// OFFSET: 0x00571A5B
// FUNCTION: fn_07710
int SK_ML_PIERCE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 10) * 10;
		data.data2 = (skLevel + 20) * 5;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTACKSKILL_TOCHARACTER_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GET_POSTDELAY:
		if (skLevel >= 1 && skLevel <= 10)
			return m_globalPostDelay[skLevel - 1];
		return 0;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0057154A
// FUNCTION: fn_07699
void SK_ML_BRANDISH::Init()
{
	SK_KN_BRANDISHSPEAR::Init();
	m_SKID = SKID_ML_BRANDISH;
	for (int i = 0; i < 10; i++)
		m_globalPostDelay[i] = 1200;
}

// OFFSET: 0x0057197B
// FUNCTION: fn_07709
int SK_ML_BRANDISH::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 5) * 20;
		if (skLevel >= 10)
			data.data2 = 5;
		else if (skLevel >= 7)
			data.data2 = 4;
		else if (skLevel >= 4)
			data.data2 = 3;
		else
			data.data2 = 2;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SPATTACKSKILL_TOCHARACTER_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GET_POSTDELAY:
		if (skLevel >= 1 && skLevel <= 10)
			return m_globalPostDelay[skLevel - 1];
		return 0;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00571590
// FUNCTION: fn_07701
void SK_ML_SPIRALPIERCE::Init()
{
	SK_LK_SPIRALPIERCE::Init();
	m_SKID = SKID_ML_SPIRALPIERCE;
	for (int i = 0; i < 10; i++)
		m_globalPostDelay[i] = 2500;
}

// OFFSET: 0x00571B11
// FUNCTION: fn_07711
int SK_ML_SPIRALPIERCE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 2) * 50;
		data.data2 = 100;
		data.data3 = 5;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GET_POSTDELAY:
		if (skLevel >= 1 && skLevel <= 10)
			return m_globalPostDelay[skLevel - 1];
		return 0;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x005715B3
// FUNCTION: fn_07702
void SK_MS_BASH::Init()
{
	SK_SM_BASH::Init();
	m_SKID = SKID_MS_BASH;
	for (int i = 0; i < 10; i++)
		m_globalPostDelay[i] = 800;
}

// OFFSET: 0x00571BC5
// FUNCTION: fn_07712
int SK_MS_BASH::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 30 + 100;
		data.data2 = (skLevel + 20) * 5;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTACKSKILL_TOCHARACTER_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GET_POSTDELAY:
		if (skLevel >= 1 && skLevel <= 10)
			return m_globalPostDelay[skLevel - 1];
		return 0;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x005715D6
// FUNCTION: fn_07703
void SK_MS_MAGNUM::Init()
{
	SK_SM_MAGNUM::Init();
	m_SKID = SKID_MS_MAGNUM;
	for (int i = 0; i < 10; i++)
		m_globalPostDelay[i] = 1500;
}

// OFFSET: 0x00571D0B
// FUNCTION: fn_07714
int SK_MS_MAGNUM::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 5) * 20;
		data.data2 = data.data1 - 50;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_2_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GETINFO_SKILL:
		return 20 - (skLevel - 1) / 2;
	case SM_GETINFO_SKILL1:
		return (skLevel + 10) * 10;
	case SM_GET_POSTDELAY:
		if (skLevel >= 1 && skLevel <= 10)
			return m_globalPostDelay[skLevel - 1];
		return 0;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

