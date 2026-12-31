// CPC functions that are in ASB7 only, included by PC.cpp. Names ours unless a comment says otherwise.
#include "AsyncDBWork/FamilyHomunADBWorks.h"
#include "AsyncDBWork/SaveCharacterInfoExADBWork.h"
#include "PetEvolution/CPetEvolutionMgr.h"
#include "Rodex/CRodexMgr.h"
#include "HomunLog.h"
#include "NpcHomun.h"
#include "PetDefaultValue.h"
#include "PetLog.h"
#include "StatusLog.h"

extern CPetLog g_petLog;
extern CHomunLog g_homunLog;
extern std::map<int, int> g_mapBabyJob2Normal;

// OFFSET: 0x004880EC
// FUNCTION: fn_03895
void CPC::GetExtendInfo(CHARINFO_EX2& out_Info) const
{
	out_Info.titleID = m_characterInfo.titleID;
	out_Info.BodyItemExtendSize = m_pcitemInventoryMgr.m_BodyItemExtendSize;
}

// 0x480c25: saves the title and the bought inventory places
// OFFSET: 0x00480C25
// FUNCTION: fn_03786
void CPC::SaveExtendInfo()
{
	CSaveCharacterInfoExADBWork* const work = new CSaveCharacterInfoExADBWork(this->GetAccountID(), this->GetCharacterID());
	if (work == NULL)
		return;
	work->m_Info.titleID = m_characterInfo.titleID;
	work->m_Info.BodyItemExtendSize = m_pcitemInventoryMgr.m_BodyItemExtendSize;
	if (!NAsyncDBMgr::GetObj()->RequestWork(work))
		delete work;
}

// OFFSET: 0x004A0446
// FUNCTION: fn_04350
void CPC::GetShortCutKey(int& out_Rotate, unsigned char* out_Keys) const
{
	out_Rotate = m_ShortCutKeyRotate;
	memcpy_s(out_Keys, 0x10a, m_ShortCutKey, 0x10a);
}

// OFFSET: 0x004A0471
// FUNCTION: fn_04351
void CPC::SetShortCutKey(int in_Rotate, const unsigned char* in_Keys)
{
	m_ShortCutKeyRotate = in_Rotate;
	m_isChangeShortCutKey = false;
	memcpy_s(m_ShortCutKey, 0x10a, in_Keys, 0x10a);
}

namespace
{
#pragma pack(push, 1)
struct ZC_CONFIG_ASB7  // 0x2d9; type 0 is the equipment window, 1 the call setting
{
	enum { TYPE_PET_AUTO_FEEDING = 2, TYPE_HOMUN_AUTO_FEEDING = 3 };
	short PacketType;
	int Config;
	int Value;
};

struct ZC_ACK_WEAR_EQUIP_ASB7  // 0x999, 11 bytes
{
	short PacketType;
	unsigned short index;
	int wearLocation;
	unsigned short viewSprite;
	unsigned char result;
};
#pragma pack(pop)
}

// OFFSET: 0x00482360
// FUNCTION: fn_03804
void CPC::SetPetAutoFeeding(bool in_isOn)
{
	if (in_isOn == m_characterInfo.bPetAutoFeeding)
		return;
	if (in_isOn == true)
	{
		CNpcPet* pet = GetMyPetObject();
		if (pet == NULL)
			return;
		const int eggITID = g_petDefaultValue.GetPetEgg(pet->m_characterInfo.job);
		if (eggITID == 0 || !CPetEvolutionMgr::GetObj()->IsAutoFeeding(eggITID))
			return;
	}
	m_characterInfo.bPetAutoFeeding = in_isOn;
	ZC_CONFIG_ASB7 packet = { 0x2d9, ZC_CONFIG_ASB7::TYPE_PET_AUTO_FEEDING, in_isOn };
	Send(sizeof(packet), (char*)&packet);

	PET_PROPERTY property;
	memset(&property, 0, sizeof(property));
	CNpcPet* pet = GetMyPetObject();
	if (pet != NULL)
		pet->ConvertInto_PET_PROPERTY(property);
	CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CPetLogDB"));
	CPetLogDB* petLogDB = (CPetLogDB*)logWork.get();
	if (petLogDB != NULL)
	{
		if (m_characterInfo.bPetAutoFeeding == true)
			petLogDB->SetPetLog(GetCharacterID(), property, GetMapName(), 5);
		else
			petLogDB->SetPetLog(GetCharacterID(), property, GetMapName(), 6);
		CAdvancedDBLogMgr::GetObj()->Request(logWork);
	}
}

#pragma pack(push, 1)
struct PACKET_ZC_MSG_COLOR_FEED  // 0x9cd
{
	short PacketType;
	unsigned short msgID;
	unsigned long color;
};
#pragma pack(pop)

// a hungry pet or homunculus is not fed by itself with a window open or an exchange concluded
// OFFSET: 0x0049C6BD
// FUNCTION: fn_04238
void CPC::AutoFeedPet()
{
	if (!m_characterInfo.bPetAutoFeeding)
		return;
	if (GetOpenWindows(0x8000) > 0)
	{
		const PACKET_ZC_MSG_COLOR_FEED packet = { 0x9cd, 0xba9, 0xff };
		Send(sizeof(packet), (char*)&packet);
		return;
	}
	if (m_exchangeItemInfo.isExchanging == true)
	{
		const PACKET_ZC_MSG_COLOR_FEED packet = { 0x9cd, 0xdde, 0xff };
		Send(sizeof(packet), (char*)&packet);
		return;
	}
	OnFeedPet();
}

// OFFSET: 0x0048BA11
// FUNCTION: fn_03990
void CPC::AutoFeedHomun()
{
	if (!m_characterInfo.bHomunAutoFeeding)
		return;
	if (GetOpenWindows(0x8000) > 0)
	{
		const PACKET_ZC_MSG_COLOR_FEED packet = { 0x9cd, 0xcd0, 0xff };
		Send(sizeof(packet), (char*)&packet);
		return;
	}
	if (m_exchangeItemInfo.isExchanging == true)
	{
		const PACKET_ZC_MSG_COLOR_FEED packet = { 0x9cd, 0xddf, 0xff };
		Send(sizeof(packet), (char*)&packet);
		return;
	}
		CCharacterMgr::GetObj()->SendMsg(this, m_pcBattle.m_myHomunID, CM_MERCE_FEED, 0, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x004814D8
// FUNCTION: fn_03800
void CPC::SetHomunAutoFeeding(bool in_isOn)
{
	if (in_isOn == m_characterInfo.bHomunAutoFeeding)
		return;
	m_characterInfo.bHomunAutoFeeding = in_isOn;
	ZC_CONFIG_ASB7 packet = { 0x2d9, ZC_CONFIG_ASB7::TYPE_HOMUN_AUTO_FEEDING, in_isOn };
	Send(sizeof(packet), (char*)&packet);

	HOMUN_DBINFO info;
	memset(&info, 0, sizeof(info));
	CNpcHomun* homun = m_pcBattle.GetMyHomun();
	if (homun != NULL)
		homun->UpdateHomunDBInfo(&info);
	CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CHomunLogDB"));
	CHomunLogDB* homunLogDB = static_cast<CHomunLogDB*>(logWork.get());
	if (homunLogDB != NULL)
	{
		if (m_characterInfo.bHomunAutoFeeding == true)
			homunLogDB->SetHomunLog(this, info, 4);
		else
			homunLogDB->SetHomunLog(this, info, 5);
		CAdvancedDBLogMgr::GetObj()->Request(logWork);
	}
}

// OFFSET: 0x0049C461
// FUNCTION: fn_04232
void CPC::WearEquip(unsigned short in_index, unsigned long in_location)
{
	if (m_isValid == 0)
	{
		AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 0x900a, 4, timeGetTime());
		return;
	}
	if (GetState() == CHARACTER_STATE_DEAD)
		return;
	ZC_ACK_WEAR_EQUIP_ASB7 packet;
	if (m_fvarb_WearTakeOff_Forbid())
	{
		packet.result = 1;
		packet.wearLocation = 0;
		packet.viewSprite = 0;
		packet.PacketType = HEADER_ZC_ACK_WEAR_EQUIP_V5;
		packet.index = in_index;
		Send(sizeof(packet), (char*)&packet);
		return;
	}
	if (IsItemMovable() == 0)
		return;
	if (m_exchangeItemInfo.AID != 0 || m_isLapineBoxOpen)
	{
		packet.result = 2;
		packet.wearLocation = 0;
		packet.viewSprite = 0;
		packet.PacketType = HEADER_ZC_ACK_WEAR_EQUIP_V5;
		packet.index = in_index;
		Send(sizeof(packet), (char*)&packet);
		return;
	}

	Request request;
	request.par1 = (short)in_index;
	request.par2 = in_location == 0 ? 0x8000 : in_location;
	request.SetID(16);
	OnDispatchClientRequest(&request);

	if (0 < m_pcSkill.m_spellCastingSKID)
	{
		CSkillTypeInfo* skill = g_skillTypeInfoMgr.SearchSkillTypeInfo(m_pcSkill.m_spellCastingSKID);
		if (skill != NULL && (skill->GetFlag() & 0x400) != 0)
			CancelCasting(1);
	}
	CheckWeaponState();
}

// A baby's job becomes the adult one. in_isGift: and the item 3932, unless the player has it.
// OFFSET: 0x00480EF0
// FUNCTION: fn_03790
void CPC::ChangeBabyToAdult(bool in_isGift)
{
	const int job = m_characterInfo.job;
	if (!IsBaby())
		return;
	if (g_mapBabyJob2Normal.find(job) == g_mapBabyJob2Normal.end())
		return;
	m_characterInfo.job = (short)g_mapBabyJob2Normal[job];
#pragma pack(push, 1)
	struct PACKET_ZC_SPRITE_CHANGE2
	{
		short PacketType;
		unsigned long GID;
		unsigned char type;
		__int64 value;
	};
#pragma pack(pop)
	PACKET_ZC_SPRITE_CHANGE2 packet = { 0 };
	packet.PacketType = HEADER_ZC_SPRITE_CHANGE2;
	packet.GID = m_pcClientUpdater.GetAccountID();
	packet.type = 0;
	packet.value = m_characterInfo.job;
	ForceSend(sizeof(packet), (char*)&packet);  // sent while the player loads a map too
	MultiCast((char*)&packet, sizeof(packet));
	if (in_isGift == true)
		m_pcitemInventoryMgr.OnSetBodyItem(0, 3932, 1);
}

// the points that come back when a status goes down by in_Count, to 1 at least
// OFFSET: 0x0048B564
// FUNCTION: fn_03981
std::pair<int, int> CPC::GetStatusLowerRefund(unsigned short in_StatusID, int in_Count) const
{
	unsigned int value = 0;
	int count = in_Count;
	switch (in_StatusID)
	{
	case VAR_STR: value = m_characterInfo.Str; break;
	case VAR_AGI: value = m_characterInfo.Agi; break;
	case VAR_VIT: value = m_characterInfo.Vit; break;
	case VAR_INT: value = m_characterInfo.Int; break;
	case VAR_DEX: value = m_characterInfo.Dex; break;
	case VAR_LUK: value = m_characterInfo.Luk; break;
	}
	int point = 0;
	if (value > 1)
	{
		if ((int)value <= count)
			count = value - 1;
		for (int i = 1; i <= count; ++i)
		{
			--value;
			point += GetStatusUpgradeCostImpl(value);
		}
	}
	return std::pair<int, int>(point, value);
}

void SendPacket_ZC_STATUS_CHANGE(CPC* const in_cpPC, unsigned short in_statusID, unsigned char in_value);

// OFFSET: 0x004A05F4
// FUNCTION: fn_04359
void CPC::LowerStatus(unsigned short in_StatusID, int in_Count)
{
	if (m_isValid == 0)
	{
		AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 35096, 4, timeGetTime());
		return;
	}
	const std::pair<int, int> refund = GetStatusLowerRefund(in_StatusID, in_Count);
	const int point = refund.first;
	const int value = refund.second;
	if (point == 0)
		return;
	int hp = 0;
	int sp = 0;
	GetParameterValue(VAR_HP, hp);
	GetParameterValue(VAR_SP, sp);
	m_pcitemInventoryMgr.m_equipedItem.EndAllItemEffects();
	m_characterInfo.jobpoint += (short)point;
	const int statusID = in_StatusID;
	if (statusID >= VAR_STR && statusID <= VAR_LUK)
	{
		const unsigned long str = m_characterInfo.Str, agi = m_characterInfo.Agi, vit = m_characterInfo.Vit;
		const unsigned long intel = m_characterInfo.Int, dex = m_characterInfo.Dex, luk = m_characterInfo.Luk;
		CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CStatusLogDB"));
		CStatusLogDB* statusLogDB = static_cast<CStatusLogDB*>(logWork.get());
		if (logWork.get() != NULL)
		{
			statusLogDB->SetStatusLog(this, str, agi, vit, intel, dex, luk, m_characterInfo.jobpoint);
			CAdvancedDBLogMgr::GetObj()->Request(logWork);
		}
	}
	switch (statusID)
	{
	case VAR_STR:
	{
		const int oldCost = m_pcClientUpdater.GetStatusUpgradeCost(VAR_STR);
		m_characterInfo.Str = (unsigned char)value;
		m_pcClientUpdater.NotifyParameter(VAR_STR, 0);
		const int cost = m_pcClientUpdater.GetStatusUpgradeCost(VAR_STR);
		if (cost != oldCost)
			SendPacket_ZC_STATUS_CHANGE(this, VAR_STANDARD_STR, (unsigned char)cost);
		m_pcClientUpdater.NotifyParameter(VAR_MAXWEIGHT, GetBodyMaxItemWeight());
		break;
	}
	case VAR_AGI:
	{
		const int oldCost = m_pcClientUpdater.GetStatusUpgradeCost(VAR_AGI);
		m_characterInfo.Agi = (unsigned char)value;
		m_pcClientUpdater.NotifyParameter(VAR_AGI, 0);
		const int cost = m_pcClientUpdater.GetStatusUpgradeCost(VAR_AGI);
		if (cost != oldCost)
			SendPacket_ZC_STATUS_CHANGE(this, VAR_STANDARD_AGI, (unsigned char)cost);
		break;
	}
	case VAR_VIT:
	{
		const int oldCost = m_pcClientUpdater.GetStatusUpgradeCost(VAR_VIT);
		m_characterInfo.Vit = (unsigned char)value;
		m_pcClientUpdater.NotifyParameter(VAR_VIT, 0);
		const int cost = m_pcClientUpdater.GetStatusUpgradeCost(VAR_VIT);
		if (cost != oldCost)
			SendPacket_ZC_STATUS_CHANGE(this, VAR_STANDARD_VIT, (unsigned char)cost);
		break;
	}
	case VAR_INT:
	{
		const int oldCost = m_pcClientUpdater.GetStatusUpgradeCost(VAR_INT);
		m_characterInfo.Int = (unsigned char)value;
		m_pcClientUpdater.NotifyParameter(VAR_INT, 0);
		const int cost = m_pcClientUpdater.GetStatusUpgradeCost(VAR_INT);
		if (cost != oldCost)
			SendPacket_ZC_STATUS_CHANGE(this, VAR_STANDARD_INT, (unsigned char)cost);
		break;
	}
	case VAR_DEX:
	{
		const int oldCost = m_pcClientUpdater.GetStatusUpgradeCost(VAR_DEX);
		m_characterInfo.Dex = (unsigned char)value;
		m_pcClientUpdater.NotifyParameter(VAR_DEX, 0);
		const int cost = m_pcClientUpdater.GetStatusUpgradeCost(VAR_DEX);
		if (cost != oldCost)
			SendPacket_ZC_STATUS_CHANGE(this, VAR_STANDARD_DEX, (unsigned char)cost);
		break;
	}
	case VAR_LUK:
	{
		const int oldCost = m_pcClientUpdater.GetStatusUpgradeCost(VAR_LUK);
		m_characterInfo.Luk = (unsigned char)value;
		m_pcClientUpdater.NotifyParameter(VAR_LUK, 0);
		const int cost = m_pcClientUpdater.GetStatusUpgradeCost(VAR_LUK);
		if (cost != oldCost)
			SendPacket_ZC_STATUS_CHANGE(this, VAR_STANDARD_LUK, (unsigned char)cost);
		break;
	}
	}
	m_pcClientUpdater.NotifyParameter(VAR_POINT, m_characterInfo.jobpoint);
	m_pcClientUpdater.SetParameterPointValue();
	m_pcClientUpdater.NotifyParameter(VAR_VIT, 0);
	switch (in_StatusID)
	{
	case VAR_AGI:
		m_pcClientUpdater.NotifyParameter(VAR_AVOIDSUCCESSVALUE, GetAvoidableSucPerOnClient());
		break;
	case VAR_VIT:
		m_pcClientUpdater.NotifyParameter(VAR_MAXHP, GetMaxHP());
		break;
	case VAR_INT:
		m_pcClientUpdater.NotifyParameter(VAR_MAXSP, GetMaxSP());
		break;
	case VAR_DEX:
		m_pcClientUpdater.NotifyParameter(VAR_HITSUCCESSVALUE, GetAttSucPercentOnClient());
		break;
	case VAR_LUK:
		m_pcClientUpdater.NotifyParameter(VAR_PLUSAVOIDSUCCESSVALUE, GetPlusAvoidableSucPerOnClient());
		break;
	}
	m_pcitemInventoryMgr.m_equipedItem.StartAllItemEffects();
	// what the highest values took away while the effects were off
	int newHP = 0;
	int newSP = 0;
	GetParameterValue(VAR_HP, newHP);
	GetParameterValue(VAR_SP, newSP);
	if (hp > newHP)
		UpdateParameterValue(VAR_HP, hp - newHP);
	if (sp > newSP)
		UpdateParameterValue(VAR_SP, sp - newSP);
}

// 0x49e377, name ours: false when the trades are switched off (RO.inf, "Restraint Trade"); the attempt is logged and counted
// OFFSET: 0x0049E377
// FUNCTION: fn_04275
bool IsTradeAllowed(const char* in_File, int in_Line, CPC* in_cpPC)
{
	if (CGVar::GetObj()->IsRestraintTrade())
	{
		NCriticalErrorLog::GetObj()->WriteFmt(in_File, in_Line, "restraint trade aid(%d) gid(%d)", in_cpPC->GetAccountID(), in_cpPC->GetCharacterID());
		in_cpPC->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 0x4826, 4, timeGetTime());
		return false;
	}
	return true;
}

// OFFSET: 0x00484F74
// FUNCTION: fn_03835
void CPC::LeaveFamily(const bool in_isBaby, const bool in_isGift)
{
	if (in_isBaby == true)
	{
		m_pcSkill.DeleteSkill(SKID_WE_BABY, 0);
		m_pcSkill.DeleteSkill(SKID_WE_CALLPARENT, 0);
		Skill3rd::Delete(GetAccountID(), GetCharacterID(), 408 , 3);
		Skill3rd::Delete(GetAccountID(), GetCharacterID(), 409 , 3);
		m_pcSkill.DeleteSkill(SKID_WE_CHEERUP, 0);
		Skill3rd::Delete(GetAccountID(), GetCharacterID(), 5065 , 3);
		ChangeBabyToAdult(in_isGift);
		m_pcClientUpdater.ReqStatus();
	}
	else
	{
		m_pcSkill.DeleteSkill(SKID_WE_CALLBABY, 0);
		Skill3rd::Delete(GetAccountID(), GetCharacterID(), 410 , 3);
	}
	m_pcSkill.NotifyAllSkillInfo();
}

// OFFSET: 0x00494124
// FUNCTION: fn_04149
void CPC::ReqBabyIndependence(const bool in_isGift)
{
	if (m_familyInfo.familyIndex != 0)
	{
	NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::DeleteFamily);
	if (work.Get() != NULL)
	{
	static_cast<CNewDeleteFamilyADBWork*>(work.Get())->Init(GetAccountID(), GetCharacterID(), m_familyInfo.familyIndex,
		in_isGift);
	CAsyncWorkMgr::GetObj()->Request(work);
	}
	}
}

// The three members leave the family, on this zone or by the inter server, and get a mail that names them.
// OFFSET: 0x004941B8
// FUNCTION: fn_04150
void CPC::OnBabyIndependence(const bool in_isGift)
{
	if (m_familyInfo.familyIndex == 0)
		return;
	const FAMILY_INFO family = m_familyInfo;
	const char* const noName = "MsgStr(3010)";
	char body[0x3e9];
	_snprintf(body, sizeof(body), "<MSG>2959,%s,%s,%s</MSG>",
		!strcmp(family.fatherName, "") ? noName : family.fatherName,
		!strcmp(family.motherName, "") ? noName : family.motherName,
		!strcmp(family.babyName, "") ? noName : family.babyName);

	for (int i = 0; i < 3; ++i)
	{
		unsigned long GID;
		char name[24] = { 0 };
		if (i == 0)
		{
			GID = family.father;
			strcpy_s(name, sizeof(name), family.fatherName);
		}
		else if (i == 1)
		{
			GID = family.mother;
			strcpy_s(name, sizeof(name), family.motherName);
		}
		else
		{
			GID = family.baby;
			strcpy_s(name, sizeof(name), family.babyName);
		}
		if (strcmp(name, "") == 0)
			continue;
		CPC* const pc = GetCharacterID() == GID ? this : CCharacterMgr::GetObj()->FindPCByGID(GID);
		if (pc != NULL)
		{
			pc->LeaveFamily(i == 2, in_isGift);
			SecureZeroMemory(&pc->m_familyInfo, sizeof(pc->m_familyInfo));
		}
		else
		{
#pragma pack(push, 1)
			struct
			{
				short PacketType;
				unsigned long GID;
				int familyIndex;
				char name[24];
			} packet = { 0 };
#pragma pack(pop)

			packet.PacketType = 0x2efa;
			packet.GID = GID;
			packet.familyIndex = family.familyIndex;
			memcpy_s(packet.name, sizeof(packet.name), name, sizeof(name));
			CCharacterMgr::GetObj()->SendToIServer(sizeof(packet), (const char*)&packet);
		}
		RODEX_SYSTEM::CRoDexMgr::GetObj()->SendMail("<MSG>2957</MSG>", "<NR><MSG>2958</MSG>", body, GID, name,
			GetMapID());
	}
}

// OFFSET: 0x004966CB
// FUNCTION: fn_04169
void CPC::OnBabyIndependence(const int in_FamilyIndex)
{
	if (in_FamilyIndex != m_familyInfo.familyIndex)
		return;
	LeaveFamily(m_familyInfo.baby == GetCharacterID(), true);
	SecureZeroMemory(&m_familyInfo, sizeof(m_familyInfo));
}

// OFFSET: 0x004812C1
// FUNCTION: fn_03798
void CPC::ClearMail()
{
	m_pcitemInventoryMgr.ClearWriteMail();
	m_mailWriteState = MAILWRITE_NONE;
}

// OFFSET: 0x004A0405
// FUNCTION: fn_04348
void CPC::SetMailWriteState(const int in_State)
{
	m_mailWriteState = in_State;
}

// OFFSET: 0x0048F344
// FUNCTION: fn_04068
bool CPC::IsMailReceiverOK() const
{
	return m_mailWriteState == MAILWRITE_RECEIVER_OK;
}

// the day's mark for the mail window; the second value is meant as the count of the day's mails, but the target always
// sets 1
// OFFSET: 0x00484A11
// FUNCTION: fn_03822
void CPC::OnMailSent()
{
	SYSTEMTIME now = { 0 };
	GetLocalTime(&now);
	SetEffective(EFST_DAILYSENDMAILCNT, 9999, (now.wYear * 100 + now.wMonth) * 100 + now.wDay, 1, 0, 0);  // EFST_DAILYSENDMAILCNT
	m_pcitemInventoryMgr.OnWriteMailSent();
	m_mailWriteState = MAILWRITE_NONE;
}

// OFFSET: 0x00488BD3
// FUNCTION: fn_03934
const char* CPC::GetMapName() const
{
	if (m_mapRes != NULL)
		return m_mapRes->m_mapName;
	return "unknown.gat";
}

// OFFSET: 0x0049CA1C
// FUNCTION: fn_04249
bool CPC::EndAsyncMonopolyProcess(int in_Type)
{
	if (nullptr == m_AsyncMonopolyProcessPtr)
		return false;
	if (!m_AsyncMonopolyProcessPtr || m_AsyncMonopolyProcessPtr->GetType() != in_Type)
		return false;
	m_AsyncMonopolyProcessPtr.reset();
	return true;
}

// ASB7 0x56db2c: a command from this character to itself, due now
// OFFSET: 0x0056DB2C
// FUNCTION: fn_07615
void CPC::InsertCommandNow(unsigned long in_CommandID, unsigned long in_Par1)
{
	COMMAND_QUEUE command;
	command.commandID = in_CommandID;
	command.executionTime = timeGetTime();
	command.sender = GetAccountID();
	command.par1 = in_Par1;
	InsertCommand(&command);
}

extern int g_SimpleCashShop;  // ZoneProcess.cpp

// ASB7 0x49d5bb: identifies an item with a magnifier of the inventory (packet 0xa35)
// OFFSET: 0x0049D5BB
// FUNCTION: fn_04263
void CPC::UseMagnifier(const short in_index)
{
	enum { MAGNIFIER = 611, NOVICE_MAGNIFIER = 12325 };
	enum { WAIT_PASSWORD = 3, WAIT_MAIL = 4 };  // GetAsyncMonopolyProcessType's, names ours
	if (m_isValid == 0)
	{
		AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 0x4cc1, 4, timeGetTime());
		return;
	}
	if (GetInstantVar((CInstantVar::enumVAR)0x62) > 0 || GetState() == CHARACTER_STATE_DEAD || (GetEffectState() & EFFECTSTATE_BURROW) != 0
		|| m_pcitemInventoryMgr.IsStoreOpen() || IsMCStoreOpen() || GetRoomID() != 0 || IsBadGuy() != 0
		|| m_pcitemInventoryMgr.m_BuyingStore.m_isStoreOpen || GetInstantVar((CInstantVar::enumVAR)4) > 0
		|| GetEffective(EFST_BLOCKING_PLAY, 0) != 0 || m_fvarb_ItemUseBlock() || GetBodyState() == BODYSTATE_IMPRISON
		|| m_exchangeItemInfo.AID != 0 || m_lockCounter > 0 || m_eventNo > 0 || IsMailWriting()
		|| GetAsyncMonopolyProcessType() == WAIT_MAIL || m_isLapineBoxOpen || m_isTraderOpen != 0
		|| GetEffective(EFST_NOACTION_WAIT, 0) != 0 || (g_SimpleCashShop == 1 && m_open_simpleCashShop == true)
		|| GetEffective(EFST_OPEN_NPC_MARKET, 0) != 0 || GetAsyncMonopolyProcessType() == WAIT_PASSWORD || m_isGuildStoreOpen == true
		|| m_isStylingShopOpen == true)
		return;
	if ((GetEffective(EFST_GOSPEL, 0) > 0 && GetEffective(EFST_GOSPEL, 0) <= 10) || GetEffective(EFST_BERSERK, 0) > 0 || GetEffective(EFST_CRYSTAL, 0) != 0 || GetEffective(EFST_DA_EDARKNESS, 0) != 0)
		return;
	if (m_isProgress)
	{
		OnStopedProgress();
		return;
	}
	if (IsExistItem(MAGNIFIER, 1, true) == true)
		ConsumeItemByUseSkill(MAGNIFIER, 1, true);
	else if (IsExistItem(NOVICE_MAGNIFIER, 1, true) == true)
		ConsumeItemByUseSkill(NOVICE_MAGNIFIER, 1, true);
	else
		return;
	m_pcitemInventoryMgr.IdentifyItem(in_index);
}

// The password windows. Earlier builds remember where the player stood; here the player can't move while a window is open,
// and an answer counts only then. Names ours.
namespace
{
enum { PASSWORD_SAVED = 4, PASSWORD_NOT_SAVED = 5, PASSWORD_OK = 6, PASSWORD_WRONG = 7, PASSWORD_PENALTY = 8 };
const int MAX_PASSWORD = 999999999;
}

namespace
{
// 0x49ea93; name ours, as the next
void SendCashPasswordResult(CPC* in_pPC, const short in_Result, const short in_ErrorCount)
{
	PACKET_ZC_RESULT_STORE_PASSWORD packet;  // the cash shop's has the same layout
	packet.PacketType = HEADER_ZC_RESULT_CASH_PASSWORD;
	packet.Result = in_Result;
	packet.ErrorCount = in_ErrorCount;
	in_pPC->Send(sizeof(packet), (char*)&packet);
}

// 0x49eac1
void SendStorePasswordResult(CPC* in_pPC, const short in_Result, const short in_ErrorCount)
{
	PACKET_ZC_RESULT_STORE_PASSWORD packet;
	packet.PacketType = HEADER_ZC_RESULT_STORE_PASSWORD;
	packet.Result = in_Result;
	packet.ErrorCount = in_ErrorCount;
	in_pPC->Send(sizeof(packet), (char*)&packet);
}
}

// OFFSET: 0x004910AE
// FUNCTION: fn_04110
void CPC::OnAckStorePassword(PACKET_CZ_ACK_STORE_PASSWORD& packet)
{
	if (m_storePasswordInfo.Password == 0 || GetInstantVar((CInstantVar::enumVAR)INSTANTVAR_STORE_PASSWORD) <= 0 || m_storePasswordInfo.PanaltyTime != 0)
	{
		AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 0x6bf3, 4, timeGetTime());
		return;
	}
	if (3 == packet.Type)
	{
		if (m_storePasswordInfo.Password == -1)
		{
			AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 0x6bfd, 4, timeGetTime());
			return;
		}
		int password = 0;
		DecryptStorePassword(packet.Password, password);
		if (password == m_storePasswordInfo.Password)
		{
			ClosePasswordWindow(false);
			if (m_storePasswordInfo.ErrorCount != 0)
			{
				m_storePasswordInfo.ErrorCount = 0;
				CStorePasswordDB::GetObj()->UpdateStorePassword(m_characterInfo.accountID, m_storePasswordInfo);
			}
			SendStorePasswordResult(this, PASSWORD_OK, (short)m_storePasswordInfo.ErrorCount);
			AsyncLoadStore(false, m_pcitemInventoryMgr.m_storeItem.GetStoreNumber(), GetStoreName());
			return;
		}
		m_storePasswordInfo.ErrorCount += 1;
		if (m_storePasswordInfo.ErrorCount >= g_storePasswordPanaltyCount)
		{
			m_storePasswordInfo.PanaltyTime = _time32(NULL) + g_storePasswordPanaltyTime;
			m_storePasswordInfo.ErrorCount = 0;
		}
		CStorePasswordDB::GetObj()->UpdateStorePassword(m_characterInfo.accountID, m_storePasswordInfo);
		if (m_storePasswordInfo.PanaltyTime != 0)
		{
			SendStorePasswordResult(this, PASSWORD_PENALTY, (short)m_storePasswordInfo.ErrorCount);
			ClosePasswordWindow(false);
			return;
		}
		SendStorePasswordResult(this, PASSWORD_WRONG, (short)m_storePasswordInfo.ErrorCount);
	}
	else if (2 == packet.Type)
	{
		int password = 0;
		int newPassword = 0;
		DecryptStorePassword(packet.Password, password);
		DecryptStorePassword(packet.NewPassword, newPassword);
		if (newPassword <= 0 || newPassword > MAX_PASSWORD)
		{
			AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 0x6c44, 4, timeGetTime());
			return;
		}
		if (m_storePasswordInfo.Password == -1)
		{
			m_storePasswordInfo.Password = newPassword;
			if (CStorePasswordDB::GetObj()->UpdateStorePassword(m_characterInfo.accountID, m_storePasswordInfo) != 0)
			{
				m_storePasswordInfo.Password = -1;
				SendStorePasswordResult(this, PASSWORD_NOT_SAVED, (short)m_storePasswordInfo.ErrorCount);
				return;
			}
			SendStorePasswordResult(this, PASSWORD_SAVED, (short)m_storePasswordInfo.ErrorCount);
			return;
		}
		if (password == m_storePasswordInfo.Password)
		{
			m_storePasswordInfo.ErrorCount = 0;
			m_storePasswordInfo.Password = newPassword;
			if (CStorePasswordDB::GetObj()->UpdateStorePassword(m_characterInfo.accountID, m_storePasswordInfo) != 0)
			{
				m_storePasswordInfo.Password = password;
				SendStorePasswordResult(this, PASSWORD_NOT_SAVED, (short)m_storePasswordInfo.ErrorCount);
				return;
			}
			SendStorePasswordResult(this, PASSWORD_SAVED, (short)m_storePasswordInfo.ErrorCount);
			return;
		}
		m_storePasswordInfo.ErrorCount += 1;
		if (m_storePasswordInfo.ErrorCount >= g_storePasswordPanaltyCount)
		{
			m_storePasswordInfo.PanaltyTime = _time32(NULL) + g_storePasswordPanaltyTime;
			m_storePasswordInfo.ErrorCount = 0;
		}
		CStorePasswordDB::GetObj()->UpdateStorePassword(m_characterInfo.accountID, m_storePasswordInfo);
		if (m_storePasswordInfo.PanaltyTime != 0)
		{
			SendStorePasswordResult(this, PASSWORD_PENALTY, (short)m_storePasswordInfo.ErrorCount);
			ClosePasswordWindow(false);
			return;
		}
		SendStorePasswordResult(this, PASSWORD_NOT_SAVED, (short)m_storePasswordInfo.ErrorCount);
		return;
	}
	else
	{
		AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 0x6c8c, 4, timeGetTime());
	}
}

// OFFSET: 0x00490CBB
// FUNCTION: fn_04107
void CPC::OnAckCashPassword(PACKET_CZ_ACK_CASH_PASSWORD& packet)
{
	if (m_CashPasswordInfo.Password == 0 || m_CashPasswordInfo.PanaltyTime != 0 || GetInstantVar((CInstantVar::enumVAR)INSTANTVAR_CASHSHOP_PASSWORD) <= 0)
	{
		AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 0x769a, 4, timeGetTime());
		return;
	}
	m_CashPasswordInfo.bIsAuth = false;
	if (3 == packet.Type)
	{
		if (m_CashPasswordInfo.Password == -1)
		{
			AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 0x76a3, 4, timeGetTime());
			return;
		}
		int password = 0;
		DecryptStorePassword(packet.Password, password);
		if (password == m_CashPasswordInfo.Password)
		{
			m_CashPasswordInfo.bIsAuth = true;
			if (m_isTraderOpen != 0)
			{
				m_isTraderOpen = 0;
				GetCashPoint(m_lastNPCAID);
			}
			else
			{
				m_Open_SeSimpleCashShop = true;
				OnSECashShopOpen();
			}
			if (m_CashPasswordInfo.ErrorCount != 0)
			{
				m_CashPasswordInfo.ErrorCount = 0;
				CStorePasswordDB::GetObj()->UpdateCashPassword(m_characterInfo.accountID, m_CashPasswordInfo);
			}
			SendCashPasswordResult(this, PASSWORD_OK, (short)m_CashPasswordInfo.ErrorCount);
			ClosePasswordWindow(true);
			return;
		}
		m_CashPasswordInfo.ErrorCount++;
		if (m_CashPasswordInfo.ErrorCount >= g_cashShopPasswordPanaltyCount)
		{
			m_CashPasswordInfo.PanaltyTime = _time32(NULL) + g_cashShopPasswordPanaltyTime;
			m_CashPasswordInfo.ErrorCount = 0;
		}
		CStorePasswordDB::GetObj()->UpdateCashPassword(m_characterInfo.accountID, m_CashPasswordInfo);
		if (m_CashPasswordInfo.PanaltyTime != 0)
		{
			SendCashPasswordResult(this, PASSWORD_PENALTY, (short)m_CashPasswordInfo.ErrorCount);
			ClosePasswordWindow(true);
		}
		else
			SendCashPasswordResult(this, PASSWORD_WRONG, (short)m_CashPasswordInfo.ErrorCount);
	}
	else if (2 == packet.Type)
	{
		int password = 0;
		int newPassword = 0;
		DecryptStorePassword(packet.Password, password);
		DecryptStorePassword(packet.NewPassword, newPassword);
		if (newPassword <= 0 || newPassword > MAX_PASSWORD)
		{
			AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 0x76ec, 4, timeGetTime());
			return;
		}
		if (m_CashPasswordInfo.Password == -1)
		{
			m_CashPasswordInfo.Password = newPassword;
			if (CStorePasswordDB::GetObj()->UpdateCashPassword(m_characterInfo.accountID, m_CashPasswordInfo) != 0)
			{
				AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 0x76f7, 4, timeGetTime());
				return;
			}
			SendCashPasswordResult(this, PASSWORD_SAVED, (short)m_CashPasswordInfo.ErrorCount);
			return;
		}
		if (password == m_CashPasswordInfo.Password)
		{
			m_CashPasswordInfo.ErrorCount = 0;
			m_CashPasswordInfo.Password = newPassword;
			if (CStorePasswordDB::GetObj()->UpdateCashPassword(m_characterInfo.accountID, m_CashPasswordInfo) != 0)
			{
				AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 0x7706, 4, timeGetTime());
				return;
			}
			SendCashPasswordResult(this, PASSWORD_SAVED, (short)m_CashPasswordInfo.ErrorCount);
			return;
		}
		m_CashPasswordInfo.ErrorCount++;
		if (m_CashPasswordInfo.ErrorCount >= g_cashShopPasswordPanaltyCount)
		{
			m_CashPasswordInfo.PanaltyTime = _time32(NULL) + g_cashShopPasswordPanaltyTime;
			m_CashPasswordInfo.ErrorCount = 0;
		}
		CStorePasswordDB::GetObj()->UpdateCashPassword(m_characterInfo.accountID, m_CashPasswordInfo);
		if (m_CashPasswordInfo.PanaltyTime != 0)
		{
			ClosePasswordWindow(true);
			SendCashPasswordResult(this, PASSWORD_PENALTY, (short)m_CashPasswordInfo.ErrorCount);
			return;
		}
		SendCashPasswordResult(this, PASSWORD_NOT_SAVED, (short)m_CashPasswordInfo.ErrorCount);
		return;
	}
	else
		AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc.cpp", 0x772b, 4, timeGetTime());
}

// OFFSET: 0x0048CA4C
// FUNCTION: fn_04015
bool CPC::IsToldPlayer(unsigned long in_AID) const
{
	return m_toldPlayers.end() != m_toldPlayers.find(in_AID);
}

// OFFSET: 0x0048C2B3
// FUNCTION: fn_03998
void CPC::AddToldPlayer(unsigned long in_AID)
{
	m_toldPlayers.insert(in_AID);
}

// OFFSET: 0x0049CA54
// FUNCTION: fn_04250
void CPC::RemoveToldPlayer(unsigned long in_AID)
{
	m_toldPlayers.erase(in_AID);
}
