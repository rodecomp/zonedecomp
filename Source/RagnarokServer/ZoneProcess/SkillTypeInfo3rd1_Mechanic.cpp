// SkillTypeInfo3rd1_Mechanic.obj: the Mechanic's skills' cast conditions, messages and value tables (base build PDB). The getters are generated from the

#include "../shared/AegisChanges.h"
#include "../../common/packet.h"
#include "GameNames.h"
#include <vector>
#include "PC.h"
#include "Actor.h"
#include "SkillTypeInfo2.h"
#include "Character.h"
#include "CharacterMgr.h"
#include "CInstantVar.h"
#include "IVItItem.h"
#include "ITP.h"
#include "ITPMgr.h"
#include "MapRes.h"
#include "MSG_TYPE.h"
#include "SectionMgr.h"
#include "Skill.h"
#include "SkillOperationAsb7.h"
#include "NPC.h"
#include "ZoneProcessStuff.h"
#include "ZoneEnums.h"
#include "Skills/SK_NC_ACCELERATION.h"
#include "Skills/SK_NC_ANALYZE.h"
#include "Skills/SK_NC_ARMSCANNON.h"
#include "Skills/SK_NC_AXEBOOMERANG.h"
#include "Skills/SK_NC_AXETORNADO.h"
#include "Skills/SK_NC_BOOSTKNUCKLE.h"
#include "Skills/SK_NC_B_SIDESLIDE.h"
#include "Skills/SK_NC_COLDSLOWER.h"
#include "Skills/SK_KO_HAPPOKUNAI.h"
#include "Skills/SK_NC_DISJOINT.h"
#include "Skills/SK_NC_EMERGENCYCOOL.h"
#include "Skills/SK_NC_FAW.h"
#include "Skills/SK_NC_FLAMELAUNCHER.h"
#include "Skills/SK_NC_HOVERING.h"
#include "Skills/SK_NC_INFRAREDSCAN.h"
#include "Skills/SK_NC_MADOGEAR.h"
#include "Skills/SK_NC_MADOLICENCE.h"
#include "Skills/SK_NC_MAGICDECOY.h"
#include "Skills/SK_NC_MAGNETICFIELD.h"
#include "Skills/SK_NC_MAINFRAME.h"
#include "Skills/SK_NC_NEUTRALBARRIER.h"
#include "Skills/SK_NC_PILEBUNKER.h"
#include "Skills/SK_NC_REPAIR.h"
#include "Skills/SK_NC_RESEARCHFE.h"
#include "Skills/SK_NC_SELFDESTRUCTION.h"
#include "Skills/SK_NC_SHAPESHIFT.h"
#include "Skills/SK_NC_SILVERSNIPER.h"
#include "Skills/SK_NC_STEALTHFIELD.h"
#include "Skills/SK_NC_TRAININGAXE.h"
#include "Skills/SK_NC_VULCANARM.h"

#include <algorithm>
#include <set>
#include "SkillTypeInfoMgr.h"
#include "ESTATE_FROSTMISTY.h"
#include "Skills/SK_NC_FAW.h"
#include "Skills/SK_NC_F_SIDESLIDE.h"
#include "Skills/SK_KO_BAKURETSU.h"
#include "Skills/SK_GN_CARTCANNON.h"
void SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM(CPC* const in_cpPlayer, int in_SKID, int in_ITID, int in_Count);
void SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_EQUIPMENT(CPC* const in_cpPlayer, int in_SKID, int in_ITID);
namespace
{
std::vector<int> InitBlockTargetMadogearSKIDTbl()
{
	std::vector<int> table;
	table.push_back(28);
	table.push_back(29);
	table.push_back(30);
	table.push_back(0x802);
	table.push_back(0x803);
	return table;
}

std::set<int> InitUseableMadogearSkillTBL()
{
	std::set<int> table;
	for (int skill = SKID_NC_MADOLICENCE; skill <= 0x8eb; ++skill)
		table.insert(skill);
	const std::vector<int> others = { SKID_MC_VENDING, SKID_MC_IDENTIFY, SKID_MC_CHANGECART, SKID_MC_CARTDECORATE, SKID_MC_CARTREVOLUTION, SKID_MC_LOUD, SKID_MC_MAMMONITE,
		SKID_WS_CARTBOOST, SKID_WS_MELTDOWN, SKID_WS_WEAPONREFINE, SKID_WS_OVERTHRUSTMAX, SKID_WS_CARTTERMINATION, SKID_BS_REPAIRWEAPON,
		SKID_BS_HAMMERFALL, SKID_BS_ADRENALINE, SKID_BS_ADRENALINE2, SKID_BS_WEAPONPERFECT, SKID_BS_MAXIMIZE, SKID_BS_OVERTHRUST,
		SKID_NC_MAGMA_ERUPTION };
	std::for_each(others.begin(), others.end(), [&table](int skill) { table.insert(skill); });
	table.insert(0x3f5);
	table.insert(SKID_AL_TELEPORT);
	return table;
}
}
static int CoolingDeviceList[3] = { 0xaf4, 0xaf9, 0xafa };


// OFFSET: 0x00669C4B
// FUNCTION: fn_15330
inline void SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_EQUIPMENT(CPC* const in_cpPlayer, int in_SKID, int in_ITID)
{
#pragma pack(push, 1)
	struct Units23AckToUseSkill
	{
		unsigned short PacketType;
		unsigned short SKID;
		unsigned long NUM;
		int ITID;  // 14 bytes in ASB7 (0x467054)
		unsigned char result;
		unsigned char cause;
	};
#pragma pack(pop)
	Units23AckToUseSkill packet = { 0 };
	packet.PacketType = HEADER_ZC_ACK_TOUSESKILL;
	packet.result = 0;
	packet.cause = USESKILL_FAIL_NEED_EQUIPMENT;
	packet.SKID = (unsigned short)in_SKID;
	packet.NUM = 1;
	packet.ITID = in_ITID;
	in_cpPlayer->Send(sizeof(packet), (char*)&packet);
}

// OFFSET: 0x00668A9A
// FUNCTION: fn_15297
inline bool SK_NC_FAW::IsFAW(int in_SKID)
{
	if (in_SKID == SKID_AB_CANTO || in_SKID == SKID_AB_CHEAL || in_SKID == SKID_AB_PRAEFATIO || in_SKID == SKID_AB_ORATIO || in_SKID == SKID_AB_EPICLESIS)
		return true;
	return false;
}

// OFFSET: 0x00668ACB
// FUNCTION: fn_15298
bool SK_NC_FAW::IsMyFAW(CPC* in_cpPC, CCharacter* in_cpCharacter)
{
	int skid = 0;
	in_cpCharacter->GetParameterValue(VAR_JOB, skid);
	if (in_cpCharacter->GetType() == NPC_MOB_TYPE && IsFAW(skid))
	{
		return static_cast<CNPC*>(in_cpCharacter)->GetMyCreatorPCAID() == in_cpPC->GetAccountID();
	}
	return false;
}

// OFFSET: 0x006698F8
// FUNCTION: fn_15324
bool SK_NC_MADOGEAR::IsTarget(int in_SKID)
{
	static std::vector<int> BlockTargetMadogearSKIDTbl = InitBlockTargetMadogearSKIDTbl();
	std::vector<int>::iterator it = std::find(BlockTargetMadogearSKIDTbl.begin(), BlockTargetMadogearSKIDTbl.end(), in_SKID);
	if (it != BlockTargetMadogearSKIDTbl.end())
		return false;
	return true;
}

// OFFSET: 0x00668B1F
// FUNCTION: fn_15299
bool SK_NC_MADOGEAR::IsSkillUseable(int in_SKID)
{
	static std::set<int> enableSkill = InitUseableMadogearSkillTBL();
	return enableSkill.find(in_SKID) != enableSkill.end();
}

// OFFSET: 0x0066998A
// FUNCTION: fn_15325
int SK_NC_MADOLICENCE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	case SM_RESET_SKILL:
		sender->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		break;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00667ED2
// FUNCTION: fn_15279
int SK_NC_MADOLICENCE::GetPlusATKamount(int in_SKLevel)
{
	static SK_NC_MADOLICENCE* cpSK_NC_MADOLICENCE = (SK_NC_MADOLICENCE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NC_MADOLICENCE);
	if (in_SKLevel <= 0)
		return 0;
	static STRUCT_SK_INTVALUE* PlusATKamountTbl = (STRUCT_SK_INTVALUE*)cpSK_NC_MADOLICENCE->GetInfo(10009);
	return (PlusATKamountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00667D82
// FUNCTION: fn_15277
int SK_NC_MADOLICENCE::GetMoveSlowPercent(int in_SKLevel)
{
	static SK_NC_MADOLICENCE* cpSK_NC_MADOLICENCE = (SK_NC_MADOLICENCE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NC_MADOLICENCE);
	if (in_SKLevel <= 0)
		return 50;
	static STRUCT_SK_INTVALUE* MoveSlowPercentTbl = (STRUCT_SK_INTVALUE*)cpSK_NC_MADOLICENCE->GetInfo(10010);
	return (MoveSlowPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00668E1E
// FUNCTION: fn_15305
int SK_NC_BOOSTKNUCKLE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (!(ch->GetEffectState() & EFFECTSTATE_MADOGEAR))
	{
		result = 33;
		return 0;
	}
	return 1;
}

// OFFSET: 0x006693A4
// FUNCTION: fn_15317
int SK_NC_PILEBUNKER::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (!(ch->GetEffectState() & EFFECTSTATE_MADOGEAR))
		{
			result = 33;
			return 0;
		}
		// 0x6693dc: also the newer pile bunkers
		if (!((CPC*)ch)->IsCurrentEquipItemID(2, 1549) && !((CPC*)ch)->IsCurrentEquipItemID(2, 0x3e9e)
			&& !((CPC*)ch)->IsCurrentEquipItemID(2, 0x3ea0) && !((CPC*)ch)->IsCurrentEquipItemID(2, 0x3e9f)
			&& !((CPC*)ch)->IsCurrentEquipItemID(2, 0x3eac) && !((CPC*)ch)->IsCurrentEquipItemID(2, 0x3ead)
			&& !((CPC*)ch)->IsCurrentEquipItemID(2, 0x3eae) && !((CPC*)ch)->IsCurrentEquipItemID(2, 0x3edc))
		{
			result = 6;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x0066988A
// FUNCTION: fn_15323
int SK_NC_VULCANARM::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (!(ch->GetEffectState() & EFFECTSTATE_MADOGEAR))
		{
			result = 33;
			return 0;
		}
		if (!((CActor*)ch)->IsExistItem(6145, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_WM_POEMOFNETHERWORLD, 6145, 1);
			result = 70;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x0066904C
// FUNCTION: fn_15310
int SK_NC_FLAMELAUNCHER::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (!(ch->GetEffectState() & EFFECTSTATE_MADOGEAR))
		{
			result = 33;
			return 0;
		}
		if (!((CPC*)ch)->IsCurrentEquipOrHaveItemID(32, 0x85b))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_WM_POEMOFNETHERWORLD, 0x85b, 1);
			result = 70;
			return 0;
		}
		if (!((CActor*)ch)->IsExistItem(6146, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_WM_POEMOFNETHERWORLD, 6146, 1);
			result = 70;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x00668E99
// FUNCTION: fn_15307
int SK_NC_COLDSLOWER::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (!(ch->GetEffectState() & EFFECTSTATE_MADOGEAR))
		{
			result = 33;
			return 0;
		}
		if (!((CActor*)ch)->IsExistItem(6146, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_WM_POEMOFNETHERWORLD, 6146, 1);
			result = 70;
			return 0;
		}
		if (!((CActor*)ch)->IsExistItem(6147, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_WM_POEMOFNETHERWORLD, 6147, 1);
			result = 70;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x00668CC4
// FUNCTION: fn_15302
int SK_NC_ARMSCANNON::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (!(ch->GetEffectState() & EFFECTSTATE_MADOGEAR))
		{
			result = 33;
			return 0;
		}
		if (!((CActor*)ch)->IsExistItem(6146, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_WM_POEMOFNETHERWORLD, 6146, 1);
			result = 70;
			return 0;
		}
		IVItItem* arrow = ((CPC*)ch)->m_pcitemInventoryMgr.GetEquipedArrow();
		if (!arrow || arrow->GetCount() <= 0)
		{
			result = 37;
			return 0;
		}
		CITP* itp = g_itpMgr.GetITP(arrow->m_ID);
		if (!itp || 19 != itp->GetType())
		{
			result = 37;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x00668BAF
// FUNCTION: fn_15300
int SK_NC_ACCELERATION::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (!(ch->GetEffectState() & EFFECTSTATE_MADOGEAR))
		{
			result = 33;
			return 0;
		}
		if (!((CActor*)ch)->IsExistItem(6146, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_NC_ACCELERATION, 6146, 1);
			result = 70;
			return 0;
		}
		if (!((CPC*)ch)->IsCurrentEquipOrHaveItemID(8, 2800) && !((CPC*)ch)->IsCurrentEquipOrHaveItemID(128, 2800))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_EQUIPMENT((CPC*)ch, SKID_NC_ACCELERATION, 2800);
			result = 70;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x006690CF
// FUNCTION: fn_15311
int SK_NC_HOVERING::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (!(ch->GetEffectState() & EFFECTSTATE_MADOGEAR))
		{
			result = 33;
			return 0;
		}
		if (!((CActor*)ch)->IsExistItem(6146, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_WM_POEMOFNETHERWORLD, 6146, 1);
			result = 70;
			return 0;
		}
		if (!((CPC*)ch)->IsCurrentEquipItemID(8, 2801) && !((CPC*)ch)->IsCurrentEquipItemID(128, 2801))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_EQUIPMENT((CPC*)ch, SKID_NC_HOVERING, 2801);
			result = 70;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x00668E47
// FUNCTION: fn_15306
int SK_NC_B_SIDESLIDE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (!((CActor*)ch)->IsExistItem(6146, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_WM_POEMOFNETHERWORLD, 6146, 1);
			result = 70;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x00669561
// FUNCTION: fn_15319
int SK_NC_SELFDESTRUCTION::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (!(ch->GetEffectState() & EFFECTSTATE_MADOGEAR))
		{
			result = 33;
			return 0;
		}
		if (((CPC*)ch)->GetSP() <= 0)
		{
			result = 1;
			return 0;
		}
		if (!((CActor*)ch)->IsExistItem(6146, 3, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_WM_POEMOFNETHERWORLD, 6146, 3);
			result = 70;
			return 0;
		}
		if (!((CPC*)ch)->IsCurrentEquipOrHaveItemID(8, 2802) && !((CPC*)ch)->IsCurrentEquipOrHaveItemID(128, 2802))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_EQUIPMENT((CPC*)ch, SKID_NC_SELFDESTRUCTION, 2802);
			result = 70;
			return 0;
		}
		int baseLevel = 0;
		ch->GetParameterValue(VAR_SP, baseLevel);
		if (baseLevel < 1)
		{
			result = 1;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x00669639
// FUNCTION: fn_15320
int SK_NC_SHAPESHIFT::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (!(ch->GetEffectState() & EFFECTSTATE_MADOGEAR))
		{
			result = 33;
			return 0;
		}
		if (!((CActor*)ch)->IsExistItem(6146, 2, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_WM_POEMOFNETHERWORLD, 6146, 2);
			result = 70;
			return 0;
		}
		if (!((CPC*)ch)->IsCurrentEquipOrHaveItemID(8, 2803) && !((CPC*)ch)->IsCurrentEquipOrHaveItemID(128, 2803))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_EQUIPMENT((CPC*)ch, SKID_NC_SHAPESHIFT, 2803);
			result = 70;
			return 0;
		}
		int stone = GetPropertyStoneItemID(level);
		if (!((CActor*)ch)->IsExistItem(stone, 3, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_WM_POEMOFNETHERWORLD, stone, 3);
			result = 70;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x00668FB8
// FUNCTION: fn_15309
int SK_NC_EMERGENCYCOOL::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (!(ch->GetEffectState() & EFFECTSTATE_MADOGEAR))
		{
			result = 33;
			return 0;
		}
		if (!((CActor*)ch)->IsExistItem(6146, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_WM_POEMOFNETHERWORLD, 6146, 1);
			result = 70;
			return 0;
		}
		if (GetDecOverHeatLimitPointAmount((CPC*)ch) <= 0)
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_EQUIPMENT((CPC*)ch, SKID_NC_EMERGENCYCOOL, 0xaf4);
			result = 70;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x00669176
// FUNCTION: fn_15312
int SK_NC_INFRAREDSCAN::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (!(ch->GetEffectState() & EFFECTSTATE_MADOGEAR))
		{
			result = 33;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x00668C56
// FUNCTION: fn_15301
int SK_NC_ANALYZE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (!(ch->GetEffectState() & EFFECTSTATE_MADOGEAR))
		{
			result = 33;
			return 0;
		}
		if (!((CActor*)ch)->IsExistItem(6146, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_WM_POEMOFNETHERWORLD, 6146, 1);
			result = 70;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x00669256
// FUNCTION: fn_15315
int SK_NC_MAGNETICFIELD::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (!(ch->GetEffectState() & EFFECTSTATE_MADOGEAR))
		{
			result = 33;
			return 0;
		}
		if (!((CActor*)ch)->IsExistItem(6146, 2, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_WM_POEMOFNETHERWORLD, 6146, 2);
			result = 70;
			return 0;
		}
		if (!((CPC*)ch)->IsCurrentEquipOrHaveItemID(8, 2805) && !((CPC*)ch)->IsCurrentEquipOrHaveItemID(128, 2805))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_EQUIPMENT((CPC*)ch, SKID_NC_MAGNETICFIELD, 2805);
			result = 70;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x006692FD
// FUNCTION: fn_15316
int SK_NC_NEUTRALBARRIER::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (!(ch->GetEffectState() & EFFECTSTATE_MADOGEAR))
		{
			result = 33;
			return 0;
		}
		if (!((CActor*)ch)->IsExistItem(6146, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_WM_POEMOFNETHERWORLD, 6146, 1);
			result = 70;
			return 0;
		}
		if (!((CPC*)ch)->IsCurrentEquipOrHaveItemID(8, 2806) && !((CPC*)ch)->IsCurrentEquipOrHaveItemID(128, 2806))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_EQUIPMENT((CPC*)ch, SKID_NC_NEUTRALBARRIER, 2806);
			result = 70;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x006697E3
// FUNCTION: fn_15322
int SK_NC_STEALTHFIELD::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (!(ch->GetEffectState() & EFFECTSTATE_MADOGEAR))
		{
			result = 33;
			return 0;
		}
		if (!((CActor*)ch)->IsExistItem(6146, 2, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_WM_POEMOFNETHERWORLD, 6146, 2);
			result = 70;
			return 0;
		}
		if (!((CPC*)ch)->IsCurrentEquipOrHaveItemID(8, 2808) && !((CPC*)ch)->IsCurrentEquipOrHaveItemID(128, 2808))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_EQUIPMENT((CPC*)ch, SKID_NC_STEALTHFIELD, 2808);
			result = 70;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x00669482
// FUNCTION: fn_15318
int SK_NC_REPAIR::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (target == NULL)
		return 0;
	if (ch->GetType() == PC_TYPE)
	{
		if (!(ch->GetEffectState() & EFFECTSTATE_MADOGEAR))
		{
			result = 33;
			return 0;
		}
		int item = GetMustHaveItem(level);
		if (!((CActor*)ch)->IsExistItem(item, 1, false))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_WM_POEMOFNETHERWORLD, item, 1);
			result = 70;
			return 0;
		}
		if (!((CPC*)ch)->IsCurrentEquipOrHaveItemID(8, 2807) && !((CPC*)ch)->IsCurrentEquipOrHaveItemID(128, 2807))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_EQUIPMENT((CPC*)ch, SKID_NC_REPAIR, 2807);
			result = 70;
			return 0;
		}
	}
	if (!(target->GetEffectState() & EFFECTSTATE_MADOGEAR))
	{
		result = 11;
		return 0;
	}
	return 1;
}

// OFFSET: 0x00669AA0
// FUNCTION: fn_15327
int SK_NC_RESEARCHFE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	return CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
}

// OFFSET: 0x006699C3
// FUNCTION: fn_15326
int SK_NC_MAINFRAME::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
		if (sender->GetType() == PC_TYPE)
		{
			int plus = GetIncDEFamount(skLevel);
			int count = sender->GetInstantVar((CInstantVar::enumVAR)29);
			if (count > 0)
				plus -= GetIncDEFamount(count);
			((CPC*)sender)->m_characterInfo.plusDEF += plus;
			sender->UpdateParameterValue(VAR_ITEMDEFPOWER, 0);
			sender->SetInstantVar((CInstantVar::enumVAR)29, skLevel);
		}
		break;
	case SM_RESET_SKILL:
		if (sender->GetType() == PC_TYPE)
		{
			int count = sender->GetInstantVar((CInstantVar::enumVAR)29);
			if (count > 0)
			{
				((CPC*)sender)->m_characterInfo.plusDEF -= GetIncDEFamount(count);
				sender->UpdateParameterValue(VAR_ITEMDEFPOWER, 0);
				sender->SetInstantVar((CInstantVar::enumVAR)29, 0);
			}
		}
		break;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x006677BB
// FUNCTION: fn_15265
int SK_NC_MAINFRAME::GetIncDEFamount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* IncDEFamountTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (IncDEFamountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00666E49
// FUNCTION: fn_15246
int SK_NC_MAINFRAME::GetAdditionalMaxOverHeatLimitPoint(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* AdditionalMaxOverHeatLimitPointTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	if (in_SKLevel <= 0)
		return 0;
	return (AdditionalMaxOverHeatLimitPointTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066759F
// FUNCTION: fn_15261
int SK_NC_MAINFRAME::GetExpireOverHeatLimitPoint(CPC* in_cpPC)
{
	static SK_NC_MAINFRAME* cpSK_NC_MAINFRAME = (SK_NC_MAINFRAME*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NC_MAINFRAME);
	if (in_cpPC->GetCategoryThirdJob() != JT_MECHANIC)
		return 0;
	unsigned short level = in_cpPC->m_pcSkill.GetSkillLevel(SKID_NC_MAINFRAME, 0);
	return cpSK_NC_MAINFRAME->GetAdditionalMaxOverHeatLimitPoint((short)level) + 150;
}

// OFFSET: 0x0066749D
// FUNCTION: fn_15259
int SK_NC_EMERGENCYCOOL::GetDecOverHeatLimitPointAmount(CPC* in_cpPC) const
{
	int count[3] = { 0 };
	for (int i = 0; i < 3; ++i)
	{
		int itid = CoolingDeviceList[i];
		if (in_cpPC->IsCurrentEquipOrHaveItemID(8, itid))
			++count[i];
		if (in_cpPC->IsCurrentEquipOrHaveItemID(128, itid))
			++count[i];
	}
	if (count[2] > 0)
		return 105;
	if (count[1] > 0)
		return 75;
	if (count[0] > 0)
		return 45;
	return 0;
}

// OFFSET: 0x00667837
// FUNCTION: fn_15266
int SK_NC_NEUTRALBARRIER::GetIncDEForMDEFpercent(int in_SKLevel)
{
	static SK_NC_NEUTRALBARRIER* cpSK_NC_NEUTRALBARRIER = (SK_NC_NEUTRALBARRIER*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NC_NEUTRALBARRIER);
	static STRUCT_SK_INTVALUE* IncDEForMDEFpercentTbl = (STRUCT_SK_INTVALUE*)cpSK_NC_NEUTRALBARRIER->GetInfo(10009);
	return (IncDEForMDEFpercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00668021
// FUNCTION: fn_15281
int SK_NC_TRAININGAXE::GetPlusATKamount(CPC* in_cpPC, short in_WeaponType)
{
	int level = in_cpPC->m_pcSkill.GetSkillLevel(SKID_NC_TRAININGAXE, 0);
	if (level <= 0)
		return 0;
	static SK_NC_TRAININGAXE* cpSK_NC_TRAININGAXE = (SK_NC_TRAININGAXE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NC_TRAININGAXE);
	static STRUCT_SK_INTVALUE* AXE_PlusATKamountTbl = (STRUCT_SK_INTVALUE*)cpSK_NC_TRAININGAXE->GetInfo(10009);
	static STRUCT_SK_INTVALUE* MACE_PlusATKamountTbl = (STRUCT_SK_INTVALUE*)cpSK_NC_TRAININGAXE->GetInfo(10028);
	if (6 == in_WeaponType || 7 == in_WeaponType)
		return (AXE_PlusATKamountTbl)->value.GetValue(level - 1);
	if (8 == in_WeaponType || 9 == in_WeaponType)
		return (MACE_PlusATKamountTbl)->value.GetValue(level - 1);
	return 0;
}

// OFFSET: 0x0066834D
// FUNCTION: fn_15284
int SK_NC_TRAININGAXE::GetPlusHitAmountByAXE(CPC* in_cpPC)
{
	int level = in_cpPC->m_pcSkill.GetSkillLevel(SKID_NC_TRAININGAXE, 0);
	if (level <= 0)
		return 0;
	static SK_NC_TRAININGAXE* cpSK_NC_TRAININGAXE = (SK_NC_TRAININGAXE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NC_TRAININGAXE);
	static STRUCT_SK_INTVALUE* AXE_PlusHitAmountTbl = (STRUCT_SK_INTVALUE*)cpSK_NC_TRAININGAXE->GetInfo(10010);
	return (AXE_PlusHitAmountTbl)->value.GetValue(level - 1);
}

// OFFSET: 0x00668438
// FUNCTION: fn_15285
int SK_NC_TRAININGAXE::GetPlusHitAmountByMACE(CPC* in_cpPC)
{
	int level = in_cpPC->m_pcSkill.GetSkillLevel(SKID_NC_TRAININGAXE, 0);
	if (level <= 0)
		return 0;
	static SK_NC_TRAININGAXE* cpSK_NC_TRAININGAXE = (SK_NC_TRAININGAXE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NC_TRAININGAXE);
	static STRUCT_SK_INTVALUE* MACE_PlusHitAmountTbl = (STRUCT_SK_INTVALUE*)cpSK_NC_TRAININGAXE->GetInfo(10029);
	return (MACE_PlusHitAmountTbl)->value.GetValue(level - 1);
}

// OFFSET: 0x00668262
// FUNCTION: fn_15283
int SK_NC_RESEARCHFE::GetPlusDEFamountByFIREorGROUND(CPC* in_cpPC)
{
	int level = in_cpPC->m_pcSkill.GetSkillLevel(SKID_NC_RESEARCHFE, 0);
	if (level <= 0)
		return 0;
	static SK_NC_RESEARCHFE* cpSK_NC_RESEARCHFE = (SK_NC_RESEARCHFE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NC_RESEARCHFE);
	static STRUCT_SK_INTVALUE* PlusDEFamountTbl = (STRUCT_SK_INTVALUE*)cpSK_NC_RESEARCHFE->GetInfo(10009);
	return (PlusDEFamountTbl)->value.GetValue(level - 1);
}

// OFFSET: 0x00668199
// FUNCTION: fn_15282
int SK_NC_RESEARCHFE::GetPlusATKamountByFIREorGROUND(int in_SKLevel)
{
	static SK_NC_RESEARCHFE* cpSK_NC_RESEARCHFE = (SK_NC_RESEARCHFE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NC_RESEARCHFE);
	static STRUCT_SK_INTVALUE* PlusATKamountTbl = (STRUCT_SK_INTVALUE*)cpSK_NC_RESEARCHFE->GetInfo(10010);
	return (PlusATKamountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00669BAF
// FUNCTION: fn_15329
void SK_NC_FLAMELAUNCHER::OperationATKSuccess(CPC* in_cpPC, int in_SKLevel, CCharacter* in_cpTarget)
{
	static SK_NC_FLAMELAUNCHER* cpSK_NC_FLAMELAUNCHER = (SK_NC_FLAMELAUNCHER*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NC_FLAMELAUNCHER);
	in_cpPC->SetHandicapState(BODY_BURNNING, in_cpTarget, cpSK_NC_FLAMELAUNCHER->GetBURNNINGSuccessPercent(in_SKLevel) * 10, 0,
		cpSK_NC_FLAMELAUNCHER->GetBURNNINGLifeTM(in_SKLevel), 0, 1);
}

// OFFSET: 0x00669AC0
// FUNCTION: fn_15328
void SK_NC_COLDSLOWER::OperationATKSuccess(CPC* in_cpPC, int in_SKLevel, CCharacter* in_cpTarget)
{
	static SK_NC_COLDSLOWER* cpSK_NC_COLDSLOWER = (SK_NC_COLDSLOWER*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NC_COLDSLOWER);
	if (!in_cpPC->SetHandicapState(BODY_FREEZING, in_cpTarget, cpSK_NC_COLDSLOWER->GetFREEZINGSuccessPercent(in_SKLevel) * 10,
		in_cpPC->GetAttackMotionTime() + 500, 0, 0, 0))
	{
		if (GetServerRandom(0, 20000) % 100 < cpSK_NC_COLDSLOWER->GetFROSTMISTYSuccessPercent(in_SKLevel))
			in_cpTarget->SetEffective(EFST_FROSTMISTY, ESTATE_FROSTMISTY::GetDefaultLifeTM(in_cpTarget), 1, 0, 0, 0);
	}
}

// the base build keeps this Init under SK_KO_HAPPOKUNAI's name (ICF with the identical Init of SK_NC_ARMSCANNON)
// FOLDED: fn_15293
void SK_KO_HAPPOKUNAI::Init()
{
	this->AddFlag(0x100);
}

// OFFSET: 0x00668D77
// FUNCTION: fn_15303
int SK_NC_AXEBOOMERANG::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE && !((CActor*)ch)->IsRightWeaponItemClass(6, 7, 24))
	{
		result = 6;
		return 0;
	}
	return 1;
}

// OFFSET: 0x00668DB2
// FUNCTION: fn_15304
int SK_NC_AXETORNADO::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (!((CActor*)ch)->IsRightWeaponItemClass(6, 7, 24))
		{
			result = 6;
			return 0;
		}
		int hp = GetReduceHPamount(level);
		int current = 0;
		ch->GetParameterValue(VAR_HP, current);
		if (current < hp)
		{
			result = 2;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x0066970B
// FUNCTION: fn_15321
int SK_NC_SILVERSNIPER::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		MONSTER_CREATED_BYSKILL* created = ((CPC*)ch)->m_pcSkill.GetMonsterCreatedBySkill(SKID_NC_SILVERSNIPER);
		if (created && created->count >= 2)
		{
			result = 19;
			return 0;
		}
		if (!((CActor*)ch)->IsExistItem(615, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_NC_SILVERSNIPER, 615, 1);
			result = 70;
			return 0;
		}
		if (!((CActor*)ch)->IsExistItem(612, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_NC_SILVERSNIPER, 612, 1);
			result = 70;
			return 0;
		}
		if (!((CActor*)ch)->IsExistItem(998, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_NC_SILVERSNIPER, 998, 1);
			result = 70;
			return 0;
		}
		if (!((CActor*)ch)->IsExistItem(999, 2, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_NC_SILVERSNIPER, 999, 2);
			result = 70;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x006691AE
// FUNCTION: fn_15313
int SK_NC_MAGICDECOY::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		MONSTER_CREATED_BYSKILL* created = ((CPC*)ch)->m_pcSkill.GetMonsterCreatedBySkill(SKID_NC_MAGICDECOY);
		if (created && created->count >= 2)
		{
			result = 19;
			return 0;
		}
		if (!IsExistConditionItem((CPC*)ch))
		{
			result = 3;
			return 0;
		}
		if (!ConsumeItem((CPC*)ch, false, 0))
		{
			result = 3;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x00668A5A
// FUNCTION: fn_15296
bool SK_NC_MAGICDECOY::IsExistConditionItem(CPC* in_cpPC) const
{
	if (((CActor*)in_cpPC)->IsExistItem(0x267, 1, true) && ((CActor*)in_cpPC)->IsExistItem(0x264, 1, true))
		return true;
	return false;
}

// OFFSET: 0x00666D57
// FUNCTION: fn_15244
bool SK_NC_MAGICDECOY::ConsumeItem(CPC* in_cpPC, bool in_bConsume, int in_ITID) const
{
	if (!in_bConsume)
	{
		if (((CActor*)in_cpPC)->IsExistItem(0x3e6, 2, true) && ((CActor*)in_cpPC)->IsExistItem(0x1b8e, 1, true))
			return true;
		return false;
	}
	((CActor*)in_cpPC)->ConsumeItemByUseSkill(0x3e6, 2, true);
	((CActor*)in_cpPC)->ConsumeItemByUseSkill(0x1b8e, 1, true);
	if (in_ITID != 0)
		((CActor*)in_cpPC)->ConsumeItemByUseSkill(in_ITID, 2, true);
	return true;
}

// OFFSET: 0x00667D5C
// FUNCTION: fn_15276
int SK_NC_MAGICDECOY::GetMonsterJob(int in_Value) const
{
	for (int i = 0; i < 4; ++i)
	{
		if (m_MappingDataTbl[i].value == in_Value)
			return m_MappingDataTbl[i].job;
	}
	return 0;
}

// OFFSET: 0x00668F20
// FUNCTION: fn_15308
int SK_NC_DISJOINT::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (target == NULL)
		return 0;
	if (ch->GetType() == PC_TYPE)
	{
		if (!((CActor*)ch)->IsExistItem(0x182a, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_NC_DISJOINT, 0x182a, 1);
			result = 70;
			return 0;
		}
		int skid = 0;
		target->GetParameterValue(VAR_JOB, skid);
		if (target->GetType() != NPC_MOB_TYPE || !SK_NC_FAW::IsFAW(skid))
		{
			result = 11;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x0066880B
// FUNCTION: fn_15292
int SK_NC_PILEBUNKER::GetResetBuffPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ResetBuffPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ResetBuffPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00667329
// FUNCTION: fn_15256
int SK_NC_FLAMELAUNCHER::GetBURNNINGSuccessPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* BURNNINGSuccessPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (BURNNINGSuccessPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006672AD
// FUNCTION: fn_15255
int SK_NC_FLAMELAUNCHER::GetBURNNINGLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* BURNNINGLifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (BURNNINGLifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006670BD
// FUNCTION: fn_15251
int SK_NC_FLAMELAUNCHER::GetApplyRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRadiusRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (ApplyRadiusRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00667041
// FUNCTION: fn_15250
int SK_NC_COLDSLOWER::GetApplyRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRadiusRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ApplyRadiusRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00667647
// FUNCTION: fn_15262
int SK_NC_COLDSLOWER::GetFREEZINGSuccessPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* FREEZINGSuccessPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (FREEZINGSuccessPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006676C3
// FUNCTION: fn_15263
int SK_NC_COLDSLOWER::GetFROSTMISTYSuccessPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* FROSTMISTYSuccessPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (FROSTMISTYSuccessPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00666F49
// FUNCTION: fn_15248
int SK_NC_ARMSCANNON::GetApplyRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRadiusRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ApplyRadiusRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066797C
// FUNCTION: fn_15268
int SK_NC_ACCELERATION::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00667A74
// FUNCTION: fn_15270
int SK_NC_HOVERING::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006671B5
// FUNCTION: fn_15253
int SK_NC_SELFDESTRUCTION::GetApplyRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRadiusRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ApplyRadiusRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066859F
// FUNCTION: fn_15287
int SK_NC_SHAPESHIFT::GetPropertyStoneItemID(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* PropertyStoneItemIDTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (PropertyStoneItemIDTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00667BE8
// FUNCTION: fn_15273
int SK_NC_SHAPESHIFT::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00666ECD
// FUNCTION: fn_15247
int SK_NC_SHAPESHIFT::GetApplyPropertyID(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyPropertyIDTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (ApplyPropertyIDTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00667231
// FUNCTION: fn_15254
int SK_NC_ANALYZE::GetApplySuccessPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplySuccessPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ApplySuccessPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00667421
// FUNCTION: fn_15258
int SK_NC_ANALYZE::GetDecDEForMDEFpercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* DecDEForMDEFpercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (DecDEForMDEFpercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006679F8
// FUNCTION: fn_15269
int SK_NC_ANALYZE::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00667139
// FUNCTION: fn_15252
int SK_NC_MAGNETICFIELD::GetApplyRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRadiusRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ApplyRadiusRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00667523
// FUNCTION: fn_15260
int SK_NC_MAGNETICFIELD::GetEFSTLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* EFSTLifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (EFSTLifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066878F
// FUNCTION: fn_15291
int SK_NC_MAGNETICFIELD::GetReduceSPamountPerSecond(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* Reduce3secSPamountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (Reduce3secSPamountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00667B6C
// FUNCTION: fn_15272
int SK_NC_NEUTRALBARRIER::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00667CE0
// FUNCTION: fn_15275
int SK_NC_STEALTHFIELD::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00668713
// FUNCTION: fn_15290
int SK_NC_STEALTHFIELD::GetReduceSPTime(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ReduceSPTimeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (ReduceSPTimeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066861B
// FUNCTION: fn_15288
int SK_NC_REPAIR::GetRecoveryHPpercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* RecoveryHPpercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (RecoveryHPpercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00667E56
// FUNCTION: fn_15278
int SK_NC_REPAIR::GetMustHaveItem(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* spMustHaveItemTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (spMustHaveItemTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00667900
// FUNCTION: fn_15267
int SK_NC_AXEBOOMERANG::GetKnockBackRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* KnockBackRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (KnockBackRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00668697
// FUNCTION: fn_15289
int SK_NC_AXETORNADO::GetReduceHPamount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ReduceHPamountTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (ReduceHPamountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00666FC5
// FUNCTION: fn_15249
int SK_NC_AXETORNADO::GetApplyRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRadiusRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (ApplyRadiusRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00667FA5
// FUNCTION: fn_15280
int SK_NC_SILVERSNIPER::GetPlusATKamount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* PlusATKamountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (PlusATKamountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00667C64
// FUNCTION: fn_15274
int SK_NC_SILVERSNIPER::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00667AF0
// FUNCTION: fn_15271
int SK_NC_MAGICDECOY::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00668523
// FUNCTION: fn_15286
int SK_NC_MAGICDECOY::GetPlusMATKamount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* PlusMATKamountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (PlusMATKamountTbl)->value.GetValue(in_SKLevel - 1);
}

// the monster by the Magic Decoy's level (linker/CIL.obj .rdata, the base build's values)
const SK_NC_MAGICDECOY::tagMappingData SK_NC_MAGICDECOY::m_MappingDataTbl[4] = { { 0x18d8, 0x7fb }, { 0x18db, 0x7fd }, { 0x18da, 0x7fe }, { 0x18d9, 0x7fc } };

// ICF twins of SK_NC_B_SIDESLIDE::IsSpellConditionGratify (one body at 0x5b00f8 in the base build; npcevent69)
// FOLDED: fn_15306
int SK_NC_F_SIDESLIDE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (!((CActor*)ch)->IsExistItem(6146, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_WM_POEMOFNETHERWORLD, 6146, 1);
			result = 70;
			return 0;
		}
	}
	return 1;
}

// ICF twins of SK_NC_RESEARCHFE::OnMsg (one body at 0x5b0e65 in the base build; npcevent69)
// FOLDED: fn_15327
int SK_NC_TRAININGAXE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	return CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
}

// ICF twins of SK_KO_HAPPOKUNAI::Init (one body at 0x5afe0f in the base build; npcevent69)
// FOLDED: fn_15293
void SK_KO_BAKURETSU::Init()
{
	this->AddFlag(0x100);
}

// FOLDED: fn_15293
void SK_GN_CARTCANNON::Init()
{
	this->AddFlag(0x100);
}

// FOLDED: fn_15293
void SK_NC_ARMSCANNON::Init()
{
	this->AddFlag(0x100);
}

#include "CInstantVar.h"
#include "PCStuff.h"
#include "ITP.h"
#include "PCSkill.h"
#include "Skills/SkillTypeInfoAsb6.h"
#include "SkillTypeInfoAsb6.inl"
#include <time.h>
#include "CharacterMgr.h"
#include "EStateTypeInfo.h"
#include "ITZMsg.h"
#include "Skills/SkillTypeInfoAsb7.h"
#include "SkillTypeInfoAsb7.inl"
#include "Skills/SkillTypeInfoScriptAsb7.h"
namespace SkillStuff
{
void PartyOperation(CPC* in_cpPC, int in_Range, Operation_BT& in_Op, bool in_IncludeSelf);
}

namespace
{
enum
{
	CAUSE_WRONG_WEAPON = 6,
	CAUSE_NO_PARTY = 92,
	CAUSE_NO_PARTNER = 94,
	WEAPON_MUSICAL = 13,
	WEAPON_WHIP = 14
};

struct SEARCHING_ENSEMBLE_PARTYNERoperation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CPC*> m_partners;
	int m_partnerJob;
	int m_SPCost;

	// OFFSET: 0x00661162
	// FUNCTION: fn_15000
	SEARCHING_ENSEMBLE_PARTYNERoperation(CPC* in_cpPC, int in_SPCost) : m_cpPC(in_cpPC), m_partnerJob(0), m_SPCost(in_SPCost)
	{
		if (CPC::GetCategorySecondJob(in_cpPC->m_characterInfo.job) == JT_BARD)
			m_partnerJob = 0x14;
		else if (CPC::GetCategorySecondJob(in_cpPC->m_characterInfo.job) == JT_DANCER)
			m_partnerJob = 0x13;
	}
	virtual void operator()(CActor* in_cpActor) const;
};

// OFFSET: 0x006611DA
// FUNCTION: fn_15001
void SEARCHING_ENSEMBLE_PARTYNERoperation::operator()(CActor* in_cpActor) const
{
	CPC* pc = (CPC*)in_cpActor;
	if (pc == m_cpPC)
		return;
	if (pc->GetEffective(EFST_SIT, 0) != 0)
		return;
	if (m_SPCost > pc->GetSP())
		return;
	if (pc->GetEffective(EFST_ENSEMBLEFATIGUE, 0) != 0)
		return;
	if (m_partnerJob != CPC::GetCategorySecondJob(pc->m_characterInfo.job))
		return;
	m_partners.push_back(static_cast<CPC*>(in_cpActor));
}

// OFFSET: 0x00662203
// FUNCTION: fn_15087
std::pair<bool, int> FindEnsemblePartner(CPC* in_cpPC, int in_SPCost)
{
	if (CPC::GetCategorySecondJob(in_cpPC->m_characterInfo.job) == JT_BARD)
	{
		CITP* weapon = in_cpPC->GetITPEquipedWeapon();
		if (weapon == NULL || weapon->GetClass() != WEAPON_MUSICAL)
			return std::pair<bool, int>(false, CAUSE_WRONG_WEAPON);
	}
	if (CPC::GetCategorySecondJob(in_cpPC->m_characterInfo.job) == JT_DANCER)
	{
		CITP* weapon = in_cpPC->GetITPEquipedWeapon();
		if (weapon == NULL || weapon->GetClass() != WEAPON_WHIP)
			return std::pair<bool, int>(false, CAUSE_WRONG_WEAPON);
	}
	if (in_cpPC->m_groupMember.empty())
		return std::pair<bool, int>(false, CAUSE_NO_PARTY);
	SEARCHING_ENSEMBLE_PARTYNERoperation op(in_cpPC, in_SPCost);
	SkillStuff::PartyOperation(in_cpPC, 4, op, false);
	int partnerAID = 0;
	if (!op.m_partners.empty())
		partnerAID = op.m_partners[0] != NULL ? op.m_partners[0]->GetAccountID() : 0;
	if (partnerAID == 0)
		return std::pair<bool, int>(false, CAUSE_NO_PARTNER);
	return std::pair<bool, int>(true, partnerAID);
}
}

#include "SkillTypeInfoScriptAsb7.inl"
