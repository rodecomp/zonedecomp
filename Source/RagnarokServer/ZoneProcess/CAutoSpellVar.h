// CAutoSpellVar: a player's auto-cast spell of one kind (CAutoSpellVar.cpp, base build PDB): every source that set it,
// the strongest (by level, then permill) in effect, and a pause count. Parameter names are ours.
#pragma once
#include <vector>

class CAutoSpellVar
{
public:
	class lcData
	{
	public:
		unsigned int m_Identity;
		unsigned int m_Level;
		unsigned int m_Permill;

		lcData() : m_Identity(0), m_Level(0), m_Permill(0) {}
		lcData(unsigned int identity, unsigned int level, unsigned int permill)
			: m_Identity(identity), m_Level(level), m_Permill(permill)
		{
		}

		// OFFSET: 0x0047AF91
		// FUNCTION: fn_03605
		virtual ~lcData() {}

		bool operator==(const lcData& rhs) const
		{
			return m_Identity == rhs.m_Identity;
		}

		// OFFSET: 0x0047AF98
		// FUNCTION: fn_03606
		bool operator<(const lcData& rhs) const
		{
			return m_Level < rhs.m_Level || (m_Level == rhs.m_Level && m_Permill < rhs.m_Permill);
		}
	};
	// inline readers of CPCBattle::AutoSpell and ResetAutoSpell2Impl (PCBattle.obj reads the members directly)
	int GetPlayRefCnt() const { return m_PlayRefCnt; }
	void Set(unsigned int identity, unsigned int level, unsigned int permill);
	void Reset(unsigned int identity);
	void Pause(unsigned int identity);
	void Resume(unsigned int identity);
	unsigned int GetPermill() const { return m_Data.m_Permill; }
	unsigned int GetLevel() const { return m_Data.m_Level; }
	CAutoSpellVar();
	virtual ~CAutoSpellVar();
private:
	int m_PlayRefCnt;
	lcData m_Data;
	std::vector<lcData> m_History;
};
