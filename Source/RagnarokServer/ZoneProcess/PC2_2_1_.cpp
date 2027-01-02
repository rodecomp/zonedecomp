// PC2_2_1_.cpp: the unit "PC2_2(1).obj" of the base build: CRACE_INFO::SetRaceInfo and SetRaceInfo_Operator
// (pc60, #269), and CPC's first-class skill dispatch (PC2_2(1).cpp): the 22_1 skill functions, spell casting,
// recovery notices, the skill-summoned monsters and the status helpers PC.cpp calls (pc67, #305).

#include "AegisChanges.h"
#include "GameNames.h"
#include "ScriptFunc.h"
#include "stdafx.h"
#include <string.h>
#include "CRACE_INFO.h"
#include "PC.h"
#include "ActorFormula_CommonSupport.h"
#include "GVar.h"
#include "SkillOperationAsb7.h"
#include "CPCFriendClass.h"
#include "NPC.h"
#include "SkillID.h"
#include "SkillTypeInfo.h"
#include "SkillTypeInfoMgr.h"
#include "Skills/SK_SA_AUTOSPELL.h"
#include "Skills/SK_MO_BLADESTOP.h"
#include "SkillOperationAsb7.h"
#include "MSG_TYPE.h"
#include "MSGpar.h"
#include "PCSkill.h"
#include "CharacterMgr.h"
#include "MapRes.h"
#include "SectionMgr.h"
#include "ITPMgr.h"
#include "Actor.h"
#include "EFFECTIVE_INFO.h"
#include "MonParameterMgr.h"
#include "ZoneProcessStuff.h"
#include "ZoneEnums.h"
#include "PCPacketHandler.h"
#include "PCPacketHandlerPackets.h"
#include "PCItemInventoryMgr.h"
#include "IVItItem.h"
#include "ITP.h"
#include "NPCMercenaryV2.h"
#include "PCBattle.h"
#include "ZoneScript.h"
#include "ITZMsg.h"
#include "SKILLATTACK_MSG.h"
#include "NCriticalErrorLog.h"
#include "PosInfo.h"
#include "CharSkill.h"
#include "ZoneSkillGroupUniqueIDGenerator.h"
#include "Skill.h"
#include "NpcMob.h"
#include "PetDefaultValue.h"
#include "NPCSkill.h"
#include "PACKET_ZC_SKILLMSG.h"
#include "PartyBookingPacket.h"
#include "PACKET_ZC_STARSKILL.h"
#include "MakerRankMgr.h"
#include "PCStuff.h"
#include "CPCFriendClass.h"

#define g_characterMgr (*InstanceCCharacterMgr())

void SendPacket_ZC_NOTIFY_ACT(CCharacter*, unsigned long, unsigned long, unsigned long, int, int, int, short,
	unsigned char, int);
  // CharSkill.cpp

// adds in_Amount to one field of the table of in_Race (in_Option picks the SP-per-attack slot for field 2)

// 0x4a019c
// OFFSET: 0x004A019C
// FUNCTION: fn_04339
void CPC::SetRaceInfo_Operator(const int in_Race, const CRACE_INFO::FIELD_TYPE in_Field, const int in_Value, const int in_Option)
{
	if (in_Race < 0 || in_Race >= CRACE_INFO::RACE_COUNT)
		return;
	switch (in_Field)
	{
	case CRACE_INFO::FIELD_IGNOREDEFCOUNT: m_fvarind_IgnoreDEFCount_Race.Set(in_Race, in_Value); break;
	case CRACE_INFO::FIELD_COMAPERCENT: m_fvarind_ComaPercent_Race.Set(in_Race, in_Value); break;
	case CRACE_INFO::FIELD_SPAMOUNT_KILL: m_fvarind_SPAmount_Kill_Race.Set(in_Race, in_Value); break;
	case CRACE_INFO::FIELD_PLUSDAMAGESELF: m_fvarind_PlusDamageSelf_Race.Set(in_Race, in_Value); break;
	case CRACE_INFO::FIELD_PLUSEXPPERCENT: m_fvarind_PlusEXPPercent_Race.Set(in_Race, in_Value); break;
	case CRACE_INFO::FIELD_PLUSCRIPERCENT: m_fvarind_PlusCRIPercent_Race.Set(in_Race, in_Value); break;
	case CRACE_INFO::FIELD_PLUSMDAMAGEPERCENT: m_fvarind_PlusMDamagePercent_Race.Set(in_Race, in_Value); break;
	case CRACE_INFO::FIELD_IGNOREMDEFPERCENT: m_fvarind_IgnoreMDEFPercent_Race.Set(in_Race, in_Value); break;
	case CRACE_INFO::FIELD_IGNOREDEFPERCENT: m_fvarind_IgnoreDEFPercent_Race.Set(in_Race, in_Value); break;
	case CRACE_INFO::FIELD_SPAMOUNT_ATTACK:
		if (in_Option == 0 || in_Option == 1)
			m_fvarind_SPAmount_Attack_Race[in_Option].Set(in_Race, in_Value);
		break;
	case CRACE_INFO::FIELD_PLUSBYRACE: m_fvarind_PlusDamage_Race.Set(in_Race, in_Value); break;
	case CRACE_INFO::FIELD_RESISTBYRACE: m_fvarind_Tolerance_Race.Set(in_Race, in_Value); break;
	}
}

// 0x4a0154; race 9999 means every race
// OFFSET: 0x004A0154
// FUNCTION: fn_04338
void CPC::SetRaceInfo(const int in_Race, const CRACE_INFO::FIELD_TYPE in_Field, const int in_Value, const int in_Option)
{
	if (in_Option > 1)
		return;
	if (in_Race == RACETYPE_ALL)
	{
		for (int race = 0; race < CRACE_INFO::RACE_COUNT; ++race)
			SetRaceInfo_Operator(race, in_Field, in_Value, in_Option);
	}
	else
		SetRaceInfo_Operator(in_Race, in_Field, in_Value, in_Option);
}

// race 9999 means every race (the 11 of the table)

// --- CPC (PC2_2(1).cpp) ---

// 2005 has this function first in the file; the later zones' text stands further down

// a Devotion source mercenary takes this player's hit: Auto Guard may block it, Defender cuts ranged damage by 20%
// OFFSET: 0x004A764E
// FUNCTION: fn_04492
void CPC::ModifyDamage_EFST_DEVOTION(CNpcMercenary* const merc, int& damage, unsigned long& aid, int a, int b,
	unsigned short skill)
{
	if (merc->GetState() == CHARACTER_STATE_DEAD || m_pcBattle.GetMercenary() != merc)
	{
		ResetEffective(EFST_DEVOTION, 0);
		return;
	}
	int level = merc->GetSKLevel(0x201d);
	if (level == 0)
	{
		ResetEffective(EFST_DEVOTION, 0);
		return;
	}
	int range = g_skillTypeInfoMgr.GetAttackRange(SKID_ML_DEVOTION, level);
	if (!merc->IsMyArea(this, range))
	{
		ResetEffective(EFST_DEVOTION, 0);
		return;
	}
	if (!merc->m_bDevotion)
	{
		ResetEffective(EFST_DEVOTION, 0);
		return;
	}
	aid = GetEffective(EFST_DEVOTION, 0);
	if (a == 1)
	{
		int percent = merc->GetEffective(EFST_AUTOGUARD, 0);
		if (percent != 0)
		{
			if (GetServerRandom(0, 20000) % 100 < percent)
			{
				NotifyUseSkill(SKID_ML_AUTOGUARD, merc->GetAccountID(), merc->GetAccountID(), 1, true);
				damage = 0;
				short guardLevel = (unsigned short)merc->GetEffective(EFST_AUTOGUARD, 1);
				int time = g_skillTypeInfoMgr.SendMsg(NULL, SKID_ML_AUTOGUARD, SM_GET_POSTDELAY, guardLevel, 0, 0, MSGpar::CVar());
				SetEffective(EFST_NOACTION, time, 1, 0, 0, 0);
			}
		}
		else if (merc->GetEffective(EFST_DEFENDER, 0) && b)
		{
			damage -= damage * 20 / 100;
		}
	}
	if (skill == 0 && damage != 0)
		NotifyAttackAction(merc, merc, merc, damage, 0);
}

// on a melee hit: the Sage's Auto Spell casts its bolt; else the Monk's Triple Attack (not with a bow-type weapon
// short of 3 arrows), else Sacrifice. Returns 0 when the normal attack is replaced
// OFFSET: 0x004A5FF3
// FUNCTION: fn_04478
int CPC::AttackByAutoSpell(unsigned long in_AID, char in_isRangeAttack)
{
	if (m_mapRes != NULL && m_mapRes->IsItPossible(12))
		return 1;
	unsigned short skill = (unsigned short)GetEffective(EFST_AUTOSPELL, 0);
	if (skill != 0)
	{
		int level = m_pcSkill.GetSkillLevel(SKID_SA_AUTOSPELL, 0);
		int percent = g_skillTypeInfoMgr.SendMsg(this, SKID_SA_AUTOSPELL, SM_GETINFO_SKILL, level, 0, 0, MSGpar::CVar());
		if (GetServerRandom(0, 20000) % 100 >= percent)
			return 1;
		int useLevel = level / 2;
		if (GetEffective(EFST_SOULLINK, 0) == 0x10)
			useLevel = level;
		const int maxLevel = m_pcSkill.GetSkillLevel(skill, 0);
		useLevel = (useLevel > maxLevel) ? maxLevel : useLevel;
		int spCost = g_skillTypeInfoMgr.GetSkillSPCost(skill, (short)useLevel) * 2 / 3;
		if (GetSP() < spCost)
			return 1;
		if (g_skillTypeInfoMgr.GetType(skill) == 2)
		{
			CCharacter* target = g_characterMgr.FastFindCharacter(in_AID);
			if (target != NULL)
			{
				MSG_TYPE1_TWODWORD pos = { 0 };
				pos.data1 = target->GetParameterValue64(VAR_CURXPOS);
				pos.data2 = target->GetParameterValue64(VAR_CURYPOS);
				g_skillTypeInfoMgr.SendMsg(this, skill, SM_USE_SKILL, useLevel, spCost, (int)&pos, MSGpar::CVar());
			}
		}
		else if (!g_skillTypeInfoMgr.IsSkillCategory(skill, 1))
			g_skillTypeInfoMgr.SendMsg(this, skill, SM_USE_SKILL, useLevel, in_AID, spCost, MSGpar::CVar());
		else
		{
			COMMAND_QUEUE command;
			command.commandID = USE_SKILL_IN;
			command.executionTime = timeGetTime();
			command.sender = GetAccountID();
			command.par1 = skill;
			command.par2 = in_AID;
			command.par3 = useLevel;
			command.par4 = spCost;
			InsertCommand(&command);
		}
		return 1;
	}

	if (GetEffective(EFST_SACRIFICE, 0) != 0 && in_isRangeAttack == 0)
	{
		if (GetEffective(EFST_SACRIFICE, 0) <= 1)
			ResetEffective(EFST_SACRIFICE, 0);
		else
			UpdateEffective(EFST_SACRIFICE, -1, 0);
		int level = m_pcSkill.GetSkillLevel(SKID_PA_SACRIFICE, 1);
		g_skillTypeInfoMgr.SendMsg(this, SKID_PA_SACRIFICE, SM_GETINFO_SKILL, level, in_AID, 0, MSGpar::CVar());
		return 0;
	}

	if (GetEffective(EFST_AUTOSHADOWSPELL, 0) != 0)
	{
		const int shadowSkill = GetEffective(EFST_AUTOSHADOWSPELL, 0);
		const int shadowLevel = GetEffective(EFST_AUTOSHADOWSPELL, 1);
		const int milliPercent = GetEffective(EFST_AUTOSHADOWSPELL, 2);
		if (GetServerRandom(0, 20000) % 1000 < milliPercent)
		{
			COMMAND_QUEUE command;
			command.commandID = USE_AUTOSPELL_IN;  // UseAutoSpell; the number is 0x38 in ASB7
			command.executionTime = timeGetTime();
			command.sender = GetAccountID();
			command.par1 = shadowSkill;
			command.par2 = in_AID;
			command.par3 = shadowLevel;
			command.par4 = 0;
			InsertCommand(&command);
		}
	}
	return 1;
}

// true: the triple attack takes the place of the normal one
// OFFSET: 0x0057B9B3
// FUNCTION: fn_07958
bool CPC::AttackByTripleAttack(unsigned long in_AID)
{
	int level = m_pcSkill.GetSkillLevel(SKID_MO_TRIPLEATTACK, 0);
	if (level == 0)
		return false;
	const float rates[4] = { 1.0f, 2.0f, 2.5f, 3.0f };
	const int friendUp = max(0, min(3, GetEffective(EFST_FRIENDUP, 0)));
	if (!((float)(GetServerRandom(0, 20000) % 100) < rates[friendUp] * 30.0f))
		return false;
	CITP* weapon = GetITPEquipedWeapon();
	if (weapon != NULL && (8 == weapon->GetType() || 15 == weapon->GetType()))
	{
		IVItItem* arrow = m_pcitemInventoryMgr.GetEquipedArrow();
		if (arrow == NULL || arrow->GetCount() < 3)
			return false;
	}
	g_skillTypeInfoMgr.SendMsg(this, SKID_MO_TRIPLEATTACK, SM_USE_SKILL, level, in_AID, 0, MSGpar::CVar());
	ResetEffective(EFST_FRIENDUP, 0);
	return true;
}

// the state's val0 is the chance in percent, val1 the level
// OFFSET: 0x0057BAFB
// FUNCTION: fn_07959
void CPC::CastFallingStar()
{
	const int percent = GetEffective(EFST_FALLINGSTAR, 0);
	if (GetServerRandom(0, 20000) % 100 >= percent)
		return;
	const int level = GetEffective(EFST_FALLINGSTAR, 1);
	g_skillTypeInfoMgr.SendMsg(this, SKID_SJ_FALLINGSTAR_ATK, SM_USE_SKILL, level, GetAccountID(), 0, MSGpar::CVar());
}

// OFFSET: 0x004B1B3E
// FUNCTION: fn_04512
void CPC::SetSpellCasting(unsigned short SKID, short SKLevel)
{
	m_pcSkill.m_spellCastingSKID = SKID;
	m_pcSkill.m_spellCastingSKLevel = SKLevel;
	if (0 != m_pcSkill.GetSkillLevel(SKID_SA_FREECAST, 0) || 0 != m_pcSkill.GetSkillLevel(SKID_LG_EXEEDBREAK, 0))
	{
		UpdateParameterValue(VAR_ASPD, 0);
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
	}
}

// a cast is cancelled when the skill allows it (not flag 1 of +0xa8, no +0xd8), or always with force
// OFFSET: 0x004A6327
// FUNCTION: fn_04479
void CPC::CancelCasting(int force)
{
	int SKID = m_pcSkill.m_spellCastingSKID;
	if (SKID != 0)
	{
		CSkillTypeInfo* info = g_skillTypeInfoMgr.SearchSkillTypeInfo((unsigned short)SKID);
		if (!info->IsKeptByCancel())
			goto cancel;
	}
	if (!force)
		return;
cancel:
	SetSpellCasting(0, 0);
	m_magicTargetAID = 0;
	DisableCommand(USE_SKILL_IN);
	DisableCommand(USE_GROUNDSKILL_IN);
#pragma pack(push, 1)
	struct
	{
		short PacketType;
		unsigned long AID;
	} p;  // ZC_DISPEL
#pragma pack(pop)
	p.PacketType = HEADER_ZC_DISPEL;
	p.AID = GetAccountID();
	Send(sizeof(p), (const char*)&p);
	MultiCast((char*)&p, sizeof(p));
}

// the Sage's auto spell list: the bolts the player knows, up to a count the skill level gives
// OFFSET: 0x004A7DA8
// FUNCTION: fn_04500
void CPC::OnAutoSpellList(int skill    )
{
	// 0x4a7da8: the list has as many entries as the player knows spells; no spell points are taken here
	static SK_SA_AUTOSPELL* cpSK_SA_AUTOSPELL = static_cast<SK_SA_AUTOSPELL*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SA_AUTOSPELL));
	const std::vector<int> spells = cpSK_SA_AUTOSPELL->GetSkillList(m_pcSkill.GetSkillLevel((unsigned short)skill, 0));
	std::vector<int> known;
	for (std::vector<int>::const_iterator iter = spells.begin(); iter != spells.end(); ++iter)
	{
		if (0 < m_pcSkill.GetSkillLevel((unsigned short)*iter, 0))
			known.push_back(*iter);
	}
	if (known.size() == 0)
		return;
#pragma pack(push, 1)
	struct PACKET_AUTOSPELLLIST  // 0xafb
	{
		short PacketType;
		short PacketLength;
	};
#pragma pack(pop)
	const unsigned int bytes = known.size() * sizeof(int);
	const int size = sizeof(PACKET_AUTOSPELLLIST) + bytes;
	PACKET_AUTOSPELLLIST* packet = (PACKET_AUTOSPELLLIST*)_malloca(size);
	if (packet == NULL)
		return;
	++m_lockCounter;
	packet->PacketType = 0xafb;
	packet->PacketLength = (short)size;
	memcpy_s(packet + 1, size - sizeof(PACKET_AUTOSPELLLIST), &known[0], bytes);
	Send(packet->PacketLength, (const char*)packet);
	_freea(packet);
}

// OFFSET: 0x004A7318
// FUNCTION: fn_04489
int CPC::IsUsableCellforWaterSkill(int x, int y)
{
	if (m_mapRes == NULL)
		return 0;
	if (m_mapRes->IsWaterCell(x, y))
	{
		if (CCharacterMgr::GetObj()->GetSkill(SKID_SA_LANDPROTECTOR, x, y, m_mapRes) == NULL)
			return 1;
	}
	else
	{
		if (CCharacterMgr::GetObj()->GetSkill(SKID_SA_DELUGE, x, y, m_mapRes) != NULL)
			return 1;
		if (CCharacterMgr::GetObj()->GetSkill(SKID_NJ_SUITON, x, y, m_mapRes) != NULL)
			return 1;
	}
	return 0;
}

// the Devotion targets and the range around the Crusader
// OFFSET: 0x004A7A6E
// FUNCTION: fn_04495
void CPC::NotifyDevotionList()
{
#pragma pack(push, 1)
	struct
	{
		short PacketType;
		unsigned long AID;
		unsigned long AIDList[5];
		short range;
	} p;  // ZC_DEVOTIONLIST
#pragma pack(pop)
	memset(&p, 0, sizeof(p));
	p.PacketType = HEADER_ZC_DEVOTIONLIST;
	p.AID = GetAccountID();
	int count = 0;
	std::list<unsigned long>::iterator it = m_devotionList.begin();
	while (true)
	{
		if (it == m_devotionList.end())
			break;
		p.AIDList[count] = *it;
		count++;
		++it;
	}
	p.range = m_pcSkill.GetSkillLevel(SKID_CR_DEVOTION, 0) + 6;
	Send(sizeof(p), (const char*)&p);
	MultiCast((char*)&p, sizeof(p));
}

// the Monk's Spirits Recovery and the Taekwon's HP/SP time skills, every 10 (or 20) seconds
// OFFSET: 0x004A50AA
// FUNCTION: fn_04476
void CPC::ApplyPlusHpSp(int maxHP, int maxSP, int weight)
{
	unsigned long now = timeGetTime();
	unsigned long hpInterval = 10000;
	unsigned long spInterval = 10000;
	int job = GetCategorySecondJob(m_characterInfo.job);
	if (job == JT_MONK)
	{
		int level = m_pcSkill.GetSkillLevel(SKID_MO_SPIRITSRECOVERY, 0);
		if (level == 0)
			return;
		if (weight >= CGVar::GetObj()->GetRecoverPenaltyOverweight())
		{
			hpInterval = 20000;
			spInterval = 20000;
		}
		if (now - m_characterTimeInfo.LastHPPlusTime > hpInterval)
		{
			m_characterTimeInfo.LastHPPlusTime = now;
			NotifyRecoveryValue(VAR_HP, level * maxHP / 500 + level * 4, maxHP);
		}
		if (now - m_characterTimeInfo.LastSPPlusTime > spInterval)
		{
			m_characterTimeInfo.LastSPPlusTime = now;
			NotifyRecoveryValue(VAR_SP, level * maxSP / 500 + level * 2, maxSP);
		}
	}
	else if (job == JT_TAEKWON || job == JT_LINKER || job == JT_STAR)
	{
		int flag = m_specialSP;
		int isRightForm = 0;
		if (now - m_characterTimeInfo.LastHPPlusTime > hpInterval)
		{
			int level = m_pcSkill.GetSkillLevel(SKID_TK_HPTIME, 0);
			if (level != 0)
			{
				m_characterTimeInfo.LastHPPlusTime = now;
				isRightForm = IsRightForm(SKID_TK_HPTIME, m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, 1);
				if (!isRightForm)
					return;
				int amount = (GetVitValue() * 2 + 100) / 100 * level * 30 + (flag ? 30 : 0);
				NotifyRecoveryValue(VAR_HP, amount, maxHP);
			}
			m_specialSP = 0;
		}
		if (now - m_characterTimeInfo.LastSPPlusTime > spInterval)
		{
			int level = m_pcSkill.GetSkillLevel(SKID_TK_SPTIME, 0);
			if (level != 0)
			{
				m_characterTimeInfo.LastSPPlusTime = now;
				if (!isRightForm
					&& !IsRightForm(SKID_TK_HPTIME, m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, 1))
					return;
				int amount = level * maxSP / 500 + (flag ? 3 : 0) + level * 3;
				char rate = (char)OnMsg(NULL, NULL, CM_GET_SKILLLEVEL, 0x1d2, 1, 0, MSGpar::CVar());
				if (rate > 0)
					amount = (int)((rate + 13) / 10.0f * amount);
				NotifyRecoveryValue(VAR_SP, amount, maxSP);
				if (flag == 1)
					SetEffective(EFST_EARTHSCROLL, 1800000, m_pcSkill.GetSkillLevel(SKID_TK_SPTIME, 0), 0, 0, 1);
			}
			m_specialSP = 0;
		}
	}
}

// adds a recovery to HP or SP, at most up to in_Max, and shows what was really gained
// OFFSET: 0x004A7BA5
// FUNCTION: fn_04497
void CPC::NotifyRecoveryValue(int in_Type, int in_Amount, int in_Max)
{
	if (in_Type == VAR_HP)
	{
		int before = m_HPAmount;
		if (before + in_Amount > in_Max)
			in_Amount = in_Max - before;
		m_HPAmount += in_Amount;
		in_Amount = m_HPAmount - before;
	}
	else if (in_Type == VAR_SP)
	{
		int before = m_SPAmount;
		if (before + in_Amount > in_Max)
			in_Amount = in_Max - before;
		m_SPAmount += in_Amount;
		in_Amount = m_SPAmount - before;
	}
	if (in_Amount > 0)
	{
		struct
		{
			short PacketType;
			short varID;
			int amount;
		} p;  // ZC_RECOVERY2
		p.PacketType = 0xa27;
		p.varID = (short)in_Type;
		p.amount = in_Amount;
		Send(8, (const char*)&p);
	}
}

// as NotifyRecoveryValue, but shows the gain as an effect number
// OFFSET: 0x004A7B06
// FUNCTION: fn_04496
void CPC::NotifyRecoveryValue2(int in_Type, int in_Amount, int in_Max)
{
	if (in_Type == VAR_HP)
	{
		int before = m_HPAmount;
		if (before + in_Amount > in_Max)
			in_Amount = in_Max - before;
		m_HPAmount += in_Amount;
		in_Amount = m_HPAmount - before;
	}
	else if (in_Type == VAR_SP)
	{
		int before = m_SPAmount;
		if (before + in_Amount > in_Max)
			in_Amount = in_Max - before;
		m_SPAmount += in_Amount;
		in_Amount = m_SPAmount - before;
	}
	if (in_Amount <= 0)
		return;
	if (in_Type == VAR_HP)
		OnShowEffect3(0x14b, in_Amount);
	else if (in_Type == VAR_SP)
		OnShowEffect3(0x14c, in_Amount);
}

// a monster a skill summons: it belongs to this player, lives lifeTime ms and has hp as its HP and max HP
// OFFSET: 0x004B1BA9
// FUNCTION: fn_04513
CNPC* CPC::SummonMobBySkill(int job, int hp, int lifeTime, int x, int y)
{
	if (g_monParameter.GetMonsterName(job) != NULL)
	{
		int type = g_monParameter.GetMonsterType(job);
		if (type != -1)
		{
			char name[24] = {0};
			strncpy(name, m_characterInfo.characterName, 24);
			CNPC* npc = CallMonster(job, x, y, m_characterInfo.mapName, name, 0, 0, type);
			if (npc != NULL)
			{
				npc->SetMyCreatorPCAID(GetAccountID(), lifeTime);
				npc->m_characterInfo.maxhp = hp;
				npc->m_characterInfo.hp = hp;
				UpdateCreatedMobCount(job, 1);
				return npc;
			}
		}
	}
	return NULL;
}

// counts the monsters a skill keeps; the last one gone ends the skill's status for some
// OFFSET: 0x004B1C81
// FUNCTION: fn_04514
void CPC::UpdateCreatedMobCount(int in_job, int in_count)
{
	switch (in_job)
	{
	case JT_MARINE_SPHERE:
		m_pcSkill.UpdateMonsterCreatedBySkill(SKID_AM_SPHEREMINE, 0x476, in_count);
		break;
	case JT_FLORA:
	case JT_G_PARASITE:
	case JT_G_FLORA:
	case JT_G_HYDRA:
	case JT_G_MANDRAGORA:
	case JT_G_GEOGRAPHER:
		m_pcSkill.UpdateMonsterCreatedBySkill(SKID_AM_CANNIBALIZE, in_job, in_count);
		break;
	case JT_SAVAGE_BABE:
		m_pcSkill.UpdateMonsterCreatedBySkill(SKID_MB_MUNAKKNOWLEDGE, 0x48f, in_count);
		break;
	case JT_GRYPHON:
		if (m_pcSkill.UpdateMonsterCreatedBySkill(SKID_MB_MUNAKKNOWLEDGE, 0x4eb, in_count) == 0)
			ResetEffective(EFST_MOVHASTE_INFINITY, 0);
		break;
	case JT_NIGHTMARE:
	case JT_NIGHTMARE_TERROR:
		if (m_pcSkill.UpdateMonsterCreatedBySkill(SKID_DE_NIGHTMARE, in_job, in_count) == 0)
			ResetEffective(EFST_DACCEL, 0);
		break;
	case JT_SILVERSNIPER:
		m_pcSkill.UpdateMonsterCreatedBySkill(SKID_NC_SILVERSNIPER, 0x7fa, in_count);
		break;
	case JT_MAGICDECOY_FIRE:
	case JT_MAGICDECOY_WATER:
	case JT_MAGICDECOY_EARTH:
	case JT_MAGICDECOY_WIND:
		m_pcSkill.UpdateMonsterCreatedBySkill(SKID_NC_MAGICDECOY, in_job, in_count);
		break;
	}
}

// the first palm strike whose time has come hits its target
// OFFSET: 0x004A63AF
// FUNCTION: fn_04480
void CPC::CheckPalmStrike()
{
	std::map<unsigned long, PalmStrikeInfo>::iterator it = m_palmstrikeList.begin();
	if (it != m_palmstrikeList.end() && timeGetTime() > it->first)
	{
		g_skillTypeInfoMgr.SendMsg(this, SKID_CH_PALMSTRIKE, SM_GETINFO_SKILL, it->second.level, it->second.AID, 0, MSGpar::CVar());
		m_palmstrikeList.erase(it);
	}
}

// OFFSET: 0x004A79A8
// FUNCTION: fn_04494
void CPC::NotifyAttackAction(CCharacter* attacker, CCharacter* sender, CCharacter* target, int damage,
	int insertCommand)
{
	if (sender == NULL || target == NULL)
		return;
	int attackedMT = 0;
	target->GetParameterValue(VAR_ATTACKEDMT, attackedMT);
	SendPacket_ZC_NOTIFY_ACT(this, sender->GetAccountID(), target->GetAccountID(), timeGetTime(), 0, attackedMT, damage,
		1, 0, 0);
	if (insertCommand && damage)
	{
		COMMAND_QUEUE command;
		command.commandID = ATTACKED_IN;
		command.executionTime = timeGetTime();
		command.sender = attacker == NULL ? 0 : attacker->GetAccountID();
		command.par1 = damage;
		command.par2 = 1;
		target->InsertCommand(&command);
	}
}


// moves (x, y) dist cells toward dir; flag 0 walks there cell by cell, flag 1 jumps
// OFFSET: 0x004A77D8
// FUNCTION: fn_04493
int CPC::MoveForward(unsigned long AID, int& x, int& y, int dir, int dist, int flag)
{
	if (m_mapRes == NULL)
		return 0;
	int step = 1;
	if (flag == 1)
		step = dist;
	int i;
	for (i = 0; i < dist; i += step)
	{
		int dx;
		int dy;
		if (dir >= 0 && dir <= 7)
		{
			dx = 0;
			dy = 0;
			switch (dir)
			{
			case 1:
				dx = -step;
			case 0:
				dy = step;
				break;
			case 3:
				dy = -step;
			case 2:
				dx = -step;
				break;
			case 5:
				dx = step;
			case 4:
				dy = -step;
				break;
			case 7:
				dy = step;
			case 6:
				dx = step;
				break;
			}
		}
		else
		{
			dx = 0;
			dy = 0;
		}
		x += dx;
		y += dy;
		if (flag == 0)
		{
			if (!m_mapRes->IsMovableCell(x, y) || !m_mapRes->IsEmptyPos(AID, x, y))
			{
				x -= dx;
				y -= dy;
				break;
			}
		}
	}
	if (flag == 0)
	{
		if (i == 0)
			return 0;
		if (!m_mapRes->IsMovableCell(x, y))
			return 0;
		if (!m_mapRes->IsEmptyPos(AID, x, y))
			return 0;
		PACKET_CZ_REQUEST_MOVE p;
		const int xPos = x;
		const int yPos = y;
		p.PacketType = HEADER_CZ_REQUEST_MOVE;
		p.dest[0] = (unsigned char)(xPos >> 2);
		p.dest[1] = (unsigned char)(xPos << 6 | (yPos >> 4) & 0x3f);
		p.dest[2] = (unsigned char)(yPos << 4 | m_pathInfo.m_moveInfo.dir & 0xf);
		m_packetHandler.OnMove(&p);
		return 1;
	}
	if (!m_mapRes->IsMovableCell(x, y))
		return 0;
	return 1;
}

// tells the Soul Linker's special zones this player is gone
// OFFSET: 0x004A63FE
// FUNCTION: fn_04481
void CPC::DelSpecialZoneList()
{
	std::list<unsigned long>::iterator it = m_pcSkill.m_specialZoneList.begin();
	while (it != m_pcSkill.m_specialZoneList.end())
	{
		CCharacter* ch = g_characterMgr.FindCharacter(*it, 3);
		if (ch != NULL)
			g_characterMgr.SendMsg(this, ch, CM_SKILL_EXPIRETIME, 0, 0, 0 , MSGpar::CVar());
		it = m_pcSkill.m_specialZoneList.erase(it);
	}
	m_pcSkill.m_specialZoneList.clear();
}

// Kaupe: a chance (the effect's value, in percent) to dodge one attack; the effect ends either way
// OFFSET: 0x004A5034
// FUNCTION: fn_04475
int CPC::Act_EFST_KAUPE()
{
	char result = 0;
	if (GetEffective(EFST_KAUPE, 0))
	{
		if (GetServerRandom(0, 20000) % 100 < (int)(GetEffective(EFST_KAUPE, 0)))
		{
			result = 1;
			OnShowEffect(0x1ce);
		}
		ResetEffective(EFST_KAUPE, 0);
	}
	return result;
}

// Kaahi: heals on being hit for SP; and the Soul Linker's 0x25f skill adds to effect 0xee
// OFFSET: 0x004A4F4F
// FUNCTION: fn_04474
void CPC::Act_EFST_KAAHI()
{
	int level = GetEffective(EFST_KAAHI, 0);
	if (level != 0 && GetSP() > level * 5 && m_HPAmount < GetMaxHP())
	{
		UpdateParameterValue(VAR_SP, -5 * level);
		NotifyRecoveryValue(VAR_HP, level * 200, GetMaxHP());
	}
	if (m_pcSkill.GetSkillLevel(SKID_DE_GPAIN, 0))
	{
		short value = GetEffective(EFST_DGAUGE, 0);
		value += m_pcSkill.GetSkillLevel(SKID_DE_GPAIN, 0) * 2;
		if (value > 1000)
			value = 1000;
		SetEffective(EFST_DGAUGE, 9999, value, 0, 0, 1);
	}
}

// the block effect: 1 blocks any attack, 2 a melee one (and stuns the attacker), 3 a ranged one (and steps
// next to the attacker)
// OFFSET: 0x004A4E0A
// FUNCTION: fn_04473
int CPC::Act_EFST_DBLOCK(CCharacter* attacker, int isRangeAttack)
{
	char result = 0;
	if (GetEffective(EFST_DBLOCK, 0) != 0)
	{
	if (GetEffective(EFST_DBLOCK, 0) == 1)
	{
		SetEffective(EFST_DBLOCK, 500, 10, 0, 0, 0);
		OnShowEffect(0x150);
		result = 1;
	}
	else if (GetEffective(EFST_DBLOCK, 0) == 2 && isRangeAttack == 0)
	{
		SetHandicapState(BODY_STUN, attacker, 9999, 0, 0, 0, 0);
		SetEffective(EFST_DBLOCK, 500, 10, 0, 0, 0);
		OnShowEffect(0x150);
		result = 1;
	}
	else if (GetEffective(EFST_DBLOCK, 0) == 3 && isRangeAttack != 0)
	{
		SetEffective(EFST_DBLOCK, 500, 10, 0, 0, 0);
		OnShowEffect(0x150);
		result = 1;
		PosInfo pos;
		attacker->GetParameterValue(VAR_CURXPOS, pos.x);
		attacker->GetParameterValue(VAR_CURYPOS, pos.y);
		OnMoveStop(pos.x + 1, pos.y, 3, false);
	}
	}
	return result;
}

// the dark warning effect: never acts in this build. Its code is a bare `return 0`, which the base build's ICF folds
// with the other zero getters (0x52aa95); noinline keeps the call its callers make
__declspec(noinline) int CPC::Act_EFST_DWARNING(CCharacter* attacker)
{
	return 0;
}

// OFFSET: 0x004A6A1D
// FUNCTION: fn_04488
int CPC::IsSkillEnable22_1(int SKID, int level, int& failReason, CCharacter* target)
{
	int result = 1;

	switch (SKID)
	{
	case SKID_CR_GRANDCROSS:
		if (m_characterInfo.magicImmune != 0)
		{
			result = 0;
			failReason = USESKILL_FAIL;
		}
		break;
	case SKID_CR_PROVIDENCE:
		if (target == NULL || target->GetType() != PC_TYPE)
		{
			result = 0;
			failReason = USESKILL_FAIL;
		}
		else if (CPC::GetCategorySecondJob(((CPC*)target)->m_characterInfo.job) == 14)
		{
			result = 0;
			failReason = USESKILL_FAIL;
		}
		break;
	case SKID_CR_SPEARQUICKEN:
		if (GetITPEquipedWeapon() == NULL)
			result = 0;
		else if (!IsRightWeaponItemClass(4, 5, 0x18))
		{
			result = 0;
			failReason = USESKILL_FAIL_THIS_WEAPON;
		}
		break;
	case SKID_CR_DEVOTION:
		if ((int)m_devotionList.size() >= level)
		{
			std::list<unsigned long>::iterator it = m_devotionList.begin();
			while (it != m_devotionList.end())
			{
				CCharacter* other = g_characterMgr.FindCharacter(*it, 0);
				if (other != NULL && IsMyArea(other, level + 6))
				{
					++it;
				}
				else
				{
					it = m_devotionList.erase(it);
					if (other != NULL && other->GetEffective(EFST_DEVOTION, 0))
					{
						((CActor*)other)->m_effectiveList[EFST_DEVOTION].val[0] = -1;
						other->ResetEffective(EFST_DEVOTION, 0);
					}
				}
			}
			if ((int)m_devotionList.size() >= level)
			{
				result = 0;
				failReason = USESKILL_FAIL;
			}
		}
		break;
	case SKID_MO_CALLSPIRITS:
		if (GetCategoryThirdJob(m_characterInfo.job) == JT_SOUL_REAPER)
		{
			result = 0;
			failReason = USESKILL_FAIL;
			break;
		}
		if (m_pcSkill.GetNumOfSpirits() >= GetEnableMaxNumSpirits(level))
		{
			result = 0;
			failReason = USESKILL_FAIL;
		}
		break;
	case SKID_MO_COMBOFINISH:
		if (GetEffective(EFST_COMBOATTACK, 0) != 3)
		{
			result = 0;
			break;
		}
	case SKID_MO_BODYRELOCATION:
		if (GetEffective(EFST_EXPLOSIONSPIRITS, 0))
			break;
	case SKID_MO_KITRANSLATION:
		if (m_pcSkill.GetNumOfSpirits() == 0)
		{
			result = 0;
			break;
		}
		break;
	case SKID_MO_FINGEROFFENSIVE:
		if (m_pcSkill.GetNumOfSpirits() == 0)
			result = 0;
		else if (GetEffective(EFST_BLADESTOP, 0) > 0 && m_pcSkill.GetSkillLevel(SKID_MO_BLADESTOP, 0) < 2)
			result = 0;
		break;
	case SKID_MO_INVESTIGATE:
		if (m_pcSkill.GetNumOfSpirits() == 0)
			result = 0;
		else if (GetEffective(EFST_BLADESTOP, 0) > 0 && m_pcSkill.GetSkillLevel(SKID_MO_BLADESTOP, 0) < 3)
			result = 0;
		break;
	case SKID_MO_STEELBODY:
	case SKID_MO_EXPLOSIONSPIRITS:
		if (m_pcSkill.GetNumOfSpirits() < 5)
		{
			result = 0;
			break;
		}
		break;
	case SKID_MO_CHAINCOMBO:
		if ((GetEffective(EFST_BLADESTOP, 0) <= 0 || m_pcSkill.GetSkillLevel(SKID_MO_BLADESTOP, 0) < 4)
			&& GetEffective(EFST_COMBOATTACK, 0) != 2)
			result = 0;
		break;
	case SKID_MO_EXTREMITYFIST:
		if (GetEffective(EFST_NOT_EXTREMITYFIST, 0) != 0)
			result = 0;
		else if (GetEffective(EFST_COMBOATTACK, 0) == 104 || GetEffective(EFST_COMBOATTACK, 0) == 106)
			result = 0;
		else
		{
			const short spirits = m_pcSkill.GetNumOfSpirits();
			if (GetEffective(EFST_EXPLOSIONSPIRITS, 0) == 0)
				result = 0;
			else if (5 > spirits)
			{
				if (spirits < 1)
					result = 0;
				else if (GetEffective(EFST_COMBOATTACK, 0) != 4 && GetEffective(EFST_COMBOATTACK, 0) != 6
					&& (GetEffective(EFST_BLADESTOP, 0) <= 0 || 5 > m_pcSkill.GetSkillLevel(SKID_MO_BLADESTOP, 0)))
					result = 0;
			}
		}
		break;
	case SKID_LK_AURABLADE:
		if (GetITPEquipedWeapon() == NULL)
			result = 0;
		break;
	case SKID_KN_CHARGEATK:
		if (target == NULL)
		{
			result = 0;
			failReason = USESKILL_FAIL;
		}
		else
		{
			PosInfo pos;
			target->GetParameterValue(VAR_CURXPOS, pos.x);
			target->GetParameterValue(VAR_CURYPOS, pos.y);
			if (!m_mapRes->IsDirectPath(m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, pos.x, pos.y, 1))
				result = 0;
		}
		break;
	case SKID_LK_PARRYING:
		{
			CITP* weapon = GetITPEquipedWeapon();
			if (weapon == NULL)
				result = 0;
			else if (weapon->GetClass() != WEAPONTYPE_TWOHANDSWORD)
			{
				result = 0;
				failReason = USESKILL_FAIL_THIS_WEAPON;
			}
		}
		break;
	case SKID_LK_SPIRALPIERCE:
		{
			CITP* weapon = GetITPEquipedWeapon();
			if (weapon == NULL)
				result = 0;
			else if (weapon->GetClass() != WEAPONTYPE_SPEAR && weapon->GetClass() != WEAPONTYPE_TWOHANDSPEAR && weapon->GetClass() != WEAPONTYPE_SWORD
				&& weapon->GetClass() != WEAPONTYPE_TWOHANDSWORD)
			{
				result = 0;
				failReason = USESKILL_FAIL_THIS_WEAPON;
			}
		}
		break;
	case SKID_LK_JOINTBEAT:
		{
			CITP* weapon = GetITPEquipedWeapon();
			if (weapon == NULL)
				result = 0;
			else if (weapon->GetClass() != WEAPONTYPE_SPEAR && weapon->GetClass() != WEAPONTYPE_TWOHANDSPEAR)
			{
				result = 0;
				failReason = USESKILL_FAIL_THIS_WEAPON;
			}
		}
		break;
	case SKID_LK_HEADCRUSH:
		if (target == NULL)
		{
			result = 0;
			failReason = USESKILL_FAIL;
		}
		else
		{
			int value;
			target->GetParameterValue(VAR_CLASS, value);
			if (value == 1)
				result = 0;
		}
		break;
	case SKID_CH_SOULCOLLECT:
		if (GetCategoryThirdJob(m_characterInfo.job) == JT_SOUL_REAPER)
			result = 0;
		break;
	case SKID_GS_GLITTERING:
		if (GetCategoryThirdJob(m_characterInfo.job) == JT_SOUL_REAPER)
		{
			result = 0;
			failReason = USESKILL_FAIL;
		}
		break;
	case 445: case 447: case 448: case 449: case 450: case 451: case 452: case 453: case 454: case 455: case 456: case 457:
	case 458: case 460: case 461: case 494: case 574: case 575:
		if (target->GetEffective(EFST_SOULGOLEM, 0) != 0 || target->GetEffective(EFST_SOULSHADOW, 0) != 0
			|| target->GetEffective(EFST_SOULFALCON, 0) != 0 || target->GetEffective(EFST_SOULFAIRY, 0) != 0)
		{
			result = 0;
			failReason = USESKILL_FAIL_CONDITION;
		}
		break;
	case SKID_HP_BASILICA:
		break;
	case SKID_CH_PALMSTRIKE:
		if (GetEffective(EFST_EXPLOSIONSPIRITS, 0) == 0)
			result = 0;
		break;
	case SKID_CH_TIGERFIST:
		if (m_pcSkill.GetNumOfSpirits() == 0)
			result = 0;
		if (GetEffective(EFST_COMBOATTACK, 0) != 4)
			result = 0;
		break;
	case SKID_CH_CHAINCRUSH:
		{
			if (m_pcSkill.GetNumOfSpirits() <= 1)
				result = 0;
			int state = GetEffective(EFST_COMBOATTACK, 0);
			if (state != 4 && state != 5)
				result = 0;
		}
		break;
	case SKID_PF_SOULBURN:
		if (!IsItPossible(0))
			result = 0;
		if (!m_pcSkill.IsEndPostdelaySkill(SKID_PF_SOULBURN))
			result = 0;
		break;
	case SKID_PF_MINDBREAKER:
		if (target == NULL)
		{
			result = 0;
			failReason = USESKILL_FAIL;
		}
		else
		{
			int value;
			target->GetParameterValue(VAR_CLASS, value);
			if (value == 1)
				result = 0;
			if (target->IsRightProperty(PROPERTY_UNDEAD))
				result = 0;
		}
		break;
	case SKID_PF_FOGWALL:
		if (m_pcSkill.GetLimitedSkillNum(SKID_PF_FOGWALL) >= 2)
			result = 0;
		break;
	case SKID_PF_SPIDERWEB:
		if (m_pcSkill.GetLimitedSkillNum(SKID_PF_SPIDERWEB) >= 3)
			result = 0;
		else if (GetItemCount(1025) == 0)
			result = 0;
		break;
	case SKID_TK_STORMKICK:
		if (GetEffective(EFST_STORMKICK_READY, 0) == 0)
			result = 0;
		break;
	case SKID_TK_DOWNKICK:
		if (GetEffective(EFST_DOWNKICK_READY, 0) == 0)
			result = 0;
		break;
	case SKID_TK_TURNKICK:
		if (GetEffective(EFST_TURNKICK_READY, 0) == 0)
			result = 0;
		break;
	case SKID_TK_COUNTER:
		if (GetEffective(EFST_COUNTER_READY, 0) == 0)
			result = 0;
		break;
	case SKID_CR_AUTOGUARD:
	case SKID_CR_SHIELDCHARGE:
	case SKID_CR_SHIELDBOOMERANG:
	case SKID_CR_REFLECTSHIELD:
	case SKID_CR_DEFENDER:
	case SKID_PA_SHIELDCHAIN:
		{
			IVItEquipItem* shield = m_pcitemInventoryMgr.GetEquipedItem(LOCATION_LARM);
			if (shield == NULL)
			{
				result = 0;
				failReason = USESKILL_FAIL;
			}
			else
			{
				CITP* itp = g_itpMgr.GetITP(shield->GetID());
				if (itp == NULL || itp->GetType() != TYPE_ARMOR)
				{
					result = 0;
					failReason = USESKILL_FAIL_THIS_WEAPON;
				}
			}
		}
		break;
	case SKID_PA_PRESSURE:
		break;
	default:
		{
			CSkillTypeInfo* info = g_skillTypeInfoMgr.SearchSkillTypeInfo((unsigned short)SKID);
			if (info != NULL)
				return info->IsSpellConditionGratify(this, target, level, failReason);
		}
		break;
	}
	return result;
}

// one Gospel (PA_GOSPEL) tick on a target. A party member gets one of the 13 good effects 20..32; anyone else that
// this player may attack gets one of the 10 bad effects 40..49. Nothing on a target that has Gospel's effect or
// Refresh. The effect number goes to the target as CM_SETEFFECTIVE EFST_GOSPEL before it is applied
// OFFSET: 0x004AF8E5
// FUNCTION: fn_04509
void CPC::SetEffectByGospel(CCharacter* target)
{
	int type = target->GetType();
	int base;
	if (type == PC_TYPE && IsMyPartyMember(target->GetAccountID()))
	{
		base = 20;
		if (GetEffective(EFST_DEVOTION, 0))
			ResetEffective(EFST_DEVOTION, 0);
	}
	else
	{
		if (!target->IsTarget(this, 1))
			return;
		base = 40;
	}

	int state = EFST_GOSPEL;
	state = target->GetEffective(state, 0);
	if (state != 0)
		return;
	if (target->GetEffective(EFST_REFRESH, 0))
		return;

	int effect;
	if (base == 20)
		effect = GetServerRandom(0, 20000) % 13 + base;
	else
		effect = GetServerRandom(0, 20000) % 10 + base;
	g_characterMgr.SendMsg(this, target, CM_SETEFFECTIVE, EFST_GOSPEL, 10000, effect , MSGpar::CVar());

	if (base == 20 && effect != 20 && effect != 26 && effect != 27)
	{
		PACKET_ZC_SKILLMSG packet;
		packet.PacketType = HEADER_ZC_SKILLMSG;
		packet.MsgNo = effect;
		g_characterMgr.SendMsg(this, target, CM_SEND_PACKET, sizeof(packet), (int)&packet, 0 , MSGpar::CVar());
	}

	switch (effect)
	{
	case 20:
		{
			int hp = GetServerRandom(0, 20000) % 9000 + 1000;
			target->UpdateParameterValue(VAR_HP, hp);
			((CPC*)target)->NotifyUseSkill(SKID_AL_HEAL, target->GetAccountID(), 0, (AEGIS_USESKILL_LEVEL)hp, true);
		}
		return;
	case 21:
		((CPC*)target)->SetBodyState(BODYSTATE_NORMAL);
		((CPC*)target)->SetHealthState(HEALTHSTATE_NORMAL);
		((CPC*)target)->ResetEffectState(EFFECTSTATE_ORCFACE);
		return;
	case 22:
		target->SetEffective(EFST_RESISTHANDICAP, 60000, 100, 0, 0, 0);
		return;
	case 23:
		target->SetEffective(EFST_MAXHPPERCENT, 60000, 100, 0, 0, 0);
		return;
	case 24:
		target->SetEffective(EFST_MAXSPPERCENT, 60000, 100, 0, 0, 0);
		return;
	case 25:
		{
			target->SetEffective(EFST_STATUSONE, 60000, SKID_PA_GOSPEL, 20, 0, 0);  // 0x4afad4
		}
		return;
	case 26:
		g_characterMgr.SendMsg(this, target, CM_BLESSING_FROM_ACOLYTE, 10, 240000, 20, MSGpar::CVar());  // 0x4afaee
		return;
	case 27:
		target->SetEffective(EFST_INC_AGI, 240000, 10, 0, 0, 0);
		g_characterMgr.SendMsg(this, target, CM_AGI_CHANGE, 12, 240000, 29, MSGpar::CVar());
		return;
	case 28:
		target->SetEffective(EFST_ASPERSIO, 60000, 1, 0, 0, 0);
		return;
	case 29:
		target->SetEffective(EFST_BENEDICTIO, 60000, 1, 0, 0, 0);
		((CPC*)target)->SetCurrentState(6);
		return;
	case 30:
		target->SetEffective(EFST_DEFENCE, 10000, 1, 0, 0, 0);
		break;
	case 31:
		((CPC*)target)->m_pcBattle.SetATKPercentInfo(SKID_PA_GOSPEL, 60000, 100);
		return;
	case 32:
		((CPC*)target)->OnChangeStatusAmount(SKID_PA_GOSPEL, VAR_BASICHIT, 60000, 50);  // 166: VAR_BASICHIT (no enum name)
		((CPC*)target)->OnChangeStatusAmount(SKID_PA_GOSPEL, VAR_BASICAVOIDANCE, 60000, 50);
		return;
	case 40:
	case 41:
		{
			const int random = GetServerRandom(0, 20000);
			int damage = effect == 40 ? random % 5000 + 3000 : random % 4000 + 1500;
			if (effect == 40)
			{
				damage -= GetModifiedTargetTotalDEF(target);
				if (damage < 0)
					damage = 0;
			}
			SKILLATTACK_MSG msg;
			msg.SKID = SKID_PA_GOSPEL;
			msg.targetAID = target->GetAccountID();
			msg.par1 = damage;
			msg.msgtype = 1;
			msg.m_HitCount = 1;
			msg.m_SKLevel = 1;
			msg.skLevel = 1;
			msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
			msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
			msg.actionType = ACTION_SKILL;
			SkillAttack(&msg, 100, 100, false);
		}
		break;
	case 42:
		SetHandicapState(HEALTH_CURSE, target, 1000, 0, 1800000, 0, 0);
		return;
	case 43:
		SetHandicapState(HEALTH_BLIND, target, 1000, 0, 1800000, 0, 0);
		return;
	case 44:
		SetHandicapState(HEALTH_POISON, target, 1000, 0, 1800000, 0, 0);
		break;
	case 45:
		if (type == PC_TYPE)
		{
			// a player gets the provoke effect alone (the 2005 build also changed its attack and defence)
		}
		else if (type == NPC_MOB_TYPE)
		{
			((CNPC*)target)->SetATKPercentInfo(SKID_PA_GOSPEL, 9999, 32);
			((CNPC*)target)->SetDEFPercentInfo(SKID_PA_GOSPEL, 9999, -55);
		}
		g_characterMgr.SendMsg(this, target, CM_SETEFFECTIVE, EFST_PROVOKE, 9999, 11, MSGpar::CVar());
		NotifyUseSkill(SKID_SM_PROVOKE, target->GetAccountID(), target->GetAccountID(), 10, true);
		break;
	case 46:
		g_characterMgr.SendMsg(this, target, CM_SETEFFECTIVE, EFST_DEFENCE, 20000, 2, MSGpar::CVar());
		break;
	case 47:
		if (type == PC_TYPE)
			((CPC*)target)->m_pcBattle.SetATKPercentInfo(SKID_PA_GOSPEL, 20000, -100);
		else if (type == NPC_MOB_TYPE)
			((CNPC*)target)->SetATKPercentInfo(SKID_PA_GOSPEL, 20000, -100);
		break;
	case 48:
	{
		int avoid;
		if (type == PC_TYPE)
		{
			avoid = ((CPC*)target)->GetAvoidableSucPerOnClient();
			((CPC*)target)->OnChangeStatusAmount(SKID_PA_GOSPEL, VAR_BASICAVOIDANCE, 20000, -avoid);
		}
		else if (type == NPC_MOB_TYPE)
		{
			target->GetParameterValue(VAR_AGI, avoid);
			g_characterMgr.SendMsg(this, target, CM_AGI_CHANGE, -avoid, 20000, SKID_PA_GOSPEL, MSGpar::CVar());
		}
		break;
	}
	case 49:
		g_characterMgr.SendMsg(this, target, CM_SETEFFECTIVE, EFST_SLOWDOWN, 20000, 1, MSGpar::CVar());
		break;
	}
}

// OFFSET: 0x004A8B6C
// FUNCTION: fn_04502
void CPC::OnTouchedSkillObj22_1(CCharacter* target, MSG_TYPE4_FIVEDWORD* data, int par)
{
	if (target == NULL)
		return;
	int type = target->GetType();
	if (type != PC_TYPE && type != NPC_MOB_TYPE && type != SKILL_TYPE)
		return;
	if (type == SKILL_TYPE && SKID_WZ_ICEWALL != static_cast<CSkill*>(target)->GetSKID())
		return;
	int SKID = (int)data->data3;
	int cellX = (int)(data->data4 >> 16);
	int cellY = (int)(data->data4 & 0xffff);
	switch ((int)data->data3)
	{
	case SKID_CR_GRANDCROSS:
		{
			if (target == this)
				return;
			const int atk = GetNormalAttackPower(target, 2, 1, 0, 0, 0, false);
			const int matk = GetMagicAttackModifiedPower(target, 100, 100, SKID_CR_GRANDCROSS, 0);
			int damage = (matk + atk) / 2;
			int def = GetModifiedTargetTotalDEF(target);
			int mdef = GetModifiedTargetTotalMDEF(target);
			int totalDef = def + mdef;
			damage = (int)((data->data2 * 40 + 100) * damage / 100) - totalDef;
			if (damage <= 0)
				damage = 1;
			int property;
			target->GetParameterValue(VAR_CURRENTSTATE, property);
			if (property % 20 == PROPERTY_SAINT)
				property = PROPERTY_SAINT;
			damage += g_zoneScript.GetAttackPlusPower(property, PROPERTY_SAINT, damage);

			SKILLATTACK_MSG msg;
			msg.targetAID = target->GetAccountID();
			msg.SKID = (unsigned short)SKID;
			msg.m_HitCount = 1;
			msg.msgtype = 1;
			msg.m_SKLevel = (short)data->data2;
			msg.skLevel = (short)data->data2;
			msg.m_Cell1 = (short)cellX;
			msg.m_Cell2 = (short)cellY;
			msg.actionType = ACTION_SPLASH;
			msg.par1 = damage;
			msg.par1 = (__int64)((double)(CActorFormula_CommonSupport(this).GetFinalDamageATKPercent_AfterApplyTargetMDEF(target, SKID_CR_GRANDCROSS) * msg.par1) / 100.0);
			if (SkillAttack(&msg, 100, 100, false) && type == NPC_MOB_TYPE)
			{
				int race;
				int cls;
				target->GetParameterValue(VAR_RACE, race);
				target->GetParameterValue(VAR_CLASS, cls);
				if (cls != 1 && (target->IsRightProperty(PROPERTY_UNDEAD) || race == RACETYPE_DEVIL))
					SetHandicapState(HEALTH_BLIND, target, 1000, 0, 0, 0, 0);
			}
			g_characterMgr.SendMsg(this, target, CM_SETINVINCIBLE, 300, SKID, 0, MSGpar::CVar());
		}
		break;
	case SKID_SA_VOLCANO:
		{
			if (type != PC_TYPE && type != NPC_MOB_TYPE)
				return;
			if (target->GetEffective(EFST_SPECIALZONE, 0) & 1)
				return;
			target->UpdateParameterValue(VAR_RESETEFFECTIVE, EFST_SPECIALZONE);
			int value = g_skillTypeInfoMgr.SendMsg(this, SKID_SA_VOLCANO, SM_GETINFO_SKILL, data->data2, 0, 0, MSGpar::CVar());
			target->UpdateParameterValue(VAR_ATTPOWER, value);
			target->UpdateParameterValue(200, value);
			g_characterMgr.SendMsg(this, target, CM_SETEFFECTIVE, EFST_SPECIALZONE, 1000, (value << 4) | 1,
				MSGpar::CVar());
		}
		break;
	case SKID_SA_DELUGE:
		{
			if (target->GetParameterValue64(VAR_JOB) == JT_EMPELIUM)
				return;
			int state = 0;
			if (type == PC_TYPE || type == NPC_MOB_TYPE)
				state = target->GetEffective(EFST_SPECIALZONE, 0);
			if (state & 2)
				return;
			target->UpdateParameterValue(VAR_RESETEFFECTIVE, EFST_SPECIALZONE);
			int value = g_skillTypeInfoMgr.SendMsg(this, SKID_SA_DELUGE, SM_GETINFO_SKILL, data->data2, 0, 0, MSGpar::CVar());
			if (type == PC_TYPE)
			{
				target->UpdateParameterValue(VAR_MAXHPPERCENT, value);
			}
			else
			{
				int maxhp;
				target->GetParameterValue(VAR_MAXHP, maxhp);
				maxhp = maxhp * value / 100;
				target->UpdateParameterValue(VAR_MAXHP, maxhp);
			}
			g_characterMgr.SendMsg(this, target, CM_SETEFFECTIVE, EFST_SPECIALZONE, 1000, (value << 4) | 2,
				MSGpar::CVar());
		}
		break;
	case SKID_SA_VIOLENTGALE:
		{
			int state = 0;
			if (type == PC_TYPE || type == NPC_MOB_TYPE)
				state = target->GetEffective(EFST_SPECIALZONE, 0);
			if (state & 4)
				return;
			target->UpdateParameterValue(VAR_RESETEFFECTIVE, EFST_SPECIALZONE);
			int value = g_skillTypeInfoMgr.SendMsg(this, SKID_SA_VIOLENTGALE, SM_GETINFO_SKILL, data->data2, 0, 0, MSGpar::CVar());
			if (type == PC_TYPE)
			{
				CITZMsg msg;
				msg.m_command = 0x11;
				msg.m_pad0 = 0;
				msg.m_statusID = 0x32;
				msg.m_amount = value;
				target->OnMsgFromItemServer(target->GetAccountID(), &msg);
			}
			else if (type == NPC_MOB_TYPE)
			{
				((CNPC*)target)->m_characterInfo.Agi += value;
			}
			g_characterMgr.SendMsg(this, target, CM_SETEFFECTIVE, EFST_SPECIALZONE, 1000, (value << 4) | 4,
				MSGpar::CVar());
		}
		break;
	case SKID_PA_GOSPEL:
		{
			if (target == this)
				return;
			int percent = g_skillTypeInfoMgr.SendMsg(this, SKID_PA_GOSPEL, SM_GETINFO_SKILL, data->data2, 0, 0, MSGpar::CVar());
			if (GetServerRandom(0, 20000) % 100 < percent && (type == PC_TYPE || type == NPC_MOB_TYPE))
				SetEffectByGospel(target);
			g_characterMgr.SendMsg(this, target, CM_SETINVINCIBLE, 10000, SKID_PA_GOSPEL, 0, MSGpar::CVar());
		}
		break;
	case SKID_PF_FOGWALL:
		{
			int level = 1;
			if (type == PC_TYPE)
			{
				if (!IsItPossible(0))
					level = 2;
			}
			else if (!target->IsTarget(this, 0))
			{
				return;
			}
			const int effect = target->GetEffective(EFST_FOGWALL, 0);
			if (type == PC_TYPE)
			{
				if (effect == 0)
					target->SetEffective(EFST_FOGWALL, 9999, level, 0, 0, 0);
				if (target == this)
					return;
				if (!target->IsTarget(this, 0))
					return;
			}
			else
			{
				if (type != NPC_MOB_TYPE)
					return;
				if (effect == 0)
					target->SetEffective(EFST_FOGWALL, 30000, level, 0, 0, 0);
			}
			if (((CActor*)target)->GetHealthState() & HEALTHSTATE_BLIND)
				return;
			SetHandicapState(HEALTH_BLIND, target, 10000, 0, 30000, 0, 0);
		}
		break;
	case SKID_PF_SPIDERWEB:
		{
			if (!target->IsTarget(this, 0))
				return;
			if (target->GetEffective(EFST_SPIDERWEB, 0) != 0)
				return;
			int x;
			int y;
			target->GetParameterValue(VAR_CURXPOS, x);
			target->GetParameterValue(VAR_CURYPOS, y);
			g_characterMgr.SendMsg(this, target, CM_MOVE_STOP, x, y, 0, MSGpar::CVar());
			int time = IsItPossible(0) ? 4000 : 8000;
			InsertAddEffectTarget(EFST_SPIDERWEB, target->GetAccountID());
			target->SetEffective(EFST_SPIDERWEB, time, data->data1, GetAccountID(), 0, 0);
			g_characterMgr.SendMsg(this, (unsigned long)data->data1, CM_SKILL_EXPIRETIME, time, 0, 0, MSGpar::CVar());
		}
		break;
	default:
		GetCharSkill()->OnTouchedSkillObj(this, target, SKID, data);
		break;
	}
}

// Lord Knight's Spiral Pierce: a spear or two-handed weapon only; a target that isn't a boss is held in place for a
// second
// OFFSET: 0x004A7392
// FUNCTION: fn_04490
int CPC::LK_SPIRALPIERCE(SKILLATTACK_MSG& msg, CCharacter* target)
{
	CITP* weapon = GetITPEquipedWeapon();
	if (weapon == NULL)
	{
		SkillUseAck(SKID_LK_SPIRALPIERCE, 0, false, USESKILL_FAIL);
		return 0;
	}
	if (4 != weapon->GetClass() && 5 != weapon->GetClass() && 2 != weapon->GetClass() && 3 != weapon->GetClass())
	{
		SkillUseAck(SKID_LK_SPIRALPIERCE, 0, false, USESKILL_FAIL_THIS_WEAPON);
		return 0;
	}
	const float factor = max(1.0f, m_characterInfo.clevel / 100.0f);
	const int percent = (int)(factor * ((msg.skLevel + 3) * 50));
	if (SkillAttack(&msg, percent, 100, false))  // 0x4a7416
	{
		int cls = 0;
		target->GetParameterValue(VAR_CLASS, cls);
		if (cls != 1)
			g_characterMgr.SendMsg(this, target, CM_SETEFFECTIVE, EFST_ANKLESNARE, 1000, 1, MSGpar::CVar());
		return 1;
	}
	return 0;
}

// ASB6 0x45fa28: first is set when the kick was refused, second is the attack's result.
// OFFSET: 0x004A45DF
// FUNCTION: fn_04461
std::pair<bool, int> CPC::TK_JUMPKICK(int in_SKLevel, int in_HitCount, int percent, CCharacter* target, int xPos, int yPos)
{
	static CSkillTypeInfo* cpSK_TK_JUMPKICK = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_TK_JUMPKICK);
	SKILLATTACK_MSG attack;
	attack.SKID = SKID_TK_JUMPKICK;
	attack.targetAID = target->GetAccountID();
	attack.m_HitCount = (short)in_HitCount;
	attack.m_SKLevel = (short)in_SKLevel;
	attack.skLevel = (short)in_SKLevel;
	attack.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
	attack.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
	attack.actionType = ACTION_SKILL;
	attack.m_Flag = 1;
	if (GetCategorySecondJob(m_characterInfo.job) == JT_LINKER)
	{
		SkillUseAck(SKID_TK_JUMPKICK, 0, false, USESKILL_FAIL_CONDITION);
		return std::pair<bool, int>(true, 0);
	}
	int aid = GetEffective(EFST_DODGE_READY, 0);
	if (aid)
	{
		target = g_characterMgr.FindCharacter(aid, 4);
		if (target == NULL)
			return std::pair<bool, int>(true, 0);
		target->GetParameterValue(VAR_CURXPOS, xPos);
		target->GetParameterValue(VAR_CURYPOS, yPos);
		attack.targetAID = aid;
		percent = m_characterInfo.clevel * 4;
		ResetEffective(EFST_DODGE_READY, 0);
	}
	int srcX = 0;
	int srcY = 0;
	GetParameterValue(VAR_CURXPOS, srcX);
	GetParameterValue(VAR_CURYPOS, srcY);
	if (!m_mapRes->IsDirectPath2(srcX, srcY, xPos, yPos, 1))
	{
		SkillUseAck(SKID_TK_JUMPKICK, 0, false, USESKILL_FAIL_POS);
		return std::pair<bool, int>(true, 0);
	}
	if (target->GetType() == PC_TYPE && !target->GetEffective(EFST_PRESERVE, 0) &&
		GetCategorySecondJob(((CPC*)target)->m_characterInfo.job) != JT_LINKER && (IsSiegeMode() || IsItPossible(0)))
	{
		// a jump kick knocks the soul link and the speed buffs off a player who isn't a soul linker
		target->ResetEffective(EFST_SOULLINK, 0);
		target->ResetEffective(EFST_ADRENALINE2, 0);
		target->ResetEffective(EFST_KAITE, 0);
		target->ResetEffective(EFST_KAAHI, 0);
		target->ResetEffective(EFST_ONEHANDQUICKEN, 0);
		target->ResetEffective(EFST_ATTHASTE_POTION3, 0);
	}
	if (GetEffective(EFST_NOT_EXTREMITYFIST, 0))
	{
		percent = m_characterInfo.clevel * 4;
		if (GetEffective(EFST_STRUP, 0))
			percent *= 2;
		ResetEffective(EFST_NOT_EXTREMITYFIST, 0);
	}
	ResetStatusAmount(SKID_SL_STAR, 0);
	const int result = SkillAttack(&attack, percent, 100, false);
	OnMoveStop(xPos, yPos, 3, false);
	return std::pair<bool, int>(false, result);
}

// a skill aimed at one character (the 2nd-job and transcendent skills this unit handles itself; the rest go to the
// skill table). par is the skill's MSG_TYPE4_FIVEDWORD: data1 the power percent, data3 the hit count, data4 the SP
// cost, data5 the level

struct HW_GRAVITATIONoperation : public SkillStuff::Operation_BT_V2
{
	CPC* m_cpPC;
	mutable std::vector<CCharacter*> m_List;

	// INLINED
	explicit HW_GRAVITATIONoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	// OFFSET: 0x004A4D89
	// FUNCTION: fn_04472
	virtual void operator()(CCharacter* in_cpCharacter) const
	{
		if (in_cpCharacter->IsTarget(m_cpPC, 0) == 0 || m_cpPC == in_cpCharacter)
			return;
		int monsterClass;
		in_cpCharacter->GetParameterValue(VAR_CLASS, monsterClass);
		if (monsterClass == 4)
			return;
		int bodyState = BODYSTATE_NORMAL;
		in_cpCharacter->GetParameterValue(VAR_BODYSTATE, bodyState);
		if (bodyState == BODYSTATE_IMPRISON)
			CCharacterMgr::GetObj()->SendMsg(m_cpPC, in_cpCharacter, CM_SETINVINCIBLE, 500, SKID_HW_GRAVITATION, 0, MSGpar::CVar());
		else
			m_List.push_back(in_cpCharacter);
	}

	// OFFSET: 0x004B1DF6
	// FUNCTION: fn_04517
	void final(int in_SKLevel, int in_ATKPercent, int in_HitCount) const
	{
		if (m_List.empty())
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_HW_GRAVITATION;
		msg.actionType = ACTION_SPLASH;
		msg.m_SKLevel = (short)in_SKLevel;
		msg.skLevel = (short)in_SKLevel;
		msg.m_Cell1 = (short)m_cpPC->m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_cpPC->m_pathInfo.m_moveInfo.yPos;
		msg.Property = 0;
		msg.srcAID = m_cpPC->GetAccountID();
		msg.m_HitCount = (short)in_HitCount;
		for (std::vector<CCharacter*>::const_iterator it = m_List.begin(); it != m_List.end(); ++it)
		{
			int percent = in_ATKPercent;
			int job;
			(*it)->GetParameterValue(VAR_JOB, job);
			if (job == JT_EMPELIUM)
				percent = m_cpPC->GetGuildSkillLevel(SKID_GD_APPROVAL) >= 1 ? 400 : 0;
			if ((*it)->GetType() == NPC_MOB_TYPE && percent > 1)
			{
				if (static_cast<CNPC*>(*it)->IsMustDamageOne(0, 1))
					percent = 1;
			}
			CCharacter* target = *it;
			msg.targetAID = target->GetAccountID();
			std::vector<CSkill*> skills;
			CCharacterMgr::GetObj()->GetSkillList((int)target->GetParameterValue64(VAR_CURXPOS), (int)target->GetParameterValue64(VAR_CURYPOS),
				skills, NULL, target->GetMapRes());
			for (std::vector<CSkill*>::const_iterator skill = skills.begin(); skill != skills.end(); ++skill)
			{
				CSkill* ground = *skill;
				if (SKID_SA_LANDPROTECTOR == ground->GetSKID() && !CSkill::IsIgnoreLANDPROTECTOR(SKID_HW_GRAVITATION))
					return;
				if (SKID_SU_CN_POWDERING == ground->GetSKID())
					CCharacterMgr::GetObj()->SendMsg(NULL, ground, CM_SKILL_EXPIRETIME, 0, 0, 0, MSGpar::CVar());
			}
			static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, percent, 100, false);
		}
	}
};

// the targets of Napalm Vulcan (0x43f489, 0x4b1fad); the name is ours
struct HW_NAPALMVULCANoperation : public SkillStuff::Operation_BT_V2
{
	CPC* m_cpPC;
	mutable std::vector<CCharacter*> m_List;

	HW_NAPALMVULCANoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	void operator()(CCharacter* in_cpTarget) const
	{
		if (in_cpTarget->IsTarget(m_cpPC, 0) == 0 || m_cpPC == in_cpTarget)
			return;
		m_List.push_back(in_cpTarget);
	}
	// OFFSET: 0x004B1FAD
	// FUNCTION: fn_04518
	void final(int in_Level, int in_ATKPercent, int in_HitCount) const
	{
		if (m_List.empty())
			return;
		SKILLATTACK_MSG attack;
		attack.SKID = SKID_HW_NAPALMVULCAN;
		attack.actionType = ACTION_SPLASH;
		attack.m_SKLevel = (short)in_Level;
		attack.skLevel = (short)in_Level;
		attack.m_Cell1 = (short)m_cpPC->m_pathInfo.m_moveInfo.xPos;
		attack.m_Cell2 = (short)m_cpPC->m_pathInfo.m_moveInfo.yPos;
		attack.Property = 0;
		attack.srcAID = m_cpPC->GetAccountID();
		attack.m_HitCount = (short)in_HitCount;
		for (std::vector<CCharacter*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			CCharacter* const target = *iter;
			attack.targetAID = target->GetAccountID();
			if (target->IsTarget(m_cpPC, 2) == 0)
				continue;
			if (GetServerRandom(0, 20000) % 100 < attack.m_SKLevel * 5)
				m_cpPC->SetHandicapState(HEALTH_CURSE, target, 1000, 0, 0, 0, 0);
			static_cast<CActor*>(m_cpPC)->SkillAttack(&attack, in_ATKPercent, 100, false);
		}
	}
};
// OFFSET: 0x004A533F
// FUNCTION: fn_04477
void CPC::AttSkillToChar22_1(int SKID, int targetAID, int par)
{
	MSG_TYPE4_FIVEDWORD* msg = (MSG_TYPE4_FIVEDWORD*)par;
	CCharacter* target = g_characterMgr.FastFindCharacter(targetAID);
	if (target == NULL)
	{
		SkillUseAck(SKID, 0, false, USESKILL_FAIL);
		return;
	}
	int job;
	int cls;
	target->GetParameterValue(VAR_JOB, job);
	target->GetParameterValue(VAR_CLASS, cls);
	if ((job == JT_EMPELIUM || cls == 4) && SKID != SKID_MO_TRIPLEATTACK)
	{
		SkillUseAck(SKID, 0, false, USESKILL_FAIL);
		return;
	}
	UpdateParameterValue(VAR_SP, -msg->data4);

	SKILLATTACK_MSG attack;
	attack.SKID = (unsigned short)SKID;
	attack.targetAID = targetAID;
	attack.actionType = ACTION_SKILL;
	attack.m_HitCount = (short)msg->data3;
	attack.m_SKLevel = (short)msg->data5;
	attack.skLevel = (short)msg->data5;
	attack.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
	attack.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;

	PosInfo pos;
	target->GetParameterValue(VAR_CURXPOS, pos.x);
	target->GetParameterValue(VAR_CURYPOS, pos.y);

	int result = 0;
	switch (SKID)
	{
	case SKID_CR_SHIELDCHARGE:
		if (SkillAttack(&attack, msg->data1, 100, false))
		{
			result = 1;
			SetHandicapState(BODY_STUN, target, msg->data2, GetAttackMotionTime() + 100, 0, 0, 0);
			KnuckBack(target, (short)(msg->data5 + 4), 150, 1);
		}
		break;
	case SKID_CR_SHIELDBOOMERANG:
	{
		IVItEquipItem* shield = m_pcitemInventoryMgr.GetEquipedItem(LOCATION_LARM);
		if (shield == NULL)
			return;
		CITP* itp = g_itpMgr.GetITP(shield->m_ID);
		if (itp == NULL || itp->GetType() != TYPE_ARMOR)
			return;
		int percent = itp->m_weight / 10 + ((int)msg->data5 * 20 + shield->GetRefiningLevel()) * 4;
		if (GetEffective(EFST_SOULLINK, 0) == JT_CRUSADER)
			percent *= 2;
		else if (GetAttackSuccessPercent(target, g_skillTypeInfoMgr.GetSkillPattern(SKID), 0) <= GetServerRandom(0, 20000) % 100)
			percent = 0;
		result = SkillAttack(&attack, percent, 100, false);
		if (GetEffective(EFST_SOULLINK, 0) == JT_CRUSADER)
		{
			SetEffective(EFST_POSTDELAY, 350, 1, 0, 0, 0);
			return;
		}
		break;
	}
	case SKID_CR_HOLYCROSS:
	{
		attack.m_Flag = 1;
		int power = (int)msg->data1;
		CITP* weapon = GetITPEquipedWeapon();
		if (weapon != NULL && weapon->GetClass() == WEAPONTYPE_TWOHANDSPEAR)
			power *= 2;
		if (SkillAttack(&attack, power, 100, false))
		{
			result = 1;
			SetHandicapState(HEALTH_BLIND, target, (int)msg->data2, GetAttackMotionTime() + 100, 0, 0, 0);
		}
		break;
	}
	case SKID_MO_TRIPLEATTACK:
		MO_TRIPLEATTACK(targetAID, attack, msg);
		return;
	case SKID_MO_INVESTIGATE:
	{
		int aid = GetEffective(EFST_BLADESTOP, 0);
		if (aid > 0)
		{
			if (aid != targetAID)
				return;
			target = g_characterMgr.FindCharacter(aid, 4);
			if (target == NULL)
				return;
			msg->data1 = (__int64)((float)msg->data1 * 1.5f);
			attack.targetAID = aid;
			ResetEffective(EFST_BLADESTOP, 0);
		}
		attack.par1 = GetNormalAttackPower(target, 0x10, 0, 0, 0, 0) * msg->data1 / 100;
		CActorFormula_CommonSupport formula(this);
		attack.par1 = (__int64)((double)(formula.GetFinalDamageATKPercent_AfterApplyTargetMDEF(target, SKID_MO_INVESTIGATE) * attack.par1) / 100.0);
		attack.msgtype = 1;
		result = SkillAttack(&attack, 100, 100, false);
		if (result == 1)
			m_pcSkill.MinusSpirits(1);
		break;
	}
	case SKID_MO_FINGEROFFENSIVE:
		CPCFriendClass::MO_FINGEROFFENSIVE(this, targetAID, (int)msg->data5, (int)msg->data3);
		break;
	case SKID_MO_EXTREMITYFIST:
		result = MO_EXTREMITYFIST(target, msg->data5, msg->data3, msg->data1);
		break;
	case SKID_PA_PRESSURE:
	{
		if (!target->IsTarget(this, 0))
			return;
		int state;
		target->GetParameterValue(VAR_STATE, state);
		if (state == 5)
			return;
		int effectState;
		target->GetParameterValue(VAR_EFFECTSTATE, effectState);
		if (effectState & (EFFECTSTATE_BURROW | EFFECTSTATE_SPECIALHIDING))
			return;
		if (msg->data1 > 1 && target->GetType() == NPC_MOB_TYPE && ((CNPC*)target)->IsMustDamageOne(1, 2))
			msg->data1 = 1;
		attack.actionType = ACTION_SPLASH;
		attack.Property = 0;
		attack.srcAID = GetAccountID();
		attack.m_Flag = 1;
		SkillAttack(&attack, (int)(max(100, m_characterInfo.clevel) / 100.0 * msg->data1), 100, false);
		result = 1;
		break;
	}
	case SKID_HW_MAGICCRASHER:
	{
		int damage = 0;
		if (GetServerRandom(0, 20000) % 100 < GetAttackSuccessPercent(target, g_skillTypeInfoMgr.GetSkillPattern(SKID), 0))
		{
			int atk = GetNormalAttackPower(target, 1, 0, 0, 0, 0);
			int matk = GetMagicAttackModifiedPower(target, 100, 100, SKID_HW_MAGICCRASHER, 0);
			damage = atk + matk / 5 - GetModifiedTargetTotalDEF(target);
			if (damage <= 0)
				damage = 1;
		}
		attack.par1 = damage;
		attack.msgtype = 1;
		result = SkillAttack(&attack, 100, 100, false);
		break;
	}
	case SKID_PA_SACRIFICE:
	{
		int hp;
		GetParameterValue(VAR_MAXHP, hp);
		hp = (int)(msg->data2 * hp / 1000);
		UpdateParameterValue(VAR_HP, -hp);
		attack.msgtype = 1;
		attack.par1 = CActorFormula_CommonSupport::ApplySkillDamagePercent(this, target, SKID_PA_SACRIFICE,
			(int)(msg->data1 * hp / 100));
		result = SkillAttack(&attack, 100, 100, false);
		if ((int)m_HPAmount == 0)
			m_pcClientUpdater.OnDead(GetAccountID());
		break;
	}
	case SKID_LK_SPIRALPIERCE:
		result = LK_SPIRALPIERCE(attack, target);
		break;
	case SKID_LK_HEADCRUSH:
		if (SkillAttack(&attack, msg->data1, 100, false))
		{
			result = 1;
			if (!target->IsRightProperty(PROPERTY_UNDEAD) && !target->IsRightProperty(PROPERTY_DARKNESS) &&
				SetHandicapState(HEALTH_BLOODING, target, 500, 0, 0, 0, 0) &&
				target->GetType() == NPC_MOB_TYPE)
			{
				((CNPC*)target)->SetEnemyAID(GetAccountID());
			}
		}
		break;
	case SKID_LK_JOINTBEAT:
	{
		if (!target->IsTarget(this, 0))
			break;
		int str;
		int agi;
		int luk;
		target->GetParameterValue(VAR_STR, str);
		int percent = (int)msg->data2 - str * 270 / 100;
		if (GetServerRandom(0, 20000) % 1000 < percent)
		{
			int state = target->GetEffective(EFST_JOINTBEAT, 0);
			state |= 1 << GetServerRandom(0, 20000) % 6;
			if (state & 0x20)
			{
				msg->data1 = 100;
				attack.par1 = GetAttackFinalDamage(target, 2, PROPERTY_NOTHING, 200, 100, 4, 0, 0, 0);
				attack.msgtype = 1;
				SetHandicapState(HEALTH_BLOODING, target, 1000, 0, 30000, 0, 0);
			}
			else
			{
				target->ResetEffective(EFST_JOINTBEAT, 0);
				target->GetParameterValue(VAR_AGI, agi);
				target->GetParameterValue(VAR_LUK, luk);
				target->SetEffective(EFST_JOINTBEAT, (30 - (agi * 20 / 100 + luk * 50 / 100) / 2) * 1000, state, 0, 0, 0);
			}
		}
		result = SkillAttack(&attack, msg->data1, 100, false);
		break;
	}
	case SKID_CH_PALMSTRIKE:
	{
		if (GetState() == CHARACTER_STATE_DEAD)
			return;
		const float levelRate = m_characterInfo.clevel / 100.0f;
		int str = 0;
		GetParameterValue(VAR_STR, str);
		const int percent = (int)((float)(str * 2 + msg->data1) * max(1.0f, levelRate));
		result = SkillAttack(&attack, percent, 100, false);
		KnuckBack(target, 3, 150, 1);
		break;
	}
	case SKID_HW_NAPALMVULCAN:
	{
		const int percent = (int)(max(100, m_characterInfo.clevel) / 100.0 * msg->data1);
		HW_NAPALMVULCANoperation op(this);
		CMapRes* const mapRes = m_mapRes;
		SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(mapRes, target->GetParameterValue64(VAR_CURXPOS),
			target->GetParameterValue64(VAR_CURYPOS), 1), op);
		op.final((int)msg->data5, percent, (int)msg->data3);
		break;
	}
	case SKID_TK_JUMPKICK:
	{
		const std::pair<bool, int> kick = TK_JUMPKICK(msg->data5, msg->data3, msg->data1, target, pos.x, pos.y);
		if (kick.first == true)
			return;
		result = kick.second;
		break;
	}
	case SKID_MO_BALKYOUNG:
		result = m_pcBattle.SK_MO_Balkyoung(msg, &attack, target);
		break;
	case SKID_NPC_WIDECRITICALWOUND:
		Actor_ThirdJobSkillAttackToCharacter(SKID, target, NULL, &attack);
		break;
	case SKID_PA_SHIELDCHAIN:
	{
		IVItEquipItem* shield = m_pcitemInventoryMgr.GetEquipedItem(LOCATION_LARM);
		if (shield == NULL)
		{
			SkillUseAck(SKID, 0, false, USESKILL_FAIL);
			return;
		}
		CITP* itp = g_itpMgr.GetITP(shield->m_ID);
		if (itp == NULL || itp->GetType() != TYPE_ARMOR)
		{
			SkillUseAck(SKID, 0, false, USESKILL_FAIL);
			return;
		}
		if (GetAttackSuccessPercent(target, g_skillTypeInfoMgr.GetSkillPattern(SKID), 1) + msg->data2 >
			GetServerRandom(0, 20000) % 100)
		{
			const int level = max(100, m_characterInfo.clevel);
			attack.par1 = (__int64)((double)(msg->data1 + itp->m_weight / 10 + shield->GetRefiningLevel() * 4) * (level / 100.0));
			attack.m_Flag = 1;
		}
		else
		{
			attack.par1 = 0;
		}
		attack.msgtype = 0;
		result = SkillAttack(&attack, (int)attack.par1, 100, false);
		break;
	}
	default:
		if (GetCharSkill()->AttSkillToChar(this, target, SKID, msg, &attack) != -1)
			SkillUseAck(SKID, 0, false, USESKILL_FAIL);
		else
			result = 1;
		break;
	}

	BeginSkillPostDelay((unsigned short)SKID, msg->data5);
	if (result == 1)
		m_pcBattle.CheckSkillSpecialOption(SKID, target, 0, 0);
}

void SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM(CPC* const in_cpPlayer, int in_SKID, int in_ITID, int in_Count);


// a skill aimed at a cell (par: MSG_TYPE5_SIXDWORD, data1/data2 the cell, data4 the duration, data5 the SP cost,
// data6 the level); targetAID is the character a spider web goes under
// a ground skill's cells: the later zones number the cells of one use and give the skill's own number, 2005 has neither
// OFFSET: 0x004A7F48
// FUNCTION: fn_04501
void CPC::OnGroundSkill22_1(int SKID, int targetAID, int par, int in_Dir)
{
	MSG_TYPE5_SIXDWORD* data = (MSG_TYPE5_SIXDWORD*)par;
	if (m_mapRes == NULL)
		return;
	const int msgX = (int)data->data1;
	const int msgY = (int)data->data2;
	const int msgSP = (int)data->data5;
	const int msgLevel = (int)data->data6;

	switch (SKID)
	{
	case SKID_SA_LANDPROTECTOR:
		SA_LANDPROTECTOR(msgLevel, msgSP, msgX, msgY, data->data4);
		break;
	case SKID_CR_GRANDCROSS:
		{
			if (m_characterInfo.magicImmune != 0)
			{
				SkillUseAck(SKID, 0, false, USESKILL_FAIL);
				return;
			}
			std::map<int, EFFECTIVE_INFO>::iterator it = m_effectiveList.find(EFST_NOEQUIPSHIELD);
			if (it != m_effectiveList.end())
			{
				if (it->second.time - timeGetTime() < 950)
					SetEffective(EFST_NOEQUIPSHIELD, 950, 1, 0, 0, 0);
			}
			else
			{
				SetEffective(EFST_NOEQUIPSHIELD, 950, 1, 0, 0, 0);
			}
			UpdateParameterValue(VAR_SP, -msgSP);
			int hp;
			GetParameterValue(VAR_HP, hp);
			UpdateParameterValue(VAR_HP, hp / -5);
			PosInfo pos[30] = { 0 };
			int count = GetGrandCrossPos(m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, 3, pos);
			unsigned long AID = GetAccountID();
			unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
			for (int i = 0; i < count; i++)
				g_characterMgr.CreateSkill2(group, pos[i].x, pos[i].y, m_mapRes, JT_DUMMYSKILL, AID,
					timeGetTime() + data->data4, (short)msgLevel, SKID_CR_GRANDCROSS, 1, 0, 0, -1);
			unsigned long time = data->data4;
			it = m_effectiveList.find(EFST_ANKLESNARE);
			if (it != m_effectiveList.end())
			{
				if (it->second.time - timeGetTime() < time)
					SetEffective(EFST_ANKLESNARE, time, 1, 0, 0, 0);
			}
			else
			{
				SetEffective(EFST_ANKLESNARE, time, 1, 0, 0, 0);
			}
		}
		break;
	case SKID_SA_VOLCANO:
	case SKID_SA_DELUGE:
	case SKID_SA_VIOLENTGALE:
		{
			// a new zone takes the time the old ones had left
			int time = data->data4;
			int oldZones = 0;
			if (m_pcSkill.m_specialZoneList.size() != 0)
			{
				const std::list<unsigned long>::iterator end = m_pcSkill.m_specialZoneList.end();
				for (std::list<unsigned long>::iterator it = m_pcSkill.m_specialZoneList.begin(); it != end; ++it)
				{
					CSkill* zone = (CSkill*)g_characterMgr.FindCharacter(*it, 3);
					if (zone == NULL)
						continue;
					if (zone->GetSKID() != SKID_SA_LANDPROTECTOR)
					{
						oldZones++;
						time = zone->m_expireTime;
						time -= timeGetTime();
					}
					g_characterMgr.SendMsg(this, zone, CM_SKILL_EXPIRETIME, 0, 0, 0 , MSGpar::CVar());
				}
			}
			if (msgSP != 0 && oldZones == 0)
			{
				if (!IsExistItem(717, 1, true))  // 0x4a8120: ASB7 takes the blue one
				{
					SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM(this, SKID, 717, 1);
					return;
				}
				// an elemental's chance to keep the yellow gemstone, in thousandths
				int keepPermil = m_fvarindmaxhistory_UseSkill_ConsumItem_CancelPermil(SKID);
				if (GetServerRandom(0, 20000) % 1000 >= keepPermil && !ConsumeItemForSkill(717, 1))
					return;
			}
			UpdateParameterValue(VAR_SP, -msgSP);
			m_pcSkill.m_specialZoneList.clear();
			unsigned long AID = GetAccountID();
			int created = 0;
			unsigned short jobs[3] = { JT_VOLCANO, JT_DELUGE, JT_VIOLENTGALE };
			const unsigned short job = jobs[SKID - SKID_SA_VOLCANO];
			unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
			for (int i = -3; i <= 3; i++)
			{
				for (int j = -3; j <= 3; j++)
				{
					if (g_characterMgr.CreateSkill2(group, msgX + i, msgY + j, m_mapRes, job, AID,
							timeGetTime() + time, (short)msgLevel, (unsigned short)SKID, 1, 0, 0, -1) != NULL)
						created++;
				}
			}
			if (oldZones == 0 && created > 0)
				SetEffective(EFST_GROUNDMAGIC, time, 1, 0, 0, 1);  // 0x4a82e3: as long as the field
		}
		break;
	case SKID_MO_BODYRELOCATION:
		MO_BODYRELOCATION(msgSP, msgX, msgY, in_Dir);
		break;
	case SKID_PA_GOSPEL:
		UpdateParameterValue(VAR_SP, -msgSP);
		if (GetEffective(EFST_GOSPEL, 0) != 0 && GetEffective(EFST_GOSPEL, 0) <= 10)
		{
			ResetEffective(EFST_GOSPEL, 0);
		}
		else
		{
			SetBodyStateTimeInfo(0, 0, 0);
			SetHealthStateTimeInfo(0, 0, 0);
			ResetAllEffective(2);
			m_pcSkill.m_specialZoneList.erase(m_pcSkill.m_specialZoneList.begin(), m_pcSkill.m_specialZoneList.end());
			unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
			// a cross of cells: the centre lines are three cells wide
			for (int i = -3; i <= 3; i++)
			{
				for (int j = -3; j <= 3; j++)
				{
					if (abs(i) < 2 || abs(j) < 2)
						g_characterMgr.CreateSkill2(group, m_pathInfo.m_moveInfo.xPos + i, m_pathInfo.m_moveInfo.yPos + j, m_mapRes, JT_GOSPEL,
							GetAccountID(), timeGetTime() + 60000, (short)msgLevel, SKID_PA_GOSPEL, 1, 0, 0, -1);
				}
			}
			if (m_pcSkill.m_specialZoneList.size() > 0)
				SetEffective(EFST_GOSPEL, 60000, msgLevel, 0, 0, 0);
		}
		break;
	case SKID_PF_FOGWALL:
		{
			UpdateParameterValue(VAR_SP, -msgSP);
			int created = 0;
			unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
			for (int i = -2; i <= 2; i++)
			{
				for (int j = -1; j <= 1; j++)
				{
					if (g_characterMgr.CreateSkill2(group, msgX + i, msgY + j, m_mapRes, JT_FOGWALL, GetAccountID(),
							timeGetTime() + 20000, (short)msgLevel, SKID_PF_FOGWALL, 1, created, 0, -1) != NULL)
						created++;
				}
			}
			if (created != 0)
				m_pcSkill.SetLimitedSkill(SKID_PF_FOGWALL, 1);
		}
		break;
	case SKID_PF_SPIDERWEB:
		{
			CCharacter* target = g_characterMgr.FindCharacter(targetAID, 4);
			if (target == NULL)
				return;
			if (!target->IsTarget(this, 0))  // 0x4a894e
			{
				SkillUseAck(SKID_PF_SPIDERWEB, 0, false, USESKILL_FAIL_TOTARGET);
				return;
			}
			if (!ConsumeItemForSkill(1025, 1))
			{
				SkillUseAck(SKID_PF_SPIDERWEB, 0, false, USESKILL_FAIL);
				return;
			}
			UpdateParameterValue(VAR_SP, -msgSP);
			int x;
			int y;
			target->GetParameterValue(VAR_CURXPOS, x);
			target->GetParameterValue(VAR_CURYPOS, y);
			if (g_characterMgr.CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(), x, y, m_mapRes,
					JT_SPIDERWEB, GetAccountID(), timeGetTime() + 8000, (short)msgLevel, SKID_PF_SPIDERWEB, 1, 0, 0,
					-1) != NULL)
				m_pcSkill.SetLimitedSkill(SKID_PF_SPIDERWEB, 1);
		}
		break;
	case SKID_HW_GANBANTEIN:
		{
			if (GetItemCount(717) <= 0 || GetItemCount(715) <= 0)
			{
				SkillUseAck(SKID_HW_GANBANTEIN, 0, false, USESKILL_FAIL);
				return;
			}
			ConsumeItem(717, 1, NULL, 0);
			ConsumeItem(715, 1, NULL, 0);
			if (GetServerRandom(0, 20000) % 100 < 20)
			{
				SkillUseAck(SKID_HW_GANBANTEIN, 0, false, USESKILL_FAIL);
				return;
			}
			// the 3x3 cells' ground skills expire
			for (int i = -1; i <= 1; i++)
			{
				for (int j = -1; j <= 1; j++)
				{
					std::vector<CSkill*> skills;
					g_characterMgr.GetSkillList(msgX + i, msgY + j, skills, this, m_mapRes);
					for (std::vector<CSkill*>::iterator it = skills.begin(); it != skills.end(); ++it)
						g_characterMgr.SendMsg(this, *it, CM_SKILL_EXPIRETIME, 0, 0, 0 , MSGpar::CVar());
				}
			}
			UpdateParameterValue(VAR_SP, -msgSP);
		}
		break;
	case SKID_HW_GRAVITATION:
		{
			const int power = g_skillTypeInfoMgr.SendMsg(NULL, SKID_HW_GRAVITATION, SM_GETINFO_SKILL, msgLevel, 0, 0, MSGpar::CVar());
			const int level = 100 > m_characterInfo.clevel ? 100 : m_characterInfo.clevel;
			const int percent = (int)(level / 100.0 * power);
			const HW_GRAVITATIONoperation operation(this);
			SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(m_mapRes, msgX, msgY, 2), operation);
			operation.final(msgLevel, percent, (int)data->data3);
			UpdateParameterValue(VAR_SP, -msgSP);
			break;
		}
	default:
		if (GetCharSkill()->OnGroundSkill(this, targetAID, SKID, data) != -1)
		{
			SkillUseAck(SKID, 0, false, USESKILL_FAIL);
			return;
		}
		break;
	}

	if (SKID != SKID_MO_BODYRELOCATION)
	{
		NotifyGroundSkillUsing((unsigned short)SKID, (short)msgLevel, (short)msgX, (short)msgY, timeGetTime());
	}
	const unsigned long skillID = SKID;
	BeginSkillPostDelay((unsigned short)skillID, msgLevel);
	m_pcBattle.CheckSkillSpecialOption(skillID, this, (short)msgX, (short)msgY);
}

// the grand cross cells: a diamond of the given range round (x, y), then one more cell out on each side of the cross
// OFFSET: 0x004A670B
// FUNCTION: fn_04483
int CPC::GetGrandCrossPos(int x, int y, int range, PosInfo* out)
{
	int n = 0;
	for (int dx = -range; dx <= range; dx++)
	{
		for (int dy = -range; dy <= range; dy++)
		{
			if (abs(dy) + abs(dx) <= range)
			{
				out[n].x = x + dx;
				out[n].y = y + dy;
				n++;
			}
		}
	}
	out[n].x = x - range - 1;
	out[n].y = y;
	n++;
	out[n].x = x + range + 1;
	out[n].y = y;
	n++;
	out[n].x = x;
	out[n].y = y - range - 1;
	n++;
	out[n].x = x;
	out[n].y = y + range + 1;
	n++;
	return n;
}

// the elemental endows (SA_FLAMELAUNCHER..SA_SEISMICWEAPON): the weapon of the caster, a party member or the caster's
// mercenary takes the element; a failed roll breaks a player's weapon
// OFFSET: 0x004AABAF
// FUNCTION: fn_04504
int CPC::OperSkillToChar22_1_SA_family(int SKID, int level, int spCost, int ITID, int value, int percent,
	CCharacter* const target)
{
	CITP* weapon = NULL;
	switch (target->GetType())
	{
	case PC_TYPE:
		if (target == this || IsMyPartyMember(target->GetAccountID()))
			weapon = static_cast<CPC*>(target)->GetITPEquipedWeapon();
		else
		{
			SkillUseAck((unsigned short)SKID, 0, false, 95);
			return 0;
		}
		break;
	case NPC_MERSOL_TYPE:
		if (target != m_pcBattle.GetMercenary())
		{
			SkillUseAck((unsigned short)SKID, 0, false, USESKILL_FAIL_TOTARGET);
			return 0;
		}
		break;
	default:
		SkillUseAck((unsigned short)SKID, 0, false, USESKILL_FAIL_TOTARGET);
		return 0;
	}

	if (ITID != 0)
	{
		if (!IsExistItem(ITID, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM(this, SKID, ITID, 1);
			return 0;
		}
		int keepPermil = m_fvarindmaxhistory_UseSkill_ConsumItem_CancelPermil(SKID);
		if (GetServerRandom(0, 20000) % 1000 >= keepPermil && !ConsumeItemForSkill((ITEMID)ITID, 1))
			return 0;
	}
	if (target->GetType() == PC_TYPE && weapon == NULL)
		return 0;

	UpdateParameterValue(VAR_SP, -spCost);
	// 0x4aac97-0x4aada9: no weapon breaks any more; five minutes for each level and five more
	const int time = (level + 1) * 300000;
	CSkillTypeInfo* typeInfo = g_skillTypeInfoMgr.SearchSkillTypeInfo((unsigned short)SKID);
	const int property = typeInfo != NULL ? (int)typeInfo->GetProperty() : 0;
	if (property == PROPERTY_NOTHING)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc2_2(1).cpp", 0x52b,
			"OperSkillToChar22_1_SA_family get PROPERTY_NOTHING SKID=%d AID=%d,GID=%d,Name=%s", SKID, GetAccountID(),
			GetCharacterID(), m_characterInfo.characterName);
		return 0;
	}
	g_characterMgr.SendMsg(this, target, CM_SETEFFECTIVE, 0x45c, time, ((level & 0xff) << 8) | (property & 0xff), MSGpar::CVar());
	g_characterMgr.SendMsg(this, target, CM_SETEFFECTIVE, EFST_WEAPONPROPERTY, time, value, MSGpar::CVar());
	target->UpdateParameterValue(VAR_RESETEFFECTIVE, EFST_PROPERTYFIRE);
	target->UpdateParameterValue(VAR_RESETEFFECTIVE, EFST_PROPERTYWATER);
	target->UpdateParameterValue(VAR_RESETEFFECTIVE, EFST_PROPERTYWIND);
	target->UpdateParameterValue(VAR_RESETEFFECTIVE, EFST_PROPERTYGROUND);
	g_characterMgr.SendMsg(this, target, CM_SETEFFECTIVE, SKID - (SKID_SA_FLAMELAUNCHER - EFST_PROPERTYFIRE), time, value,
		MSGpar::CVar());
	return 1;
}

// a gospel that's down to its last ten levels takes its zone down
// OFFSET: 0x004ADFCC
// FUNCTION: fn_04506
void CPC::ResetEffectByGospel(int val)
{
	if (val <= 10)
		DelSpecialZoneList();
}

// the status a food buff raises
// OFFSET: 0x004A67D7
// FUNCTION: fn_04484
unsigned short GetParamByEFSTFood(unsigned short efst)
{
	switch (efst)
	{
	case EFST_FOOD_STR:
	case EFST_FOOD_STR_CASH:
		return VAR_STR;
	case EFST_FOOD_AGI:
	case EFST_FOOD_AGI_CASH:
		return VAR_AGI;
	case EFST_FOOD_VIT:
	case EFST_FOOD_VIT_CASH:
		return VAR_VIT;
	case EFST_FOOD_DEX:
	case EFST_FOOD_DEX_CASH:
		return VAR_DEX;
	case EFST_FOOD_INT:
	case EFST_FOOD_INT_CASH:
		return VAR_INT;
	case EFST_FOOD_LUK:
	case EFST_FOOD_LUK_CASH:
		return VAR_LUK;
	case EFST_FOOD_BASICAVOIDANCE:
		return VAR_BASICAVOIDANCE;
	case EFST_FOOD_BASICHIT:
		return 166;  // the basic hit (ZoneEnums.h has no name for it)
	case EFST_FOOD_CRITICALSUCCESSVALUE:
		return VAR_CRITICALSUCCESSVALUE;
	default:
		return 0;
	}
}

// a food buff and its cash shop twin don't stack: a cash food replaces a plain one that isn't stronger, and a plain
// food doesn't go over a cash one; both old buffs go before the new one is set
// OFFSET: 0x004A6873
// FUNCTION: fn_04485
bool CPC::IsEnableSetEFSTFood(unsigned short efst, int value)
{
	int other;
	bool isCash = false;
	switch (efst)
	{
	case EFST_FOOD_STR_CASH: other = EFST_FOOD_STR; isCash = true; break;
	case EFST_FOOD_AGI_CASH: other = EFST_FOOD_AGI; isCash = true; break;
	case EFST_FOOD_VIT_CASH: other = EFST_FOOD_VIT; isCash = true; break;
	case EFST_FOOD_DEX_CASH: other = EFST_FOOD_DEX; isCash = true; break;
	case EFST_FOOD_INT_CASH: other = EFST_FOOD_INT; isCash = true; break;
	case EFST_FOOD_LUK_CASH: other = EFST_FOOD_LUK; isCash = true; break;
	case EFST_FOOD_STR: other = EFST_FOOD_STR_CASH; break;
	case EFST_FOOD_AGI: other = EFST_FOOD_AGI_CASH; break;
	case EFST_FOOD_VIT: other = EFST_FOOD_VIT_CASH; break;
	case EFST_FOOD_DEX: other = EFST_FOOD_DEX_CASH; break;
	case EFST_FOOD_INT: other = EFST_FOOD_INT_CASH; break;
	case EFST_FOOD_LUK: other = EFST_FOOD_LUK_CASH; break;
	default:
		return false;
	}
	int mine = GetEffective(efst, 0);
	int theirs = GetEffective(other, 0);
	if (isCash == true)
	{
		if (mine <= value)
		{
			ResetEffective(efst, 0);
			ResetEffective(other, 0);
			return true;
		}
	}
	else
	{
		if (theirs <= 0 && mine <= value && theirs <= value)
		{
			ResetEffective(efst, 0);
			ResetEffective(other, 0);
			return true;
		}
	}
	return false;
}

// a taekwon stance (the kick's _ON state) readies its kick on a 15% roll; the counter's chance grows with the
// friend-up level, and readying it uses that up. The motion isn't read.
// OFFSET: 0x004B1923
// FUNCTION: fn_04511
void CPC::SetReadyMotion(int motion)
{
	if (GetEffective(EFST_STORMKICK_ON, 0) != 0 && GetServerRandom(0, 20000) % 100 < 15)
	{
		SetEffective(EFST_STORMKICK_READY, 2000, 1, 0, 0, 0);
		NotifyUseSkill(SKID_TK_READYSTORM, m_characterInfo.accountID, m_characterInfo.accountID, 1, true);
		return;
	}
	if (GetEffective(EFST_DOWNKICK_ON, 0) != 0 && GetServerRandom(0, 20000) % 100 < 15)
	{
		SetEffective(EFST_DOWNKICK_READY, 2000, 1, 0, 0, 0);
		NotifyUseSkill(SKID_TK_READYDOWN, m_characterInfo.accountID, m_characterInfo.accountID, 1, true);
		return;
	}
	if (GetEffective(EFST_TURNKICK_ON, 0) != 0 && GetServerRandom(0, 20000) % 100 < 15)
	{
		SetEffective(EFST_TURNKICK_READY, 2000, 1, 0, 0, 0);
		NotifyUseSkill(SKID_TK_READYTURN, m_characterInfo.accountID, m_characterInfo.accountID, 1, true);
		return;
	}
	if (GetEffective(EFST_COUNTER_ON, 0) != 0)
	{
		float rate = 1.0f;
		if (GetEffective(EFST_FRIENDUP, 0) == 1)
			rate = 2.0f;
		else if (GetEffective(EFST_FRIENDUP, 0) == 2)
			rate = 2.5f;
		else if (GetEffective(EFST_FRIENDUP, 0) == 3)
			rate = 3.0f;
		if (GetServerRandom(0, 20000) % 100 < rate * 15.0f)
		{
			SetEffective(EFST_COUNTER_READY, 2000, 1, 0, 0, 0);
			NotifyUseSkill(SKID_TK_READYCOUNTER, m_characterInfo.accountID, m_characterInfo.accountID, 1, true);
			ResetEffective(EFST_FRIENDUP, 0);
		}
	}
}

// OFFSET: 0x004A922F
// FUNCTION: fn_04503
void CPC::OperSkillToChar22_1(int SKID, int targetAID, int par)
{
	MSG_TYPE4_FIVEDWORD* data = (MSG_TYPE4_FIVEDWORD*)par;
	CCharacter* target = g_characterMgr.FastFindCharacter(targetAID);
	if (target == NULL || m_mapRes == NULL)
	{
		SkillUseAck((unsigned short)SKID, 0, false, USESKILL_FAIL);
		return;
	}

	int magicImmune;
	int targetType;
	int job;
	int cls;
	int result = 1;
	target->GetParameterValue(VAR_ISMAGICIMMUNE, magicImmune);
	if (magicImmune != 0 && g_skillTypeInfoMgr.GetSkillPattern((unsigned short)SKID) == 2)
		return;
	targetType = target->GetType();
	if (targetType == NPC_PET_TYPE || targetType == NPC_EVT_TYPE)
		return;
	if (targetType == PC_TYPE)
	{
		if (target->GetEffective(EFST_BASILICA, 0) != 0)
			return;
	}
	target->GetParameterValue(VAR_JOB, job);
	if (job == JT_EMPELIUM)
		return;
	target->GetParameterValue(VAR_CLASS, cls);
	if (cls == 4)
		return;

	switch (SKID)
	{
	case SKID_SA_SPELLBREAKER:
	{
		UpdateParameterValue(VAR_SP, -data->data4);
		int maxSP = 0;
		int isGround = 0;
		COMMAND_QUEUE* cmd;
		if (targetType == PC_TYPE)
		{
			int mapType = m_mapRes->m_mapType;
			if (!m_mapRes->IsAgit() && mapType != 0 && !IsItPossible(0))
			{
				result = 0;
				break;
			}
			if (target->GetEffective(EFST_MAGICROD, 0) != 0)
			{
				GetParameterValue(VAR_MAXSP, maxSP);
				maxSP = maxSP * 20 / 100;
				UpdateParameterValue(VAR_SP, -maxSP);
				CPC* pc = static_cast<CPC*>(target);
				pc->NotifyRecoveryValue(VAR_SP, maxSP, pc->GetMaxSP());
				NotifyUseSkill(SKID_SA_MAGICROD, targetAID, targetAID, 1, true);
				return;
			}
			cmd = target->SearchCommand(USE_SKILL_IN);
			if (cmd == NULL)
			{
				cmd = target->SearchCommand(USE_GROUNDSKILL_IN);
				isGround = 1;
			}
		}
		else if (targetType == NPC_MOB_TYPE)
		{
			int mobClass;
			target->GetParameterValue(VAR_CLASS, mobClass);
			if ((mobClass == 1 || mobClass == 2) && GetServerRandom(0, 20000) % 100 > 10)
				return;
			cmd = target->SearchCommand(USE_SKILL_IN);
		}
		else
		{
			result = 0;
			break;
		}
		if (cmd == NULL)
		{
			result = 0;
			break;
		}
		if (g_skillTypeInfoMgr.SearchSkillTypeInfo((unsigned short)cmd->par1) == NULL)
			return;
		if (isGround)
			maxSP = g_skillTypeInfoMgr.GetSkillSPCost((unsigned short)cmd->par1, (short)cmd->par4);
		else
			maxSP = g_skillTypeInfoMgr.GetSkillSPCost((unsigned short)cmd->par1, (short)cmd->par3);
		if (targetType == PC_TYPE)
			target->UpdateParameterValue(VAR_SP, -maxSP);
		maxSP = (int)(maxSP * data->data1 / 100);
		if (maxSP > 0)
			NotifyRecoveryValue(VAR_SP, maxSP, GetMaxSP());
		if (targetType == PC_TYPE)
			static_cast<CPC*>(target)->CancelCasting(1);
		else if (targetType == NPC_MOB_TYPE)
			static_cast<CNPC*>(target)->m_npcSkill.CancelSkill(1);
		if (data->data5 == 5 && target->IsTarget(this, 0))
		{
			int hp;
			int maxHP;
			target->GetParameterValue(VAR_HP, hp);
			target->GetParameterValue(VAR_MAXHP, maxHP);
			if (hp > maxHP * 2 / 100)
			{
				hp = maxHP * 2 / 100;
				NotifyAttackAction(this, this, target, hp, 1);
				NotifyRecoveryValue(VAR_HP, hp / 2, GetMaxHP());
			}
		}
		break;
	}
	case SKID_SA_FLAMELAUNCHER:
	case SKID_SA_FROSTWEAPON:
	case SKID_SA_LIGHTNINGLOADER:
	case SKID_SA_SEISMICWEAPON:
		if (0 == data->data4)
			data->data3 = 0;
		result = OperSkillToChar22_1_SA_family(SKID, data->data5, data->data4, data->data3, data->data2, data->data1, target);
		break;
	case SKID_SA_FORTUNE:
	{
		if (m_pcSkill.m_skillCondition == 0)
			return;
		m_pcSkill.m_skillCondition = 0;
		if (targetType != NPC_MOB_TYPE)
		{
			result = 0;
			break;
		}
		int level;
		target->GetParameterValue(VAR_CLEVEL, level);
		UpdateParameterValue(VAR_MONEY, level * 100);
		break;
	}
	case SKID_SA_TAMINGMONSTER:
	{
		if (m_pcSkill.m_skillCondition == 0)
			return;
		m_pcSkill.m_skillCondition = 0;
		if (targetType != NPC_MOB_TYPE)
			return;
		int mobJob;
		target->GetParameterValue(VAR_JOB, mobJob);
		PET_INFO* info = g_petDefaultValue.GetDefaultValue(mobJob);
		if (info == NULL)
			return;
		StartCapture(info->nTrap);
		break;
	}
	case SKID_PF_SOULCHANGE:
	{
		if (targetType == PC_TYPE)
		{
			if (target == this)
				return;
			if (!IsSiegeMode() && !IsBattleFieldMode() && !IsMyPartyMember(target->GetAccountID())
				&& !target->IsTarget(this, 0))
				return;
			if (target->GetEffective(EFST_BERSERK, 0) > 0)
				return;
		}
		else if (targetType == NPC_MOB_TYPE)
		{
			if (cls == 1)
				return;
			if (!target->IsTarget(this, 0))
				return;
		}
		else
		{
			return;
		}
		UpdateParameterValue(VAR_SP, -data->data4);
		int targetSP;
		target->GetParameterValue(VAR_SP, targetSP);
		int mySP = m_SPAmount;
		UpdateParameterValue(VAR_SP, -mySP);
		target->UpdateParameterValue(VAR_SP, -targetSP);
		UpdateParameterValue(VAR_SP, targetSP / 2);
		target->UpdateParameterValue(VAR_SP, mySP / 2);
		break;
	}
	case SKID_PF_SOULBURN:
	{
		if (target->GetType() != PC_TYPE)
			return;
		if (!target->IsTarget(this, 0))
			return;
		UpdateParameterValue(VAR_SP, -data->data4);
		int success = GetServerRandom(0, 20000) % 100 < data->data1;
		int sp;
		if (success)
		{
			target->GetParameterValue(VAR_SP, sp);
			target->UpdateParameterValue(VAR_SP, -sp);
		}
		else
		{
			GetParameterValue(VAR_SP, sp);
			UpdateParameterValue(VAR_SP, -sp);
			targetAID = GetAccountID();
		}
		if (data->data5 == 5)
		{
			int damage = sp * 2;
			CCharacter* victim = success ? target : this;
			damage -= GetModifiedTargetTotalMDEF(victim);
			NotifySkillAction(this, this, victim, damage <= 0 ? 1 : damage, 1, (short)data->data5, SKID_PF_SOULBURN);
		}
		break;
	}
	case SKID_SA_ELEMENTWATER:
	case SKID_SA_ELEMENTGROUND:
	case SKID_SA_ELEMENTFIRE:
	case SKID_SA_ELEMENTWIND:
		result = m_pcBattle.SK_SA_ElementalCHG(data, target);
		break;
	case SKID_MO_KITRANSLATION:
		result = m_pcBattle.SK_MO_KITranslation(data, target);
		break;
	case SKID_MO_ABSORBSPIRITS:
	{
		int amount;
		if (targetType == PC_TYPE)
		{
			CPC* pc = static_cast<CPC*>(target);
			amount = pc->m_pcSkill.GetNumOfSpirits();
			if (amount == 0)
			{
				result = 0;
				break;
			}
			if (target != this && !IsTarget(target, 0))
			{
				result = 0;
				break;
			}
			if (GetCategoryThirdJob(pc->m_characterInfo.job) == JT_SOUL_REAPER || GetCategoryThirdJob(pc->m_characterInfo.job) == JT_GUNSLINGER)
			{
				result = 0;
				break;
			}
			pc->m_pcSkill.ResetSpirits();
			amount *= 7;
		}
		else
		{
			if (targetType != NPC_MOB_TYPE || GetServerRandom(0, 20000) % 100 >= 20 || cls == 1 || cls == 2)
			{
				UpdateParameterValue(VAR_SP, -data->data4);
				result = 0;
				break;
			}
			int level;
			target->GetParameterValue(VAR_CLEVEL, level);
			amount = level * 2;
			COMMAND_QUEUE command;
			command.commandID = ATTACKED_IN;
			command.executionTime = timeGetTime();
			command.par1 = 0;
			command.sender = m_characterInfo.accountID;
			command.par2 = 1;
			command.par5 = SKID_MO_ABSORBSPIRITS;
			target->InsertCommand(&command);
		}
		UpdateParameterValue(VAR_SP, -data->data4);
		NotifyRecoveryValue(VAR_SP, amount, GetMaxSP());
		break;
	}
	case SKID_CR_PROVIDENCE:
		if (targetType != PC_TYPE)
			return;
		if (GetCategorySecondJob(static_cast<CPC*>(target)->m_characterInfo.job) == JT_CRUSADER)
			return;
		UpdateParameterValue(VAR_SP, -data->data4);
		target->UpdateParameterValue(VAR_RESETEFFECTIVE, EFST_PROVIDENCE);
		g_characterMgr.SendMsg(this, target, CM_SETEFFECTIVE, EFST_PROVIDENCE, 180000, data->data1, MSGpar::CVar());
		break;
	case SKID_CR_DEVOTION:
	{
		UpdateParameterValue(VAR_SP, -data->data4);
		int targetLevel;
		int myLevel;
		target->GetParameterValue(VAR_CLEVEL, targetLevel);
		GetParameterValue(VAR_CLEVEL, myLevel);
		if (targetType != PC_TYPE)
		{
			result = 0;
			break;
		}
		if (GetCategorySecondJob(static_cast<CPC*>(target)->m_characterInfo.job) == JT_CRUSADER)
		{
			result = 0;
			break;
		}
		if (!IsMyPartyMember(targetAID))
		{
			result = 0;
			break;
		}
		if (abs(targetLevel - myLevel) > 10)
		{
			result = 0;
			break;
		}
		if (!IsMyArea(target, data->data1))
		{
			result = 0;
			break;
		}
		if (target->GetState() == CHARACTER_STATE_DEAD)
		{
			result = 0;
			break;
		}
		unsigned long aid = GetAccountID();
		g_characterMgr.SendMsg(this, target, CM_SETEFFECTIVE, EFST_DEVOTION, data->data2, aid, MSGpar::CVar());
		break;
	}
	case SKID_SA_DEATH:
		if (m_pcSkill.m_skillCondition == 0)
			return;
		m_pcSkill.m_skillCondition = 0;
		if (!target->IsTarget(this, 0))
			return;
		if (targetType == NPC_MOB_TYPE)
		{
			CNPC* npc = static_cast<CNPC*>(target);
			if (npc->m_characterInfo._class == 1)
				return;
			npc->OnDead(0);
		}
		else if (targetType == PC_TYPE)
		{
			int hp;
			target->GetParameterValue(VAR_HP, hp);
			COMMAND_QUEUE command;
			command.sender = 0;
			command.commandID = ATTACKED_IN;
			command.executionTime = timeGetTime();
			command.par1 = hp;
			command.par2 = 1;
			target->InsertCommand(&command);
		}
		else
		{
			return;
		}
		break;
	case SKID_SA_MONOCELL:
	{
		if (m_pcSkill.m_skillCondition == 0)
			return;
		m_pcSkill.m_skillCondition = 0;
		if (targetType != NPC_MOB_TYPE)
		{
			result = 0;
			break;
		}
		int mobClass;
		target->GetParameterValue(VAR_CLASS, mobClass);
		if (mobClass == 1)
		{
			result = 0;
			break;
		}
		int mobJob;
		target->GetParameterValue(VAR_JOB, mobJob);
		SummonMobList list;
		list.num = 1;
		list.summonMob.clear();
		const unsigned long poringID = 1002;
		list.summonMob.push_front(poringID);
		static_cast<CNPC*>(target)->Metamorphosis(&list);
		static_cast<CNPC*>(target)->SetCurrentFSMState(0);
		break;
	}
	case SKID_SA_CLASSCHANGE:
	{
		if (m_pcSkill.m_skillCondition == 0)
			return;
		m_pcSkill.m_skillCondition = 0;
		int mobClass;
		target->GetParameterValue(VAR_CLASS, mobClass);
		if (mobClass == 2)
			return;
		if (targetType != NPC_MOB_TYPE)
		{
			result = 0;
			break;
		}
		if (static_cast<CNPC*>(target)->m_npcType == 0x1d)
			return;
		int mobJob;
		target->GetParameterValue(VAR_JOB, mobJob);
		int mob = g_summonMobBySkillTable.GetRandomMatch(SKID_SA_CLASSCHANGE);
		if (mob == -1 || g_monParameter.GetMonsterName(mob) == NULL)
		{
			result = 0;
			break;
		}
		SummonMobList list;
		list.num = 1;
		list.summonMob.clear();
		const unsigned long mobID = mob;
		list.summonMob.push_front(mobID);
		static_cast<CNPC*>(target)->Metamorphosis(&list);
		static_cast<CNPC*>(target)->SetCurrentFSMState(0);
		break;
	}
	case SKID_SA_DISPELL:
		if (target->GetType() == PC_TYPE && static_cast<CPC*>(target)->IsInvincibleTime() == true)
			return;
		if (!IsItPossible(0))
		{
			if (targetType == PC_TYPE)
			{
				if (!IsMyPartyMember(target->GetAccountID()))
					return;
			}
			else if (targetType != NPC_MOB_TYPE)
			{
				return;
			}
		}
		if (GetServerRandom(0, 20000) % 100 >= data->data1)
		{
			result = 0;
			break;
		}
		if (0 != data->data4 && !ConsumeItemForSkill(715, 1))
		{
			result = 0;
			break;
		}
		UpdateParameterValue(VAR_SP, -data->data4);
		if (targetType == PC_TYPE)
		{
			CPC* pc = static_cast<CPC*>(target);
			if (target->GetEffective(EFST_SOULLINK, 0) == JT_ROGUE)
				break;
			if (GetCategorySecondJob(pc->m_characterInfo.job) == JT_LINKER)
				break;
			pc->ResetAllEffective(1);
		}
		else if (targetType == NPC_MOB_TYPE)
		{
			static_cast<CNpcMob*>(target)->ResetEffectiveByDispel();
		}
		else
		{
			break;
		}
		g_characterMgr.SendMsg(NULL, target, CM_TIME_BODYSTATE, 0, 0, 0, MSGpar::CVar());
		g_characterMgr.SendMsg(NULL, target, CM_TIME_HEALTHSTATE, 0, 0, 0, MSGpar::CVar());
		break;
	case SKID_HP_ASSUMPTIO:
		if (target->GetType() == PC_TYPE)
		{
			UpdateParameterValue(VAR_SP, -data->data4);
			target->ResetEffective(EFST_KAITE, 0);
			result = 1;
			target->SetEffective(EFST_ASSUMPTIO_BUFF, data->data1, data->data5, 0, 0, 0);
		}
		else if (target->GetType() == NPC_MERSOL_TYPE)
		{
			g_characterMgr.SendMsg(this, target, CM_SETEFFECTIVE, EFST_ASSUMPTIO, data->data1, 1, MSGpar::CVar());
		}
		else
		{
			return;
		}
		break;
	case SKID_PF_MINDBREAKER:
	{
		if (targetType != PC_TYPE && targetType != NPC_MOB_TYPE)
			return;
		if (!target->IsTarget(this, 1))
			return;
		if (target->GetParameterValue64(EFST_MINDBREAKER) != 0)
			return;
		UpdateParameterValue(VAR_SP, -data->data4);
		if (GetServerRandom(0, 20000) % 100 >= (data->data5 + 11) * 5)
			break;
		COMMAND_QUEUE command;
		command.commandID = ATTACKED_IN;
		command.executionTime = timeGetTime();
		command.sender = m_characterInfo.accountID;
		command.par1 = 0;
		command.par2 = 1;
		command.par5 = SKID_PF_MINDBREAKER;
		target->InsertCommand(&command);
		if (target->GetType() == NPC_MOB_TYPE)
		{
			static_cast<CNPC*>(target)->SetMATKPercentInfo(SKID_PF_MINDBREAKER, 30000, data->data1);
			static_cast<CNPC*>(target)->SetMDEFPercentInfo(SKID_PF_MINDBREAKER, 30000, -data->data2);
		}
		else if (targetType == PC_TYPE)
		{
			static_cast<CPC*>(target)->m_pcBattle.SetMATKPercentInfo(SKID_PF_MINDBREAKER, 30000, data->data1);
			static_cast<CPC*>(target)->m_pcBattle.SetMDEFPercentInfo(SKID_PF_MINDBREAKER, 30000, -data->data2);
		}
		g_characterMgr.SendMsg(this, target, CM_SETEFFECTIVE, EFST_MINDBREAKER, 30000, 1, MSGpar::CVar());
		break;
	}

	case SKID_SL_ALCHEMIST:
	{
		if (targetType != PC_TYPE)
			return;
		UpdateParameterValue(VAR_SP, -data->data4);
		CPC* pc = static_cast<CPC*>(target);
		if (GetCategorySecondJob(pc->m_characterInfo.job) != JT_ALCHEMIST)
		{
			result = 0;
			break;
		}
		target->SetEffective(EFST_SOULLINK, data->data1, JT_ALCHEMIST, data->data5, 0, 1);
		pc->m_pcSkill.AddSkillFromItemServer(SKID_AM_BERSERKPITCHER, 1, 1, -1);
		if (pc->m_pcSkill.GetSkillLevel(SKID_AM_PHARMACY, 0) >= 10)
		{
			pc->m_pcSkill.AddSkillFromItemServer(SKID_AM_TWILIGHT1, 1, 1, -1);
			for (std::list<unsigned long>::iterator it = m_groupMember.begin(); it != m_groupMember.end(); ++it)
			{
				CPC* member = static_cast<CPC*>(g_characterMgr.FindCharacter(*it, PC_TYPE));
				if (member == NULL || !IsMyArea(member, 18))
					continue;
				if (GetCategorySecondJob(member->m_characterInfo.job) == JT_SUPERNOVICE)
				{
					pc->m_pcSkill.AddSkillFromItemServer(SKID_AM_TWILIGHT2, 1, 1, -1);
					break;
				}
				if (GetCategorySecondJob(member->m_characterInfo.job) == JT_TAEKWON)
				{
					pc->m_pcSkill.AddSkillFromItemServer(SKID_AM_TWILIGHT3, 1, 1, -1);
					break;
				}
			}
		}
		result = 1;
		SetEffective(EFST_SMA_READY, 3000, 1, 0, 0, 1);
		break;
	}
	case SKID_SL_MONK:
		if (targetType != PC_TYPE)
			return;
		UpdateParameterValue(VAR_SP, -data->data4);
		if (GetCategorySecondJob(static_cast<CPC*>(target)->m_characterInfo.job) != JT_MONK)
		{
			result = 0;
			break;
		}
		target->SetEffective(EFST_SOULLINK, data->data1, JT_MONK, data->data5, 0, 1);
		result = 1;
		SetEffective(EFST_SMA_READY, 3000, 1, 0, 0, 1);
		break;
	case SKID_SL_STAR:
	{
		if (targetType != PC_TYPE)
			return;
		UpdateParameterValue(VAR_SP, -data->data4);
		CPC* pc = static_cast<CPC*>(target);
		if (GetCategorySecondJob(pc->m_characterInfo.job) != JT_STAR)
		{
			result = 0;
			break;
		}
		target->SetEffective(EFST_SOULLINK, data->data1, JT_STAR, data->data5, 0, 1);
		if (pc->m_pcSkill.GetSkillLevel(SKID_SG_KNOWLEDGE, 0) >= 9)
			pc->m_pcSkill.AddSkillFromItemServer(SKID_SG_FUSION, 1, 1, -1);
		result = 1;
		SetEffective(EFST_SMA_READY, 3000, 1, 0, 0, 1);
		break;
	}
	case SKID_SL_SAGE:
		if (targetType != PC_TYPE)
			return;
		UpdateParameterValue(VAR_SP, -data->data4);
		if (GetCategorySecondJob(static_cast<CPC*>(target)->m_characterInfo.job) != JT_SAGE)
		{
			result = 0;
			break;
		}
		target->SetEffective(EFST_SOULLINK, data->data1, JT_SAGE, data->data5, 0, 1);
		result = 1;
		SetEffective(EFST_SMA_READY, 3000, 1, 0, 0, 1);
		break;
	case SKID_SL_SUPERNOVICE:
	{
		if (targetType != PC_TYPE)
			return;
		UpdateParameterValue(VAR_SP, -data->data4);
		CPC* pc = static_cast<CPC*>(target);
		if (GetCategorySecondJob(pc->m_characterInfo.job) != JT_SUPERNOVICE)
		{
			result = 0;
			break;
		}
		if (GetServerRandom(0, 20000) % 100 == 1)
		{
			pc->m_characterInfo.neverDie = 0;
			if (pc->m_characterInfo.joblevel >= 70 || GetPureJob(pc->m_characterInfo.job) == JT_SUPERNOVICE2)
			{
				pc->m_pcClientUpdater.NotifyStatuePlusInfo();
				target->OnShowEffect(338);
			}
		}
		target->SetEffective(EFST_SOULLINK, data->data1, JT_SUPERNOVICE, data->data5, 0, 1);
		result = 1;
		SetEffective(EFST_SMA_READY, 3000, 1, 0, 0, 1);
		break;
	}
	case SKID_SL_KNIGHT:
	{
		if (targetType != PC_TYPE)
			return;
		UpdateParameterValue(VAR_SP, -data->data4);
		CPC* pc = static_cast<CPC*>(target);
		if (GetCategorySecondJob(pc->m_characterInfo.job) != JT_KNIGHT)
		{
			result = 0;
			break;
		}
		target->SetEffective(EFST_SOULLINK, data->data1, JT_KNIGHT, data->data5, 0, 1);
		if (pc->m_pcSkill.GetSkillLevel(SKID_KN_TWOHANDQUICKEN, 0) >= 10)
			pc->m_pcSkill.AddSkillFromItemServer(SKID_KN_ONEHAND, 1, 1, -1);
		result = 1;
		SetEffective(EFST_SMA_READY, 3000, 1, 0, 0, 1);
		break;
	}
	case SKID_SL_WIZARD:
		if (targetType != PC_TYPE)
			return;
		UpdateParameterValue(VAR_SP, -data->data4);
		if (GetCategorySecondJob(static_cast<CPC*>(target)->m_characterInfo.job) != JT_WIZARD)
		{
			result = 0;
			break;
		}
		target->SetEffective(EFST_SOULLINK, data->data1, JT_WIZARD, data->data5, 0, 1);
		result = 1;
		SetEffective(EFST_SMA_READY, 3000, 1, 0, 0, 1);
		break;
	case SKID_SL_PRIEST:
		if (targetType != PC_TYPE)
			return;
		UpdateParameterValue(VAR_SP, -data->data4);
		if (GetCategorySecondJob(static_cast<CPC*>(target)->m_characterInfo.job) != JT_PRIEST)
		{
			result = 0;
			break;
		}
		target->SetEffective(EFST_SOULLINK, data->data1, JT_PRIEST, data->data5, 0, 1);
		result = 1;
		SetEffective(EFST_SMA_READY, 3000, 1, 0, 0, 1);
		break;
	case SKID_SL_BARDDANCER:
	{
		if (targetType != PC_TYPE)
			return;
		UpdateParameterValue(VAR_SP, -data->data4);
		CPC* pc = static_cast<CPC*>(target);
		if (GetCategorySecondJob(pc->m_characterInfo.job) != JT_BARD && GetCategorySecondJob(pc->m_characterInfo.job) != JT_DANCER)
		{
			result = 0;
			break;
		}
		if (GetCategorySecondJob(pc->m_characterInfo.job) == JT_BARD)
		{
			if (pc->m_pcSkill.GetSkillLevel(SKID_BA_WHISTLE, 0) >= 10)
				pc->m_pcSkill.AddSkillFromItemServer(SKID_DC_HUMMING, 10, 1, -1);
			if (pc->m_pcSkill.GetSkillLevel(SKID_BA_ASSASSINCROSS, 0) >= 10)
				pc->m_pcSkill.AddSkillFromItemServer(SKID_DC_DONTFORGETME, 10, 1, -1);
			if (pc->m_pcSkill.GetSkillLevel(SKID_BA_POEMBRAGI, 0) >= 10)
				pc->m_pcSkill.AddSkillFromItemServer(SKID_DC_FORTUNEKISS, 10, 1, -1);
			if (pc->m_pcSkill.GetSkillLevel(SKID_BA_APPLEIDUN, 0) >= 10)
				pc->m_pcSkill.AddSkillFromItemServer(SKID_DC_SERVICEFORYOU, 10, 1, -1);
		}
		else
		{
			if (pc->m_pcSkill.GetSkillLevel(SKID_DC_HUMMING, 0) >= 10)
				pc->m_pcSkill.AddSkillFromItemServer(SKID_BA_WHISTLE, 10, 1, -1);
			if (pc->m_pcSkill.GetSkillLevel(SKID_DC_DONTFORGETME, 0) >= 10)
				pc->m_pcSkill.AddSkillFromItemServer(SKID_BA_ASSASSINCROSS, 10, 1, -1);
			if (pc->m_pcSkill.GetSkillLevel(SKID_DC_FORTUNEKISS, 0) >= 10)
				pc->m_pcSkill.AddSkillFromItemServer(SKID_BA_POEMBRAGI, 10, 1, -1);
			if (pc->m_pcSkill.GetSkillLevel(SKID_DC_SERVICEFORYOU, 0) >= 10)
				pc->m_pcSkill.AddSkillFromItemServer(SKID_BA_APPLEIDUN, 10, 1, -1);
		}
		target->SetEffective(EFST_SOULLINK, data->data1, JT_BARD, data->data5, 0, 1);
		result = 1;
		SetEffective(EFST_SMA_READY, 3000, 1, 0, 0, 1);
		break;
	}
	case SKID_SL_ROGUE:
		if (targetType != PC_TYPE)
			return;
		UpdateParameterValue(VAR_SP, -data->data4);
		if (GetCategorySecondJob(static_cast<CPC*>(target)->m_characterInfo.job) != JT_ROGUE)
		{
			result = 0;
			break;
		}
		target->SetEffective(EFST_SOULLINK, data->data1, JT_ROGUE, data->data5, 0, 1);
		result = 1;
		SetEffective(EFST_SMA_READY, 3000, 1, 0, 0, 1);
		break;
	case SKID_SL_ASSASIN:
		if (targetType != PC_TYPE)
			return;
		UpdateParameterValue(VAR_SP, -data->data4);
		if (GetCategorySecondJob(static_cast<CPC*>(target)->m_characterInfo.job) != JT_ASSASSIN)
		{
			result = 0;
			break;
		}
		target->SetEffective(EFST_SOULLINK, data->data1, JT_ASSASSIN, data->data5, 0, 1);
		result = 1;
		SetEffective(EFST_SMA_READY, 3000, 1, 0, 0, 1);
		break;
	case SKID_SL_BLACKSMITH:
	{
		if (targetType != PC_TYPE)
			return;
		UpdateParameterValue(VAR_SP, -data->data4);
		CPC* pc = static_cast<CPC*>(target);
		if (GetCategorySecondJob(pc->m_characterInfo.job) != JT_BLACKSMITH)
		{
			result = 0;
			break;
		}
		target->SetEffective(EFST_SOULLINK, data->data1, JT_BLACKSMITH, data->data5, 0, 1);
		if (pc->m_pcSkill.GetSkillLevel(SKID_BS_ADRENALINE, 0) >= 5)
			pc->m_pcSkill.AddSkillFromItemServer(SKID_BS_ADRENALINE2, 1, 1, -1);
		result = 1;
		SetEffective(EFST_SMA_READY, 3000, 1, 0, 0, 1);
		break;
	}
	case SKID_SL_HUNTER:
	{
		if (targetType != PC_TYPE)
			return;
		UpdateParameterValue(VAR_SP, -data->data4);
		CPC* pc = static_cast<CPC*>(target);
		if (GetCategorySecondJob(pc->m_characterInfo.job) != JT_HUNTER)
		{
			result = 0;
			break;
		}
		if (pc->m_pcSkill.GetSkillLevel(SKID_AC_DOUBLE, 0) >= 10)
			pc->m_pcSkill.AddSkillFromItemServer(SKID_HT_POWER, 1, 1, -1);
		target->SetEffective(EFST_SOULLINK, data->data1, JT_HUNTER, data->data5, 0, 1);
		result = 1;
		SetEffective(EFST_SMA_READY, 3000, 1, 0, 0, 1);
		break;
	}
	case SKID_SL_SOULLINKER:
		if (targetType != PC_TYPE)
			return;
		UpdateParameterValue(VAR_SP, -data->data4);
		if (GetCategorySecondJob(static_cast<CPC*>(target)->m_characterInfo.job) != JT_LINKER)
		{
			result = 0;
			break;
		}
		if (target == this)
		{
			result = 0;
			break;
		}
		target->SetEffective(EFST_SOULLINK, data->data1, JT_LINKER, data->data5, 0, 1);
		result = 1;
		SetEffective(EFST_SMA_READY, 3000, 1, 0, 0, 1);
		break;
	case SKID_SL_CRUSADER:
		if (targetType != PC_TYPE)
			return;
		UpdateParameterValue(VAR_SP, -data->data4);
		if (GetCategorySecondJob(static_cast<CPC*>(target)->m_characterInfo.job) != JT_CRUSADER)
		{
			result = 0;
			break;
		}
		target->SetEffective(EFST_SOULLINK, data->data1, JT_CRUSADER, data->data5, 0, 1);
		result = 1;
		SetEffective(EFST_SMA_READY, 3000, 1, 0, 0, 1);
		break;
	case SKID_SL_HIGH:
	{
		if (targetType != PC_TYPE)
			return;
		UpdateParameterValue(VAR_SP, -data->data4);
		CPC* pc = static_cast<CPC*>(target);
		if (pc->m_characterInfo.job < JT_SWORDMAN_H || pc->m_characterInfo.job > JT_THIEF_H)
		{
			result = 0;
			break;
		}
		if (pc->m_characterInfo.clevel >= 70)
		{
			result = 0;
			break;
		}
		target->SetEffective(EFST_SOULLINK, data->data1, JT_SWORDMAN_H, data->data5, 0, 1);
		result = 1;
		SetEffective(EFST_SMA_READY, 3000, 1, 0, 0, 1);
		break;
	}
	case SKID_SL_GUNNER:
		if (targetType != PC_TYPE)
			return;
		UpdateParameterValue(VAR_SP, -data->data4);
		if (GetCategorySecondJob(static_cast<CPC*>(target)->m_characterInfo.job) != JT_GUNSLINGER)
		{
			result = 0;
			break;
		}
		target->SetEffective(EFST_SOULLINK, data->data1, JT_GUNSLINGER, data->data5, 0, 1);
		result = 1;
		SetEffective(EFST_SMA_READY, 3000, 1, 0, 0, 1);
		break;
	case SKID_SL_NINJA:
		if (targetType != PC_TYPE)
			return;
		UpdateParameterValue(VAR_SP, -data->data4);
		if (GetCategorySecondJob(static_cast<CPC*>(target)->m_characterInfo.job) != JT_NINJA)
		{
			result = 0;
			break;
		}
		target->SetEffective(EFST_SOULLINK, data->data1, JT_NINJA, data->data5, 0, 1);
		result = 1;
		SetEffective(EFST_SMA_READY, 3000, 1, 0, 0, 1);
		break;

	default:
		if (GetCharSkill()->OperSkillToChar(this, target, SKID, data) != -1)
			result = 0;
		else
			result = 1;
		break;
	}
	if (result == 0)
	{
		SkillUseAck((unsigned short)SKID, 0, false, USESKILL_FAIL);
		return;
	}
	NotifyUseSkill((unsigned short)SKID, targetAID, m_characterInfo.accountID, data->data5, true);
	BeginSkillPostDelay((unsigned short)SKID, data->data5);
	m_pcBattle.CheckSkillSpecialOption(SKID, target, 0, 0);
}

// the property each Seven Wind level gives (TK_SEVENWIND's EFST value)
extern "C" int PropetyTbl[7] = { 2, 4, 1, 3, 8, 7, 6 };


// the combo delay packet (ZC_COMBODELAY)
#pragma pack(push, 1)
struct AegisComboDelayPacket
{
	short PacketType;
	unsigned long AID;
	int delayTime;
};
#pragma pack(pop)

// the combo's numbers are 90 higher in the later zones
#define COMBO_VALUE(n) ((n) + 90)

// OFFSET: 0x004AADB0
// FUNCTION: fn_04505
void CPC::OperSkillToSelf22_1(int SKID, int targetAID, int par)
{
	MSG_TYPE4_FIVEDWORD* data = (MSG_TYPE4_FIVEDWORD*)par;
	int msgSP = (int)data->data4;
	const int msgLevel = (int)data->data5;

	switch (SKID)
	{
	case SKID_CR_TRUST:
		if (msgLevel == 0)
		{
			int level = m_pcSkill.GetSkillLevel((unsigned short)SKID, 0);
			if (level == 0)
				return;
			UpdateParameterValue(VAR_MAXHPAMOUNT, -200 * level);
			m_resistByProperty.Set(6, -5 * level);
			return;
		}
		if (!m_pcSkill.m_isSkillLoaded)
		{
			m_characterInfo.plusMaxHP += data->data1;
			m_resistByProperty.Set(6, data->data2);
		}
		else
		{
			UpdateParameterValue(VAR_MAXHPAMOUNT, 200);
			m_resistByProperty.Set(6, 5);
		}
		return;

	case SKID_CR_AUTOGUARD:
		if (GetEffective(EFST_AUTOGUARD, 0))
		{
			ResetEffective(EFST_AUTOGUARD, 0);
			break;
		}
		UpdateParameterValue(VAR_SP, -msgSP);
		SetEffective(EFST_AUTOGUARD, 300000, data->data1, msgLevel, 0, 1);
		break;

	case SKID_CR_REFLECTSHIELD:
		UpdateParameterValue(VAR_SP, -msgSP);
		SetEffective(EFST_REFLECTSHIELD, 300000, data->data1, 0, 0, 1);
		break;

	case SKID_CR_DEFENDER:
	{
		UpdateParameterValue(VAR_SP, -msgSP);
		if (GetEffective(EFST_DEFENDER, 0))
		{
			ResetEffective(EFST_DEFENDER, 0);
			return;
		}
		SetEffective(EFST_DEFENDER, 180000, msgLevel, 0, 0, 0);
		for (std::list<unsigned long>::iterator it = m_devotionList.begin(); it != m_devotionList.end(); ++it)
		{
			CCharacter* ch = g_characterMgr.FindCharacter(*it, 0);
			if (ch != NULL)
				g_characterMgr.SendMsg(this, ch, CM_SETEFFECTIVE, EFST_DEFENDER, 180000, msgLevel , MSGpar::CVar());
		}
		break;
	}

	case SKID_CR_SPEARQUICKEN:
		UpdateParameterValue(VAR_SP, -msgSP);
		ResetEffective(EFST_SPEARQUICKEN, 0);
		SetEffective(EFST_SPEARQUICKEN, data->data2, msgLevel, 0, 0, 0);
		break;

	case SKID_MO_DODGE:
		UpdateParameterValue(VAR_BASICAVOIDANCE, 0);
		return;

	case SKID_MO_CALLSPIRITS:
		if (GetCategoryThirdJob(m_characterInfo.job) == JT_SOUL_REAPER)
			return;
		if (m_pcSkill.GetNumOfSpirits() >= GetEnableMaxNumSpirits((int)data->data5))
			return;
		UpdateParameterValue(VAR_SP, -msgSP);
		m_pcSkill.AddSpirits(1, 5);
		break;

	case SKID_MO_CHAINCOMBO:
	{
		int aid = GetTargetAID();
		if (aid == 0)
		{
			aid = GetEffective(EFST_BLADESTOP, 0);
			if (aid <= 0)
				return;
			if (g_characterMgr.FindCharacter(aid, 4) == NULL)
				return;
			ResetEffective(EFST_BLADESTOP, 0);
		}
		else if (g_characterMgr.FindCharacter(aid, 4) == NULL)
		{
			return;
		}
		int sp = msgSP;
		if (GetEffective(EFST_SOULLINK, 0) == 15)
			sp = 2;
		UpdateParameterValue(VAR_SP, -sp);

		int hitCount = (int)data->data3;
		int percent = (int)data->data1;
		CITP* const weapon = GetITPEquipedWeapon();
		if (weapon != NULL && WEAPONTYPE_KNUKLE == weapon->GetClass())
		{
			hitCount = 6;
			percent = (msgLevel + 5) * 100;
		}
		SKILLATTACK_MSG msg;
		msg.SKID = (unsigned short)SKID;
		msg.targetAID = aid;
		msg.m_HitCount = (short)hitCount;
		msg.m_SKLevel = (short)msgLevel;
		msg.skLevel = (short)msgLevel;
		msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
		msg.actionType = ACTION_SKILL;
		msg.m_Flag = 1;

		int agi;
		int dex;
		GetParameterValue(VAR_AGI, agi);
		GetParameterValue(VAR_DEX, dex);
		int delay = 1000 - 4 * agi - 2 * dex;
		AegisComboDelayPacket packet;
		packet.PacketType = HEADER_ZC_COMBODELAY;
		packet.AID = GetAccountID();
		packet.delayTime = delay;
		if (m_pcSkill.GetSkillLevel(SKID_MO_COMBOFINISH, 0) && m_pcSkill.GetNumOfSpirits() > 0)
		{
			SetEffective(EFST_COMBOATTACK, delay, data->data2 + COMBO_VALUE(10), 0, 0, 0);
			packet.delayTime += 300;
		}
		else
		{
			SetEffective(EFST_COMBOATTACK, delay, COMBO_VALUE(10), 0, 0, 0);
		}
		Send(sizeof(packet), (const char*)&packet);
		MultiCast((char*)&packet, sizeof(packet));
		SkillAttack(&msg, percent, 100, false);
		return;
	}

	case SKID_MO_COMBOFINISH:
	{
		unsigned long aid = GetTargetAID();
		if (aid == 0 || g_characterMgr.FindCharacter(aid, 4) == NULL)
			return;
		int sp = msgSP;
		if (GetEffective(EFST_SOULLINK, 0) == 15)
			sp = 2;
		UpdateParameterValue(VAR_SP, -sp);
		m_pcSkill.MinusSpirits(1);

		SKILLATTACK_MSG msg;
		msg.SKID = (unsigned short)SKID;
		msg.targetAID = aid;
		msg.m_HitCount = (short)data->data3;
		msg.m_SKLevel = (short)msgLevel;
		msg.skLevel = (short)msgLevel;
		msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
		msg.actionType = ACTION_SKILL;

		int agi;
		int dex;
		GetParameterValue(VAR_AGI, agi);
		GetParameterValue(VAR_DEX, dex);
		int delay = 1000 - 4 * agi - 2 * dex;
		AegisComboDelayPacket packet;
		packet.PacketType = HEADER_ZC_COMBODELAY;
		packet.AID = GetAccountID();
		packet.delayTime = delay;

		bool combo = false;
		if (m_pcSkill.GetSkillLevel(SKID_MO_EXTREMITYFIST, 0) && m_pcSkill.GetNumOfSpirits() >= 1
			&& GetEffective(EFST_EXPLOSIONSPIRITS, 0))
		{
			m_pcSkill.NotifySkillInfo_FakeType(SKID_MO_EXTREMITYFIST, 4);
			combo = true;
		}
		else if (m_pcSkill.GetSkillLevel(SKID_CH_TIGERFIST, 0) && m_pcSkill.GetNumOfSpirits() >= 1)
		{
			combo = true;
		}
		else if (m_pcSkill.GetSkillLevel(SKID_CH_CHAINCRUSH, 0) && m_pcSkill.GetNumOfSpirits() >= 2)
		{
			combo = true;
		}
		if (combo)
		{
			SetEffective(EFST_COMBOATTACK, delay, COMBO_VALUE(14), 0, 0, 0);
			packet.delayTime += 300;
		}
		else
		{
			SetEffective(EFST_COMBOATTACK, delay, COMBO_VALUE(10), 0, 0, 0);
		}
		Send(sizeof(packet), (const char*)&packet);
		MultiCast((char*)&packet, sizeof(packet));

		if (GetEffective(EFST_SOULLINK, 0) == 15)
		{
			MSG_TYPE2_THREEDWORD splash(0, 0, 0);
			splash.data1 = SKID;
			splash.data2 = msgLevel;
			SplashAttack(data->data1, (short)m_pathInfo.m_moveInfo.xPos, (short)m_pathInfo.m_moveInfo.yPos, 0, 2, 2,
				m_characterInfo.accountID, &splash, data->data1, 1);
		}
		else
		{
			SkillAttack(&msg, data->data1, 100, false);
		}

		int friendLevel = GetEffective(EFST_FRIEND, 0);
		if (friendLevel)
		{
			for (std::list<unsigned long>::iterator it = m_groupMember.begin(); it != m_groupMember.end(); ++it)
			{
				unsigned long memberAID = *it;
				CCharacter* ch = g_characterMgr.FindCharacter(memberAID, 0);
				if (ch != NULL && IsMyArea(ch, 0x12) && CPC::GetCategorySecondJob(static_cast<CPC*>(ch)->m_characterInfo.job) == JT_STAR
					&& memberAID != m_characterInfo.accountID)
					g_characterMgr.SendMsg(NULL, ch, CM_SETEFFECTIVE, EFST_FRIENDUP, 120000,
						GetEffective(EFST_FRIEND, 0) , MSGpar::CVar());
			}
		}
		return;
	}

	case SKID_MO_STEELBODY:
		UpdateParameterValue(VAR_SP, -msgSP);
		SetEffective(EFST_STEELBODY, data->data1, 1, 0, 0, 0);
		m_pcSkill.MinusSpirits(5);
		break;

	case SKID_MO_BLADESTOP:
		CPCFriendClass::MO_BLADESTOP(this, *data);
		break;

	case SKID_MO_EXPLOSIONSPIRITS:
		UpdateParameterValue(VAR_SP, -msgSP);
		SetEffective(EFST_EXPLOSIONSPIRITS, data->data2, data->data1, (int)data->data5, 0, 0);
		m_pcSkill.MinusSpirits(5);
		break;

	case SKID_SA_CASTCANCEL:
	{
		if (m_pcSkill.m_spellCastingSKID == 0)
			return;
		UpdateParameterValue(VAR_SP, -msgSP);
		int level;
		COMMAND_QUEUE* cmd = SearchCommand(USE_SKILL_IN);
		if (cmd == NULL)
		{
			cmd = SearchCommand(USE_GROUNDSKILL_IN);
			if (cmd == NULL)
				return;
			level = cmd->par4;
		}
		else
		{
			level = cmd->par3;
		}
		int sp = g_skillTypeInfoMgr.GetSkillSPCost(cmd->par1, level);
		UpdateParameterValue(VAR_SP, (int)(sp * data->data1 / -100));
		CancelCasting(1);
		break;
	}

	case SKID_SA_AUTOSPELL:
	{
		int autoSKID = data->data1;
		if (m_pcSkill.GetSkill(autoSKID, 0) == NULL)
			return;
		SetEffective(EFST_AUTOSPELL, (m_pcSkill.GetSkillLevel((unsigned short)SKID, 0) + 3) * 30000, autoSKID, 0, 0, 0);
		m_pcBattle.CheckSkillSpecialOption(SKID, this, 0, 0);
		return;
	}

	case SKID_SA_MAGICROD:
		UpdateParameterValue(VAR_SP, -msgSP);
		SetEffective(EFST_MAGICROD, data->data2, data->data1, 0, 0, 0);
		break;

	case SKID_SA_DRAGONOLOGY:
	{
		int level = m_pcSkill.GetSkillLevel((unsigned short)SKID, 0);
		short intTbl[5] = { 1, 1, 2, 2, 3 };
		if (msgLevel == 0)
		{
			if (level == 0)
				return;
			SetRaceInfo(9, CRACE_INFO::FIELD_RESISTBYRACE, -3 * level, 0);
			SetRaceInfo(9, CRACE_INFO::FIELD_PLUSBYRACE, -3 * level, 0);
			UpdateParameterValue(VAR_INTAMOUNT, -intTbl[level - 1]);
		}
		else if (!m_pcSkill.m_isSkillLoaded)
		{
			SetRaceInfo(9, CRACE_INFO::FIELD_RESISTBYRACE, data->data1, 0);
			SetRaceInfo(9, CRACE_INFO::FIELD_PLUSBYRACE, data->data2, 0);
			if (level > 0)
				UpdateParameterValue(VAR_INTAMOUNT, intTbl[level - 1]);
		}
		else
		{
			SetRaceInfo(9, CRACE_INFO::FIELD_RESISTBYRACE, 3, 0);
			SetRaceInfo(9, CRACE_INFO::FIELD_PLUSBYRACE, 3, 0);
			if (m_pcSkill.GetSkillLevel(SKID_SA_DRAGONOLOGY, 0) % 2)
				UpdateParameterValue(VAR_INTAMOUNT, m_pcSkill.GetSkillLevel(SKID_SA_DRAGONOLOGY, 0) % 2);
		}
		return;
	}

	case SKID_SA_ABRACADABRA:
		SA_ABRACADABRA(SKID, msgSP, msgLevel);
		break;

	case SKID_SA_SUMMONMONSTER:
		if (m_pcSkill.m_skillCondition == 0)
			return;
		m_pcSkill.m_skillCondition = 0;
		OnSummon(0x25c);
		break;

	case SKID_SA_QUESTION:
		if (m_pcSkill.m_skillCondition == 0)
			return;
		m_pcSkill.m_skillCondition = 0;
		OnEmotion(ET_QUESTION);
		break;

	case SKID_SA_LEVELUP:
		if (m_pcSkill.m_skillCondition == 0)
			return;
		m_pcSkill.m_skillCondition = 0;
		g_characterMgr.SendMsg(this, this, CM_ADD_EXP, 500000, 0, 0 , MSGpar::CVar());
		break;

	case SKID_SA_FULLRECOVERY:
	{
		if (m_pcSkill.m_skillCondition == 0)
			return;
		m_pcSkill.m_skillCondition = 0;
		int maxHP;
		int maxSP;
		GetParameterValue(VAR_MAXHP, maxHP);
		GetParameterValue(VAR_MAXSP, maxSP);
		UpdateParameterValue(VAR_HP, maxHP);
		UpdateParameterValue(VAR_SP, maxSP);
		SetHealthState(HEALTHSTATE_NORMAL);
		SetBodyState(BODYSTATE_NORMAL);
		break;
	}

	case SKID_SA_INSTANTDEATH:
		if (m_pcSkill.m_skillCondition == 0)
			return;
		m_pcSkill.m_skillCondition = 0;
		m_pcClientUpdater.OnDead(0);
		break;

	case SKID_SA_REVERSEORCISH:
		if (msgSP > 0 && m_pcSkill.m_skillCondition == 0)
			return;
		m_pcSkill.m_skillCondition = 0;
	case SKID_ALL_REVERSEORCISH:
		SetEffective(EFST_MASK, 180000, 1, 0, 0, 0);
		break;

	case SKID_SA_COMA:
	{
		if (m_pcSkill.m_skillCondition == 0)
			return;
		m_pcSkill.m_skillCondition = 0;
		int hp;
		int sp;
		GetParameterValue(VAR_HP, hp);
		GetParameterValue(VAR_SP, sp);
		UpdateParameterValue(VAR_HP, 1 - hp);
		UpdateParameterValue(VAR_SP, 1 - sp);
		break;
	}

	case SKID_WE_MALE:
	{
		if (m_marriageInfo.partnerGID == 0)
			return;
		CPC* partner = g_characterMgr.FindPCByGID(m_marriageInfo.partnerGID);
		if (partner == NULL)
			return;
		int amount;
		int maxHP;
		if (partner->GetEffective(EFST_BERSERK, 0) > 0)
		{
			amount = 0;
		}
		else
		{
			GetParameterValue(VAR_MAXHP, maxHP);
			if (maxHP < 10) return;
			UpdateParameterValue(VAR_HP, -maxHP * 10 / 100);
			partner->GetParameterValue(VAR_MAXHP, maxHP);
			amount = maxHP * 10 / 100;
			partner->UpdateParameterValue(VAR_HP, amount);
		}
		targetAID = partner->GetAccountID();
		NotifyUseSkill((unsigned short)SKID, targetAID, m_characterInfo.accountID, (AEGIS_USESKILL_LEVEL)amount, true);
		break;
	}

	case SKID_WE_FEMALE:
	{
		if (m_marriageInfo.partnerGID == 0)
			return;
		CPC* partner = g_characterMgr.FindPCByGID(m_marriageInfo.partnerGID);
		if (partner == NULL)
			return;
		int amount;
		if (partner->GetEffective(EFST_BERSERK, 0) > 0)
		{
			amount = 0;
		}
		else
		{
			int maxSP;
			GetParameterValue(VAR_MAXSP, maxSP);
			if (maxSP < 10) return;
			UpdateParameterValue(VAR_SP, -maxSP * 10 / 100);
			partner->GetParameterValue(VAR_MAXSP, maxSP);
			amount = maxSP * 10 / 100;
			partner->UpdateParameterValue(VAR_SP, amount);
		}
		targetAID = partner->GetAccountID();
		if (GetCategorySecondJob(m_characterInfo.job) == JT_SUPERNOVICE && m_marriageInfo.bMarried
			&& m_characterInfo.sex == 0 && GetServerRandom(0, 20000) % 100 < 10)
		{
			partner->SetEffective(EFST_STATUSONE, 300000, SKID_WE_FEMALE, 1, 0, 0);
			SetEffective(EFST_STATUSONE, 300000, SKID_WE_FEMALE, -1, 0, 0);
		}
		NotifyUseSkill((unsigned short)SKID, targetAID, m_characterInfo.accountID, (AEGIS_USESKILL_LEVEL)amount, true);
		break;
	}

	case SKID_WE_CALLPARTNER:
	{
		if (m_marriageInfo.partnerGID == 0)
			return;
		if (IsItPossible(2) == 0)
		{
			struct
			{
				short PacketType;
				short result;
			} refuse;
			refuse.PacketType = HEADER_ZC_NOTIFY_MAPINFO;
			refuse.result = 1;
			Send(sizeof(refuse), (const char*)&refuse);
			return;
		}
		const std::pair<bool, CMyPoint> freePos = FindFreeCallPos(m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, 1, m_mapRes, false);
		if (!freePos.first)
		{
			SendPacket_ZC_MSG_SKILL(this, SKID_WE_CALLPARTNER, 2953);
			return;
		}
		CSkill* skill = g_characterMgr.CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(),
			freePos.second.m_x, freePos.second.m_y,
			m_mapRes, 0xb2, GetAccountID(), timeGetTime() + 15000, 1, SKID_WE_CALLPARTNER,
			m_marriageInfo.partnerGID, 1, 0, -1);
		if (skill == NULL)
			return;
		m_pcSkill.SetLimitedSkill(SKID_WE_CALLPARTNER, 1);
#pragma pack(push, 1)
		struct
		{
			short PacketType;
			char name[24];
		} call;
#pragma pack(pop)
		call.PacketType = HEADER_ZC_COUPLENAME;
		memcpy_s(call.name, sizeof(call.name), m_marriageInfo.partnerName, 24);
		Send(sizeof(call), (const char*)&call);
		MultiCast((char*)&call, sizeof(call));
		break;
	}

	case SKID_LK_AURABLADE:
		UpdateParameterValue(VAR_SP, -msgSP);
		SetEffective(EFST_AURABLADE, data->data2, data->data1, 0, 0, 0);
		break;

	case SKID_LK_PARRYING:
		UpdateParameterValue(VAR_SP, -msgSP);
		SetEffective(EFST_PARRYING, data->data2, data->data1, 0, 0, 0);
		break;

	case SKID_LK_CONCENTRATION:
	{
		UpdateParameterValue(VAR_SP, -msgSP);
		int time = 60000;
		ResetEffective(EFST_LKCONCENTRATION, 0);
		SetEffective(EFST_LKCONCENTRATION, time, data->data1, 0, 0, 0);
		m_fvarshistory_INC_ItemATK_Percent.Set(SKID_LK_CONCENTRATION, data->data2);
		m_pcBattle.SetDEFPercentInfo(SKID_LK_CONCENTRATION, time, -data->data3);
		UpdateParameterValue(VAR_ITEMDEFPOWER, 0);
		SetEffective(EFST_ENDURE, time, 1, 0, 0, 0);
		SetEffective(EFST_ENDURE_MDEF, time, 1, 0, 0, 0);
		break;
	}

	case SKID_LK_TENSIONRELAX:
		if (!IsSitable())
			return;
		UpdateParameterValue(VAR_SP, -msgSP);
		m_packetHandler.RequestSit();
		SetEffective(EFST_TENSIONRELAX, 9999, 1, 0, 0, 0);
		break;

	case SKID_LK_BERSERK:
	case SKID_LK_FURY:
		if (GetEffective(EFST_BERSERK, 0) > 0)
			return;
		UpdateParameterValue(VAR_SP, -(int)m_SPAmount);
		SetEffective(EFST_BERSERK, 9999, m_characterInfo.MHP_Percent * 2, 0, 0, 0);
		SetEffective(EFST_ENDURE, 9999, 1, 0, 0, 0);
		SetEffective(EFST_ENDURE_MDEF, 9999, 1, 0, 0, 0);
		break;

	case SKID_HP_MEDITATIO:
		if (msgLevel == 0)
		{
			int level = m_pcSkill.GetSkillLevel((unsigned short)SKID, 0);
			if (level == 0)
				return;
			UpdateParameterValue(VAR_SPACCELERATION, -3 * level);
			UpdateParameterValue(VAR_MAXSPPERCENT, -level);
		}
		else if (!m_pcSkill.m_isSkillLoaded)
		{
			m_characterTimeInfo.SPAcceleration += data->data1;
			m_characterInfo.MSP_Percent += data->data2;
		}
		else
		{
			UpdateParameterValue(VAR_SPACCELERATION, 3);
			UpdateParameterValue(VAR_MAXSPPERCENT, 1);
		}
		return;

	case SKID_HW_SOULDRAIN:
		if (msgLevel == 0)
		{
			int level = m_pcSkill.GetSkillLevel((unsigned short)SKID, 0);
			if (level == 0)
				return;
			UpdateParameterValue(VAR_MAXSPPERCENT, -2 * level);
		}
		else if (!m_pcSkill.m_isSkillLoaded)
		{
			m_characterInfo.MSP_Percent += data->data1;
		}
		else
		{
			UpdateParameterValue(VAR_MAXSPPERCENT, 2);
		}
		return;

	case SKID_HW_MAGICPOWER:
		UpdateParameterValue(VAR_SP, -msgSP);
		SetEffective(EFST_MAGICPOWER, data->data2, data->data1, 0, 0, 0);
		break;

	case SKID_HP_BASILICA:
		UpdateParameterValue(VAR_SP, -msgSP);
		SetEffective(EFST_BASILICA_BUFF, data->data1, msgLevel, 0, 0, 0);
		break;

	case SKID_PA_SACRIFICE:
		UpdateParameterValue(VAR_SP, -msgSP);
		SetEffective(EFST_SACRIFICE, 9999, 5, 0, 0, 0);
		break;

	case SKID_CH_PALMSTRIKE:
	{
		CCharacter* target = g_characterMgr.FindCharacter(targetAID, 4);
		if (target == NULL || !target->IsTarget(this, 0))
			return;
		if (m_palmstrikeList.size() >= 5)
		{
			SkillUseAck((unsigned short)SKID, 0, false, USESKILL_FAIL);
			return;
		}
		UpdateParameterValue(VAR_SP, -msgSP);
		PalmStrikeInfo info;
		info.AID = targetAID;
		info.level = msgLevel;
		m_palmstrikeList.insert(std::make_pair(timeGetTime() + 1500, info));
		break;
	}

	case SKID_CH_TIGERFIST:
	{
		const unsigned long aid = GetTargetAID();
		CCharacter* target = g_characterMgr.FindCharacter(aid, 4);
		if (target == NULL)
			return;
		int sp = msgSP;
		if (GetEffective(EFST_SOULLINK, 0) == 15)
			sp = 2;
		UpdateParameterValue(VAR_SP, -sp);

		SKILLATTACK_MSG msg;
		msg.SKID = (unsigned short)SKID;
		msg.targetAID = aid;
		msg.m_HitCount = (short)data->data3;
		msg.m_SKLevel = (short)msgLevel;
		msg.skLevel = (short)msgLevel;
		msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
		msg.actionType = ACTION_SKILL;
		const float levelRate = m_characterInfo.clevel / 100.0f;
		SkillAttack(&msg, (int)((float)data->data1 * max(1.0f, levelRate)), 100, false);

		if (GetServerRandom(0, 20000) % 100 < data->data2)
		{
			int time = msgLevel * 4000;
			int minTime = (m_characterInfo.clevel + 100) * 30;
			if (target->GetType() == NPC_MOB_TYPE)
			{
				int cls;
				target->GetParameterValue(VAR_CLASS, cls);
				if (cls == 1)
					time /= 5;
			}
			int agi;
			target->GetParameterValue(VAR_AGI, agi);
			time += -(agi * time) / 200;
			if (time < minTime)
				time = minTime;
			g_characterMgr.SendMsg(this, target, CM_SETEFFECTIVE, EFST_ANKLESNARE, time / 2, 1 , MSGpar::CVar());
		}
		m_pcSkill.MinusSpirits(1);

		int agi;
		int dex;
		GetParameterValue(VAR_AGI, agi);
		GetParameterValue(VAR_DEX, dex);
		int delay = 1000 - 4 * agi - 2 * dex;
		AegisComboDelayPacket packet;
		packet.PacketType = HEADER_ZC_COMBODELAY;
		packet.AID = GetAccountID();
		packet.delayTime = delay;
		if (m_pcSkill.GetSkillLevel(SKID_CH_CHAINCRUSH, 0) && m_pcSkill.GetNumOfSpirits() >= 2)
		{
			SetEffective(EFST_COMBOATTACK, delay, COMBO_VALUE(15), 0, 0, 0);
			packet.delayTime += 300;
			Send(sizeof(packet), (const char*)&packet);
			MultiCast((char*)&packet, sizeof(packet));
		}
		else
		{
			Send(sizeof(packet), (const char*)&packet);
			MultiCast((char*)&packet, sizeof(packet));
			SetEffective(EFST_COMBOATTACK, delay, COMBO_VALUE(10), 0, 0, 0);
		}
		break;
	}

	case SKID_CH_CHAINCRUSH:
	{
		const unsigned long aid = GetTargetAID();
		CCharacter* target = g_characterMgr.FindCharacter(aid, 4);
		if (target == NULL)
			return;
		int sp = msgSP;
		if (GetEffective(EFST_SOULLINK, 0) == 15)
			sp = 2;
		UpdateParameterValue(VAR_SP, -sp);

		SKILLATTACK_MSG msg;
		msg.SKID = (unsigned short)SKID;
		msg.targetAID = aid;
		msg.m_HitCount = (short)data->data3;
		msg.m_SKLevel = (short)msgLevel;
		msg.skLevel = (short)msgLevel;
		msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
		msg.actionType = ACTION_SKILL;
		msg.m_Flag = 1;
		const float levelRate = m_characterInfo.clevel / 100.0f;
		SkillAttack(&msg, (int)((float)data->data1 * max(1.0f, levelRate)), 100, false);
		m_pcSkill.MinusSpirits(1);

		int agi;
		int dex;
		GetParameterValue(VAR_AGI, agi);
		GetParameterValue(VAR_DEX, dex);
		int delay = 1000 - 4 * agi - 2 * dex;
		AegisComboDelayPacket packet;
		packet.PacketType = HEADER_ZC_COMBODELAY;
		packet.AID = GetAccountID();
		packet.delayTime = delay;
		if (m_pcSkill.GetSkillLevel(SKID_MO_EXTREMITYFIST, 0) && m_pcSkill.GetNumOfSpirits() >= 1
			&& GetEffective(EFST_EXPLOSIONSPIRITS, 0))
		{
			m_pcSkill.NotifySkillInfo_FakeType(SKID_MO_EXTREMITYFIST, 4);
			SetEffective(EFST_COMBOATTACK, delay, COMBO_VALUE(16), 0, 0, 0);
			packet.delayTime += 300;
			Send(sizeof(packet), (const char*)&packet);
			MultiCast((char*)&packet, sizeof(packet));
		}
		else
		{
			Send(sizeof(packet), (const char*)&packet);
			MultiCast((char*)&packet, sizeof(packet));
			SetEffective(EFST_COMBOATTACK, delay, COMBO_VALUE(10), 0, 0, 0);
		}
		break;
	}

	case SKID_CH_SOULCOLLECT:
		UpdateParameterValue(VAR_SP, -msgSP);
		m_pcSkill.MinusSpirits(m_pcSkill.GetNumOfSpirits());
		m_pcSkill.AddSpirits(GetEnableMaxNumSpirits(5), 5);
		break;

	case SKID_PF_HPCONVERSION:
	{
		int hp = GetMaxHP() / 10;
		if (hp >= (int)m_HPAmount || (int)m_SPAmount == (short)GetMaxSP())
			return;
		UpdateParameterValue(VAR_HP, -hp);
		int amount = data->data2 * hp / 100;
		NotifyRecoveryValue(VAR_SP, amount, GetMaxSP());
		break;
	}

	case SKID_PF_MEMORIZE:
		SetEffective(EFST_MEMORIZE, 9999, 5, 0, 0, 0);
		break;

	case SKID_WE_BABY:
	{
		int maxSP;
		GetParameterValue(VAR_MAXSP, maxSP);
		UpdateParameterValue(VAR_SP, -maxSP * 10 / 100);
		CPC* const father = g_characterMgr.FindPCByGID(m_familyInfo.father);
		if (father != NULL && father->m_mapRes == m_mapRes && IsMyArea(father, 9))
		{
			g_characterMgr.SendMsg(this, father, CM_SETEFFECTIVE, EFST_PROTECTEXP, 120000, 1, MSGpar::CVar());
			NotifyUseSkill((unsigned short)SKID, father->GetAccountID(), m_characterInfo.accountID, msgLevel, true);
		}
		CPC* const mother = g_characterMgr.FindPCByGID(m_familyInfo.mother);
		if (mother != NULL && mother->m_mapRes == m_mapRes && IsMyArea(mother, 9))
		{
			g_characterMgr.SendMsg(this, mother, CM_SETEFFECTIVE, EFST_PROTECTEXP, 120000, 1, MSGpar::CVar());
			NotifyUseSkill((unsigned short)SKID, mother->GetAccountID(), m_characterInfo.accountID, msgLevel, true);
		}
		return;
	}

	case SKID_WE_CALLBABY:
		if (m_familyInfo.baby == 0)
			return;
	case SKID_WE_CALLPARENT:
	{
		if (IsItPossible(2) == 0)
		{
			struct
			{
				short PacketType;
				short result;
			} refuse;
			refuse.PacketType = HEADER_ZC_NOTIFY_MAPINFO;
			refuse.result = 1;
			Send(sizeof(refuse), (const char*)&refuse);
			return;
		}
		if (m_mapRes == NULL)
			return;
		const std::pair<bool, CMyPoint> freePos = FindFreeCallPos(m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, 1, m_mapRes, false);
		if (!freePos.first)
		{
			SendPacket_ZC_MSG_SKILL(this, SKID, 2953);
			return;
		}
		CSkill* skill = g_characterMgr.CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(),
			freePos.second.m_x, freePos.second.m_y,
			m_mapRes, 0xb2, GetAccountID(), timeGetTime() + 15000, 1, LOWORD(SKID), 1, 1, 0, -1);
		if (skill == NULL)
			return;
		m_pcSkill.SetLimitedSkill(SKID, 1);
		break;
	}

	case SKID_TK_RUN:
	{
		UpdateParameterValue(VAR_SP, -msgSP);
		if (GetEffective(EFST_RUN, 0))
		{
			if (GetEquipItem(LOCATION_RARM) == NULL && timeGetTime() - m_characterTimeInfo.SPLastHealTime <= 800)
				SetEffective(EFST_STRUP, 150000, 1, 0, 0, 1);
			ResetEffective(EFST_RUN, 0);
			break;
		}
		int x = m_pathInfo.m_moveInfo.xPos;
		int y = m_pathInfo.m_moveInfo.yPos;
		if (MoveForward(m_characterInfo.accountID, x, y, m_pathInfo.m_moveInfo.dir, 1, 0))
		{
			SetEffective(EFST_RUN, 9999, 0x37, 0, 0, 0);
			m_characterTimeInfo.SPLastHealTime = timeGetTime();
		}
		else
		{
			SetEffective(EFST_TING, 100, 1, 0, 0, 1);
		}
		break;
	}

	case SKID_TK_READYSTORM:
	case SKID_TK_READYDOWN:
	case SKID_TK_READYTURN:
	case SKID_TK_READYCOUNTER:
		if (GetCategorySecondJob(m_characterInfo.job) == JT_LINKER)
			return;
	case SKID_TK_DODGE:
		UpdateParameterValue(VAR_SP, -msgSP);
		if (GetEffective(data->data1, 0))
		{
			ResetEffective(data->data1, 0);
			break;
		}
		SetEffective(data->data1, 9999, 1, 0, 0, 1);
		break;

	case SKID_TK_HIGHJUMP:
	{
		int x = m_pathInfo.m_moveInfo.xPos;
		int y = m_pathInfo.m_moveInfo.yPos;
		int dist = msgLevel * 2;
		bool jumped = false;
		if (IsSiegeMode() || IsItPossible(1))
		{
			if (m_pathInfo.m_moveInfo.dir % 2)
				dist = dist * 2 / 3;
			if (MoveForward(m_characterInfo.accountID, x, y, m_pathInfo.m_moveInfo.dir, dist + 1, 1))
			{
				x = m_pathInfo.m_moveInfo.xPos;
				y = m_pathInfo.m_moveInfo.yPos;
				if (MoveForward(m_characterInfo.accountID, x, y, m_pathInfo.m_moveInfo.dir, dist, 1)
					&& m_mapRes->IsEmptyPos(GetAccountID(), x, y))
					jumped = true;
			}
		}
		if (!jumped)
		{
			x = m_pathInfo.m_moveInfo.xPos;
			y = m_pathInfo.m_moveInfo.yPos;
		}
		UpdateParameterValue(VAR_SP, -msgSP);
		NotifyUseSkill((unsigned short)SKID, targetAID, m_characterInfo.accountID, msgLevel, true);
		OnMoveStop(x, y, 7, false);
		return;
	}

	case SKID_SG_FEEL:
		OnStarPlaceRemember(msgLevel - 1, 0, 0);
		UpdateParameterValue(VAR_SP, -msgSP);
		return;

	case SKID_SG_SUN_WARM:
	{
		if (m_pcSkill.m_warpInfo[0].mapName != NULL && GetEffective(EFST_SG_WARM, 0) == 0
			&& (strcmp(m_pcSkill.m_warpInfo[0].mapName, m_characterInfo.mapName) == 0 || GetEffective(EFST_SKE, 0) != 0))
		{
			UpdateParameterValue(VAR_SP, -msgSP);
			unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
			for (int dx = -1; dx <= 1; ++dx)
			{
				for (int dy = -1; dy <= 1; ++dy)
				{
					CSkill* skill = g_characterMgr.CreateSkill2(group, m_pathInfo.m_moveInfo.xPos + dx,
						m_pathInfo.m_moveInfo.yPos + dy, m_mapRes, data->data2, m_characterInfo.accountID,
						timeGetTime() + data->data1, (short)msgLevel, LOWORD(SKID), 1, 0, 1, -1);
					if (skill != NULL)
						m_pcSkill.AddPlayingSkill(skill->GetAccountID(), dx, dy);
				}
			}
			SetEffective(EFST_SG_WARM, data->data1, data->data3, 0, SKID, 0);
			SetEffective(EFST_SG_SUN_WARM, data->data1, 1, 0, 0, 0);
			m_pcSkill.m_playStartedTime = timeGetTime();
			break;
		}
		ResetStatusAmount(SKID_SL_STAR, 0);
		NotifyUseSkill((unsigned short)SKID, targetAID, m_characterInfo.accountID, msgLevel, false);
		return;
	}

	case SKID_SG_MOON_WARM:
	{
		if (m_pcSkill.m_warpInfo[1].mapName != NULL && GetEffective(EFST_SG_WARM, 0) == 0
			&& (strcmp(m_pcSkill.m_warpInfo[1].mapName, m_characterInfo.mapName) == 0 || GetEffective(EFST_SKE, 0) != 0))
		{
			UpdateParameterValue(VAR_SP, -msgSP);
			unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
			for (int dx = -1; dx <= 1; ++dx)
			{
				for (int dy = -1; dy <= 1; ++dy)
				{
					CSkill* skill = g_characterMgr.CreateSkill2(group, m_pathInfo.m_moveInfo.xPos + dx,
						m_pathInfo.m_moveInfo.yPos + dy, m_mapRes, data->data2, m_characterInfo.accountID,
						timeGetTime() + data->data1, (short)msgLevel, LOWORD(SKID), 1, 0, 1, -1);
					if (skill != NULL)
						m_pcSkill.AddPlayingSkill(skill->GetAccountID(), dx, dy);
				}
			}
			SetEffective(EFST_SG_WARM, data->data1, data->data3, 0, SKID, 0);
			SetEffective(EFST_SG_MOON_WARM, data->data1, 1, 0, 0, 0);
			m_pcSkill.m_playStartedTime = timeGetTime();
			break;
		}
		ResetStatusAmount(SKID_SL_STAR, 0);
		NotifyUseSkill((unsigned short)SKID, targetAID, m_characterInfo.accountID, msgLevel, false);
		return;
	}

	case SKID_SG_STAR_WARM:
	{
		if (m_pcSkill.m_warpInfo[2].mapName != NULL && GetEffective(EFST_SG_WARM, 0) == 0
			&& (strcmp(m_pcSkill.m_warpInfo[2].mapName, m_characterInfo.mapName) == 0 || GetEffective(EFST_SKE, 0) != 0))
		{
			UpdateParameterValue(VAR_SP, -msgSP);
			unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
			for (int dx = -1; dx <= 1; ++dx)
			{
				for (int dy = -1; dy <= 1; ++dy)
				{
					CSkill* skill = g_characterMgr.CreateSkill2(group, m_pathInfo.m_moveInfo.xPos + dx,
						m_pathInfo.m_moveInfo.yPos + dy, m_mapRes, data->data2, m_characterInfo.accountID,
						timeGetTime() + data->data1, (short)msgLevel, LOWORD(SKID), 1, 0, 1, -1);
					if (skill != NULL)
						m_pcSkill.AddPlayingSkill(skill->GetAccountID(), dx, dy);
				}
			}
			SetEffective(EFST_SG_WARM, data->data1, data->data3, 0, SKID, 0);
			SetEffective(EFST_SG_STAR_WARM, data->data1, 1, 0, 0, 0);
			m_pcSkill.m_playStartedTime = timeGetTime();
			break;
		}
		ResetStatusAmount(SKID_SL_STAR, 0);
		NotifyUseSkill((unsigned short)SKID, targetAID, m_characterInfo.accountID, msgLevel, false);
		return;
	}

	case SKID_TK_STORMKICK:
	{
		if (GetCategorySecondJob(m_characterInfo.job) == JT_LINKER)
			return;
		UpdateParameterValue(VAR_SP, -msgSP);
		MSG_TYPE2_THREEDWORD splash(0, 0, 0);
		splash.data1 = SKID;
		splash.data2 = msgLevel;
		SplashAttack(data->data1, (short)m_pathInfo.m_moveInfo.xPos, (short)m_pathInfo.m_moveInfo.yPos, 0, 2, 2,
			m_characterInfo.accountID, &splash, data->data1, 1);
		ResetEffective(EFST_STORMKICK_READY, 0);
		if (m_characterInfo.job == JT_TAEKWON && (*CMakerRankMgr::GetObj()).GetMakerPower(m_characterInfo.characterID, 2) == 1)
		{
			SetEffective(EFST_DOWNKICK_READY, 1000, 1, 0, 0, 0);
			SetEffective(EFST_TURNKICK_READY, 1000, 1, 0, 0, 0);
			SetEffective(EFST_COUNTER_READY, 1000, 1, 0, 0, 0);
			SetEffective(EFST_POSTDELAY, 500, 1, 0, 0, 0);
		}
		break;
	}

	case SKID_TK_DOWNKICK:
	{
		if (GetCategorySecondJob(m_characterInfo.job) == JT_LINKER)
			return;
		const unsigned long aid = GetTargetAID();
		CCharacter* target = g_characterMgr.FindCharacter(aid, 4);
		if (target == NULL)
			return;
		UpdateParameterValue(VAR_SP, -msgSP);
		SKILLATTACK_MSG msg;
		msg.SKID = (unsigned short)SKID;
		msg.targetAID = aid;
		msg.m_HitCount = (short)data->data3;
		msg.m_SKLevel = (short)msgLevel;
		msg.skLevel = (short)msgLevel;
		msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
		msg.actionType = ACTION_SKILL;
		msg.m_Flag = 1;
		if (SkillAttack(&msg, data->data1, 100, false))
			SetHandicapState(BODY_STUN, target, 0x8235, GetAttackMotionTime(), 3000, 0, 0);
		ResetEffective(EFST_DOWNKICK_READY, 0);
		if (m_characterInfo.job == JT_TAEKWON && (*CMakerRankMgr::GetObj()).GetMakerPower(m_characterInfo.characterID, 2) == 1)
		{
			SetEffective(EFST_STORMKICK_READY, 1000, 1, 0, 0, 0);
			SetEffective(EFST_TURNKICK_READY, 1000, 1, 0, 0, 0);
			SetEffective(EFST_COUNTER_READY, 1000, 1, 0, 0, 0);
			SetEffective(EFST_POSTDELAY, 500, 1, 0, 0, 0);
		}
		return;
	}

	case SKID_TK_TURNKICK:
	{
		if (GetCategorySecondJob(m_characterInfo.job) == JT_LINKER)
			return;
		const unsigned long aid = GetTargetAID();
		CCharacter* target = g_characterMgr.FindCharacter(aid, 4);
		if (target == NULL)
			return;
		UpdateParameterValue(VAR_SP, -msgSP);
		SKILLATTACK_MSG msg;
		msg.SKID = (unsigned short)SKID;
		msg.targetAID = aid;
		msg.m_HitCount = (short)data->data3;
		msg.m_SKLevel = (short)msgLevel;
		msg.skLevel = (short)msgLevel;
		msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
		msg.actionType = ACTION_SKILL;
		msg.m_Flag = 1;
		if (SkillAttack(&msg, data->data1, 100, false) != 0)
		{
			int x;
			int y;
			target->GetParameterValue(VAR_CURXPOS, x);
			target->GetParameterValue(VAR_CURYPOS, y);
			MSG_TYPE2_THREEDWORD splash(0, 0, 0);
			splash.data1 = SKID;
			splash.data2 = msgLevel;
			SplashAttack(data->data1, (short)x, (short)y, 1, 1, 1, aid, &splash, data->data1, 1);
		}
		ResetEffective(EFST_TURNKICK_READY, 0);
		if (m_characterInfo.job == JT_TAEKWON && (*CMakerRankMgr::GetObj()).GetMakerPower(m_characterInfo.characterID, 2) == 1)
		{
			SetEffective(EFST_STORMKICK_READY, 1000, 1, 0, 0, 0);
			SetEffective(EFST_DOWNKICK_READY, 1000, 1, 0, 0, 0);
			SetEffective(EFST_COUNTER_READY, 1000, 1, 0, 0, 0);
			SetEffective(EFST_POSTDELAY, 500, 1, 0, 0, 0);
		}
		return;
	}

	case SKID_TK_COUNTER:
	{
		if (GetCategorySecondJob(m_characterInfo.job) == JT_LINKER)
			return;
		const unsigned long aid = GetTargetAID();
		CCharacter* target = g_characterMgr.FindCharacter(aid, 4);
		if (target == NULL)
			return;
		UpdateParameterValue(VAR_SP, -msgSP);
		SKILLATTACK_MSG msg;
		msg.SKID = (unsigned short)SKID;
		msg.targetAID = aid;
		msg.m_HitCount = (short)data->data3;
		msg.m_SKLevel = (short)msgLevel;
		msg.skLevel = (short)msgLevel;
		msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
		msg.actionType = ACTION_SKILL;
		msg.m_Flag = 1;
		SkillAttack(&msg, data->data1, data->data2, false);
		ResetEffective(EFST_COUNTER_READY, 0);
		if (GetEffective(EFST_FRIEND, 0))
		{
			for (std::list<unsigned long>::iterator it = m_groupMember.begin(); it != m_groupMember.end(); ++it)
			{
				unsigned long memberAID = *it;
				CCharacter* ch = g_characterMgr.FindCharacter(memberAID, 0);
				if (ch != NULL && IsMyArea(ch, 0x12)
					&& GetCategorySecondJob(static_cast<CPC*>(ch)->m_characterInfo.job) == JT_MONK
					&& memberAID != m_characterInfo.accountID)
				{
					g_characterMgr.SendMsg(NULL, ch, CM_SETEFFECTIVE, EFST_FRIENDUP, 120000,
						GetEffective(EFST_FRIEND, 0) , MSGpar::CVar());
					g_characterMgr.SendMsg(NULL, ch, CM_SETEFFECTIVE, EFST_FRIEND, 120000,
						GetEffective(EFST_FRIEND, 0) , MSGpar::CVar());
				}
			}
		}
		if (m_characterInfo.job == JT_TAEKWON && (*CMakerRankMgr::GetObj()).GetMakerPower(m_characterInfo.characterID, 2) == 1)
		{
			SetEffective(EFST_STORMKICK_READY, 1000, 1, 0, 0, 0);
			SetEffective(EFST_DOWNKICK_READY, 1000, 1, 0, 0, 0);
			SetEffective(EFST_TURNKICK_READY, 1000, 1, 0, 0, 0);
			SetEffective(EFST_POSTDELAY, 500, 1, 0, 0, 0);
		}
		return;
	}

	case SKID_SG_SUN_COMFORT:
	{
		const char* comfortMap = m_pcSkill.m_warpInfo[0].mapName;
		if (comfortMap != NULL
			&& (strcmp(m_pcSkill.m_warpInfo[0].mapName, m_characterInfo.mapName) == 0 || GetEffective(EFST_SKE, 0) != 0))
		{
			SYSTEMTIME st;
			GetLocalTime(&st);
			if (st.wDay % 2 == 0 || GetEffective(EFST_SKE, 0) != 0)
			{
				UpdateParameterValue(VAR_SP, -msgSP);
				SetEffective(EFST_SUN_COMFORT, data->data1, data->data3, 0, 0, 1);
				break;
			}
		}
		NotifyUseSkill((unsigned short)SKID, targetAID, m_characterInfo.accountID, msgLevel, false);
		return;
	}

	case SKID_SG_MOON_COMFORT:
	{
		const char* comfortMap = m_pcSkill.m_warpInfo[1].mapName;
		if (comfortMap != NULL
			&& (strcmp(m_pcSkill.m_warpInfo[1].mapName, m_characterInfo.mapName) == 0 || GetEffective(EFST_SKE, 0) != 0))
		{
			SYSTEMTIME st;
			GetLocalTime(&st);
			if (st.wDay % 2 == 1 || GetEffective(EFST_SKE, 0) != 0)
			{
				UpdateParameterValue(VAR_SP, -msgSP);
				SetEffective(EFST_MOON_COMFORT, data->data1, data->data3, 0, 0, 1);
				OnChangeStatusAmount(SKID_SG_MOON_COMFORT, VAR_BASICAVOIDANCE, data->data1, data->data3);
				break;
			}
		}
		NotifyUseSkill((unsigned short)SKID, targetAID, m_characterInfo.accountID, msgLevel, false);
		return;
	}

	case SKID_SG_STAR_COMFORT:
	{
		const char* comfortMap = m_pcSkill.m_warpInfo[2].mapName;
		if (comfortMap != NULL
			&& (strcmp(m_pcSkill.m_warpInfo[2].mapName, m_characterInfo.mapName) == 0 || GetEffective(EFST_SKE, 0) != 0))
		{
			SYSTEMTIME st;
			GetLocalTime(&st);
			if (st.wDay % 5 == 0 || GetEffective(EFST_SKE, 0) != 0)
			{
				UpdateParameterValue(VAR_SP, -msgSP);
				SetEffective(EFST_STAR_COMFORT, data->data1, data->data3, 0, 0, 1);
				break;
			}
		}
		NotifyUseSkill((unsigned short)SKID, targetAID, m_characterInfo.accountID, msgLevel, false);
		return;
	}

	case SKID_TK_SEVENWIND:
	{
		UpdateParameterValue(VAR_SP, -msgSP);
		int efstTbl[8] = { 0, EFST_PROPERTYGROUND, EFST_PROPERTYWIND, EFST_PROPERTYWATER, EFST_PROPERTYFIRE,
			EFST_PROPERTYTELEKINESIS, EFST_PROPERTYDARK, EFST_ASPERSIO };
		for (int i = 1; i < 8; ++i)
			ResetEffective(efstTbl[i], 0);
		SetEffective(efstTbl[msgLevel], 300000, 1, 0, 0, 1);
		int property = PropetyTbl[(msgLevel >= 1 && msgLevel <= _countof(PropetyTbl)) ? msgLevel - 1 : 0];
		SetEffective(EFST_TK_SEVENWIND, 301000, property, 0, 0, 0);
		break;
	}

	case SKID_SG_FUSION:
		UpdateParameterValue(VAR_SP, -msgSP);
		if (GetEffective(EFST_STAR2, 0))
		{
			NotifyUseSkill((unsigned short)SKID, targetAID, m_characterInfo.accountID, msgLevel, true);
			ResetEffectState(EFFECTSTATE_STAR2);
			m_pcClientUpdater.NotifySpriteChange(this, 0, m_characterInfo.job);
		}
		else if (GetEffective(EFST_SOULLINK, 0) == JT_STAR)
		{
			NotifyUseSkill((unsigned short)SKID, targetAID, m_characterInfo.accountID, msgLevel, true);
			SetEffectStateTimeInfo(data->data1, 0x8000);
			m_pcClientUpdater.NotifySpriteChange(this, 0, m_characterInfo.job);
			ResetEffective(EFST_SOULLINK, 0);
		}
		else
		{
			NotifyUseSkill((unsigned short)SKID, targetAID, m_characterInfo.accountID, msgLevel, false);
			return;
		}
		break;

	case SKID_SL_KAINA:
		if (msgLevel == 0)
		{
			int level = m_pcSkill.GetSkillLevel((unsigned short)SKID, 0);
			if (level == 0)
				return;
			UpdateParameterValue(VAR_MAXSPAMOUNT, -30 * level);
		}
		else if (!m_pcSkill.m_isSkillLoaded)
		{
			m_characterInfo.plusMaxSP += data->data2;
		}
		else
		{
			UpdateParameterValue(VAR_MAXSPAMOUNT, 30);
		}
		return;

	case SKID_HP_MANARECHARGE:
		if (msgLevel == 0)
		{
			int level = m_pcSkill.GetSkillLevel(SKID_HP_MANARECHARGE, 0);
			if (level == 0)
				return;
			const int key = 0;
			const int& val = (int)data->data2;
			m_pcBattle.m_reduceSPcostPercent[key] -= val * level;
		}
		else if (!m_pcSkill.m_isSkillLoaded)
		{
			const int key = 0;
			const int val = (int)data->data1;
			m_pcBattle.m_reduceSPcostPercent[key] += val;
		}
		else
		{
			const int key = 0;
			const int val = (int)data->data2;
			m_pcBattle.m_reduceSPcostPercent[key] += val;
		}
		return;

	case SKID_PF_DOUBLECASTING:
		SetEffective(EFST_DOUBLECASTING, data->data2, data->data1, 0, 0, 1);
		UpdateParameterValue(VAR_SP, -msgSP);
		break;

	case SKID_TK_MISSION:
	{
		if (m_characterInfo.job != JT_TAEKWON)
			break;
		UpdateParameterValue(VAR_SP, -msgSP);
		char newMission = 0;
		if (m_pcSkill.m_warpInfo[0].yPos == 0 && m_pcSkill.m_warpInfo[0].xPos != 0 && GetServerRandom(0, 20000) % 100 == 27)
			newMission = 1;
		PACKET_ZC_STARSKILL packet;
		if (m_pcSkill.m_warpInfo[0].yPos < 100 && m_pcSkill.m_warpInfo[0].xPos != 0 && newMission != 1)
		{
			packet.PacketType = HEADER_ZC_STARSKILL;
			const char* name = g_monParameter.GetMonsterName(m_pcSkill.m_warpInfo[0].xPos);
			if (name == NULL)
				break;
			memcpy_s(packet.mapName, sizeof(packet.mapName), name, 24);
			packet.mapName[23] = 0;
			packet.monsterID = m_pcSkill.m_warpInfo[0].xPos;
			packet.result = 20;
			packet.star = (unsigned char)m_pcSkill.m_warpInfo[0].yPos;
			Send(sizeof(packet), (const char*)&packet);
		}
		else
		{
			int monster;
			char flag;
			do
			{
				flag = 0;
				monster = GetServerRandom(0, 20000) % 687 + 1001;
				MONPARAMETER* param = g_monParameter.GetMonParameter(monster);
				if (param == NULL)
					continue;
				if (param->_class == 0)
					flag = 1;
				if (param->exp > 0)
					++flag;
				if (param->HP > 0 && param->HP < 30000)
					++flag;
				if ((unsigned int)(monster - 1220) <= 27)
				{
					flag = 0;
					continue;
				}
				if (monster == 1187)
					flag = 0;
			} while (flag < 3);
			packet.PacketType = HEADER_ZC_STARSKILL;
			const char* name = g_monParameter.GetMonsterName(monster);
			if (name == NULL || strlen(name) < 3)
				break;
			memcpy_s(packet.mapName, sizeof(packet.mapName), name, 24);
			packet.mapName[23] = 0;
			packet.monsterID = monster;
			m_pcSkill.m_warpInfo[0].xPos = (short)monster;
			m_pcSkill.m_warpInfo[0].yPos = 0;
			packet.result = 20;
			packet.star = (unsigned char)m_pcSkill.m_warpInfo[0].yPos;
			Send(sizeof(packet), (const char*)&packet);
		}
		break;
	}

	case SKID_CR_SHRINK:
		if (GetEffective(EFST_CR_SHRINK, 0))
		{
			ResetEffective(EFST_CR_SHRINK, 0);
			break;
		}
		UpdateParameterValue(VAR_SP, -msgSP);
		SetEffective(EFST_CR_SHRINK, data->data3, data->data1, 0, 0, 1);
		break;

	case SKID_SA_CREATECON:
		m_pcBattle.SK_SA_CreateConverter(data);
		break;

	default:
		return;
	}

	if (SKID != SKID_WE_MALE && SKID != SKID_WE_FEMALE)
		NotifyUseSkill((unsigned short)SKID, targetAID, m_characterInfo.accountID, msgLevel, true);
	BeginSkillPostDelay((unsigned short)SKID, msgLevel);
	m_pcBattle.CheckSkillSpecialOption(SKID, this, 0, 0);
}


#include "EStateTypeInfoMgr.h"
#include "EStateTypeInfo.h"
#include "Skills/SK_AB_DUPLELIGHT_MELEE.h"
#include "Skills/SK_AB_DUPLELIGHT_MAGIC.h"
#include "Skills/SK_AB_EXPIATIO.h"
#include "Skills/SK_AB_ORATIO.h"

namespace
{

#pragma pack(push, 1)
struct PACKET_ZC_MSG_STATE_CHANGE2_PC  // 0x43f, ASB7 0x983
{
	short PacketType;
	unsigned short index;
	unsigned long AID;
	bool state;
	int TotalMS;
	unsigned long RemainMS;
	int val[3];
};

struct PACKET_ZC_BLADESTOP_PC  // 0x1d1
{
	short PacketType;
	unsigned long srcAID;
	unsigned long destAID;
	int flag;
};
#pragma pack(pop)
}


// OFFSET: 0x004AFE79
// FUNCTION: fn_04510
bool CPC::SetEffective(int index, int time, int val1, int val2, int val3, bool isSendClient , bool in_isEnter, int in_TotalMS)
{
	if (time == 0)
		return 0;
	if (IsItPossible(37) && m_mapRes->IsPropertyBlockBuff(index) == true)
		return 0;

	int flag = 1;
	switch (index)
	{
	case EFST_ENDURE:
	case EFST_ENDURE_MDEF:
	{
		EFFECTIVE_INFO* cur = GetEffectiveInfo(index);
		if (cur != NULL)
		{
			if (cur->time == 9999)
			{
				if (time == 9999)
					++cur->val[2];
				return 0;
			}
			if (time == 9999)
				ResetEffective(index, 0);
		}
		break;
	}
	case EFST_ONEHANDQUICKEN:
		if (GetEffective(EFST_ONEHANDQUICKEN, 0))
			ResetEffective(EFST_ONEHANDQUICKEN, 0);
	case EFST_TWOHANDQUICKEN:
		if (GetEffective(EFST_TWOHANDQUICKEN, 0))
			ResetEffective(EFST_TWOHANDQUICKEN, 0);
	case EFST_ADRENALINE:
		if (GetEffective(EFST_ADRENALINE, 0))
			ResetEffective(EFST_ADRENALINE, 0);
	case EFST_SPEARQUICKEN:
	case EFST_ADRENALINE2:
		isSendClient = true;
		if (GetEffective(EFST_DEC_AGI, 0))
			flag = 0;
	case EFST_CONCENTRATION:
	case EFST_SHOUT:
		if (GetEffective(EFST_QUAGMIRE, 0))
			flag = 0;
		break;
	case EFST_ANGELUS:
	case EFST_BLESSING:
	case EFST_INC_AGI:
	case EFST_IMPOSITIO:
	case EFST_EXPIATIO:
	case EFST_DUPLELIGHT:
	{
		int cur = GetEffective(index, 0);
		if (cur > 0)
		{
			if (cur <= val1)
				ResetEffective(index, 0);
			else
				return 0;
		}
		break;
	}
	case EFST_HLIF_AVOID:
	case EFST_ORATIO:
		if (val1 < GetEffective(index, 0))
			return false;
		break;
	case EFST_DEC_AGI:
		if (GetEffective(EFST_REFRESH, 0))
			return 0;
		break;
	case EFST_OVERTHRUST:
		if (GetEffective(EFST_OVERTHRUSTMAX, 0))
			return 0;
		break;
	case EFST_DEVOTION:
		ResetEffective(EFST_DEVOTION, 0);
		break;
	case EFST_WEAPONPROPERTY:
		ResetEffective(EFST_WEAPONPROPERTY, 0);
		isSendClient = true;
		break;
	case EFST_PARTYFLEE:
	case EFST_EPICLESIS:
	{
		int cur = GetEffective(index, 0);
		if (cur != 0)
		{
			if (val1 <= cur)
				return 0;
			ResetEffective(index, 0);
		}
		break;
	}
	case EFST_CARTBOOST:
		if (GetEffective(EFST_DEC_AGI, 0))
		{
			ResetEffective(EFST_DEC_AGI, 0);
			flag = 0;
		}
		if (GetEffective(EFST_QUAGMIRE, 0))
		{
			ResetEffective(EFST_QUAGMIRE, 0);
			flag = 0;
		}
		break;
	case EFST_RESISTHANDICAP:
	case EFST_MAXHPPERCENT:
	case EFST_MAXSPPERCENT:
		if (GetEffective(index, 0))
		{
			UpdateEffectiveTime(index, time);
			return 0;
		}
		break;
	case EFST_PATTACK:
	case EFST_PSPEED:
	case EFST_PDEFENSE:
	case EFST_PCRITICAL:
	case EFST_DA_HEADDEF:
	{
		int cur = GetEffective(index, 0);
		if (cur == 0)
			break;
		if (val1 >= cur)
		{
			ResetEffective(index, 0);
			break;
		}
		return false;
	}
	case EFST_DAURA:
		if (GetEffective(EFST_DAURA, 0) > 0)
			m_pcSkill.DestroyPlayingSkill();
		break;
	case EFST_FOOD_STR:
	case EFST_FOOD_AGI:
	case EFST_FOOD_VIT:
	case EFST_FOOD_DEX:
	case EFST_FOOD_INT:
	case EFST_FOOD_LUK:
	case EFST_FOOD_STR_CASH:
	case EFST_FOOD_AGI_CASH:
	case EFST_FOOD_VIT_CASH:
	case EFST_FOOD_DEX_CASH:
	case EFST_FOOD_INT_CASH:
	case EFST_FOOD_LUK_CASH:
		if (!IsEnableSetEFSTFood((unsigned short)index, val1))
			flag = 0;
		isSendClient = true;
		break;
	case EFST_FOOD_BASICAVOIDANCE:
	case EFST_FOOD_BASICHIT:
	case EFST_FOOD_CRITICALSUCCESSVALUE:
		if (GetEffective(index, 0) > val1)
			flag = 0;
		if (0 == GetParamByEFSTFood((unsigned short)index))
			flag = 0;
		isSendClient = true;
		break;
	case EFST_PROVIDENCE:
	case EFST_DA_FIRSTSLOT:
	case EFST_ANGEL_PROTECT:
	{
		int cur = GetEffective(index, 0);
		if (cur != 0)
			ResetEffective(index, 0);
		break;
	}
	default:
		flag = SetEffectiveCheckup(index, time, val1, val2, val3);
		break;
	}
	if (!flag)
		return false;

	int attr = isSendClient ? 3 : 0;
	ESTATE* estate = EStateTypeInfoMgr::GetObj()->GetPtr(index);
	if (estate != NULL)
	{
		if (estate->m_isDeBuff && GetEffective(EFST_REFRESH, 0))
			return 0;
		attr |= ((estate->m_isSendMultiCast | estate->m_isActorAppearance) ? 2 : 0)
		      | ((estate->m_isSend | estate->m_isActorAppearance) ? 1 : 0)
		      | (estate->m_isBackwardCompatibilitySend ? 3 : 0);
	}

	EFFECTIVE_INFO info;
	info.time = (time == 9999) ? 9999 : timeGetTime() + time;
	if (in_TotalMS == -1)
		in_TotalMS = time;
	info.TotalMS = in_TotalMS;
	info.val[0] = val1;
	info.val[1] = val2;
	info.val[2] = val3;
	info.Attr = attr;
	info.bDeleteDBWhenReset = 0;
	if (const EFFECTIVE_INFO* old = GetEffectiveInfo(index))
		info.bDeleteDBWhenReset = old->bDeleteDBWhenReset;
	std::map<int, EFFECTIVE_INFO>& effectiveList = m_effectiveList;
	effectiveList[index] = info;
	int bForceSend = 0;
	EStateTypeInfoMgr::GetObj()->RunScript(GetAccountID(), 2, index);

	switch (index)
	{
	case EFST_DUPLELIGHT:
	{
		int skLevel = val1;
		// GLOBAL: gl_03884
		static const SK_AB_DUPLELIGHT_MELEE* pSetSK_AB_DUPLELIGHT_MELEE
			= static_cast<const SK_AB_DUPLELIGHT_MELEE*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_AB_DUPLELIGHT_MELEE));
		m_pcBattle.SetAutoSpell2_MLEATK(1, SKID_AB_DUPLELIGHT_MELEE, skLevel, pSetSK_AB_DUPLELIGHT_MELEE->GetSpellPercent(skLevel), 350);
		// GLOBAL: gl_03885
		static const SK_AB_DUPLELIGHT_MAGIC* pSetSK_AB_DUPLELIGHT_MAGIC
			= static_cast<const SK_AB_DUPLELIGHT_MAGIC*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_AB_DUPLELIGHT_MAGIC));
		m_pcBattle.SetAutoSpell2_MLEATK(1, SKID_AB_DUPLELIGHT_MAGIC, skLevel, pSetSK_AB_DUPLELIGHT_MAGIC->GetSpellPercent(skLevel), 350);
		break;
	}
	case EFST_EXPIATIO:
	{
		// GLOBAL: gl_03886
		static const SK_AB_EXPIATIO* pSetSK_AB_EXPIATIO
			= static_cast<const SK_AB_EXPIATIO*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_AB_EXPIATIO));
		int skLevel = val1;
		int percent = pSetSK_AB_EXPIATIO->GetIgnoreDEFPercent(skLevel);
		for (int i = 0; i < 7; ++i)
			*reinterpret_cast<short*>(&m_characterInfo.classInfo[i * 3 + 2]) += (short)percent;
		percent = pSetSK_AB_EXPIATIO->GetIgnoreMDEFPercent(skLevel);
		for (int i = 0; i < 7; ++i)
			reinterpret_cast<short*>(&m_characterInfo.classInfo[i * 3 + 1])[1] += (short)percent;
		break;
	}
	case EFST_ORATIO:
	{
		// GLOBAL: gl_03887
		static const SK_AB_ORATIO* pSetSK_AB_ORATIO
			= static_cast<const SK_AB_ORATIO*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_AB_ORATIO));
		m_resistByProperty.Set(6, -(pSetSK_AB_ORATIO->GetSaintPropertyResistDecPercent(val1)));
		break;
	}
	case EFST_POSTDELAY:
		if (time != 9999 && m_characterInfo.reducePostDelay != 0)
		{
			time += m_characterInfo.reducePostDelay * time / -100;
			info.time = timeGetTime() + time;
			effectiveList[index] = info;
		}
		break;
	case EFST_ENCHANTPOISON:
		ResetEffective(EFST_ASPERSIO, 0);
		ResetEffective(EFST_WEAPONPROPERTY, 0);
		ResetEffective(EFST_PROPERTYDARK, 0);
		ResetEffective(EFST_PROPERTYTELEKINESIS, 0);
		UpdateParameterValue(VAR_ATTACKPROPERTY, 5);
		break;
	case EFST_ASPERSIO:
		ResetEffective(EFST_ENCHANTPOISON, 0);
		ResetEffective(EFST_WEAPONPROPERTY, 0);
		ResetEffective(EFST_PROPERTYDARK, 0);
		ResetEffective(EFST_PROPERTYTELEKINESIS, 0);
		UpdateParameterValue(VAR_ATTACKPROPERTY, 6);
		break;
	case EFST_IMPOSITIO:
		UpdateParameterValue(VAR_UNKNOWN_01, 0);
		UpdateParameterValue(200, val1);
		break;
	case EFST_INC_AGI:
		ResetEffective(EFST_DEC_AGI, 0);
		OnChangeStatusAmount(SKID_AL_INCAGI, VAR_AGI, time, val1 + 2);
		UpdateParameterValue(VAR_PLUSASPDPERCENT, val1);
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		break;
	case EFST_STAR2:
	case EFST_WUGRIDER:
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		break;
	case EFST_BLESSING:
		OnChangeStatusAmount(SKID_AL_BLESSING, VAR_STR, time, val1);
		OnChangeStatusAmount(SKID_AL_BLESSING, VAR_INT, time, val1);
		OnChangeStatusAmount(SKID_AL_BLESSING, VAR_DEX, time, val1);
		UpdateParameterValue(VAR_HITSUCCESSVALUE, val2);
		break;
	case EFST_SHOUT:
		OnChangeStatusAmount(SKID_MC_LOUD, VAR_STR, time, val1);
		OnChangeStatusAmount(SKID_MC_LOUD, VAR_ATTPOWER, time, val2);
		break;
	case EFST_CRUCIS:
		ResetEffective(EFST_ANGELUS, 0);
		break;
	case EFST_QUAGMIRE:
		ResetEffective(EFST_MAGNETICFIELD, 0);
		ResetEffective(EFST_CONCENTRATION, 0);
		ResetEffective(EFST_SHOUT, 0);
		ResetEffective(EFST_INC_AGI, 0);
		ResetEffective(EFST_TWOHANDQUICKEN, 0);
		ResetEffective(EFST_ADRENALINE, 0);
		ResetEffective(EFST_SPEARQUICKEN, 0);
		ResetEffective(EFST_WINDWALK, 0);
		ResetEffective(EFST_CARTBOOST, 0);
		ResetEffective(EFST_ADRENALINE2, 0);
		ResetEffective(EFST_ONEHANDQUICKEN, 0);
	case EFST_HIDING:
	case EFST_RIDING:
	case EFST_MOVHASTE_POTION:
	case EFST_BDPLAYING:
	case EFST_WINDWALK:
	case EFST_CARTBOOST:
	case EFST_CHASEWALK:
	case EFST_MOVESLOW_POTION:
	case EFST_HLIF_AVOID:
	case EFST_DACCEL:
	case EFST_MOVHASTE_HORSE:
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		UpdateParameterValue(VAR_ASPD, 0);
		break;
	case EFST_TWOHANDQUICKEN:
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		UpdateParameterValue(VAR_ASPD, 0);
		UpdateParameterValue(VAR_PLUSASPDPERCENT, 10);
		OnChangeStatusAmount(SKID_KN_TWOHANDQUICKEN, VAR_CRITICALSUCCESSVALUE, 9999, (val2 + 2) * 10);
		UpdateParameterValue(VAR_HITSUCCESSVALUE, val2 * 2);
		m_characterInfo.virtue |= 1;
		break;
	case EFST_ONEHANDQUICKEN:
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		UpdateParameterValue(VAR_ASPD, 0);
		UpdateParameterValue(VAR_PLUSASPDPERCENT, 15);
		m_characterInfo.virtue |= 1;
		break;
	case EFST_NJ_BUNSINJYUTSU:
		m_characterInfo.virtue |= 0x4000;
		bForceSend = true;
		break;
	case EFST_ATTHASTE_POTION1:
	case EFST_ATTHASTE_POTION2:
	case EFST_ATTHASTE_POTION3:
	case EFST_ATTHASTE_INFINITY:
	case EFST_ADRENALINE2:
	case EFST_DEVIL1:
	case EFST_STAR_COMFORT:
	case EFST_PSPEED:
		UpdateParameterValue(VAR_ASPD, 0);
		break;
	case EFST_PDEFENSE:
	case EFST_DA_HEADDEF:
		m_characterInfo.plusDEF += val1;
		UpdateParameterValue(VAR_ITEMDEFPOWER, 0);
		break;
	case EFST_PCRITICAL:
		OnChangeStatusAmount(SKID_DE_PCRITICAL, VAR_CRITICALSUCCESSVALUE, 9999, val1);
		NotifyParameter(VAR_CRITICALSUCCESSVALUE, GetCriticalSuccessValue());
		break;
	case EFST_DENERGY:
		ResetStatusAmount(SKID_DE_ENERGY, 0);
		OnChangeStatusAmount(SKID_DE_ENERGY, VAR_BASICAVOIDANCE, 9999, val1);
		if (GetEffective(EFST_DGAUGE, 0))
			ResetEffective(EFST_DGAUGE, 0);
		break;
	case EFST_DA_ENERGY:
		ResetStatusAmount(SKID_DA_ENERGY, 0);
		OnChangeStatusAmount(SKID_DA_ENERGY, VAR_INT, 9999, val1);
		break;
	case EFST_DBARRIER:
		UpdateParameterValue(VAR_ITEMDEFPOWER, 0);
		UpdateParameterValue(VAR_MDEFPOWER, 0);
		m_characterInfo.virtue |= 0x10;
		break;
	case EFST_DPUNISH:
		UpdateParameterValue(VAR_ITEMDEFPOWER, 0);
		UpdateParameterValue(VAR_MDEFPOWER, 0);
		break;
	case EFST_DGAUGE:
		break;
	case EFST_AUTOSHADOWSPELL:
		break;
	case EFST_DAURA:
	{
		unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
		for (int i = -1; i <= 1; ++i)
		{
			for (int j = -1; j <= 1; ++j)
			{
				CSkill* skill = CCharacterMgr::GetObj()->CreateSkill2(group, m_pathInfo.m_moveInfo.xPos + i,
					m_pathInfo.m_moveInfo.yPos + j, m_mapRes, 134, m_characterInfo.accountID, timeGetTime() + 3600000, 1,
					0x254, 1, 0, 1, -1);
				if (skill != NULL)
					m_pcSkill.AddPlayingSkill(skill->GetAccountID(), i, j);
			}
		}
		m_pcSkill.m_playStartedTime = timeGetTime();
		m_characterInfo.virtue |= 0x1000;
		bForceSend = true;
		isSendClient = true;
		break;
	}
	case EFST_SG_SUN_WARM:
	case EFST_SG_MOON_WARM:
	case EFST_SG_STAR_WARM:
		m_characterInfo.virtue |= 0x1000;
		bForceSend = true;
		isSendClient = true;
		break;
	case EFST_BARRIER:
		ResetEffective(EFST_ASSUMPTIO2, 0);
		break;
	case EFST_OVERTHRUST:
		m_characterInfo.virtue |= 2;
		break;
	case EFST_ENERGYCOAT:
		m_characterInfo.virtue |= 4;
		break;
	case EFST_SPEARQUICKEN:
		bForceSend = true;
		UpdateParameterValue(VAR_ASPD, 0);
		UpdateParameterValue(VAR_PLUSASPDPERCENT, 10);
		m_characterInfo.criPercent += val1 * 30;
		m_characterInfo.extDodgePercent += val1 * 2;
		UpdateParameterValue(VAR_CRITICALSUCCESSVALUE, 0);
		UpdateParameterValue(VAR_BASICAVOIDANCE, 0);
		m_characterInfo.virtue |= 1;
		break;
	case EFST_PROVIDENCE:
		bForceSend = true;
		m_resistByProperty.Set(6, val1);
		SetRaceInfo(6, CRACE_INFO::FIELD_RESISTBYRACE, val1, 0);
		break;
	case EFST_DA_FIRSTSLOT:
		SetRaceInfo(val1, CRACE_INFO::FIELD_PLUSBYRACE, 50, 0);
		break;
	case EFST_CRYSTAL:
		SetEffectState(EFFECTSTATE_SPECIALHIDING);
		break;
	case EFST_WEAPONPROPERTY:
		ResetEffective(EFST_ASPERSIO, 0);
		ResetEffective(EFST_ENCHANTPOISON, 0);
		ResetEffective(EFST_PROPERTYDARK, 0);
		ResetEffective(EFST_PROPERTYTELEKINESIS, 0);
		UpdateParameterValue(VAR_ATTACKPROPERTY, val1);
		break;
	case EFST_PROPERTYFIRE:
		UpdateParameterValue(VAR_ATTACKPROPERTY, 3);
		bForceSend = true;
		break;
	case EFST_NOEQUIPWEAPON:
	case EFST_NOEQUIPSHIELD:
	case EFST_NOEQUIPARMOR:
	case EFST_NOEQUIPHELM:
	case EFST_PROTECTWEAPON:
	case EFST_PROTECTSHIELD:
	case EFST_PROTECTARMOR:
	case EFST_PROTECTHELM:
	case EFST_AUTOSPELL:
	case EFST_COMBOATTACK:
	case EFST_STOP:
	case EFST_PARRYING:
	case EFST_TENSIONRELAX:
	case EFST_MELTDOWN:
	case EFST_BLOODING:
	case EFST_MINDBREAKER:
	case EFST_MEMORIZE:
	case EFST_PROTECTEXP:
		bForceSend = true;
		break;
	case EFST_PROPERTYWATER:
		UpdateParameterValue(VAR_ATTACKPROPERTY, 1);
		bForceSend = true;
		break;
	case EFST_PROPERTYGROUND:
		UpdateParameterValue(VAR_ATTACKPROPERTY, 2);
		bForceSend = true;
		break;
	case EFST_PROPERTYWIND:
		UpdateParameterValue(VAR_ATTACKPROPERTY, 4);
		bForceSend = true;
		break;
	case EFST_MASK:
		SetEffectState(EFFECTSTATE_ORCFACE);
		break;
	case EFST_STEELBODY:
		m_characterInfo.virtue |= 0x10;
	case EFST_DEFENDER:
		UpdateParameterValue(VAR_ASPD, 0);
		m_pcClientUpdater.NotifyParameter(VAR_SPEED, GetSpeed());
		bForceSend = true;
		break;
	case EFST_EXPLOSIONSPIRITS:
		UpdateParameterValue(VAR_CRITICALSUCCESSVALUE, 0);
		m_pcClientUpdater.NotifyParameter(VAR_CRITICALSUCCESSVALUE, GetCriticalSuccessValue());
		m_characterInfo.virtue |= 8;
		bForceSend = true;
		break;
	case EFST_BLADESTOP:
		if (val1 > 0)
		{
			PACKET_ZC_BLADESTOP_PC packet;
			packet.PacketType = HEADER_ZC_BLADESTOP;
			packet.srcAID = GetAccountID();
			packet.destAID = val1;
			packet.flag = 1;
			Send(sizeof(packet), (char*)&packet);
			MultiCast((char*)&packet, sizeof(packet));
			m_characterInfo.virtue |= 0x20;
		}
		break;
	case EFST_MAXHPPERCENT:
		UpdateParameterValue(VAR_MAXHPPERCENT, val1);
		break;
	case EFST_EPICLESIS:
		UpdateParameterValue(VAR_MAXHPPERCENT, val1);
		break;
	case EFST_BENEDICTIO:
		ResetEffective(EFST_PROPERTYUNDEAD, 0);
		break;
	case EFST_PROPERTYUNDEAD:
		m_characterInfo.virtue |= 0x10000;
		ResetEffective(EFST_BENEDICTIO, 0);
		ResetEffective(EFST_INC_AGI, 0);
		ResetEffective(EFST_BLESSING, 0);
		SetCurrentState(29);
		break;
	case EFST_GLORIA:
		m_pcClientUpdater.NotifyParameter(VAR_LUK, GetLukValue());
		break;
	case EFST_STATUSONE:
		bForceSend = true;
		effectiveList[index].val[0] = val1;
		OnChangeStatusAmount(val1, VAR_STR, time, val2);
		OnChangeStatusAmount(val1, VAR_AGI, time, val2);
		OnChangeStatusAmount(val1, VAR_VIT, time, val2);
		OnChangeStatusAmount(val1, VAR_INT, time, val2);
		OnChangeStatusAmount(val1, VAR_DEX, time, val2);
		OnChangeStatusAmount(val1, VAR_LUK, time, val2);
		break;
	case EFST_ENDURE:
		m_characterTimeInfo.DamageNoMotionTime = (time != 9999) ? timeGetTime() + time : 9999;
		if (time != 9999)
			effectiveList[index].val[1] = 7;
		break;
	case EFST_ENDURE_MDEF:
		UpdateParameterValue(VAR_MDEFPOWER, 0);
		if (time != 9999)
			effectiveList[index].val[1] = 7;
		index = 1;
		break;
	case EFST_AURABLADE:
		m_characterInfo.virtue |= 0x40;
		bForceSend = true;
		break;
	case EFST_ASSUMPTIO:
		m_characterInfo.virtue |= 0x800;
		bForceSend = true;
		break;
	case EFST_BERSERK:
		if (val1 >= 0)
		{
			UpdateParameterValue(VAR_MAXHPPERCENT, val1);
			UpdateParameterValue(VAR_HP, GetMaxHP());
			UpdateParameterValue(VAR_ASPD, 0);
			UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
			m_characterInfo.virtue |= 0x80;
			bForceSend = true;
		}
		break;
	case EFST_LKCONCENTRATION:
		UpdateParameterValue(VAR_BASICHIT, 0);
		bForceSend = true;
		break;
	case EFST_MAGICPOWER:
		m_characterInfo.virtue |= 0x100;
		bForceSend = true;
		break;
	case EFST_JOINTBEAT:
		bForceSend = true;
		if (val1 & 1)
			UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		if (val1 & 2)
			UpdateParameterValue(VAR_ASPD, 0);
		if (val1 & 4)
		{
			UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
			UpdateParameterValue(VAR_ASPD, 0);
		}
		if (val1 & 8)
			m_pcBattle.SetDEFPercentInfo(399, time, -50);
		if (val1 & 0x10)
		{
			m_pcBattle.SetDEFPercentInfo(399, time, -25);
			m_pcBattle.SetATKPercentInfo(399, time, -25);
		}
		break;
	case EFST_MOON:
		m_characterInfo.virtue |= 0x200;
		bForceSend = true;
		break;
	case EFST_MARIONETTE_MASTER:
	case EFST_MARIONETTE:
		m_characterInfo.virtue |= 0x400;
		bForceSend = true;
		break;
	case EFST_RUN:
		bForceSend = true;
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		break;
	case EFST_PROPERTYDARK:
		ResetEffective(EFST_ENCHANTPOISON, 0);
		UpdateParameterValue(VAR_ATTACKPROPERTY, 7);
		break;
	case EFST_PROPERTYTELEKINESIS:
		ResetEffective(EFST_ENCHANTPOISON, 0);
		UpdateParameterValue(VAR_ATTACKPROPERTY, 8);
		break;
	case EFST_KAITE:
		ResetEffective(EFST_ASSUMPTIO2, 0);
		m_characterInfo.virtue |= 0x2000;
		isSendClient = true;
		break;
	case EFST_STRUP:
		OnChangeStatusAmount(SKID_TK_RUN, VAR_STR, 150000, 10);
		isSendClient = true;
		break;
	case EFST_PLUSATTACKPOWER:
		UpdateParameterValue(VAR_UNKNOWN_01, 0);
		break;
	case EFST_PLUSMAGICPOWER:
		UpdateParameterValue(VAR_UNKNOWN_05, 0);
		break;
	case EFST_SPIDERWEB:
		UpdateParameterValue(VAR_BASICAVOIDANCE, 0);
		break;
	case EFST_RESISTHANDICAP:
		for (int i = 1; i <= 10; ++i)
			m_fvars_ResistHandicapState.Set(i, val1);
		break;
	case EFST_MAXSPPERCENT:
		UpdateParameterValue(VAR_MAXSPPERCENT, val1);
		break;
	case EFST_CHASEWALK2:
	{
		short skLevel = m_pcSkill.GetSkillLevel(SKID_ST_CHASEWALK, 0);
		int addStr = 1;
		addStr <<= (skLevel - 1);
		OnChangeStatusAmount(SKID_ST_CHASEWALK, VAR_STR, time, addStr);
		break;
	}
	case EFST_OVERTHRUSTMAX:
		ResetEffective(EFST_OVERTHRUST, 0);
		m_characterInfo.virtue |= 2;
		break;
	case EFST_LONGING:
	{
		int quicken = GetEffective(EFST_BDPLAYING, 1);
		UpdateEffective(EFST_BDPLAYING, -quicken, 1);
	}
	case EFST_SLOWDOWN:
		UpdateAttackMotionTime();
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		break;
	case EFST_HERMODE:
		if (val1 != 5)
		{
			m_characterInfo.magicImmune |= 4;
			bForceSend = true;
		}
		break;
	case EFST_TAROTCARD:
		OnChangeStatusAmount(SKID_CG_TAROTCARD, VAR_BASICHIT, 30000, -20);
		OnChangeStatusAmount(SKID_CG_TAROTCARD, VAR_BASICAVOIDANCE, 30000, -20);
		break;
	case EFST_RG_CCONFINE_M:
		OnChangeStatusAmount(SKID_RG_CLOSECONFINE, VAR_BASICAVOIDANCE, time, 10);
		SetEffective(EFST_DISABLEMOVE, time, 1, 0, 0, 0);
		isSendClient = true;
		break;
	case EFST_RG_CCONFINE_S:
		SetEffective(EFST_DISABLEMOVE, time, 1, 0, 0, 0);
		isSendClient = true;
		break;
	case EFST_GS_ADJUSTMENT:
		OnChangeStatusAmount(SKID_GS_ADJUSTMENT, VAR_BASICHIT, time, info.val[1]);
		OnChangeStatusAmount(SKID_GS_ADJUSTMENT, VAR_BASICAVOIDANCE, time, info.val[2]);
		break;
	case EFST_GS_ACCURACY:
		OnChangeStatusAmount(SKID_GS_INCREASING, VAR_BASICHIT, time, info.val[0]);
		OnChangeStatusAmount(SKID_GS_INCREASING, VAR_AGI, time, info.val[1]);
		OnChangeStatusAmount(SKID_GS_INCREASING, VAR_DEX, time, info.val[1]);
		break;
	case EFST_GS_GATLINGFEVER:
	{
		int plusASPD = g_skillTypeInfoMgr.SendMsg(NULL, SKID_GS_GATLINGFEVER, SM_GETINFO_SKILL, val3, 3, 0, MSGpar::CVar());
		UpdateParameterValue(VAR_PLUSASPDPERCENT, plusASPD);
		int avoidance = g_skillTypeInfoMgr.SendMsg(NULL, SKID_GS_GATLINGFEVER, SM_GETINFO_SKILL, val3, 2, 0, MSGpar::CVar());
		OnChangeStatusAmount(SKID_GS_GATLINGFEVER, VAR_BASICAVOIDANCE, time, avoidance);
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		break;
	}
	case EFST_NJ_SUITON:
		OnChangeStatusAmount(SKID_NJ_SUITON, VAR_AGI, time, info.val[1]);
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		break;
	case EFST_NJ_NEN:
		OnChangeStatusAmount(SKID_NJ_NEN, VAR_STR, time, info.val[0]);
		OnChangeStatusAmount(SKID_NJ_NEN, VAR_INT, time, info.val[0]);
		break;
	case EFST_FOOD_STR:
	case EFST_FOOD_AGI:
	case EFST_FOOD_VIT:
	case EFST_FOOD_DEX:
	case EFST_FOOD_INT:
	case EFST_FOOD_LUK:
	case EFST_FOOD_BASICAVOIDANCE:
	case EFST_FOOD_BASICHIT:
	case EFST_FOOD_CRITICALSUCCESSVALUE:
	case EFST_FOOD_STR_CASH:
	case EFST_FOOD_AGI_CASH:
	case EFST_FOOD_VIT_CASH:
	case EFST_FOOD_DEX_CASH:
	case EFST_FOOD_INT_CASH:
	case EFST_FOOD_LUK_CASH:
		OnChangeStatusAmount(30000, GetParamByEFSTFood((unsigned short)index), time, val1);
		break;
	case EFST_CASH_BOSS_ALARM:
	{
		CNPC* boss = CCharacterMgr::GetObj()->FindBossInMap(m_mapRes->m_mapID);
		if (boss != NULL)
		{
			effectiveList[index].val[0] = boss->GetAccountID();
			CCharacterMgr::GetObj()->SendMsg(this, boss, CM_REQ_ADD_BOSS_PCLIST, 0, 0, 0, MSGpar::CVar());
		}
		break;
	}
	case EFST_DEVOTION:
	{
		CCharacter* target = CCharacterMgr::GetObj()->FindCharacter(val1, UNKNOWN_TYPE);
		if (target == NULL)
			return 0;
		if (target->GetType() != PC_TYPE)
			break;
		CPC* owner = static_cast<CPC*>(target);
		unsigned long aid = GetAccountID();
		bool isFound = false;
		for (std::list<unsigned long>::iterator it = owner->m_devotionList.begin(); it != owner->m_devotionList.end(); ++it)
		{
			if (*it == aid)
			{
				isFound = true;
				break;
			}
		}
		if (!isFound)
		{
			if (owner->m_devotionList.empty())
				owner->m_devotionList.push_front(aid);
			else
				owner->m_devotionList.push_front(aid);
		}
		owner->NotifyDevotionList();
		break;
	}
	case EFST_PARTYFLEE:
		OnChangeStatusAmount(SKID_ALL_PARTYFLEE, VAR_BASICAVOIDANCE, time, val1);
		break;
	case EFST_ANGEL_PROTECT:
		UpdateParameterValue(VAR_HPACCELERATION, 50);
		UpdateParameterValue(VAR_SPACCELERATION, 50);
		break;
	case EFST_PROVOKE:
	{
		ResetEffective(EFST_ANGELUS, 0);
		if (val1 > 10)
			val1 = 10;
		int percent = g_skillTypeInfoMgr.SendMsg(NULL, SKID_SM_PROVOKE, SM_GETINFO_SKILL, val1, 0, 0, MSGpar::CVar());
		m_pcBattle.SetATKPercentInfo(6, time, percent - 100);
		UpdateParameterValue(VAR_STATUSDEFPOWER, 0);
		break;
	}
	case EFST_VITALITYACTIVATION:
		m_charBuff2.m_heal.hp_modifyPercent += 50;
		m_charBuff2.m_heal.sp_modifyPercent -= 50;
		UpdateParameterValue(VAR_SPACCELERATION, -100);
		break;
	case EFST_ABUNDANCE:
		m_pcBattle.SetSPAmountTime(6069, 10000, (short)val1);
		break;
	case EFST_REFLECTSHIELD:
		ResetEffective(EFST_LG_REFLECTDAMAGE, 0);
		break;
	default:
		SetEffectiveComplete(index, time, val1, val2, val3);
		break;
	case EFST_WAVE1:
	case EFST_WAVE2:
	case EFST_WAVE3:
	case EFST_WAVE4:
		break;
	}

	if (index < 43 || bForceSend || isSendClient)
		attr |= 3;

#pragma pack(push, 1)
	struct PACKET_ZC_EFST_SET_ENTER
	{
		short PacketType;
		unsigned long AID;
		short index;
		int TotalMS;
		int RemainMS;
		int val[3];
	};
#pragma pack(pop)
	if (in_isEnter)
	{
		PACKET_ZC_EFST_SET_ENTER enter = { 0 };
		enter.PacketType = HEADER_ZC_EFST_SET_ENTER2;
		enter.AID = m_characterInfo.accountID;
		enter.index = (short)index;
		enter.TotalMS = in_TotalMS;
		enter.RemainMS = time;
		enter.val[0] = info.val[0];
		enter.val[1] = info.val[1];
		enter.val[2] = info.val[2];
		if (attr & 1)
			Send(sizeof(enter), (char*)&enter);
		if (attr & 2)
			MultiCast((char*)&enter, sizeof(enter));
		if (attr & 3)
			SendPacketToPartyInMapOuterRange(sizeof(enter), (char*)&enter);
	}
	else
	{
	PACKET_ZC_MSG_STATE_CHANGE2_PC packet = { 0 };
	packet.PacketType = HEADER_ZC_MSG_STATE_CHANGE3;
	packet.state = true;
	packet.index = (unsigned short)index;
	packet.TotalMS = in_TotalMS;
	packet.RemainMS = time;
	packet.AID = m_characterInfo.accountID;
	packet.val[0] = info.val[0];
	packet.val[1] = info.val[1];
	packet.val[2] = info.val[2];
	if (attr & 1)
		Send(sizeof(packet), (char*)&packet);
	if (attr & 2)
		MultiCast((char*)&packet, sizeof(packet));
	if (attr & 3)
		SendPacketToPartyInMapOuterRange(sizeof(packet), (char*)&packet);
	}
	if (estate != NULL && estate->m_isSave)
		m_isSetEffectiveBySpecialItem = true;
	return true;
}

namespace Effect3rd
{
void Delete(int in_AID, int in_GID, int in_EfstID);  // PC.cpp
}
int GetIndexFromBitFlag(int bitFlag);  // StdAfx.cpp

namespace
{

#pragma pack(push, 1)
struct PACKET_ZC_MSG_STATE_CHANGE_PC  // 0x196
{
	short PacketType;
	unsigned short index;
	unsigned long AID;
	bool state;
};
#pragma pack(pop)
}


// OFFSET: 0x004ADFDE
// FUNCTION: fn_04507
void CPC::ResetEffective(int index, int defaultValue)
{
	EFFECTIVE_INFO* info = GetEffectiveInfo(index);
	if (info == NULL)
		return;
	EStateTypeInfoMgr* mgr = EStateTypeInfoMgr::GetObj();
	mgr->RunScript(GetAccountID(), 4, index);

	BOOL bReset = TRUE;
	switch (index)
	{
	case EFST_ENDURE:
	case EFST_ENDURE_MDEF:
		if (info->time == 9999 && info->val[2] > 0)
		{
			--info->val[2];
			bReset = FALSE;
		}
		break;
	case EFST_SPLASHER:
		CCharacterMgr::GetObj()->SendMsg(NULL, (unsigned long)info->val[0], CM_SKILL_BANUMSPLASHER, m_characterInfo.accountID, info->val[1], 0,
		                                 MSGpar::CVar());
		break;
	case EFST_DAURA:
		if (GetEffective(EFST_DAURA, 0) == 0)
			return;
		break;
	case EFST_NOACTION_WAIT:
		if (defaultValue == 0)
		{
			AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc2_2(1).cpp", 10023, 4, timeGetTime());
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc2_2(1).cpp", 10024,
				"void CPC::ResetEffective() EFST_NOACTION_WAIT time out AID=%d,GID=%d,Name=%s", GetAccountID(),
				GetCharacterID(), m_characterInfo.characterName);
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc2_2(1).cpp", 10029,
				"val0=[%d] val1=[%d] val2=[%d] ElaspTM = %d msec", info->val[0], info->val[1], info->val[2],
				timeGetTime() - info->val[2]);
		}
		else
		{
			if (info->val[0] != defaultValue)
				return;
			defaultValue = 0;
		}
		break;
	case EFST_GRAVITYCONTROL:
		if (defaultValue != 0)
		{
			defaultValue = 0;
			info->val[1] = 0;
		}
		break;
	case EFST_WUGDASH:
		if (defaultValue == 1)
			RA_WUGDASH_EFFECT();
		defaultValue = 0;
		break;
	default:
		bReset = ResetEffectiveCheckup(index, defaultValue, info);
		break;
	}
	if (!bReset)
		return;

	int old1 = info->val[0];
	int old2 = info->val[1];
	int old3 = info->val[2];
	BOOL bNotifyState = FALSE;
	unsigned int attr = info->Attr;
	info->val[0] = defaultValue;
	info->val[1] = defaultValue;
	info->val[2] = defaultValue;
	if (defaultValue == 0)
	{
		info->time = 0;
		if (info->bDeleteDBWhenReset != 0)
		{
			info->bDeleteDBWhenReset = 0;
			Effect3rd::Delete(GetAccountID(), GetCharacterID(), index);
		}
	}
	BOOL bForceSend = FALSE;
	if (old1 == 0)
		return;

	switch (index)
	{
	case EFST_DUPLELIGHT:
	{
		// GLOBAL: gl_03879
		static const SK_AB_DUPLELIGHT_MELEE* cpSK_AB_DUPLELIGHT_MELEE
			= static_cast<const SK_AB_DUPLELIGHT_MELEE*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_AB_DUPLELIGHT_MELEE));
		m_pcBattle.ResetAutoSpell2_MLEATK(1, SKID_AB_DUPLELIGHT_MELEE, 350);
		// GLOBAL: gl_03880
		static const SK_AB_DUPLELIGHT_MAGIC* cpSK_AB_DUPLELIGHT_MAGIC
			= static_cast<const SK_AB_DUPLELIGHT_MAGIC*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_AB_DUPLELIGHT_MAGIC));
		m_pcBattle.ResetAutoSpell2_MLEATK(1, SKID_AB_DUPLELIGHT_MAGIC, 350);
		break;
	}
	case EFST_EXPIATIO:
	{
		// GLOBAL: gl_03883
		static const SK_AB_EXPIATIO* cpSK_AB_EXPIATIO
			= static_cast<const SK_AB_EXPIATIO*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_AB_EXPIATIO));
		int percent = cpSK_AB_EXPIATIO->GetIgnoreDEFPercent(old1);
		for (int i = 0; i < 7; ++i)
			*reinterpret_cast<short*>(&m_characterInfo.classInfo[i * 3 + 2]) -= (short)percent;
		percent = cpSK_AB_EXPIATIO->GetIgnoreMDEFPercent(old1);
		for (int i = 0; i < 7; ++i)
			reinterpret_cast<short*>(&m_characterInfo.classInfo[i * 3 + 1])[1] -= (short)percent;
		break;
	}
	case EFST_ORATIO:
	{
		// GLOBAL: gl_03872
		static const SK_AB_ORATIO* cpSK_AB_ORATIO
			= static_cast<const SK_AB_ORATIO*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_AB_ORATIO));
		m_resistByProperty.Set(6, cpSK_AB_ORATIO->GetSaintPropertyResistDecPercent(old1));
		break;
	}
	case EFST_PROVOKE:
		m_pcBattle.ResetATKPercentInfo(6);
		UpdateParameterValue(VAR_STATUSDEFPOWER, 0);
		bForceSend = TRUE;
		break;
	case EFST_ENDURE:
		m_characterTimeInfo.DamageNoMotionTime = 0;
		if (GetEffective(EFST_ENDURE_MDEF, 0))
			ResetEffective(EFST_ENDURE_MDEF, 0);
		bForceSend = TRUE;
		break;
	case EFST_ENDURE_MDEF:
		UpdateParameterValue(VAR_MDEFPOWER, 0);
		index = 1;
		bForceSend = TRUE;
		break;
	case EFST_CONCENTRATION:
		ResetStatusAmount(SKID_AC_CONCENTRATION, 0);
		bForceSend = TRUE;
		break;
	case EFST_IMPOSITIO:
		UpdateParameterValue(VAR_UNKNOWN_01, 0);
		UpdateParameterValue(200, -old1);
		bForceSend = TRUE;
		break;
	case EFST_INC_AGI:
		ResetStatusAmount(SKID_AL_INCAGI, 0);
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		UpdateParameterValue(VAR_PLUSASPDPERCENT, -old1);
		bForceSend = TRUE;
		break;
	case EFST_DEC_AGI:
		ResetStatusAmount(SKID_AL_DECAGI, 0);
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		bForceSend = TRUE;
		break;
	case EFST_QUAGMIRE:
		ResetStatusAmount(SKID_WZ_QUAGMIRE, 0);
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		bForceSend = TRUE;
		break;
	case EFST_BLESSING:
		ResetStatusAmount(SKID_AL_BLESSING, 0);
		UpdateParameterValue(VAR_HITSUCCESSVALUE, -old2);
		bForceSend = TRUE;
		break;
	case EFST_STRUP:
		ResetStatusAmount(SKID_TK_RUN, 0);
		bForceSend = TRUE;
		break;
	case EFST_DA_BLACK:
	{
		int maxHP;
		GetParameterValue(VAR_MAXHP, maxHP);
		int damage = maxHP * old1 / 100;
		UpdateParameterValue(VAR_HP, -damage);
		OnShowEffect3(659, damage);
		int hp;
		GetParameterValue(VAR_HP, hp);
		if (hp > 0)
			SetEffective(EFST_DA_BLACK, 4000, old1, 0, 0, 1);
		else
			m_pcClientUpdater.OnDead(0);
		break;
	}
	case EFST_CRYSTAL:
	{
		CCharacter* ch = CCharacterMgr::GetObj()->FastFindCharacter((unsigned long)old1);
		if (ch != NULL)
		{
			int x;
			int y;
			ch->GetParameterValue(VAR_CURXPOS, x);
			ch->GetParameterValue(VAR_CURYPOS, y);
			if (m_mapRes != ch->m_mapRes)
				m_pcClientUpdater.MapMove(ch->m_mapRes->m_mapName, (short)x, (short)y, 0, 0);
			int dx = x - m_pathInfo.m_moveInfo.xPos;
			int dy = y - m_pathInfo.m_moveInfo.yPos;
			if (dx < 0)
				dx = -dx;
			if (dy < 0)
				dy = -dy;
			if (dx > 7 || dy > 7)
				OnMoveStop(x, y, 7, false);
			SetEffective(EFST_CRYSTAL, 3000, old1, 0, 0, 1);
		}
		else
		{
			ResetEffectState(EFFECTSTATE_SPECIALHIDING);
			m_pcClientUpdater.MapMove(GetRestartMapName(), m_characterInfo.sxPos, m_characterInfo.syPos, 0, 0);
		}
		break;
	}
	case EFST_DA_TIMEOUT:
		if (old1 == 1)
			m_pcClientUpdater.OnDead(0);
		break;
	case EFST_DA_MAGICCART:
	{
		NEIGHBORHOOD_SECTION result;
		result.section[0] = NULL;
		result.section[1] = NULL;
		result.section[2] = NULL;
		result.section[3] = NULL;
		m_mapRes->m_sectionMgr.GetNeighborhoodSections(m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, 3, &result);
		int count = 0;
		for (int i = 0; i < 4; ++i)
		{
			std::vector<CCharacter*>* section = result.section[i];
			if (section == NULL)
				continue;
			for (std::vector<CCharacter*>::iterator it = section->begin(); it != section->end(); ++it)
			{
				CCharacter* ch = *it;
				if (ch == NULL || ch == this)
					continue;
				if (!ch->IsTarget(this, 0))
					continue;
				PosInfo pos;
				ch->GetParameterValue(VAR_CURXPOS, pos.x);
				ch->GetParameterValue(VAR_CURYPOS, pos.y);
				if (abs(m_pathInfo.m_moveInfo.xPos - pos.x) > 1 || abs(m_pathInfo.m_moveInfo.yPos - pos.y) > 1)
					continue;
				if (++count > 3)
					break;
				if (GetSP() <= 3)
				{
					count = 0;
					break;
				}
				UpdateParameterValue(VAR_SP, -3);
				SKILLATTACK_MSG msg;
				msg.SKID = SKID_DA_CARTSWING;
				msg.targetAID = ch->GetAccountID();
				msg.actionType = ACTION_SKILL;
				msg.m_HitCount = 1;
				msg.m_SKLevel = 1;
				msg.skLevel = 1;
				msg.m_Flag = 1;
				msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
				msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
				SkillAttack(&msg, old1, 100, false);
			}
		}
		if (count > 0)
			SetEffective(EFST_DA_MAGICCART, 1000, old1, 0, 0, 1);
		break;
	}
	case EFST_KAITE:
		m_characterInfo.virtue &= ~0x2000;
		bForceSend = TRUE;
		break;
	case EFST_WEAPONPROPERTY:
		ResetEffective(EFST_PROPERTYFIRE, 0);
		ResetEffective(EFST_PROPERTYWATER, 0);
		ResetEffective(EFST_PROPERTYWIND, 0);
		ResetEffective(EFST_PROPERTYGROUND, 0);
		UpdateParameterValue(VAR_ATTACKPROPERTY, 0);
		break;
	case EFST_ENCHANTPOISON:
	case EFST_ASPERSIO:
	case EFST_PROPERTYFIRE:
	case EFST_PROPERTYWATER:
	case EFST_PROPERTYWIND:
	case EFST_PROPERTYGROUND:
	case EFST_PROPERTYDARK:
	case EFST_PROPERTYTELEKINESIS:
		UpdateParameterValue(VAR_ATTACKPROPERTY, 0);
		bForceSend = TRUE;
		ResetEffective(EFST_TK_SEVENWIND, 0);
		break;
	case EFST_BENEDICTIO:
		SetCurrentState((short)m_characterPInfo.armor);
		bForceSend = TRUE;
		break;
	case EFST_GLORIA:
		m_pcClientUpdater.NotifyParameter(VAR_LUK, GetLukValue());
		bForceSend = TRUE;
		break;
	case EFST_BDPLAYING:
		ResetEffective(EFST_MOON, 0);
		SetState(1);
	case EFST_HIDING:
	case EFST_RIDING:
	case EFST_ATTHASTE_POTION1:
	case EFST_ATTHASTE_POTION2:
	case EFST_ATTHASTE_POTION3:
	case EFST_ATTHASTE_INFINITY:
	case EFST_MOVHASTE_POTION:
	case EFST_CARTBOOST:
	case EFST_CHASEWALK:
	case EFST_ADRENALINE2:
	case EFST_MOVESLOW_POTION:
	case EFST_HLIF_AVOID:
	case EFST_MOVHASTE_HORSE:
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
	case EFST_STAR_COMFORT:
	case EFST_PSPEED:
		UpdateParameterValue(VAR_ASPD, 0);
		break;
	case EFST_DACCEL:
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		UpdateParameterValue(VAR_ASPD, 0);
		if (m_pcSkill.GetSkillLevel(SKID_DE_ACCEL, 0))
			SetHandicapState(BODY_STONECURSE, this, 9999, 0, 0, 0, 0);
		break;
	case EFST_TWOHANDQUICKEN:
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		UpdateParameterValue(VAR_ASPD, 0);
		UpdateParameterValue(VAR_PLUSASPDPERCENT, -10);
		ResetStatusAmount(SKID_KN_TWOHANDQUICKEN, 52);
		UpdateParameterValue(VAR_HITSUCCESSVALUE, -old2 * 2);
		m_characterInfo.virtue &= ~1;
		bForceSend = TRUE;
		break;
	case EFST_ONEHANDQUICKEN:
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		UpdateParameterValue(VAR_ASPD, 0);
		UpdateParameterValue(VAR_PLUSASPDPERCENT, -15);
		m_characterInfo.virtue &= ~1;
		break;
	case EFST_NJ_BUNSINJYUTSU:
		m_characterInfo.virtue &= ~0x4000;
		bForceSend = TRUE;
		break;
	case EFST_OVERTHRUST:
		m_characterInfo.virtue &= ~2;
		bForceSend = TRUE;
		break;
	case EFST_ENERGYCOAT:
		m_characterInfo.virtue &= ~4;
		bForceSend = TRUE;
		break;
	case EFST_CLOAKING:
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		SetEffective(EFST_IMPOSSIBLEPICKUP, 3000, 1, 0, 0, 0);
		bForceSend = TRUE;
		break;
	case EFST_SHOUT:
		ResetStatusAmount(SKID_MC_LOUD, 0);
		bForceSend = TRUE;
		break;
	case EFST_SPEARQUICKEN:
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		UpdateParameterValue(VAR_ASPD, 0);
		UpdateParameterValue(VAR_PLUSASPDPERCENT, -10);
		m_characterInfo.criPercent += old1 * -30;
		m_characterInfo.extDodgePercent += -2 * old1;
		UpdateParameterValue(VAR_CRITICALSUCCESSVALUE, 0);
		UpdateParameterValue(VAR_BASICAVOIDANCE, 0);
		m_characterInfo.virtue &= ~1;
		bForceSend = TRUE;
		break;
	case EFST_DEVOTION:
	{
		ResetEffective(EFST_DEFENDER, 0);
		CCharacter* other = CCharacterMgr::GetObj()->FindCharacter((unsigned long)old1, UNKNOWN_TYPE);
		if (other == NULL)
			break;
		switch (other->GetType())
		{
		case PC_TYPE:
		{
			CPC* pc = static_cast<CPC*>(other);
			unsigned long aid = GetAccountID();
			for (std::list<unsigned long>::iterator it = pc->m_devotionList.begin(); it != pc->m_devotionList.end(); ++it)
			{
				if (*it == aid)
				{
					pc->m_devotionList.erase(it);
					break;
				}
			}
			pc->NotifyDevotionList();
			break;
		}
		case NPC_MERSOL_TYPE:
			CCharacterMgr::GetObj()->SendMsg(this, other, CM_DEVOTIONLIST_REMOVE, GetAccountID(), 0, 0, MSGpar::CVar());
			break;
		}
		break;
	}
	case EFST_PROVIDENCE:
		m_resistByProperty.Set(6, -(old1));
		SetRaceInfo(6, CRACE_INFO::FIELD_RESISTBYRACE, -old1, 0);
		bForceSend = TRUE;
		break;
	case EFST_DA_FIRSTSLOT:
		SetRaceInfo(old1, CRACE_INFO::FIELD_PLUSBYRACE, -50, 0);
		break;
	case EFST_DA_HEADDEF:
		m_characterInfo.plusDEF -= old1;
		UpdateParameterValue(VAR_ITEMDEFPOWER, 0);
		break;
	case EFST_DEFENDER:
		if (m_devotionList.size() > 0)
		{
			for (std::list<unsigned long>::iterator it = m_devotionList.begin(); it != m_devotionList.end(); ++it)
			{
				CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(*it, PC_TYPE);
				if (ch != NULL)
					ch->UpdateParameterValue(VAR_RESETEFFECTIVE, 62);
			}
		}
		m_pcClientUpdater.NotifyParameter(VAR_SPEED, GetSpeed());
		UpdateParameterValue(VAR_ASPD, 0);
		bForceSend = TRUE;
		break;
	case EFST_SPECIALZONE:
	{
		int amount = old1 >> 4;
		if (amount <= 0)
			break;
		if (old1 & 1)
		{
			UpdateParameterValue(VAR_ATTPOWER, -amount);
			UpdateParameterValue(200, -amount);
			return;
		}
		else if (old1 & 2)
		{
			if (CCharacterMgr::GetObj()->GetSkill(SKID_SA_DELUGE, m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, m_mapRes) != NULL)
			{
				m_characterInfo.MHP_Percent -= amount;
				return;
			}
			UpdateParameterValue(VAR_MAXHPPERCENT, -amount);
		}
		else if (old1 & 4)
		{
			m_characterInfo.extDodgePercent -= amount;
			if (CCharacterMgr::GetObj()->GetSkill(SKID_SA_VIOLENTGALE, m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, m_mapRes) != NULL)
				return;
			UpdateParameterValue(VAR_BASICAVOIDANCE, 0);
		}
		break;
	}
	case EFST_MASK:
		ResetEffectState(EFFECTSTATE_ORCFACE);
		break;
	case EFST_BLADESTOP:
	{
		CCharacter* other = CCharacterMgr::GetObj()->FindCharacter((unsigned long)old1, UNKNOWN_TYPE);
		if (other == NULL)
			break;
		if (other->GetType() == PC_TYPE)
		{
			if (other->GetEffective(EFST_BLADESTOP, 0) > 0)
				other->ResetEffective(EFST_BLADESTOP, 0);
		}
		else if (other->GetType() == NPC_MOB_TYPE)
		{
			if (other->GetEffective(EFST_BLADESTOP, 0) != 0)
				other->ResetEffective(EFST_BLADESTOP, 0);
		}
		PACKET_ZC_BLADESTOP_PC packet;
		packet.PacketType = HEADER_ZC_BLADESTOP;
		packet.srcAID = GetAccountID();
		packet.flag = 0;
		packet.destAID = (unsigned long)old1;
		Send(sizeof(packet), (char*)&packet);
		MultiCast((char*)&packet, sizeof(packet));
		m_characterInfo.virtue &= ~0x20;
		break;
	}
	case EFST_STEELBODY:
		UpdateParameterValue(VAR_ASPD, 0);
		m_pcClientUpdater.NotifyParameter(VAR_SPEED, GetSpeed());
		m_characterInfo.virtue &= ~0x10;
		bForceSend = TRUE;
		break;
	case EFST_SG_SUN_WARM:
	case EFST_SG_MOON_WARM:
	case EFST_SG_STAR_WARM:
		m_characterInfo.virtue &= ~0x1000;
		bForceSend = TRUE;
		bNotifyState = TRUE;
		break;
	case EFST_DAURA:
		m_characterInfo.virtue &= ~0x1000;
		m_pcSkill.DestroyPlayingSkill();
		bForceSend = TRUE;
		break;
	case EFST_COMBOATTACK:
		if (old1 > 100)
			SetEffective(EFST_COMBOATTACK, 300, old1 - 100, 0, 0, 0);
		else
			m_pcSkill.ResetSkillFakeTypeList();
		bForceSend = TRUE;
		break;
	case EFST_EXPLOSIONSPIRITS:
		UpdateParameterValue(VAR_CRITICALSUCCESSVALUE, 0);
		m_pcClientUpdater.NotifyParameter(VAR_CRITICALSUCCESSVALUE, GetCriticalSuccessValue());
		m_characterInfo.virtue &= ~8;
		bForceSend = TRUE;
		break;
	case EFST_MAXHPPERCENT:
		UpdateParameterValue(VAR_MAXHPPERCENT, -old1);
		break;
	case EFST_EPICLESIS:
		UpdateParameterValue(VAR_MAXHPPERCENT, -old1);
		break;
	case EFST_STOP:
	{
		CCharacter* other = CCharacterMgr::GetObj()->FindCharacter((unsigned long)old1, NPC_TYPE);
		if (other != NULL && other->GetEffective(EFST_STOP, 0))
			other->ResetEffective(EFST_STOP, 0);
		bForceSend = TRUE;
		break;
	}
	case EFST_PROPERTYUNDEAD:
		m_characterInfo.virtue &= ~0x10000;
		SetCurrentState((short)m_characterPInfo.armor);
		break;
	case EFST_STATUSONE:
		ResetStatusAmount((unsigned short)old1, 0);
		bForceSend = TRUE;
		break;
	case EFST_AURABLADE:
		m_characterInfo.virtue &= ~0x40;
		bForceSend = TRUE;
		break;
	case EFST_LKCONCENTRATION:
	{
		std::map<int, EFFECTIVE_INFO>::iterator it = m_effectiveList.find(1);
		if (it != m_effectiveList.end() && it->second.time != 9999)
			ResetEffective(EFST_ENDURE, 0);
		m_fvarshistory_INC_ItemATK_Percent.Reset(357);
		m_pcBattle.ResetDEFPercentInfo(357);
		UpdateParameterValue(VAR_ITEMDEFPOWER, 0);
		UpdateParameterValue(VAR_BASICHIT, 0);
	}
	case EFST_NOEQUIPWEAPON:
	case EFST_NOEQUIPSHIELD:
	case EFST_NOEQUIPARMOR:
	case EFST_NOEQUIPHELM:
	case EFST_PROTECTWEAPON:
	case EFST_PROTECTSHIELD:
	case EFST_PROTECTARMOR:
	case EFST_PROTECTHELM:
	case EFST_AUTOSPELL:
	case EFST_PARRYING:
	case EFST_TENSIONRELAX:
	case EFST_MELTDOWN:
	case EFST_BLOODING:
	case EFST_MEMORIZE:
	case EFST_PROTECTEXP:
		bForceSend = TRUE;
		break;
	case EFST_AUTOBERSERK:
		ResetEffective(EFST_PROVOKE, 0);
		bForceSend = TRUE;
		break;
	case EFST_MINDBREAKER:
		m_pcBattle.ResetMATKPercentInfo(402);
		m_pcBattle.ResetMDEFPercentInfo(402);
		bForceSend = TRUE;
		break;
	case EFST_MAGICPOWER:
		m_characterInfo.virtue &= ~0x100;
		bForceSend = TRUE;
		break;
	case EFST_BERSERK:
		if (old1 <= 0)
			break;
		UpdateParameterValue(VAR_MAXHPPERCENT, -old1);
		UpdateParameterValue(VAR_ASPD, 0);
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		ResetEffective(EFST_ENDURE, 0);
		m_characterInfo.virtue &= ~0x80;
		bForceSend = TRUE;
		break;
	case EFST_JOINTBEAT:
		if (old1 & 1)
			UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		if (old1 & 2)
			UpdateParameterValue(VAR_ASPD, 0);
		if (old1 & 4)
		{
			UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
			UpdateParameterValue(VAR_ASPD, 0);
		}
		if (old1 & 8)
			m_pcBattle.ResetDEFPercentInfo(399);
		if (old1 & 0x10)
		{
			m_pcBattle.ResetDEFPercentInfo(399);
			m_pcBattle.ResetATKPercentInfo(399);
		}
		bForceSend = TRUE;
		break;
	case EFST_GOSPEL:
		ResetEffectByGospel(old1);
		break;
	case EFST_FOGWALL:
		if (GetHealthState() & HEALTHSTATE_BLIND)
		{
			ResetHealthState(0x10);
			index = GetIndexFromBitFlag(0x10);
			m_HealthStateTime[index][1] = 0;
			m_HealthStateTime[index][0] = 0;
		}
		break;
	case EFST_WINDWALK:
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		ResetStatusAmount(SKID_SN_WINDWALK, 0);
		break;
	case EFST_MOON:
		m_characterInfo.virtue &= ~0x200;
		bForceSend = TRUE;
		break;
	case EFST_MARIONETTE_MASTER:
		m_characterInfo.virtue &= ~0x400;
		ResetStatusAmount(SKID_CG_MARIONETTE, 0);
		CCharacterMgr::GetObj()->SendMsg(NULL, (unsigned long)old1, CM_RESETEFFECTIVE, 122, 0, 0, MSGpar::CVar());
		bForceSend = TRUE;
		break;
	case EFST_MARIONETTE:
		m_characterInfo.virtue &= ~0x400;
		ResetStatusAmount(SKID_CG_MARIONETTE, 0);
		bForceSend = TRUE;
		break;
	case EFST_RUN:
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		ResetEffective(EFST_DRIFT, 0);
		bForceSend = TRUE;
		break;
	case EFST_DODGE_READY:
		m_pcSkill.ResetSkillFakeTypeList();
		break;
	case EFST_PLUSATTACKPOWER:
		UpdateParameterValue(VAR_UNKNOWN_01, 0);
		bForceSend = TRUE;
		break;
	case EFST_PLUSMAGICPOWER:
		UpdateParameterValue(VAR_UNKNOWN_05, 0);
		bForceSend = TRUE;
		break;
	case EFST_SPIDERWEB:
		ResetEffective(EFST_DISABLEMOVE, 0);
		{
			CCharacter* other = CCharacterMgr::GetObj()->FindCharacter((unsigned long)old2, UNKNOWN_TYPE);
			if (other != NULL)
				static_cast<CActor*>(other)->InsertRemoveEffectTarget(EFST_SPIDERWEB, GetAccountID());
		}
		UpdateParameterValue(VAR_BASICAVOIDANCE, 0);
		break;
	case EFST_RESISTHANDICAP:
		for (int i = 1; i <= 10; ++i)
			m_fvars_ResistHandicapState.Set(i, -old1);
		break;
	case EFST_MAXSPPERCENT:
		UpdateParameterValue(VAR_MAXSPPERCENT, -old1);
		break;
	case EFST_CHASEWALK2:
		ResetStatusAmount(SKID_ST_CHASEWALK, 0);
		break;
	case EFST_SLOWDOWN:
		UpdateAttackMotionTime();
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		break;
	case EFST_STAR2:
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		break;
	case EFST_WUGRIDER:
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		break;
	case EFST_OVERTHRUSTMAX:
		m_characterInfo.virtue &= ~2;
		break;
	case EFST_LONGING:
		if (GetEffective(EFST_BDPLAYING, 0))
		{
			CCharacterMgr::GetObj()->SendMsg(NULL, m_pcSkill.m_partnerAID, CM_PLAYSKILL_CANCEL, 0, 0, 0, MSGpar::CVar());
			m_pcSkill.DestroyPlayingSkill();
		}
		UpdateAttackMotionTime();
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		break;
	case EFST_HERMODE:
		m_characterInfo.magicImmune &= ~4;
		bForceSend = TRUE;
		break;
	case EFST_RG_CCONFINE_M:
		ResetStatusAmount(SKID_RG_CLOSECONFINE, 0);
		ResetEffective(EFST_DISABLEMOVE, 0);
		bForceSend = TRUE;
		break;
	case EFST_RG_CCONFINE_S:
		ResetEffective(EFST_DISABLEMOVE, 0);
		bForceSend = TRUE;
		break;
	case EFST_GS_ADJUSTMENT:
		ResetStatusAmount(SKID_GS_ADJUSTMENT, 0);
		break;
	case EFST_GS_ACCURACY:
		ResetStatusAmount(SKID_GS_INCREASING, 0);
		break;
	case EFST_GS_GATLINGFEVER:
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		ResetStatusAmount(SKID_GS_GATLINGFEVER, 0);
		{
			int percent = g_skillTypeInfoMgr.SendMsg(NULL, SKID_GS_GATLINGFEVER, SM_GETINFO_SKILL, old3, 3, 0, MSGpar::CVar());
			UpdateParameterValue(VAR_PLUSASPDPERCENT, -percent);
		}
		break;
	case EFST_NJ_SUITON:
		ResetStatusAmount(SKID_NJ_SUITON, 0);
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		break;
	case EFST_NJ_NEN:
		ResetStatusAmount(SKID_NJ_NEN, 0);
		break;
	case EFST_FOOD_STR:
	case EFST_FOOD_AGI:
	case EFST_FOOD_VIT:
	case EFST_FOOD_DEX:
	case EFST_FOOD_INT:
	case EFST_FOOD_LUK:
	case EFST_FOOD_BASICAVOIDANCE:
	case EFST_FOOD_BASICHIT:
	case EFST_FOOD_CRITICALSUCCESSVALUE:
	case EFST_FOOD_STR_CASH:
	case EFST_FOOD_AGI_CASH:
	case EFST_FOOD_VIT_CASH:
	case EFST_FOOD_DEX_CASH:
	case EFST_FOOD_INT_CASH:
	case EFST_FOOD_LUK_CASH:
		ResetStatusAmount(30000, GetParamByEFSTFood((unsigned short)index));
		bNotifyState = TRUE;
		break;
	case EFST_TRICKDEAD:
		SetState(1);
		bForceSend = TRUE;
		break;
	case EFST_CASH_BOSS_ALARM:
		CCharacterMgr::GetObj()->SendMsg(this, (unsigned long)old1, CM_REQ_DEL_BOSS_PCLIST, 0, 0, 0, MSGpar::CVar());
		break;
	case EFST_PARTYFLEE:
		ResetStatusAmount(SKID_ALL_PARTYFLEE, 0);
		break;
	case EFST_ANGEL_PROTECT:
		UpdateParameterValue(VAR_HPACCELERATION, -50);
		UpdateParameterValue(VAR_SPACCELERATION, -50);
		break;
	case EFST_VITALITYACTIVATION:
		m_charBuff2.m_heal.hp_modifyPercent -= 50;
		m_charBuff2.m_heal.sp_modifyPercent += 50;
		UpdateParameterValue(VAR_SPACCELERATION, 100);
		break;
	case EFST_ABUNDANCE:
		m_pcBattle.SetSPAmountTime(6069, 10000, (short)-old1);
		break;
	case EFST_SUN_COMFORT:
		break;
	case EFST_AUTOSHADOWSPELL:
		break;
	default:
		ResetEffectiveComplete(index, old1, old2, old3);
		break;
	}

	if (index < 43 || bForceSend || bNotifyState)
		attr |= 3;

	PACKET_ZC_MSG_STATE_CHANGE_PC packet;
	packet.PacketType = HEADER_ZC_MSG_STATE_CHANGE;
	packet.index = (unsigned short)index;
	packet.AID = m_characterInfo.accountID;
	packet.state = false;
	if (attr & 1)
		Send(sizeof(packet), (char*)&packet);
	if (attr & 2)
		MultiCast((char*)&packet, sizeof(packet));
	if (attr & 3)
		SendPacketToPartyInMapOuterRange(sizeof(packet), (char*)&packet);
}

// scales power by the percent of the land skill under the PC (volcano, deluge, violent gale) and the spider web on
// the target; the percent starts at 0, so without either power becomes 0 (as in the base build and CNPC's version)
// the later zones add the percents up and take them at the end, 2005 takes each at once
#define GROUND_POWER(skid) { const int level = skill->m_level; percent = g_skillTypeInfoMgr.SendMsg(this, skid, SM_GET_PLUSATTPOWER, level, 0, 0, MSGpar::CVar()); }
// OFFSET: 0x004A74A2
// FUNCTION: fn_04491
void CPC::ModifyAttackPowerByEffective(CCharacter* target, int type, int& power)
{
	int percent = 0;
	int flags = GetEffective(EFST_SPECIALZONE, 0);
	if (flags != 0)
	{
		CSkill* skill = CCharacterMgr::GetObj()->GetSkill(m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, m_mapRes);
		if (skill == NULL)
			ResetEffective(EFST_SPECIALZONE, 0);
		else if ((flags & 1) && type % 10 == 3)
		{
			if (skill->GetSKID() == SKID_SA_VOLCANO)
				GROUND_POWER(SKID_SA_VOLCANO);
		}
		else if ((flags & 2) && type % 10 == 1)
		{
			if (skill->GetSKID() == SKID_SA_DELUGE)
				GROUND_POWER(SKID_SA_DELUGE);
		}
		else if ((flags & 4) && type % 10 == 4)
		{
			if (skill->GetSKID() == SKID_SA_VIOLENTGALE)
				GROUND_POWER(SKID_SA_VIOLENTGALE);
		}
	}
	if (type % 10 == 3 && target != NULL)
	{
		int web = EFST_SPIDERWEB;
		web = target->GetEffective(web, 0);
		if (web != 0)
		{
			percent += 200;
			target->ResetEffective(EFST_SPIDERWEB, 0);
			int x;
			int y;
			target->GetParameterValue(VAR_CURXPOS, x);
			target->GetParameterValue(VAR_CURYPOS, y);
			CSkill* wall = CCharacterMgr::GetObj()->GetSkill(SKID_PF_SPIDERWEB, x, y, m_mapRes);
			if (wall != NULL)
				CCharacterMgr::GetObj()->SendMsg(this, (CCharacter*)wall, CM_SKILL_EXPIRETIME, 500, 0, 0 , MSGpar::CVar());
		}
	}
	power = power * percent / 100;
}

// 0x4af70c: one Yellow Gemstone, and a second that an effect may spare; skills the map doesn't allow aren't drawn
// OFFSET: 0x004AF70C
// FUNCTION: fn_04508
void CPC::SA_ABRACADABRA(const int in_SKID, const int& in_SP, const int& in_Level)
{
	int lack = 0;
	if (!IsExistItem(715, 1, false))
		++lack;
	if (!IsExistItem(715, 2, true))
		++lack;
	if (lack != 0)
	{
		SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM(this, in_SKID, 715, lack);
		return;
	}
	ConsumeItem(715, 1, NULL, 0);
	ConsumeItemForSkill(715, 1);
	UpdateParameterValue(VAR_SP, -in_SP);
	unsigned short skill = g_zoneScript.GetSkillByAbracadabra((short)in_Level, GetMapRes(), GetType());
	if (0 == skill || g_skillTypeInfoMgr.SearchSkillTypeInfo(skill) == NULL)
	{
		int tries = 1;
		while (true)
		{
			skill = (unsigned short)GetServerRandom(5, 5390);
			if (!((skill >= 142 && skill < 210) || skill >= 331 || (skill >= 226 && skill <= 247) || (skill >= 290 && skill <= 303)
				|| g_skillTypeInfoMgr.GetType(skill) == 0))
			{
				CMapRes* const mapRes = GetMapRes();
				if (mapRes == NULL || !mapRes->IsPropertyBlockSkill(skill, GetType()))
					break;
			}
			if (++tries >= 100)
				return;
		}
	}
	short level = (short)in_Level;
	CSkillTypeInfo* const info = g_skillTypeInfoMgr.SearchSkillTypeInfo(skill);
	if (info != NULL && info->GetMaxLevel() < level)
		level = info->GetMaxLevel();
	CITZMsg msg;
	msg.m_command = SF_Skill;
	msg.m_pad0 = skill;
	msg.m_statusID = level;
	OnMsgFromItemServer(GetAccountID(), &msg);
	m_pcSkill.m_skillCondition = 1;
	m_pcSkill.m_abracadabraSKID = skill;
}

