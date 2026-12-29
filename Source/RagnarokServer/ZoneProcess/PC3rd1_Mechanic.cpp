// PC3rd1_Mechanic.obj: the Mechanic's skills that need a unit of their own (base build PDB; Silver Sniper, Magic Decoy,
// Magnetic Field, Stealth Field, Neutral Barrier, Hovering, Shape Shift, Arms Cannon, Flame Launcher, Cold Slower).
// The six cpSK_ pointers the other units read are globals set by a guarded static; the others are function-local
// statics in the base too.
#include "AegisChanges.h"
#include "GameNames.h"
#include "PC.h"
#include "ActorFormula_CommonSupport.h"
#include "CVarLenPacketPtr.h"
#include "NPC.h"
#include "CharacterMgr.h"
#include "MapRes.h"
#include "SectionMgr.h"
#include "MSGpar.h"
#include "PosInfo.h"
#include "ITP.h"
#include "IVItItem.h"
#include "EFFECTIVE_INFO.h"
#include "EStateTypeInfo.h"
#include "EStateTypeInfoMgr.h"
#include "NewPoisonItemInfo.h"
#include "SkillID.h"
#include "SkillTypeInfo.h"
#include "SkillTypeInfo2.h"
#include "SkillTypeInfoMgr.h"
#include "SKILLATTACK_MSG.h"
#include "MSG_TYPE.h"
#include "Skills/SK_NC_FAW.h"
#include "ZoneEnums.h"
#include "ZoneProcessStuff.h"
#include "ZoneSkillGroupUniqueIDGenerator.h"
#include "CInstantVar.h"
#include "ZoneScript.h"
#include "PC3rd2_WandererMinstrel.h"  // PAR_SEGREATE_INT_HIGH
#include "Skills/SK_RK_ABUNDANCE.h"
#include "Skills/SK_GC_CROSSIMPACT.h"
#include "Skills/SK_GC_VENOMIMPRESS.h"
#include "Skills/SK_GC_POISONINGWEAPON.h"
#include "Skills/SK_GC_WEAPONBLOCKING.h"
#include "Skills/SK_GC_WEAPONCRUSH.h"
#include "Skills/SK_GC_VENOMPRESSURE.h"
#include "Skills/SK_GC_POISONSMOKE.h"
#include "Skills/SK_NC_ACCELERATION.h"
#include "Skills/SK_NC_ANALYZE.h"
#include "Skills/SK_NC_AXEBOOMERANG.h"
#include "Skills/SK_NC_AXETORNADO.h"
#include "Skills/SK_NC_BOOSTKNUCKLE.h"
#include "Skills/SK_NC_EMERGENCYCOOL.h"
#include "Skills/SK_NC_PILEBUNKER.h"
#include "Skills/SK_NC_POWERSWING.h"
#include "Skills/SK_NC_REPAIR.h"
#include "Skills/SK_NC_SELFDESTRUCTION.h"
#include "Skills/SK_NC_VULCANARM.h"
#include "Skills/SK_RA_AIMEDBOLT.h"
#include "Skills/SK_RA_FEARBREEZE.h"
#include "ITPMgr.h"
#include "Skill.h"
#include "PCItemInventoryMgr.h"
#include "PCSkill.h"
#include "PCBattle.h"
#include "CBigMonster.h"
#include "Skills/SK_NC_MAGICDECOY.h"
#include "Skills/SK_NC_SILVERSNIPER.h"
#include "Skills/SK_NC_MAGNETICFIELD.h"
#include "Skills/SK_NC_STEALTHFIELD.h"
#include "Skills/SK_NC_NEUTRALBARRIER.h"
#include "Skills/SK_NC_HOVERING.h"
#include "Skills/SK_NC_SHAPESHIFT.h"
#include "Skills/SK_NC_FLAMELAUNCHER.h"
#include "Skills/SK_NC_COLDSLOWER.h"
#include "Skills/SK_NC_ARMSCANNON.h"
#include "PartyBookingPacket.h"
#include <windows.h>
#include <mmsystem.h>
#include <list>
#include <map>
#include <vector>


namespace SkillStuff
{
// OFFSET: 0x0043F640
// FUNCTION: fn_02019
inline const std::vector<CActor*> GetNeighborActorList(CMapRes* in_cpMapRes, int in_xPos, int in_yPos, int in_Range)
{
	std::vector<CActor*> result;
	if (in_cpMapRes == NULL)
		return result;

	NEIGHBORHOOD_SECTION sections;
	sections.section[0] = NULL;
	sections.section[1] = NULL;
	sections.section[2] = NULL;
	sections.section[3] = NULL;
	in_cpMapRes->m_sectionMgr.GetNeighborhoodSections(in_xPos, in_yPos, in_Range, &sections);
	for (int i = 0; i < 4; ++i)
	{
		std::vector<CCharacter*>* const section = sections.section[i];
		if (section == NULL)
			continue;
		for (std::vector<CCharacter*>::iterator it = section->begin(); it != section->end(); ++it)
		{
			CCharacter* ch = *it;
			if (ch == NULL || !ch->IsActor())
				continue;
			int x = 0;
			int y = 0;
			ch->GetParameterValue(VAR_CURXPOS, x);
			ch->GetParameterValue(VAR_CURYPOS, y);
			if (abs(in_xPos - x) <= InstanceCBigMonster()->GetRadius(ch) + in_Range &&
				abs(in_yPos - y) <= InstanceCBigMonster()->GetRadius(ch) + in_Range)
				result.push_back((CActor*)ch);
		}
	}
	return result;
}
}  // namespace SkillStuff

namespace SkillStuff
{
// the functor the skills hand to an area; the 2013 RTTI names it as the base of every *operation
class Operation_BT
{
public:
	virtual void operator()(CActor* in_cpActor) const = 0;
};
// name ours: Gravity's code walks the list that GetNeighborActorList returns in an inlined helper
inline void ForEachActor(const std::vector<CActor*>& in_List, const Operation_BT& in_Operation)
{
	for (std::vector<CActor*>::const_iterator iter = in_List.begin(); iter != in_List.end(); ++iter)
		in_Operation(*iter);
}
}

namespace
{

struct NC_MAGNETICFIELDoperation : public SkillStuff::Operation_BT
{
	// OFFSET: 0x004BC0BE
	// FUNCTION: fn_04606
	virtual void operator()(CActor* in_cpActor) const
	{
		in_cpActor->SetEffective(EFST_MAGNETICFIELD, m_LifeTM, m_SKLevel, m_ReduceSP, 0, 0);
	}
	NC_MAGNETICFIELDoperation(CPC* in_cpPC, int in_LifeTM, int in_SKLevel, int in_ReduceSP)
		: m_cpPC(in_cpPC), m_LifeTM(in_LifeTM), m_SKLevel(in_SKLevel), m_ReduceSP(in_ReduceSP)
	{
	}
private:
	CPC* m_cpPC;
	int m_LifeTM;
	int m_SKLevel;
	int m_ReduceSP;
};

struct NC_ARMSCANNONoperation : public SkillStuff::Operation_BT
{
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor != m_cpPC && in_cpActor->IsTarget(m_cpPC, 0))
			m_targets.push_back(in_cpActor);
	}
	explicit NC_ARMSCANNONoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	// OFFSET: 0x004BD0A0
	// FUNCTION: fn_04618
	void final(int in_SKLevel, int in_Extra, int in_xPos, int in_yPos, int in_Property) const
	{
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_NC_ARMSCANNON;
		msg.msgtype = 1;
		msg.actionType = ACTION_SPLASH;
		msg.m_SKLevel = in_SKLevel;
		msg.skLevel = in_SKLevel;
		msg.m_HitCount = 1;
		msg.m_Cell1 = in_xPos;
		msg.m_Cell2 = in_yPos;
		msg.Property = (char)in_Property;
		for (std::vector<CActor*>::const_iterator it = m_targets.begin(); it != m_targets.end(); ++it)
		{
			CActor* t = *it;
			msg.targetAID = t->GetAccountID();
			int size = 0;
			int factor = 0;  // an unknown size leaves it 0
			t->GetParameterValue(VAR_SCALE, size);
			if (size == 0)
				factor = (int)(m_cpPC->m_characterInfo.clevel * (in_SKLevel * 400 + 300) / 120.0);
			else if (size == 1)
				factor = (int)(m_cpPC->m_characterInfo.clevel * (in_SKLevel * 350 + 300) / 120.0);
			else if (size == 2)
				factor = (int)(m_cpPC->m_characterInfo.clevel * (in_SKLevel + 1) * 300 / 120.0);
			int normal = m_cpPC->GetNormalAttackPower(t, 1, SKID_NC_ARMSCANNON, in_SKLevel, in_Property, 1);  // the cannon ball's
			int mastery = m_cpPC->m_pcSkill.GetPassiveSkillPlusAttackPower(m_cpPC->GetITPEquipedWeapon(), t, SKID_NC_ARMSCANNON);
			int targetProperty = 0;
			t->GetParameterValue(VAR_CURRENTSTATE, targetProperty);
			const int propertyBonus = in_Extra + g_zoneScript.GetAttackPlusPower(targetProperty, in_Property, in_Extra);
			msg.par1 = (__int64)((propertyBonus + mastery + normal) * (factor / 100.0) - m_cpPC->GetModifiedTargetTotalDEF(t));
			CActorFormula_CommonSupport support(m_cpPC);
			msg.par1 = (__int64)(support.GetFinalDamageATKPercent_AfterApplyTargetMDEF(t, SKID_NC_ARMSCANNON) * msg.par1 / 100.0);
			m_cpPC->SkillAttack_Manual(&msg, 100, 100);
		}
	}
private:
	CPC* m_cpPC;
	mutable std::vector<CActor*> m_targets;
};

}  // namespace


// OFFSET: 0x004BCD7B
// FUNCTION: fn_04616
CActor::SKILL_RETURN CPC::NC_SILVERSNIPER(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_NC_SILVERSNIPER* cpSK_NC_SILVERSNIPER = (SK_NC_SILVERSNIPER*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NC_SILVERSNIPER);
	if (m_mapRes != NULL && !m_mapRes->IsMovableCell(in_Data.xPos, in_Data.yPos))
	{
		this->SkillUseAck((unsigned short)in_Data.SKID, 0, false, USESKILL_FAIL);
		return SKILL_RETURN_FAIL_CONDITION;
	}
	int lifeTM = cpSK_NC_SILVERSNIPER->GetLifeTM(in_Data.skLevel);
	int hp = this->GetMaxHP() / 3 + m_characterInfo.clevel * 12 + in_Data.skLevel * 1000;
	CNPC* npc = this->SummonMobBySkill(0x7fa, hp, lifeTM, in_Data.xPos, in_Data.yPos);
	if (npc != NULL)
	{
	npc->m_characterInfo.atk1 += cpSK_NC_SILVERSNIPER->GetPlusATKamount(in_Data.skLevel);
		this->ReduceSPByUseSkill(in_Data.spCost);
		this->ConsumeItemByUseSkill(0x3e6, 1, true);
		this->ConsumeItemByUseSkill(0x3e7, 2, true);
		return SKILL_RETURN_SUCCESS;
	}
	return SKILL_RETURN_FAIL;
}

struct PACKET_ZC_MAKINGARROW_LIST  // 0x1ad: the item IDs follow
{
	short PacketType;
	unsigned short PacketLength;
};

// OFFSET: 0x004BC04E
// FUNCTION: fn_04604
template<>
CVarLenPacketPtr<PACKET_ZC_MAKINGARROW_LIST, 8>::CVarLenPacketPtr()
	: m_Vector(sizeof(PACKET_ZC_MAKINGARROW_LIST))
{
	m_Vector.reserve(sizeof(PACKET_ZC_MAKINGARROW_LIST) + 16);
}

// OFFSET: 0x004BC5CC
// FUNCTION: fn_04611
CActor::SKILL_RETURN CPC::NC_MAGICDECOY(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_NC_MAGICDECOY* cpSK_NC_MAGICDECOY =
		(SK_NC_MAGICDECOY*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NC_MAGICDECOY);
	for (std::list<COMMAND_QUEUE>::iterator it = m_commandQueue.begin(); it != m_commandQueue.end(); ++it)
	{
		if (it->commandID == REMEMBER_SKILL_USEINFO && it->par1 == (unsigned long)in_Data.SKID)
			it->executionTime = 0;
	}
	if (m_mapRes != NULL && !m_mapRes->IsMovableCell(in_Data.xPos, in_Data.yPos))
	{
		this->SkillUseAck((unsigned short)in_Data.SKID, 0, false, USESKILL_FAIL);
		return SKILL_RETURN_FAIL_CONDITION;
	}
	CVarLenPacketPtr<PACKET_ZC_MAKINGARROW_LIST, 8> packet;
	for (int i = 0; i < 4; ++i)
	{
		ITEMID itemID = (ITEMID)cpSK_NC_MAGICDECOY->m_MappingDataTbl[i].value;
		if (this->IsExistItem(itemID, 2, true))
			packet.add((unsigned char*)&itemID, sizeof(itemID));
	}
	const int length = packet.size();
	if ((unsigned int)length > sizeof(PACKET_ZC_MAKINGARROW_LIST))
	{
		this->SetEffective(EFST_NC_MAGICDECOY_OPERATOR, 0x270f, 1, 0, 0, 0);  // the state shuts the item window and sets EFST_STOP
		packet->PacketType = HEADER_ZC_MAKINGARROW_LIST;
		packet->PacketLength = (unsigned short)length;
		this->Send(length, packet);
		COMMAND_QUEUE cq;
		cq.commandID = REMEMBER_SKILL_USEINFO;
		cq.executionTime = timeGetTime() + 0x2bf20;
		cq.par1 = in_Data.SKID;
		cq.par2 = in_Data.skLevel;
		cq.par3 = in_Data.xPos;
		cq.par4 = in_Data.yPos;
		cq.par5 = in_Data.spCost;
		this->InsertCommand(&cq);
		return SKILL_RETURN_SUCCESS;
	}
	return SKILL_RETURN_FAIL;
}

// OFFSET: 0x004BC7AF
// FUNCTION: fn_04612
void CPC::NC_MAGICDECOY_operate(int in_ITID)
{
	static SK_NC_MAGICDECOY* cpSK_NC_MAGICDECOY =
		(SK_NC_MAGICDECOY*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NC_MAGICDECOY);
	if (!this->GetEffective(EFST_NC_MAGICDECOY_OPERATOR, 0))  // no list was sent
	{
		this->AddErrorCnt("PC3rd1_Mechanic.cpp", 146, 4, timeGetTime());
		return;
	}
	this->ResetEffective(EFST_NC_MAGICDECOY_OPERATOR, 0);
	int job = cpSK_NC_MAGICDECOY->GetMonsterJob(in_ITID);
	if (job <= 0)
	{
		this->SkillUseAck(SKID_NC_MAGICDECOY, 0, false, USESKILL_FAIL);
		return;
	}
	COMMAND_QUEUE* found = NULL;
	for (std::list<COMMAND_QUEUE>::iterator it = m_commandQueue.begin(); it != m_commandQueue.end(); ++it)
	{
		if (it->commandID == REMEMBER_SKILL_USEINFO && it->par1 == SKID_NC_MAGICDECOY)
		{
			it->executionTime = 0;
			found = &*it;
		}
	}
	if (found == NULL)
	{
		this->SkillUseAck(SKID_NC_MAGICDECOY, 0, false, USESKILL_FAIL);
		return;
	}
	int level = found->par2;
	int x = found->par3;
	int y = found->par4;
	int spCost = found->par5;
	{
		std::pair<bool, int> r = cpSK_NC_MAGICDECOY->IsSpellConditionGratify2nd(this, NULL, level, spCost);
		if (!r.first)
		{
			this->SkillUseAck(SKID_NC_MAGICDECOY, 0, false, (unsigned char)r.second);
			return;
		}
	}
	int lifeTM = cpSK_NC_MAGICDECOY->GetLifeTM(level);
	int hp = (this->GetMaxSP() + m_characterInfo.clevel * 3 + level * 250) * 4;
	CNPC* npc = this->SummonMobBySkill(job, hp, lifeTM, x, y);
	if (npc != NULL)
	{
		npc->m_characterInfo.atk2 += cpSK_NC_MAGICDECOY->GetPlusMATKamount(level);
		this->ReduceSPByUseSkill(spCost);
		cpSK_NC_MAGICDECOY->ConsumeItem(this, true, in_ITID);
	}
}


// OFFSET: 0x004BC986
// FUNCTION: fn_04613
CActor::SKILL_RETURN CPC::NC_MAGNETICFIELD(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_NC_MAGNETICFIELD* cpSK_NC_MAGNETICFIELD = (SK_NC_MAGNETICFIELD*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NC_MAGNETICFIELD);
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->ConsumeItemByUseSkill(0x1802, 2, true);
	this->Broadcast_ZC_NOTIFY_SKILL2(this->GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);
	NC_MAGNETICFIELDoperation operation(this, cpSK_NC_MAGNETICFIELD->GetEFSTLifeTM(in_Data.skLevel), in_Data.skLevel,
		cpSK_NC_MAGNETICFIELD->GetReduceSPamountPerSecond(in_Data.skLevel));
	int radius = cpSK_NC_MAGNETICFIELD->GetApplyRadiusRange(in_Data.skLevel);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(m_mapRes, m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, radius), operation);
	return SKILL_RETURN_SUCCESS;
}


// OFFSET: 0x004BCEC3
// FUNCTION: fn_04617
CActor::SKILL_RETURN CPC::NC_STEALTHFIELD(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_NC_STEALTHFIELD* cpSK_NC_STEALTHFIELD = (SK_NC_STEALTHFIELD*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NC_STEALTHFIELD);
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->ConsumeItemByUseSkill(0x1802, 2, true);
	this->ResetEffective(EFST_NEUTRALBARRIER_MASTER, 0);
	this->ResetEffective(EFST_STEALTHFIELD_MASTER, 0);
	int lifeTM = cpSK_NC_STEALTHFIELD->GetLifeTM(in_Data.skLevel);
	int x = m_pathInfo.m_moveInfo.xPos;
	int y = m_pathInfo.m_moveInfo.yPos;
	int count = 0;
	unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
	for (int i = -2; i <= 2; ++i)
	{
		for (int j = -2; j <= 2; ++j)
		{
			CSkill* skill = CCharacterMgr::GetObj()->CreateSkill2(group, x + i, y + j, m_mapRes, 0xe3,
				this->GetAccountID(), timeGetTime() + lifeTM + 0x2710, (short)in_Data.skLevel,
				(unsigned short)in_Data.SKID, 1, 0, 0, -1);
			if (skill != NULL)
			{
				++count;
				m_pcSkill.AddPlayingSkill(skill->GetAccountID(), i, j);
			}
		}
	}
	if (count > 0)
	{
		this->SetEffective(EFST_STEALTHFIELD_MASTER, lifeTM, in_Data.skLevel, cpSK_NC_STEALTHFIELD->GetReduceSPTime(in_Data.skLevel), 0, 0);
		return SKILL_RETURN_SUCCESS;
	}
	return SKILL_RETURN_FAIL;
}

// OFFSET: 0x004BCABE
// FUNCTION: fn_04614
CActor::SKILL_RETURN CPC::NC_NEUTRALBARRIER(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_NC_NEUTRALBARRIER* cpSK_NC_NEUTRALBARRIER =
		(SK_NC_NEUTRALBARRIER*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NC_NEUTRALBARRIER);
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->ConsumeItemByUseSkill(0x1802, 1, true);
	int lifeTM = cpSK_NC_NEUTRALBARRIER->GetLifeTM(in_Data.skLevel);
	int x = m_pathInfo.m_moveInfo.xPos;
	int y = m_pathInfo.m_moveInfo.yPos;
	this->ResetEffective(EFST_NEUTRALBARRIER_MASTER, 0);
	this->ResetEffective(EFST_STEALTHFIELD_MASTER, 0);
	int count = 0;
	unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
	for (int i = -2; i <= 2; ++i)
	{
		for (int j = -2; j <= 2; ++j)
		{
			CSkill* skill = CCharacterMgr::GetObj()->CreateSkill2(group, x + i, y + j, m_mapRes, 0xe2,
				this->GetAccountID(), timeGetTime() + lifeTM + 0x2710, (short)in_Data.skLevel,
				(unsigned short)in_Data.SKID, 1, 0, 0, -1);
			if (skill != NULL)
			{
				++count;
				m_pcSkill.AddPlayingSkill(skill->GetAccountID(), i, j);
			}
		}
	}
	if (count > 0)
	{
		this->SetEffective(EFST_NEUTRALBARRIER_MASTER, lifeTM, 1, 0, 0, 0);
		return SKILL_RETURN_SUCCESS;
	}
	return SKILL_RETURN_FAIL;
}


// OFFSET: 0x004BC50E
// FUNCTION: fn_04610
CActor::SKILL_RETURN CPC::NC_HOVERING(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_NC_HOVERING* cpSK_NC_HOVERING = (SK_NC_HOVERING*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NC_HOVERING);
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->ConsumeItemByUseSkill(0x1802, 1, true);
	this->SetEffective(EFST_HOVERING, cpSK_NC_HOVERING->GetLifeTM(in_Data.skLevel), in_Data.skLevel, 0, 0, 0);
	return SKILL_RETURN_SUCCESS;
}


// OFFSET: 0x004BCC89
// FUNCTION: fn_04615
CActor::SKILL_RETURN CPC::NC_SHAPESHIFT(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_NC_SHAPESHIFT* cpSK_NC_SHAPESHIFT = (SK_NC_SHAPESHIFT*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NC_SHAPESHIFT);
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->ConsumeItemByUseSkill(0x1802, 2, true);
	this->ConsumeItemByUseSkill(cpSK_NC_SHAPESHIFT->GetPropertyStoneItemID(in_Data.skLevel), 3, true);
	this->SetEffective(EFST_SHAPESHIFT, cpSK_NC_SHAPESHIFT->GetLifeTM(in_Data.skLevel), in_Data.skLevel,
		cpSK_NC_SHAPESHIFT->GetApplyPropertyID(in_Data.skLevel), 0, 0);
	return SKILL_RETURN_SUCCESS;
}


// OFFSET: 0x004BC0E8
// FUNCTION: fn_04607
CActor::SKILL_RETURN CPC::NC_ARMSCANNON(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_NC_ARMSCANNON* cpSK_NC_ARMSCANNON = (SK_NC_ARMSCANNON*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NC_ARMSCANNON);
	short atk = 0;
	int prop = 0;
	IVItItem* arrow = m_pcitemInventoryMgr.GetEquipedArrow();
	if (arrow != NULL)
	{
		CITP* itp = g_itpMgr.GetITP(arrow->GetID());
		if (itp != NULL)
		{
			itp->GetAttackValue(atk);
			prop = itp->GetProperty();
		}
	}
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->ConsumeItemByUseSkill(0x1802, 1, true);
	int x = 0;
	int y = 0;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, x);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, y);
	int radius = cpSK_NC_ARMSCANNON->GetApplyRadiusRange(in_Data.skLevel);
	NC_ARMSCANNONoperation operation(this);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(m_mapRes, x, y, radius), operation);
	operation.final(in_Data.skLevel, atk, x, y, prop);
	m_pcBattle.CheckConsumedArrow(this->ConsumeEquipedArrow(1));
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004BC3DD
// FUNCTION: fn_04609
CActor::SKILL_RETURN CPC::NC_FLAMELAUNCHER(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data,
	SKILLATTACK_MSG& in_Msg)
{
	static SK_NC_FLAMELAUNCHER* cpSK_NC_FLAMELAUNCHER =
		(SK_NC_FLAMELAUNCHER*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NC_FLAMELAUNCHER);
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->ConsumeItemByUseSkill(0x1802, 1, true);
	PosInfo pos;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, pos.x);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, pos.y);
	MSG_TYPE1_TWODWORD info;
	info.data1 = SKID_NC_FLAMELAUNCHER;
	info.data2 = in_Data.skLevel;
	const int damage = (int)((short)m_characterInfo.clevel * (in_Data.skLevel + 1) * 300 / 150.0);
	const int radius = cpSK_NC_FLAMELAUNCHER->GetApplyRadiusRange(in_Data.skLevel);
	this->SplashAttack2(damage, pos, 0, radius, radius, &info, 1, 100, &pos);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004BC287
// FUNCTION: fn_04608
CActor::SKILL_RETURN CPC::NC_COLDSLOWER(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_NC_COLDSLOWER* cpSK_NC_COLDSLOWER =
		(SK_NC_COLDSLOWER*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NC_COLDSLOWER);
	this->ConsumeItemByUseSkill(0x1802, 1, true);
	this->ConsumeItemByUseSkill(0x1803, 1, true);
	this->ReduceSPByUseSkill(in_Data.spCost);
	int xPos = in_Data.xPos;
	int yPos = in_Data.yPos;
	int radius = cpSK_NC_COLDSLOWER->GetApplyRadiusRange(in_Data.skLevel);
	this->NotifyGroundSkillUsing((unsigned short)in_Data.SKID, (short)in_Data.skLevel, (short)in_Data.xPos,
		(short)in_Data.yPos, timeGetTime());
	int damage = (int)(m_characterInfo.clevel * (in_Data.skLevel + 1) * 300 / 150.0);
	MSG_TYPE2_THREEDWORD info(in_Data.SKID, in_Data.skLevel, 0);
	this->SplashAttack(damage, (short)xPos, (short)yPos, 0, radius, radius, this->GetAccountID(), &info,
		0, 1);
	return SKILL_RETURN_SUCCESS;
}
