// CStatusPlusInfoByJLV: the stat bonuses a job gets by job level (StatusPlusInfoByJLV.cpp, base build PDB; one
// object, g_StatusPlusnfoByJLV, ZoneProcess2nd's), from StatPlusInfo.scp: for each job, the stat raised at each of
// its 70 job levels; CalculateResult sums them into a STATUS per job and level. Members as the PDB declares them.
#pragma once
#include "AegisChanges.h"
#include <map>
#include <string>

struct STATUS
{
	int Str;
	int Agi;
	int Vit;
	int Int;
	int Dex;
	int Luk;
};

class CStatusPlusInfoByJLV
{
public:
	CStatusPlusInfoByJLV();
	virtual ~CStatusPlusInfoByJLV();

public:
	void Init();
	STATUS* GetResultPlusStatusInfo(unsigned long job, unsigned char level, const int isNotSuper);

private:
	void LoadScript();
	int GetStatEnum(const char* name);
	void CalculateResult();

private:
	std::map<unsigned long, std::map<int, int> > m_statusInfo;
	std::map<unsigned long, std::map<int, STATUS> > m_TotalStatusInfo;
	std::map<std::string, unsigned short> m_statID;
};

extern CStatusPlusInfoByJLV g_StatusPlusnfoByJLV;
