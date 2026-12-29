// CCharMTInfo: the characters' attack motion times by job group and item class (CharMTInfo.cpp, base build PDB; one
// object, g_charMTInfo), from AttackMotionTimeInfo.scp. Members as the PDB declares them.
#pragma once
#include "AegisBuilds.h"
#include <map>
#include <string>
#include <utility>
#include <vector>

class CCharMTInfo
{
public:
	CCharMTInfo();
	virtual ~CCharMTInfo();

public:
	void Init();
	std::pair<bool, std::string> LoadAttackMTInfo();
	void LoadAttackedMTInfo();
	int GetAttackMT(unsigned long job, unsigned long itemClass);
	int GetAttackedMT(unsigned long job);

private:
	unsigned long GetJobType(unsigned long job);

private:
	int m_attackMTInfo[31][24];
	int m_attackedMTInfo;
	std::map<unsigned long, std::map<int, int> > m_attackMotionTime;
	std::vector<int> m_itemClassList;
};

extern CCharMTInfo g_charMTInfo;
