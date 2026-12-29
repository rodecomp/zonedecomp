// CMVPInfo: the MVP monsters' experience bonus and item rewards, read from the script database's MVP table and
// keyed by job (MVPInfo.cpp, base build PDB; one object, g_mvpInfo). Members as the PDB declares them.
#pragma once
#include "AegisChanges.h"
#include <map>
#include "ODBC.h"

struct MVPINFO
{
	int expPercent;
	int itemPercent[3];
	char name[24];
	char itemName[3][24];
};

class CMVPInfo  // no connection of its own (pooled sessions)
{
public:
	CMVPInfo();
	virtual ~CMVPInfo();

public:
	void Reset();
	void LoadInfoFromDB();
	MVPINFO* GetInfo(unsigned long job);
	void Init(const char* Script, const char* Info);

private:
	void AddInfo(unsigned long job, MVPINFO* info);

private:
	std::map<unsigned long, MVPINFO*> m_info;
};

extern CMVPInfo g_mvpInfo;
