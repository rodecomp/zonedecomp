// PCElemental.obj: CPCElemental, the player's elemental.
// Create_Before works out the elemental's summary from the summoner and asks the DB to create it; Create_After calls
// the NPC when the DB answers. Load calls it again at log-on, GetSaveData reads it back for the save, Delete asks the
// DB to delete it and Release dismisses it when the player leaves.
#include <map>
#include "PC.h"
#include "PCElemental.h"
#include "NPCElemental.h"
#include "CharacterMgr.h"
#include "MapRes.h"
#include "MonParameterMgr.h"
#include "PCSkill.h"
#include "SkillID.h"
#include "SkillTypeInfoMgr.h"
#include "CInstantVar.h"
#include "ZoneEnums.h"
#include "Skills/SK_SO_EL_SYMPATHY.h"
#include "AsyncDBWork/NAsyncDBMgr.h"
#include "AsyncDBWork/ElementalCreateADBWork.h"
#include "AsyncDBWork/ElementalDeleteADBWork.h"
#include "AsyncDBWork/LogonPermitADBWork.h"
#include "AsyncDBWork/SaveAllADBWork.h"
#include "NCriticalErrorLog.h"


namespace
{

// the elemental's summary: its HP, SP and battle values from the summoner's, by kind and scale
ElementalStuff::ESummaryData CreateElemenatlSummaryData(CPC* in_cpPlayer, const ElementalStuff::enumKind in_Kind,
	const ElementalStuff::enumScale in_Scale)
{
	ElementalStuff::ESummaryData data;

	const int maxHP = in_cpPlayer->GetMaxHP();
	const int maxSP = in_cpPlayer->GetMaxSP();
	const int intValue = in_cpPlayer->GetIntValue();
	const int dexValue = in_cpPlayer->GetDexValue();
	const int avoidable = in_cpPlayer->GetAvoidableSucPerOnClient();
	const int attSuc = in_cpPlayer->GetAttSucPercentOnClient();

	int jobLevel = 1;
	int cLevel = 1;
	in_cpPlayer->GetParameterValue(VAR_JOBLEVEL, jobLevel);
	in_cpPlayer->GetParameterValue(VAR_CLEVEL, cLevel);

	int statusDefPower = 0;
	int itemDefPower = 0;
	statusDefPower = (int)in_cpPlayer->GetParameterValue64(VAR_STATUSDEFPOWER);
	itemDefPower = (int)in_cpPlayer->GetParameterValue64(VAR_ITEMDEFPOWER);

	int magicStatusDefPower = 0;
	int magicItemDefPower = 0;
	magicStatusDefPower = (int)in_cpPlayer->GetParameterValue64(VAR_MAGICSTATUSDEFPOWER);
	magicItemDefPower = (int)in_cpPlayer->GetParameterValue64(VAR_MAGICITEMDEFPOWER);

	data.m_hp = data.m_maxhp = (int)(maxHP / 3 + (intValue + jobLevel * 2) * 10 * ((in_Scale + 2) / 3.0));
	data.m_sp = data.m_maxsp = maxSP / 4;
	data.m_atk = maxSP / (18 / in_Scale);
	data.m_matk = (dexValue / 4 + intValue / 2) * in_Scale;
	data.m_attackMT = (400 > 750 - 45 / ((in_Scale < 1) ? 1 : in_Scale) - cLevel - dexValue)
		? 400 : 750 - 45 / ((in_Scale < 1) ? 1 : in_Scale) - cLevel - dexValue;
	data.m_def = cLevel / (5 - in_Scale) + itemDefPower + statusDefPower;
	data.m_mdef = intValue / (5 - in_Scale) + magicItemDefPower + magicStatusDefPower;
	data.m_flee = cLevel / (5 - in_Scale) + avoidable;
	data.m_hit = jobLevel + attSuc;

	switch (in_Kind)
	{
	case ElementalStuff::KIND_AGNI:
		data.m_atk += in_Scale * 20;
		data.m_hit += in_Scale * 10;
		break;
	case ElementalStuff::KIND_AQUA:
		data.m_mdef += in_Scale * 10;
		data.m_matk += in_Scale * 20;
		break;
	case ElementalStuff::KIND_VENTUS:
		data.m_flee += in_Scale * 20;
		data.m_matk += in_Scale * 10;
		break;
	case ElementalStuff::KIND_TERA:
		data.m_def += in_Scale * 25;
		data.m_atk += in_Scale * 5;
		break;
	}

	// SO_EL_SYMPATHY raises the elemental's HP, SP, ATK and MATK
	static SK_SO_EL_SYMPATHY* cpSK_SO_EL_SYMPATHY = (SK_SO_EL_SYMPATHY*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SO_EL_SYMPATHY);
	PC_SKILL_INFO* info = in_cpPlayer->m_pcSkill.GetSkill(SKID_SO_EL_SYMPATHY, 0);
	if (info != NULL)
	{
		data.m_hp = data.m_maxhp
			= (int)(data.m_maxhp + data.m_maxhp * cpSK_SO_EL_SYMPATHY->GetIncMaxHPPercent(info->level) / 100.0);
		data.m_sp = data.m_maxsp
			= (int)(data.m_maxsp + data.m_maxsp * cpSK_SO_EL_SYMPATHY->GetIncMaxSPPercent(info->level) / 100.0);
		data.m_atk += cpSK_SO_EL_SYMPATHY->GetIncATKMATKAmount(info->level);
		data.m_matk += cpSK_SO_EL_SYMPATHY->GetIncATKMATKAmount(info->level);
	}

	return data;
}

// the elementals' monster (sprite) IDs by kind and scale
// OFFSET: 0x0058B35B
// FUNCTION: fn_08354
std::map<int, std::map<int, int> > GetElementalSpriteTbl()
{
	std::map<int, std::map<int, int> > Tbl;
	Tbl[ElementalStuff::KIND_AGNI][ElementalStuff::SCALE_SMALL] = 2114;
	Tbl[ElementalStuff::KIND_AGNI][ElementalStuff::SCALE_MEDIUM] = 2115;
	Tbl[ElementalStuff::KIND_AGNI][ElementalStuff::SCALE_BIG] = 2116;
	Tbl[ElementalStuff::KIND_AQUA][ElementalStuff::SCALE_SMALL] = 2117;
	Tbl[ElementalStuff::KIND_AQUA][ElementalStuff::SCALE_MEDIUM] = 2118;
	Tbl[ElementalStuff::KIND_AQUA][ElementalStuff::SCALE_BIG] = 2119;
	Tbl[ElementalStuff::KIND_VENTUS][ElementalStuff::SCALE_SMALL] = 2120;
	Tbl[ElementalStuff::KIND_VENTUS][ElementalStuff::SCALE_MEDIUM] = 2121;
	Tbl[ElementalStuff::KIND_VENTUS][ElementalStuff::SCALE_BIG] = 2122;
	Tbl[ElementalStuff::KIND_TERA][ElementalStuff::SCALE_SMALL] = 2123;
	Tbl[ElementalStuff::KIND_TERA][ElementalStuff::SCALE_MEDIUM] = 2124;
	Tbl[ElementalStuff::KIND_TERA][ElementalStuff::SCALE_BIG] = 2125;
	return Tbl;
}

// OFFSET: 0x0058B2BB
// FUNCTION: fn_08353
int GetElementalSpriteID(const ElementalStuff::enumKind in_Kind, const ElementalStuff::enumScale in_Scale)
{
	static std::map<int, std::map<int, int> > Tbl = GetElementalSpriteTbl();
	return Tbl[in_Kind][in_Scale];
}

// sets the elemental's state when the scope ends (STATE_NONEXISTENT unless the creation got through)
class ELStateObject
{
private:
	CPCElemental::enumState m_State;
	CPCElemental* m_cpPCElemental;

public:
	void operator()(const CPCElemental::enumState in_State) { m_State = in_State; }

	ELStateObject(CPCElemental* in_cpPCElemental, const CPCElemental::enumState in_State)
		: m_State(in_State), m_cpPCElemental(in_cpPCElemental)
	{
	}
	~ELStateObject() { m_cpPCElemental->SetState(m_State); }
};

// ends the player's EFST_NOACTION_WAIT that Create_Before set, if it is still this work's
class ELNoactionObject
{
private:
	CPC* m_cpPlayer;
	const int m_Identity;

public:
	ELNoactionObject(CPC* in_cpPlayer, const int in_Identity) : m_cpPlayer(in_cpPlayer), m_Identity(in_Identity) {}
	~ELNoactionObject()
	{
		const int identity = m_cpPlayer->GetEffective(EFST_NOACTION_WAIT, 0);
		if (identity == 0)
		{
			m_cpPlayer->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcelemental.cpp", 288, 4, timeGetTime());
			return;
		}

		if (identity == m_Identity)
			m_cpPlayer->ResetEffective(EFST_NOACTION_WAIT, identity);
	}
};

}  // namespace

// FOLDED: fn_08345
CPCElemental::CPCElemental() : m_State(STATE_NONEXISTENT)
{
}

// FOLDED: fn_00591
CPCElemental::~CPCElemental()
{
}

// OFFSET: 0x0058B64D
// FUNCTION: fn_08356
void CPCElemental::Init()
{
	m_State = STATE_NONEXISTENT;
	m_AID = 0;
}

// OFFSET: 0x0058B087
// FUNCTION: fn_08350
bool CPCElemental::Create_Before(CPC* in_cpPlayer, const ElementalStuff::enumKind in_Kind,
	const ElementalStuff::enumScale in_Scale, const int in_LifeTM, const int in_ReduceSPAmount)
{
	in_cpPlayer->ResetEffective(EFST_EL_COST, 0);

	if (m_State != STATE_NONEXISTENT)
		return false;

	CElementalCreateADBWork* work = new(std::nothrow) CElementalCreateADBWork(in_cpPlayer->GetAccountID(),
		in_cpPlayer->GetCharacterID(), in_Kind, in_Scale, CreateElemenatlSummaryData(in_cpPlayer, in_Kind, in_Scale),
		in_LifeTM, in_ReduceSPAmount);
	if (work == NULL)
		return false;

	if (!NAsyncDBMgr::GetObj()->RequestWork(work))
	{
		delete work;
		return false;
	}

	m_State = STATE_CREATE;
	in_cpPlayer->SetEffective(EFST_NOACTION_WAIT, 40000, work->GetIdentity(), work->GetType(), timeGetTime(), 0);
	return true;
}

// OFFSET: 0x0058AE69
// FUNCTION: fn_08349
void CPCElemental::Create_After(CPC* in_cpPlayer, const CElementalCreateADBWork* in_cpWork)
{
	ELStateObject stateObj(this, STATE_NONEXISTENT);
	ELNoactionObject noactionObj(in_cpPlayer, in_cpWork->GetIdentity());

	CMapRes* mapRes = in_cpPlayer->GetMapRes();
	if (mapRes == NULL)
		return;

	if (in_cpWork->GetResult() != CElementalCreateADBWork::RESULT_SUCCESS)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcelemental.cpp", 402, "Create Elemental Error(%d)", in_cpWork->GetResult());
		return;
	}

	if (m_State != STATE_CREATE)
		return;

	int xPos = 0;
	int yPos = 0;
	in_cpPlayer->GetParameterValue(VAR_CURXPOS, xPos);
	in_cpPlayer->GetParameterValue(VAR_CURYPOS, yPos);
	mapRes->GetRandomPosByRange(xPos, yPos, 2, 2, in_cpPlayer->GetAccountID());

	CNpcElemental* elemental = (CNpcElemental*)in_cpPlayer->CallMonster(
		GetElementalSpriteID(in_cpWork->GetKind(), in_cpWork->GetScale()), xPos, yPos, mapRes->m_mapName,
		g_monParameter.GetMonsterName(GetElementalSpriteID(in_cpWork->GetKind(), in_cpWork->GetScale())),
		in_cpPlayer->GetAccountID(), in_cpPlayer->GetCharacterID(), ELEMENTAL_TYPE_WAIT);
	if (elemental == NULL)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcelemental.cpp", 439, "CallMonster()");
		return;
	}

	elemental->SetSummaryData(in_cpWork->GetKind(), in_cpWork->GetScale(), in_cpWork->GetSummaryData());
	m_AID = elemental->GetAccountID();
	elemental->PacketSend_ZC_EL_INIT();
	elemental->SetEffective(EFST_EL_WAIT, 9999, 1, 0, 0, 0);
	stateObj(STATE_ACTIVE);
	elemental->SetInstantVar(CInstantVar::NPC_SPECIAL_ASPD, elemental->m_characterInfo.attackMT);
	in_cpPlayer->SetEffective(EFST_EL_COST, in_cpWork->GetLifeTM(), 1, in_cpWork->GetReduceSPAmount(), 0, 0);
}

// OFFSET: 0x0058B19B
// FUNCTION: fn_08351
void CPCElemental::Delete(CPC* in_cpPlayer)
{
	if (m_State != STATE_ACTIVE)
		return;

	CCharacter* character = CCharacterMgr::GetObj()->FindCharacter(m_AID, NPC_TYPE);
	if (character == NULL || character->GetType() != NPC_ELEMENTAL_TYPE)
		return;

	CElementalDeleteADBWork* work
		= new(std::nothrow) CElementalDeleteADBWork(in_cpPlayer->GetAccountID(), in_cpPlayer->GetCharacterID());
	if (work == NULL)
		return;

	if (!NAsyncDBMgr::GetObj()->RequestWork(work))
	{
		delete work;
		return;
	}

	in_cpPlayer->SetEffective(EFST_NOACTION_WAIT, 40000, work->GetIdentity(), work->GetType(), timeGetTime(), 0);

	CNpcElemental* elemental = (CNpcElemental*)character;
	elemental->ResetAllEffective(0);
	elemental->SetInstantVar(CInstantVar::NPC_SPECIAL_ASPD, 0);
	CCharacterMgr::GetObj()->SendMsg(elemental, elemental, CM_DISAPPEAR, 0, 0, 0, MSGpar::CVar());

	m_State = STATE_NONEXISTENT;
	m_AID = 0;
}

// OFFSET: 0x0058B655
// FUNCTION: fn_08357
void CPCElemental::Load(CPC* in_cpPlayer, const CLogonPermitADBWorkStuff::CElementalData& in_Data)
{
	if (in_Data.m_Kind == 0 || in_Data.m_Scale == 0)
		return;

	CMapRes* mapRes = in_cpPlayer->GetMapRes();
	if (mapRes == NULL)
		return;

	if (m_State != STATE_NONEXISTENT)
		return;

	int xPos = 0;
	int yPos = 0;
	in_cpPlayer->GetParameterValue(VAR_CURXPOS, xPos);
	in_cpPlayer->GetParameterValue(VAR_CURYPOS, yPos);
	mapRes->GetRandomPosByRange(xPos, yPos, 2, 2, in_cpPlayer->GetAccountID());

	CNpcElemental* elemental = (CNpcElemental*)in_cpPlayer->CallMonster(GetElementalSpriteID((ElementalStuff::enumKind)in_Data.m_Kind, (ElementalStuff::enumScale)in_Data.m_Scale), xPos, yPos,
		mapRes->m_mapName, g_monParameter.GetMonsterName(GetElementalSpriteID((ElementalStuff::enumKind)in_Data.m_Kind, (ElementalStuff::enumScale)in_Data.m_Scale)),
		in_cpPlayer->GetAccountID(), in_cpPlayer->GetCharacterID(), ELEMENTAL_TYPE_WAIT);
	if (elemental == NULL)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcelemental.cpp", 506, "CallMonster()");
		return;
	}

	elemental->SetSummaryData((ElementalStuff::enumKind)in_Data.m_Kind, (ElementalStuff::enumScale)in_Data.m_Scale, in_Data.m_SummaryData);
	elemental->SetEfstData(in_Data.m_EfstList);
	m_AID = elemental->GetAccountID();
	elemental->PacketSend_ZC_EL_INIT();
	m_State = STATE_ACTIVE;
	elemental->SetInstantVar(CInstantVar::NPC_SPECIAL_ASPD, elemental->m_characterInfo.attackMT);

	if (in_cpPlayer->GetEffective(EFST_EL_COST, 0) == 0)
		in_cpPlayer->SetEffective(EFST_EL_COST, 100, 1, 1, 0, 0);
}

// OFFSET: 0x0058B5FF
// FUNCTION: fn_08355
void CPCElemental::GetSaveData(CPC* in_cpPlayer, CSaveAllADBWorkStuff::CElementalData& out_Data)
{
	if (m_State != STATE_ACTIVE)
		return;

	CCharacter* character = CCharacterMgr::GetObj()->FindCharacter(m_AID, NPC_TYPE);
	if (character == NULL || character->GetType() != NPC_ELEMENTAL_TYPE)
		return;

	CNpcElemental* elemental = (CNpcElemental*)character;
	elemental->GetSummaryData(out_Data.m_SummaryData);
	elemental->GetEffectData(out_Data.m_EfstList);
	out_Data.m_bExist = true;
}

// OFFSET: 0x0058B7B8
// FUNCTION: fn_08358
void CPCElemental::Release()
{
	if (m_State == STATE_NONEXISTENT)
		return;

	CCharacterMgr::GetObj()->SendMsg(NULL, m_AID, CM_DISAPPEAR, 0, 0, 0, MSGpar::CVar());
	m_State = STATE_NONEXISTENT;
	m_AID = 0;
}

// OFFSET: 0x0058B2AA
// FUNCTION: fn_08352
unsigned long CPCElemental::GetAID() const
{
	if (m_State == STATE_NONEXISTENT)
		return 0;
	if (m_State == STATE_CREATE)
		return 0;

	return m_AID;
}
