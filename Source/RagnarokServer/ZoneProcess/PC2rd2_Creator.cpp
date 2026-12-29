// PC2rd2_Creator.obj: the Creator's Acid Demonstration (base build PDB).
#include "../shared/AegisChanges.h"
#include "GameNames.h"
#include "PC.h"
#include "CharacterMgr.h"
#include "SKILLATTACK_MSG.h"
#include "ZoneProcessStuff.h"
#include "ZoneEnums.h"
#include <string.h>

void SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM(CPC* const in_cpPlayer, int in_SKID, int in_ITID, int in_Count);

// 0x4b8219: Acid Demonstration and the Genetic's Fire Expansion with acid; name ours
// OFFSET: 0x004B8219
// FUNCTION: fn_04544
int AcidDemonstrationDamageAsb7(CPC* in_cpPC, CCharacter* in_cpTarget, int in_SKLevel)
{
	int attack = in_cpPC->GetNormalAttackPower(in_cpTarget, 1, 490, 0, 0, 1);
	const int effect = in_cpTarget->GetEffective(EFST_DEFENDER, 0);
	if (effect != 0)
		attack += attack * (effect * 15 + 5) / -100;
	const int sum = attack + in_cpPC->GetMagicAttackModifiedPower(in_cpTarget, 100, 100, 490, 0);
	int vit = 0;
	in_cpTarget->GetParameterValue(VAR_VIT, vit);
	const int vitLow = vit < 120 ? vit : 120;
	const int vitHigh = vit > 120 ? vit - 120 : 0;
	const float highPart = (float)(vitHigh * sum) / (float)(vit >= 1 ? vit : 1);
	int damage = (int)((highPart + vitLow * sum / 10.0) * 0.7 * in_SKLevel);
	damage -= (in_cpPC->GetModifiedTargetTotalDEF(in_cpTarget) + in_cpPC->GetModifiedTargetTotalMDEF(in_cpTarget)) / 2;
	if (damage < 0)
		damage = 0;
	return in_cpTarget->GetType() == PC_TYPE ? damage / 2 : damage;
}

// OFFSET: 0x004B7E8A
// FUNCTION: fn_04542
int CPC::CR_ACIDDEMONSTRATION(CCharacter* in_cpTarget, int in_SKLevel, int in_HitCount, int in_Chance)
{
	if (GetItemCount(7136) == 0)
	{
		SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM(this, SKID_CR_ACIDDEMONSTRATION, 7136, 1);
		return 0;
	}
	if (GetItemCount(7135) == 0)
	{
		SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM(this, SKID_CR_ACIDDEMONSTRATION, 7135, 1);
		return 0;
	}
	ConsumeItem(7136, 1, 0, 0);
	ConsumeItem(7135, 1, 0, 0);
	const int damage = AcidDemonstrationDamageAsb7(this, in_cpTarget, in_SKLevel);
	SKILLATTACK_MSG msg;
	msg.SKID = SKID_CR_ACIDDEMONSTRATION;
	msg.targetAID = in_cpTarget->GetAccountID();
	msg.m_HitCount = (short)in_HitCount;
	msg.m_SKLevel = (short)in_SKLevel;
	msg.skLevel = (short)in_SKLevel;
	msg.m_Flag = 1;
	msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
	msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
	msg.actionType = ACTION_SKILL;
	msg.par1 = damage;
	msg.msgtype = 1;
	if (SkillAttack(&msg, 100, 100, false) != 0)
	{
		if (GetServerRandom(0, 20000) % 100 < in_Chance)
		{
			CCharacterMgr::GetObj()->SendMsg(NULL, in_cpTarget, CM_DAMAGE_WEAPON, 0, 0, 0, MSGpar::CVar());
			CCharacterMgr::GetObj()->SendMsg(NULL, in_cpTarget, CM_DAMAGE_ARMOR, 0, 0, 0, MSGpar::CVar());
		}
		return 1;
	}
	return 0;
}
