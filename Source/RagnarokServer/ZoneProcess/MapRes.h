// CMapRes: a map. Partial: its virtual functions in vftable order, the members as far
// as CIMWTWork_LoadMap needs them and the functions CCharacter calls.
#pragma once
#include <string>
#include <map>
#include <vector>
#include <deque>
#include "SectionMgr.h"
#include "PathFinder.h"
#include "AegisBuilds.h"
#include "GameNames.h"
#include "MapResScheduler.h"

class CMapTypeProperty;
struct MAPPROPERTY_FLAGS;  // MapTypeProperty.h
class CMapPropertyCountPK;
class CCharacter;

extern const int g_sectionScale;

// a broadcast message (CMapRes::Broadcast): the packet's command, the sending kind and the font
struct BROADCAST_INFO
{
	short command;
	short flag;
	unsigned long color;
	short fontType;
	short fontSize;
	short fontAlign;
	short fontY;
	char* text;
	int param;
};

// a monster's tomb (0x3c bytes; CMapRes::GetMobTombInfo returns an empty one for a monster without)
#include "stMobTombInfo.h"  // one definition (npc32), the base build's layout

class CMapRes
{
public:
	// the quest notices still to show: a player's AID -> the quest list of the map, and the queue of players to serve
	class CArlimi_Check
	{
	public:
		void AddArlimiCheckList(unsigned long in_AID, const std::vector<unsigned long>& in_List);
		void RemoveArlimiCheckList(unsigned long in_AID);
		void Process(unsigned long in_MapID);

		std::map<unsigned long, std::vector<unsigned long> > m_Map;
		std::deque<unsigned long> m_Queue;
	};
	// FOLDED: fn_01344
	virtual const bool isInstantMap() { return false; } // folded with IsAgit by the linker (no public)
	bool IsPropertyBlockSkill(int skillID, int objectType);
	bool IsPropertyBlockItem(int itemID);
	bool IsPropertyBlockEquipItem(int itemID);
	bool IsPropertyIneffectiveEquipItem(ITEMID itemID);
	bool IsPropertyBlockBuff(int buffID);
	int GetPropertyTrapDurationPercent(int skillID);
	int GetSkillDamagePercent(int skillID);
	MAPPROPERTY_FLAGS GetPropertyFlags();
	CMapRes(int mapType);
	virtual ~CMapRes();
	virtual int Load(const char* fName, int mapID, int mapType);
	virtual void Reset();
	virtual void OnTimer();
	virtual unsigned long GetGDID();
	char* GetName() { return m_mapName; }
	int GetID() { return m_mapID; }  // these two: names from the 2010 debug data
	int GetHeight() { return m_height; }
	int GetWidth() { return m_width; }
	int GetRandomPos(int& x, int& y);
	void GetRandomPos(int& x, int& y, int minRange, int maxRange, unsigned long flag);
	int GetRandomPosByRange(int& x, int& y, int rangeX, int rangeY, unsigned long flag);
	int GetRandomPosExceptWarp(int& x, int& y);
	int GetValidPos(int& x, int& y);
	// --- the functions of MapRes.cpp ---
	int UpdateTileInfo(int x, int y, int tile);
	int IsItPossible(int property);
	void Broadcast(const BROADCAST_INFO* info);
	void Send(int len, const char* data, int type, int param);
	void SendIf(const char* data, int len, std::function<bool(CCharacter*)> in_Pred);  // 0x69a877, name ours
	int IsWaterCell(int xPos, int yPos);
	int IsMovableCell(int xPos, int yPos) const;
	// OFFSET: 0x004261EE
	// FUNCTION: fn_01205
	int IsInMap(int in_X, int in_Y) const  // 0x4261ee, name ours
	{
		if (in_X < 0 || in_Y < 0 || in_X >= m_width || in_Y >= m_height)
			return 0;
		return 1;
	}
	int IsConnected(int x, int y, int dx, int dy);  // MapRes.cpp, no source (the next cell of a path)
	int IsArrowCrossCell(int xPos, int yPos);
	int IsDirectPath(int xPos, int yPos, int dxPos, int dyPos, int isClientPath);
	bool IsDirectPath2(int x1, int y1, int x2, int y2, unsigned char flag);
	int IsValidPosition(int xPos, int yPos);
	int IsExsistCells(int x, int y, int range, unsigned long flag);
	// the section manager's and the path finder's functions, by the names the 2010 debug data gives CMapRes
	std::vector<CCharacter*>* GetSectionByCellPos(int in_X, int in_Y) { return m_sectionMgr.GetSectionByCellPos(in_X, in_Y); }
	int GetEmptyPosition(unsigned long in_AID, int& out_X, int& out_Y) { return m_sectionMgr.GetEmptyPosition(in_AID, out_X, out_Y); }
	virtual int AddCharacter(int x, int y, CCharacter* character);
	void RemoveCharacter(CCharacter* in_cpCharacter) { m_sectionMgr.RemoveCharacter(in_cpCharacter); }
	int MoveCharacter(std::vector<CCharacter*>* in_pBefore, std::vector<CCharacter*>* in_pAfter, CCharacter* in_cpCharacter)
	{
		return m_sectionMgr.MoveCharacter(in_pBefore, in_pAfter, in_cpCharacter);
	}
	void GetNeighborhoodSections(int in_X, int in_Y, int in_Range, NEIGHBORHOOD_SECTION* out_pResult)
	{
		m_sectionMgr.GetNeighborhoodSections(in_X, in_Y, in_Range, out_pResult);
	}
	int GetSectionSize() { return m_sectionMgr.GetSectionSize(); }
	int GetTotalSectionSize() { return m_sectionMgr.GetTotalSectionSize(); }
	// OFFSET: 0x005488AC
	// FUNCTION: fn_06951
	void ForEach(std::function<void(CCharacter*)> in_Func) { m_sectionMgr.ForEach(in_Func); }  // 0x5488ac, name ours
	// OFFSET: 0x0069938A
	// FUNCTION: fn_16740
	void FindIf(std::function<bool(CCharacter*)> in_Func) { m_sectionMgr.FindIf(in_Func); }  // 0x69938a, name ours
	int FindPath(unsigned long in_Time, int in_StartX, int in_StartY, int in_StartSubX, int in_StartSubY, int in_DestX, int in_DestY,
		int in_Speed, CPathInfo* out_pPathInfo)
	{
		return m_pathFinder.FindPath(in_Time, in_StartX, in_StartY, in_StartSubX, in_StartSubY,
			in_DestX, in_DestY, in_Speed, out_pPathInfo);
	}
	int IsEmptyPos(unsigned long in_AID, int in_X, int in_Y) { return m_sectionMgr.IsEmptyPos(in_AID, in_X, in_Y); }
	int GetCellType(int xPos, int yPos);
	// OFFSET: 0x0073971C
	// FUNCTION: fn_20803
	void SectionMgrInit() { m_sectionMgr.Init(GetName(), GetWidth(), GetHeight(), g_sectionScale, this); }
	CMapTypeProperty* m_Property;
	CArlimi_Check m_Arlimi_Check;  // +0x8
	void SetClosing(const char* in_File, int in_Line, int in_State, unsigned long in_Time);  // 0x60ef41, name ours: the map is about to be deleted
	int m_asb6Unknown30;  // ASB6 +0x30: set to 0 in its constructor (0x6100fa); use unknown
	int m_height;
	int m_width;
	unsigned char* m_TileInfo;
	int m_mapType;
	int m_mapID;
	char m_mapName[16];
	virtual std::string GetLoadFileName();
	virtual bool IsBattleField();
	virtual bool IsAgit();
	CPathFinder m_pathFinder;  // +0x54
	CSectionMgr m_sectionMgr;
	bool AllocMapPropertyCountPK();
	bool UpdateWinPoint(unsigned long AID, int winPoint);
	bool DeleteWinPoint(unsigned long AID);
	void AddMobTombInfo(unsigned long in_AID, short in_Hour, short in_Min, const std::string& in_PCName, const std::string& in_MobName);
	const stMobTombInfo& GetMobTombInfo(unsigned long mobID) const;
	int GetLivePCCount();  // ASB7 0x699412, name ours
	unsigned long FindEventNpc(int in_job);  // ASB7 0x699572, name ours
	void ShowMobHP();  // ASB7 0x69a955, name ours
	void SetString(std::string in_key, std::string in_value);  // ASB7 0x69a900, name ours
	std::string GetString(std::string in_key) const;  // ASB7 0x69945c, name ours
	// ASB7 0x699aad, name ours: the cells in a square that one can walk on
	std::vector<class CMyPoint> GetMovableCells(const int in_xPos, const int in_yPos, const int in_Range, const bool in_WithCentre);
	virtual void Process();
	// FOLDED: fn_01349
	virtual void RemoveGuildFlag(unsigned long in_GDID, unsigned long in_AID) {}  // slot 11, name ours: CAgitMapRes's
	unsigned long InsertSchedule(std::tr1::shared_ptr<MapResScheduler::CTask>& in_Task);
	void Insert_QuestArlimiCheck(const unsigned long AID);
private:
	friend class CPCFriendClass;  // RG_BACKSTAP reads the cell with GetTileInfo
	unsigned char GetTileInfo(int xPos, int yPos) const;
public:
	int m_unknown740;  // +0x740
	CMapPropertyCountPK* m_pMapPropertyCountPK;  // +0x744
	MapResScheduler::CScheduler m_Scheduler;  // +0x748
	std::map<unsigned long, stMobTombInfo> m_MobTombList;  // +0x75c
	std::map<std::string, std::string> m_strings;  // ASB7 +0x758, name ours (scripts SetMapStr, GetMapStr)
};
