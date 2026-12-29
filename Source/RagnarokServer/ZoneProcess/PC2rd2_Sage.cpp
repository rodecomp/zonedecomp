// PC2rd2_Sage.obj: the Sage's Land Protector (base build PDB).
#include "PC.h"
#include "CharacterMgr.h"
#include "Character.h"
#include "ZoneSkillGroupUniqueIDGenerator.h"
#include "ZoneEnums.h"
#include <mmsystem.h>

void SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM(CPC* const in_cpPlayer, int in_SKID, int in_ITID, int in_Count);

// CPC's flag that skips the item check (+0xa14), not declared in PC.h yet

// OFFSET: 0x004B8A52
// FUNCTION: fn_04550
bool IsOn_SA_LANDPROTECTOR(CCharacter* in_cpCharacter)
{
	int xPos;
	int yPos;
	in_cpCharacter->GetParameterValue(VAR_CURXPOS, xPos);
	in_cpCharacter->GetParameterValue(VAR_CURYPOS, yPos);
	return CCharacterMgr::GetObj()->GetSkill(SKID_SA_LANDPROTECTOR, xPos, yPos, in_cpCharacter->GetMapRes()) ? true : false;
}

// OFFSET: 0x004B8A98
// FUNCTION: fn_04551
void CPC::SA_LANDPROTECTOR(int in_SKLevel, int in_SPCost, int in_xPos, int in_yPos, int in_Duration)
{
	if (in_SPCost != 0 && ((CPC*)(this))->m_characterInfo.noJamstone == 0 && GetEffective(EFST_INTOABYSS, 0) == 0)
	{
		ITEMID itemID = 715;
		if (GetItemCount(itemID) <= 0)
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM(this, SKID_SA_LANDPROTECTOR, itemID, 1);
			return;
		}
		itemID = 717;
		if (GetItemCount(itemID) <= 0)
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM(this, SKID_SA_LANDPROTECTOR, itemID, 1);
			return;
		}
	}
	UpdateParameterValue(VAR_SP, -in_SPCost);
	ResetEffective(EFST_GROUNDMAGIC, 0);
	DelSpecialZoneList();
	unsigned long accountID = GetAccountID();
	int range;
	if (in_SKLevel == 5)
		range = 11;
	else
		range = (in_SKLevel >= 3) * 2 + 7;
	int half = range / 2;
	const int start = -half;
	int created = 0;
	unsigned int groupID = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
	for (int x = start; x <= half; x++)
	{
		for (int y = start; y <= half; y++)
		{
			if (CCharacterMgr::GetObj()->CreateSkill2(groupID, in_xPos + x, in_yPos + y, m_mapRes, 157, accountID,
				timeGetTime() + in_Duration, (short)in_SKLevel, SKID_SA_LANDPROTECTOR, 1, 0, 0, -1))
				created++;
		}
	}
	if (created > 0 && in_SPCost != 0)
	{
		ConsumeItemForSkill(715, 1);
		ConsumeItemForSkill(717, 1);
	}
}
