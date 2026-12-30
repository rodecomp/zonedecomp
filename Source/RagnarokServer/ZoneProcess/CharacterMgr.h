// CCharacterMgr (CharacterMgr.cpp): the zone's characters: the players by index and by account ID, the NPCs, items
// and skills on the maps (each from its pool), the warp NPCs and bosses by map, and what is sent to all of them.
// A singleton. Members and methods in the order and at the offsets of the base build's PDB (0x10c bytes).
#pragma once

#include <string>
extern const char* g_SkillObjectName;  // Skill.cpp
#include "AegisBuilds.h"
#include <windows.h>
#include <list>
#include <map>
#include <string>
#include <vector>
#include "MSGpar.h"
#include "../NetLib/MemoryMgr.h"
#include "CRecycleCStoreAssistantObjectPool.h"

class CCharacter;
class CPC;
class CNPC;
class CItem;
class CSkill;
class CStoreAssistant;
class CPCIndexMap;
class CPCSessionMap;
class CITP;
class CMapRes;
class CMapInfo;
class CMsg;
class CITZMsg;
class IVItEquipItem;
struct ITEM_INFO;

struct SKILL_CELL_OFFSET
{
	/* 0000 */ short x;
	/* 0002 */ short y;
};

// PC_INDEX_DATA (base build PDB): where a player's account ID is in m_PC, and since when
struct PC_INDEX_DATA
{
	int index;
	unsigned long connectionTime;
};

// CBroadCastFunc (base build PDB): what BroadCast does with each player
class CBroadCastFunc
{
public:
	virtual void operator()(CPC* in_cpPC) = 0;
	// OFFSET: 0x0067E675
	// FUNCTION: fn_15974
	virtual ~CBroadCastFunc() {}
};

class CCharacterMgr
{
public:
	bool InstantMapAdd(const int in_mapID, const CMapInfo& in_MapInfo);
	void InstantMapRemove(const int in_mapID, const std::string in_mapName);
	bool isOK() const { return m_bOK; }

private:
	CCharacterMgr();
	virtual ~CCharacterMgr();

public:
	static bool CreateInstance();
	static void DestroyInstance();
	// Not in the PDB: how the units with source reach the singleton.
	static CCharacterMgr* GetObj() { return m_cpSelf; }

private:
	friend CCharacterMgr* InstanceCCharacterMgr();
	// --- pkt33 additions ---
	friend class CPCPacketHandler;  // AddPCToIndexInfo, SearchPCFromIndexInfo
	// --- end pkt33 additions ---
	friend struct AegisCharMgr25Access;  // not Gravity's: the stand-in for CPCPacketHandler's AddPCToIndexInfo call
	static CCharacterMgr* m_cpSelf;
	bool m_bOK;  // +0x4

public:
	void Init(int MaxCharacter);
	int AddCharacter(CCharacter* character);
	void RemoveCharacter(CCharacter* character);
	void Free(CCharacter* character);
	CItem* AllocItem();
	CStoreAssistant* AllocStoreAssistant();  // 0x59895f: with its account ID; NULL: none left
	CItem* CreateItem(CITP* itp, ITEM_INFO* itemInfo);
	CItem* GetNeighborhoodItem(short xPos, short yPos, short range, CMapRes* mapRes);
	CSkill* AllocSkill(const std::string in_Name = g_SkillObjectName);  // 0x598906
	CSkill* CreateSkill3(const int in_SKID, CMapRes* const in_cpMapRes, const int in_xPos, const int in_yPos,
		const unsigned int in_SKGroupUniqueID, const char in_SKLevel, const unsigned long in_CreatorAID,
		unsigned long in_ExpiredTime, const short in_JobType, const unsigned short in_EffectID, const int in_Par1,
		const int in_Par2, const int in_Par3, const std::string in_Name = g_SkillObjectName);  // 0x598de1
	CSkill* CreateSkill2(const unsigned int in_SKGroupUniqueID, const int in_xPos, const int in_yPos,
		CMapRes* const in_cpMapRes, const int in_SKID, const unsigned long in_CreatorAID, unsigned long in_ExpiredTime,
		const short in_JobType, const unsigned short in_EffectID, const int in_Par1, const int in_Par2,
		const int in_Par3, const char in_SKLevel, const std::string in_Name = g_SkillObjectName);  // 0x598c3c
	// 0x598e5b, names ours: a skill made of several cells, given as offsets from its place. Returns the unseen object
	// that owns them; NULL when no cell could be made. in_Option: see SKILL_GROUP_OPTION.
	enum SKILL_GROUP_OPTION
	{
		ADD_PC_PLAYING_SKILL = 0x10,  // the cells go to the player's playing skills
		ADD_NPC_PLAYING_SKILL = 0x20,  // to the monster's
	};
	CSkill* CreateSkillGroup(const int in_xPos, const int in_yPos, CMapRes* const in_cpMapRes, const int in_Job,
		CCharacter* const in_cpCreator, unsigned long in_ExpiredTime, const short in_Level, const unsigned short in_SKID,
		const int in_Par1, const int in_Par2, const int in_IgnorePath,
		const std::vector<SKILL_CELL_OFFSET> in_Cells, const char in_RadiusRange, const int in_Option);
	CSkill* CreateSkillGroup(const int in_xPos, const int in_yPos, CMapRes* const in_cpMapRes, const int in_Job,
		CCharacter* const in_cpCreator, unsigned long in_ExpiredTime, const short in_Level, const unsigned short in_SKID,
		const int in_Par1, const int in_Par2, const int in_IgnorePath,
		const std::vector<std::pair<short, short> > in_Cells, const char in_RadiusRange, const int in_Option);

private:
	void ImplGetSkill(const int in_xPos, const int in_yPos, std::vector<CSkill*>& io_List, CMapRes* in_cpMapRes,
		CCharacter* in_cpCharacter);

public:
	CSkill* GetSkillWithSKGroupUniqueID(const int in_xPos, const int in_yPos, const unsigned int in_SKGroupUniqueID,
		CMapRes* in_cpMapRes) const;
	CSkill* GetSkill(int xPos, int yPos, CMapRes* mapRes);
	CSkill* GetSkill(int skillID, int xPos, int yPos, CMapRes* mapRes);
	CSkill* GetSkillByJob(const int in_job, const int in_xPos, const int in_yPos, CMapRes* in_cpMapRes) const;
	int GetSkillList(int xPos, int yPos, std::vector<CSkill*>& skillList, CCharacter* ch, CMapRes* mapRes);
	void DestroySkillGroup(CMapRes* in_mapRes, int in_xPos, int in_yPos, int in_SKID, unsigned int in_SKGroupUniqueID);
	bool IntersectionSkill(CMapRes* in_cpMapRes, const int in_xPos, const int in_yPos, const int in_SKID,
		const int in_Range);
	void DestroyAllNPC();
	CNPC* AddNPC(void* par, const unsigned long in_AID, const unsigned long in_Type);
	int GetMonsterCount();
	int GetNPCCount() { return (int)m_npcMap.size(); }
	void SendMsgFromNPCServer(unsigned long senderAID, unsigned long receiverAID, CMsg* msg, unsigned long par1,
		unsigned long par2);
	void SendToNPCServer(int len, const char* buf);
	void RegisterBossInMap(CNPC* npc);
	CNPC* FindBossInMap(int mapID);
	bool CheckChashTraderNpc();
	unsigned char GetNpcType(unsigned long AID);
	void ClearBossInMap();
	void AddPCToIndexInfo(CPC* in_pPC);  // 0x5986c4, the older builds' name
	CPC* FindPCByGID(unsigned long GID);
	int GetPCCountIntheMap(char* mapName);
	CPC* FindCharacterByIndex(const unsigned long in_AID, const int in_Index) const;
	CPC* FindCharacter(const char* characterName);
	CCharacter* FindCharacter(unsigned long AID, unsigned long type);
	unsigned long GetAID();
	void PutAID(unsigned long AID);
	CCharacter* FastFindCharacter(unsigned long AID);
	int SendMsg(CCharacter* sender, unsigned long receiverAID, unsigned long msgID, int par1, int par2, int par3,
		MSGpar::CVar par4);
	int SendMsg(CCharacter* sender, CCharacter* receiver, unsigned long msgID, int par1, int par2, int par3,
		MSGpar::CVar par4);
	void SendCommand(unsigned long receiverAID, CITZMsg* msg);
	char* GetCharName(unsigned long AID);
	void GetVar(unsigned long AID, CMsg* reqMsg, CMsg* resMsg);
	void GetVarFromPC(unsigned long AID, CMsg* reqMsg, CMsg* resMsg);
	void ProcessAllCharacter();
	void Multicast(CMapRes* mapRes, int xPos, int yPos, int len, char* buf, int range);  // 0x59af54
	int GetCurPlayChar();
	int GetCurValidPlayChar();
	int GetCurDisconnectCountPlayChar();
	void BroadCast(int len, char* buf);
	void BroadCast(CBroadCastFunc& in_Func);
	void BroadCastExceptME(int len, char* buf, const char* charName);
	void SendToHServer(int len, const char* buf);
	void SendToIServer(int len, const char* buf);
	IVItEquipItem* GetEquipItem(unsigned long AID, unsigned long index);
	char* GetGuildName(unsigned long GDID);
	void AddWarpNpcList(CMapRes* mapRes, CNPC* npc);
	void RemoveWarpNpcList(CMapRes* mapRes, CNPC* npc);
	std::vector<CNPC*> GetWarpNpcList(CMapRes* mapRes) const;
	// ASB7 0x59a1e0, name ours: the ground skills that reach into an area
	std::vector<CSkill*> GetSkillList(const class CMyRect& in_Rect, CMapRes* in_cpMapRes, const CSkill* in_cpExcept) const;
	void Flush(int mapID, int GDID, int type);
	void ExpelOtherGuild(const int in_mapID, const int in_GDID);
	int GetSkillSize();
	int GetSkillObjCnt() const;
	int GetSkillObjCapacity() const;
	int GetItemObjCnt() const;
	int GetItemObjCapacity() const;
	void InitLotto();
	short GetDistance(CCharacter* src, CCharacter* dest);
	int KickPlayerInMap(const int in_mapID);
	CPC* GetOnePlayerInMap(const int in_mapID);
	void FinalDungeon_Skill(const std::string in_mapName);
	int FinalDungeon_Skill(CMapRes* const in_cpMapRes);
	int FinalDungeon_Item(CMapRes* const in_cpMapRes);
	int FinalDungeon_Npc(CMapRes* const in_cpMapRes);
	int FinalDungeon_NpcEvent(CMapRes* const in_cpMapRes);
	bool IsSkillInRadius(CMapRes* in_cpMapRes, const int in_SKID, const int in_xPos, const int in_yPos,
		const int in_Radius) const;  // 0x59ab61
	CCharacter* FindStoreAssistant(const unsigned long in_AID);  // 0x59c089, name ours
	void FinalDungeon_Item(const std::string in_mapName);
	void FinalDungeon_Npc(const std::string in_mapName);
	void FinalDungeon_NpcEvent(const char* in_mapName);

private:
	CNPC* AllocNPC(unsigned char type);
	CNPC* FindNPCByAID(unsigned long AID);
	CItem* SearchItem(unsigned long AID);
	CSkill* SearchSkill(unsigned long AID);
	void SendToAllPC(int len, char* buf);
	bool Create();  // 0x598ad9, name ours: the two maps of the players
	void Destroy();  // 0x5991e4, name ours
	CCharacter* SearchPCFromIndexInfo(unsigned long AID);
	void OnDisconnect(CPC* in_cpPlayer);
	void OnDisconnect_STEP_NONE(CPC* in_cpPlayer);
	void OnDisconnect_STEP_REMOVE(CPC* in_cpPlayer);
	void OnDisconnect_STEP_ARRANGE(CPC* in_cpPlayer);
	void OnDisconnect_STEP_ASYNCDB_SAVE_REQUEST(CPC* const in_cpPlayer);
	void OnDisconnect_STEP_COMPLETE(CPC* in_cpPlayer);
	void OnDisconnect_STEP_ASYNCDB_SAVE_COMPLETE(CPC* in_cpPlayer);
	int IsSendable(CPC* pc);

private:
	long m_curPlayChar;  // +0x8
	long m_curValidPlayChar;  // +0xc
	long m_curDisconnectCountPlayChar;  // +0x10
	CMemoryMgr<CItem> m_itemMemoryPool;  // +0x14
	CMemoryMgr<CSkill> m_skillMemoryPool;  // +0x38
	std::map<unsigned long, CItem*> m_item;  // +0x5c
	std::map<unsigned long, CSkill*> m_skill;  // +0x64
	std::map<int, CNPC*> m_npcMap;  // +0x6c
	RTL_CRITICAL_SECTION m_csPC;  // +0x74
	std::map<unsigned int, std::vector<unsigned int> > m_WarpNPCList2nd;  // +0x8c: the warp NPCs' AIDs by map ID
	std::map<int, int> m_bossInMap;  // +0x94: the boss's AID by map ID
	CRecycleCStoreAssistantObjectPool<CStoreAssistant> m_storeAssistantPool;  // +0x9c, name ours
	std::map<unsigned long, CStoreAssistant*> m_storeAssistant;  // +0xbc, name ours
	CPCIndexMap* m_pPCIndexMap;  // +0xc4, name ours
	CPCSessionMap* m_pPCSessionMap;  // +0xc8, name ours
};

// the singleton, as Gravity's code reads it (an inline friend, as CProcessMgr.h's: LTCG sees a call, not the global,
// when it picks the conventions, so the callee keeps `this` as a parameter)
inline CCharacterMgr* InstanceCCharacterMgr() { return CCharacterMgr::m_cpSelf; }
