// CStatpointPerLevel: the status points a character gets per level, from statpointperlevel3rd.scp
// (g_statpointPerLevel). Members as the base build's PDB declares them.
#pragma once
#include "AegisBuilds.h"
#include "AegisChanges.h"
#include <map>

class CStatpointPerLevel
{
public:
	CStatpointPerLevel();
	virtual ~CStatpointPerLevel();

public:
	void Init();
	BOOL LoadStatpointPerLevel();
	int GetStatpointPerLevel(int level) { return m_statpointPerLevel[level]; }

private:
	enum { MAX_LEVEL = 150 };
	std::map<int, int> m_statpointPerLevel;  // 0x8630c0: no highest level
	const char* m_szpLoadFileName;  // +0x14
};

extern CStatpointPerLevel g_statpointPerLevel;
