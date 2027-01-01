// CPCSkill (PCSkill.cpp and its PCSkill*.cpp parts, base build PDB, 500 bytes): a player's skills, warp memory,
// playing skills, spirits, Millennium Shields and the Force of Vanguard. Layout and member access from the PDB.
#pragma once
#include "AegisBuilds.h"  // ITEMID
#include "WARP_POSITION.h"
#include "PC_SKILL_INFO.h"
#include "PosInfo.h"
#include "AsyncDBWork/SaveAllADBWork.h"
#include "AsyncDBWork/LogonPermitADBWork.h"
#include "AsyncDBWork/Skill3rdUpdateADBWork.h"
#include <deque>
#include <list>
#include <map>
#include <vector>
class CCharacter;
class CITP;
class CZGuildInfo;

// A player's spirits (CPCSkill: spheres and the Kagerou/Oboro charms), named in the PDB (SPIRTIS_ as spelled there)
enum
{
	SPIRITS_TYPE_NONE = 0,
	SPIRITS_TYPE_CHARM_WATER = 1,
	SPIRITS_TYPE_CHARM_LAND = 2,
	SPIRITS_TYPE_CHARM_FIRE = 3,
	SPIRITS_TYPE_CHARM_WIND = 4,
	SPIRTIS_TYPE_SPHERE = 5,
};

class CPC;
struct WARPPORTAL_INFO;
struct SKILLINFO;
struct MAKABLEITEM_INFO;

// a monster a skill created for the player (the Mechanic's Silver Sniper and Magic Decoy count them; base build PDB, 12 bytes)
struct MONSTER_CREATED_BYSKILL
{
	unsigned short SKID;  // +0x0
	int monsterJob;  // +0x4
	short count;  // +0x8
};

// a skill lent for a while (base build PDB, 8 bytes)
struct DYNAMIC_SKILLINFO
{
	unsigned short SKID;  // +0x0
	int orgDispLevel;  // +0x4
};

// a dancer or bard's playing skill and its offset from the player (base build PDB, 16 bytes)
struct PLAY_SKILLINFO
{
	unsigned long skAID;  // +0x0
	PosInfo deltaPos;  // +0x4
};

// a guild master's parameter bonus (base build PDB, 8 bytes)
struct PARAMETER
{
	int varType;
	int amount;
};

// ZC_SKILL_SELECT_REQUEST (0x442): the skills a player may pick from (Auto Shadow Spell); 8 bytes then a short per skill
#pragma pack(push, 1)
struct PACKET_ZC_SKILL_SELECT_REQUEST
{
	enum enumWHY { WHY_LOWERVER_COMPATIBILITY = 0, WHY_SC_AUTOSHADOWSPELL = 1 };
	short PacketType;
	short PacketLength;
	enumWHY why;
	unsigned short SKIDList[];
};
#pragma pack(pop)

namespace Skill3rd
{
int GetAttr(int in_SKID);
void Delete(int in_AID, int in_GID, int in_SKID, int in_What);  // PC.cpp, 0x484da9: CSkill3rdDeleteADBWork::enumWhat
void Update(CPC* in_cpPlayer, CSkill3rdUpdateADBWork::enumAferAction in_AfterAction, int in_SKID, PC_SKILL_INFO* in_pInfo);
}

class CPCSkill
{
public:
	unsigned short GetSpellCastingSKID() const { return m_spellCastingSKID; }
	friend class CPC;
	enum
	{
		SPIRITS_CHARM_KEEPTIME = 300000,
		SPIRITS_SPHERE_KEEPTIME = 600000,
	};
	friend class CPCFriendClass;  // Lux Anima passes the shield on
	bool IsMillenniumShield() const { return !m_millenniumShieldList.empty(); }

	struct MILLENNIUMSHIELD
	{
		int hp;
		unsigned long time;
	};
	CPCSkill();
	virtual ~CPCSkill();
	void Init(bool in_bFirst);
	void Reset(bool in_bFirst);
	int AddSkill(unsigned short in_SKID, PC_SKILL_INFO* in_pInfo, SKILLINFO* in_pSkillInfo, bool in_bNotify);
	void AddSkillFromItemServer(unsigned short in_SKID, int in_Level, unsigned long in_Flag, int in_Count);
	void DeleteSkillFromItemServer(unsigned short in_SKID, int in_Level);
	bool PreAddSkillFromItemServer(unsigned short in_SKID, int in_Level, unsigned long in_Flag, int in_Index, int in_Count);
	void AddSkillFromNPCEvent(unsigned short in_SKID, int in_Level, int in_bNotify);
	void DeleteSkill(unsigned short in_SKID, int in_bNotify);
	PC_SKILL_INFO* GetSkill(unsigned short in_SKID, int in_bTotal);
	int SendSkillSelectList(const std::vector<int>& in_List, PACKET_ZC_SKILL_SELECT_REQUEST::enumWHY in_Why);
	bool LoadSkill3rd(std::vector<CLogonPermitADBWork::CSkill3rdData::tagSkill>& in_List);
	void NotifyCoolTimeList();  // 0x70b5fc: packet 0x985
	bool LoadSkill3rd(CLogonPermitADBWork::CSkill3rdData& in_Data);  // 0x709ebf
	void GetSkill3rdDBFormat(CSaveAllADBWork::CSkill3rdData& out_Data);  // 0x7090ff
	bool LoadSkill3rd_Parse(std::vector<CLogonPermitADBWork::CSkill3rdData::tagSkill>& in_List);
	bool LoadSkill3rd_Correction();
	void UpgradSkill3rdLevel(int in_SKID);
	void UpgradSkill3rdLevelAfter(int in_SKID);
	void NotifyPostDelaySkillList();
	void ApplyPassiveSkill(unsigned short in_SKID, unsigned short in_Level);
	void NotifySkillInfo(unsigned short in_SKID, bool in_bAdd, int in_Level);
	void NotifyAllSkillInfo();
	void NotifySkillInfoDelete(int in_SKID) const;
	void NotifySkillInfo_FakeType(unsigned short in_SKID, int in_Type);
	void CheckAllEnableSkill();
	int IsConditionalSkill(unsigned short in_SKID);
	int IsEnableSkill(unsigned short in_SKID, short in_Level);
	int AM_IsMakableItemBySkill(int in_ITID);
	int AM_IsMakableItemByItem(int in_ITID);
	int AM_ManufactureItem(int in_ITID, unsigned long type, int in_Count, MAKABLEITEM_INFO* in_pInfo);
	void SetMyOwner(CPC* in_pc);
	short GetSkillLevel(unsigned short in_SKID, int in_bTotal);
	int GetSkillType(unsigned short in_SKID);
	short GetSkillRange(unsigned short in_SKID, short in_Level);
	void UpdateAvailableInfo(unsigned short in_SKID, bool in_bAvailable);
	int GetWarpInfoXpos(char in_Index);
	void LoadWarpInfo();
	void LoadStarPlaceInfo();
	void UpdateStarPlace(char* in_mapName, short in_Index);
	int GetWarpInfo(WARPPORTAL_INFO* out_pInfo);
	short GetWarpXPos();
	short GetWarpYPos();
	void SetWarpXPos(short in_xPos);
	void SetWarpYPos(short in_yPos);
	int SearchWarpList(char* in_mapName, short& out_x, short& out_y, int in_Index);
	void SetWarpExpireTime(unsigned long in_time);
	void SetWarpSize(int in_Size);
	unsigned long GetWarpExpireTime();
	int GetWarpSize();
	void PushWarpPosition(short in_x, short in_y, char* in_mapName);
	int GetPlusItemWeight();
	void SetPlusItemWeight(int in_Weight);
	int GetDiscountPercent();
	int GetOverChargePercent();
	void UpdateSkillType(unsigned short in_SKID, int in_Type, unsigned long in_Level);
	int GetTotalFirstJobSkillLevel();
	int GetTotalSecondJobSkillLevel();
	int GetTotalThirdJobSkillLevel();
	int GetTotalNextJobSkillLevel();  // 0x429e8d, name ours: 0
	void ResetFirstJobSkillLevel();
	void ResetSecondJobSkillLevel();
	void ResetThirdJobSkillLevel();
	int IsSecondSkill(unsigned short in_SKID);
	int IsFirstSkill(unsigned short in_SKID);
	static bool IsSecondSkill(const int in_SKID, const int in_Job);
	static bool IsFirstSkill(const int in_SKID, const int in_Job);
	static int IsFourthSkill(unsigned short in_SKID);  // 0x7099de, name ours
	static int IsThirdSkill(unsigned short in_SKID);
	void SetFireWallCount(int in_Index, int in_Count);
	int GetFireWallIndex();
	int GetPassiveSkillPlusAttackPower(CITP* in_cpWeapon, CCharacter* in_cpTarget, int in_SKID);
	int GetPassiveSkillPlusMeleeAttackPowerbyPercent(CITP* in_cpWeapon, CCharacter* in_cpTarget, int in_SKID);
	int GetPassiveSkillPlusAttackPowerbyPercent(CITP* in_cpWeapon, CCharacter* in_cpTarget, int in_SKID);
	int IsMakableItemBySkill(ITEMID in_ITID);
	int IsMakableItemByItem(ITEMID in_ITID);
	int ManufactureItem(ITEMID in_ITID, unsigned long in_Count, MAKABLEITEM_INFO* in_pInfo);
	char* GetTalkBoxcontents();
	void SetContents(unsigned short in_SKID, char* in_Contents);
	char* GetContents(unsigned short in_SKID);
	void AddPlayingSkill(unsigned long in_AID, int in_dx, int in_dy);
	void DeletePlayingSkill(unsigned long in_AID);
	unsigned long GetPartnerAID() { return m_partnerAID; }
	void DestroyPlayingSkill();
	void SetPosPlayingSkill(int in_x, int in_y);
	void DisappearPlayingSkill();
	// PCSkill2_2(1).cpp: the spirits
	short GetNumOfSpirits() { return static_cast<short>(m_spiritsTime.size()); }
	void ResetSpirits();
	short GetNumOfCharms() { return static_cast<short>(m_charmsTime.size()); }
	// INLINED
	int GetNumOfCharms(const int type) { return m_spiritsType == type ? (int)m_charmsTime.size() : 0; }
	void ResetCharms();  // 0x70be5e
	void UpdateCharmsInfo();  // 0x70cfa9
	int GetSpiritsType() { return m_spiritsType; }
	bool IsSpiritsCharm() const;
private:
	static bool IsSpiritsCharm(const int in_SpiritsType)
	{
		return in_SpiritsType >= SPIRITS_TYPE_CHARM_WATER && in_SpiritsType <= SPIRITS_TYPE_CHARM_WIND;
	}
public:
	void AddSpirits(const int in_Num, const int in_SpiritsType);
private:
	void AddSpirits_charm(const int in_Num, const int in_SpiritsType);
	void AddSpirits_Sphere(const int in_Num);
	void SetSpirits_Charm_SideEffect();
	void ReSetSpirits_Charm_SideEffect();
public:
	void MinusSpirits(short in_Num);
	void UpdateSpiritsInfo();
	void SetLimitedSkill(unsigned long in_SKID, int in_Num);
	int GetLimitedSkillNum(unsigned long in_SKID);
	void SetPostdelaySkill(unsigned long in_SKID, unsigned long in_Delay);
	int IsEndPostdelaySkill(unsigned long in_SKID);
	void SetMasterSkill(CZGuildInfo* in_pGuild);
	void ApplyGDPassiveSkill(CPC* in_cpMaster);
	int GetLimitNumByCannibalize(int in_Level);
	void UpdatePlusItemWeightBySkill();
	MONSTER_CREATED_BYSKILL* GetMonsterCreatedBySkill(unsigned short in_SKID);
	int UpdateMonsterCreatedBySkill(unsigned short in_SKID, int in_MonsterJob, int in_Count);
private:
	void UpdateWarpList(char* in_mapName, short in_x, short in_y);
	void ApplyPassiveSkillByReset(unsigned short in_SKID);
	void AddMillenniumShield(int in_Num, int in_Time = 180000);  // ASB6 0x4d56d9
	void UpdateMillenniumShield();
	void NotifyMillenniumShieldCount(bool in_bAdd);
	void ResetForceOfVanguard();
	void AddForceOfVanguard(unsigned short in_SKID);
	void UpdateForceOfVanguard();
	void NotifyForceOfVanguardCount();
public:
	void ResetGDMasterParamList();  // 0x70bf42, name ours
	void ResetMillenniumShield();
	bool DamageToMillenniumShield(int in_Damage);
	// PCSkill2_2(2).cpp
	void AddSkillImitation3rd(unsigned short in_SKID, int in_Level, unsigned short in_ImitationSKID);
	void ResetSkillFakeTypeList();
	void SetWarpInfo(const WARPPORTAL_INFO& in_Info);
	void SetStarPlaceInfo(const WARPPORTAL_INFO& in_Info);
	// data members (PDB offsets); public as other units read them
	int m_plusItemWeight;  // +0x8
	int m_plusItemWeightBySkill;  // +0xc
	short m_warpXPos;  // +0x10
	short m_warpYPos;  // +0x12
	unsigned long m_warpExpireTime;  // +0x14
	int m_warpSize;  // +0x18
	char m_talkBoxContents[80];  // +0x1c
	char m_graffitiContents[80];  // +0x6c
	CPC* m_pc;  // +0xbc
	int m_sanctuaryCnt;  // +0xc0
	int m_stormGustCnt;  // +0xc4
	int m_fireWallCount[3];  // +0xc8
	MONSTER_CREATED_BYSKILL m_monsterCreatedBySkill[3];  // +0xd4
	int m_playSkillCount;  // +0xf8
	int m_warpCount;  // +0xfc
	unsigned short m_encoreSKID;  // +0x100
	unsigned short m_encoreSkLevel;  // +0x102
	unsigned long m_partnerAID;  // +0x104
	unsigned long m_playStartedTime;  // +0x108
	unsigned long m_graffitiAID;  // +0x10c
	unsigned long m_weaponMasterAID;  // +0x110
	int m_isEncoreSkill;  // +0x114
	std::map<unsigned short, PC_SKILL_INFO> m_skill;  // +0x118
	std::map<unsigned short, PC_SKILL_INFO> m_disposableSkill;  // +0x128
	std::vector<DYNAMIC_SKILLINFO> m_dynamicSkill;  // +0x138
	std::deque<WARP_POSITION> m_warpInfo;  // +0x148
	std::vector<PLAY_SKILLINFO> m_playSkillList;  // +0x160
	unsigned long m_playSkillGroupAID;  // +0x150: the object that owns the playing skills' cells (Moonlit Water Mill), name ours
	std::map<unsigned short, PARAMETER> m_GDMasterParamList;  // +0x170
	unsigned short m_spellCastingSKID;  // +0x180
	short m_spellCastingSKLevel;  // +0x182
	std::list<unsigned long> m_specialZoneList;  // +0x184
	int m_isSkillLoaded;  // +0x190
	int m_spiritsType;  // +0x194
	std::list<unsigned long> m_charmsTime;  // +0x170
	std::list<unsigned long> m_spiritsTime;  // +0x198
	int m_skillCondition;  // +0x1a4
	unsigned long m_abracadabraSKID;  // +0x1a8
	int m_bCallPartner;  // +0x1ac
	std::map<unsigned long, int> m_limitedSkill;  // +0x1b0
	std::list<MILLENNIUMSHIELD> m_millenniumShieldList;  // +0x1c0
	std::list<unsigned long> m_forceOfVanguard;  // +0x1cc
	std::vector<unsigned short> m_SkillFakeTypeList;  // +0x1e4
public:
	// the skills' cool times are not in PC_SKILL_INFO any more; name ours
	class CCoolTimeList
	{
	public:
		__forceinline void Start(int in_SKID, unsigned long in_Delay, unsigned long in_Now)
		{
			SKILL_COOLTIME coolTime;
			coolTime.RemainMS = in_Now + in_Delay;
			coolTime.TotalMS = in_Delay;
			m_list[in_SKID] = coolTime;
		}
		void Load(unsigned long in_Now);  // 0x707f7e: the database has remaining times
		unsigned long GetEndTime(int in_SKID) const;  // 0x670425: 0 for a skill without one
		int GetTotalTime(int in_SKID) const;  // 0x671292

	public:
		std::map<int, SKILL_COOLTIME> m_list;  // RemainMS is the end time (timeGetTime) here
};
	CCoolTimeList m_coolTimes;  // ASB7 +0x1b0

	// the Soul Reaper's soul energy (PCSkill2_2(1).cpp); names ours
public:
	int GetNumOfSouls() const { return (int)m_soulsTime.size(); }
	void AddSoul();  // 0x707c05
	void MinusSouls(unsigned int in_Num);  // 0x70c924
	void UpdateSoulsInfo();  // 0x70cb60
	void DeleteDisposableSkills();  // 0x708081, name ours

private:
	std::vector<unsigned long> m_soulsTime;  // ASB7 +0x1b8: when each of them is gone
	int m_notifiedSouls;  // +0x1c4: the number the clients know
	unsigned long m_soulsCheckTime;  // +0x1c8
};
