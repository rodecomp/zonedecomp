// CSectionMgr (SectionMgr.cpp, base build PDB): a map's characters by 40-cell section. Only Init and the neighbourhood
// lookup are in source (SectionMgr.cpp is partial).
#pragma once
#include <vector>
#include <functional>
#include <string>

class CCharacter;
class CMapRes;
class CPC;
class CNPCSkill;
class CNPCSkillCondition;

struct NEIGHBORHOOD_SECTION
{
	std::vector<CCharacter*>* section[4];
};

class CSectionMgr
{
public:
	CSectionMgr();
	virtual ~CSectionMgr();
	void Init(std::string mapName, int xSize, int ySize, int scale, const CMapRes* mapRes);
	std::vector<CCharacter*>* GetSectionByCellPos(int, int);
	int GetEmptyPosition(unsigned long, int&, int&);
	int AddCharacter(int x, int y, CCharacter* character);
	void RemoveCharacter(CCharacter* character);
	int GetTotalSectionSize();
	int MoveCharacter(std::vector<CCharacter*>*, std::vector<CCharacter*>*, CCharacter*);
	void GetNeighborhoodSections(int in_x, int in_y, int in_range, NEIGHBORHOOD_SECTION* out_pResult);
	int GetSectionSize();
	void ForEach(std::function<void(CCharacter*)> in_Func);  // 0x425b81, name ours: every character of the map
	void FindIf(std::function<bool(CCharacter*)> in_Func);  // 0x425bea, name ours: up to the first it is true for
private:
	// the base build's IsEmptyPos is private (its mangled name has AAE); its users reach it as friends
	friend class CMapRes;
	friend class CPCFriendClass;
	friend class CPC;
	friend class CNPCSkill;
	friend class CPCBattle;  // battle40: SK_NJ_ShadowJump
	int IsEmptyPos(unsigned long in_AID, int in_X, int in_Y);
	std::vector<CCharacter*>* GetSectionListPtr(const int in_index);
	int m_w;
	int m_h;
	int m_scale;
	std::vector<std::vector<CCharacter*> > m_sectionList;  // +0x10
	CMapRes* m_mapRes;  // +0x1c
	std::string m_mapName;  // +0x20
	int m_MaxSectionList;
};
