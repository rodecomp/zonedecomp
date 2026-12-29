// SkillTypeInfo3rd1_RuneKnight.obj: the Rune Knight's skills' cast conditions and the Enchant Blade's life table (base build
// PDB).

#include "../shared/AegisChanges.h"
#include "../../common/packet.h"
#include "GameNames.h"
#include "PC.h"
#include "SkillTypeInfo2.h"
#include "CharacterMgr.h"
#include "MSG_TYPE.h"
#include "Character.h"
#include "CITP.h"
#include "PCStuff.h"
#include "ZoneEnums.h"
#include "Skills/SK_RK_ENCHANTBLADE.h"
#include "Skills/SK_RK_IGNITIONBREAK.h"
#include "Skills/SK_RK_HUNDREDSPEAR.h"
#include "Skills/SK_RK_DRAGONBREATH.h"
#include "Skills/SK_RK_WINDCUTTER.h"


#pragma pack(push, 1)
struct AegisRKNeedWeaponClass
{
	unsigned short PacketType;
	unsigned short SKID;
	unsigned long NUM;
	int ITID;  // 14 bytes in ASB7 (0x467054)
	unsigned char result;
	unsigned char cause;
};
#pragma pack(pop)

// OFFSET: 0x00469D55
// FUNCTION: fn_03070
inline void SendPacket_ZC_ACK_TOUSESKILL_NEED_EQUIPPED_WEAPON_CLASS(CPC* const in_cpPlayer, int in_SKID, int in_Class)
{
	AegisRKNeedWeaponClass packet = { 0 };
	packet.PacketType = HEADER_ZC_ACK_TOUSESKILL;
	packet.SKID = (unsigned short)in_SKID;
	packet.NUM = in_Class;
	packet.result = 0;
	packet.cause = USESKILL_FAIL_NEED_EQUIPPED_WEAPON_CLASS;
	in_cpPlayer->Send(sizeof(packet), (char*)&packet);
}

// OFFSET: 0x0066AD9C
// FUNCTION: fn_15368
int SK_RK_ENCHANTBLADE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (target != NULL && target->GetType() == PC_TYPE)
		return 1;
	result = 11;
	return 0;
}

// OFFSET: 0x0066AC10
// FUNCTION: fn_15364
int SK_RK_ENCHANTBLADE::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_RK_ENCHANTBLADE::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_15239
int SK_RK_IGNITIONBREAK::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE && ((CPC*)ch)->GetITPEquipedWeapon() == NULL)
	{
		result = 6;
		return 0;
	}
	return 1;
}

// FOLDED: fn_03157
int SK_RK_IGNITIONBREAK::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0066ADC1
// FUNCTION: fn_15369
int SK_RK_HUNDREDSPEAR::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CITP* itp = ((CPC*)ch)->GetITPEquipedWeapon();
		if (itp == NULL)
		{
			SendPacket_ZC_ACK_TOUSESKILL_NEED_EQUIPPED_WEAPON_CLASS((CPC*)ch, SKID_RK_HUNDREDSPEAR, WEAPONTYPE_SPEAR);
			result = 70;
			return 0;
		}
		const short weaponClass = itp->GetClass();
		if (weaponClass != WEAPONTYPE_SPEAR && weaponClass != WEAPONTYPE_TWOHANDSPEAR)
		{
			SendPacket_ZC_ACK_TOUSESKILL_NEED_EQUIPPED_WEAPON_CLASS((CPC*)ch, SKID_RK_HUNDREDSPEAR, WEAPONTYPE_SPEAR);
			result = 70;
			return 0;
		}
	}
	return 1;
}

// FOLDED: fn_15211
int SK_RK_HUNDREDSPEAR::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0066AD08
// FUNCTION: fn_15366
int SK_RK_DRAGONBREATH::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (!DragonStuff::IsMount(ch->GetEffectState(), DragonStuff::KINDMASK_ALL))
	{
		result = 25;
		return 0;
	}
	return 1;
}

// FOLDED: fn_03159
int SK_RK_DRAGONBREATH::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int spCost, int postionData, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		skilldata.xPos = ((__int64*)postionData)[0];
		skilldata.yPos = ((__int64*)postionData)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, SKID, 0, (int)&skilldata,
			MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, spCost, postionData, MSGpar::CVar());
		break;
	}
	return 0;
}

// ICF twins of SK_RK_IGNITIONBREAK::IsSpellConditionGratify (one body at 0x5b243b in the base build; npcevent69)
// FOLDED: fn_15239
int SK_RK_WINDCUTTER::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE && ((CPC*)ch)->GetITPEquipedWeapon() == NULL)
	{
		result = 6;
		return 0;
	}
	return 1;
}

// Wind Cutter's fear on a hit target: the chance by level (base build: .rdata 0x719b60, right after the
// SkillTypeInfo2.cpp literal). LTCG passes the target in a register and the actor and level on the stack.
void SK_RK_WINDCUTTER::ApplyFEAR(CActor* in_cpActor, CCharacter* in_cpTarget, int in_SKLevel)
{
	static const int FEARPercentTbl[5] = { 50, 70, 90, 110, 130 };
	in_cpActor->SetHandicapState(HEALTH_FEAR, in_cpTarget, FEARPercentTbl[in_SKLevel - 1], 0, 0, 0, 0);
}
