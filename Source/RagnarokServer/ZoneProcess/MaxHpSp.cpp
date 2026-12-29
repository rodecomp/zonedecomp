// CMaxHpSp: LTCG folds g_maxHpSp, the one object, in for `this`. The new tables' job names become jobs through
// g_monParameter; transcendent jobs get a quarter more, baby jobs 70%, the third jobs their group's values.
#include "MonParameterMgr.h"  // first: ODBC.h before windows.h
#include "MaxHpSp.h"
#include "AegisChanges.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Path.h"
#include "PartyBookingPacket.h"

extern CPathData g_pathData;
short GetThirdJobGroup(short job);
bool IsBaby(short in_Job);
int GetPureJob(int job);

CMaxHpSp g_maxHpSp;


static inline bool IsThirdJob(unsigned short job)
{
	return job >= JT_RUNE_KNIGHT && job <= JT_MADOGEAR_B;
}

static inline bool IsThirdJobBaby(unsigned short job)
{
	return job >= JT_RUNE_KNIGHT_B && job <= JT_SHADOW_CHASER_B;
}

CMaxHpSp::CMaxHpSp()
{
}

CMaxHpSp::~CMaxHpSp()
{
}


void CMaxHpSp::Init()
{
	m_maxHPValue.clear();
}


// OFFSET: 0x0044A9F8
// FUNCTION: fn_02413
int CMaxHpSp::LoadMaxHPSP()
{
	this->LoadSp2();
	this->LoadHp2();
	return 0;
}

// OFFSET: 0x0044AA0B
// FUNCTION: fn_02414
int CMaxHpSp::LoadSp2()
{
	FILE* fp = fopen(g_pathData.SetFileName("maxsp3.scp"), "rt");
	if (fp == NULL)
	{
		MessageBoxA(NULL, "Error", "Load maxsp Failed!", MB_OK);
		ExitProcess(0);
	}

	char buf[1024] = { 0 };
	int isHeader = TRUE;
	std::map<int, int> column;
	int col = 0;
	int jobCount = 0;
	int level = 1;
	while (!feof(fp))
	{
		fscanf(fp, "%s", buf);
		if (strstr(buf, "//") != NULL)
		{
			fgets(buf, sizeof(buf), fp);
			continue;
		}

		if (isHeader)
		{
			int job = g_monParameter.GetJobID(buf);
			if (job != -1)
			{
				column[col] = job;
				++col;
				continue;
			}
			isHeader = FALSE;
			jobCount = col;
			col = 0;
		}

		if (jobCount == 0)
			break;
		if (col == jobCount)
		{
			col = 0;
			++level;
		}
		m_maxSPValue[column[col]][level] = atoi(buf);
		++col;
	}

	fclose(fp);
	return 0;
}

// OFFSET: 0x0044A7A8
// FUNCTION: fn_02412
int CMaxHpSp::LoadHp2()
{
	FILE* fp = fopen(g_pathData.SetFileName("maxhp3.scp"), "rt");
	if (fp == NULL)
	{
		MessageBoxA(NULL, "Error", "Load maxhp Failed!", MB_OK);
		ExitProcess(0);
	}

	char buf[1024] = { 0 };
	int isHeader = TRUE;
	std::map<int, int> column;
	int col = 0;
	int jobCount = 0;
	int level = 1;
	while (!feof(fp))
	{
		fscanf(fp, "%s", buf);
		if (strstr(buf, "//") != NULL)
		{
			fgets(buf, sizeof(buf), fp);
			continue;
		}

		if (isHeader)
		{
			int job = g_monParameter.GetJobID(buf);
			if (job != -1)
			{
				column[col] = job;
				++col;
				continue;
			}
			isHeader = FALSE;
			jobCount = col;
			col = 0;
		}

		if (jobCount == 0)
			break;
		if (col == jobCount)
		{
			col = 0;
			++level;
		}
		m_maxHPValue[column[col]][level] = atoi(buf);
		++col;
	}

	fclose(fp);
	return 0;
}

// OFFSET: 0x0044A501
// FUNCTION: fn_02408
int CMaxHpSp::GetSp2(int job, int level)
{
	if (job == JT_SUPERNOVICE)
		job = JT_NOVICE;
	if (job == JT_SUPERNOVICE2)
		job = JT_NOVICE;

	if (job >= JT_NOVICE_H && job <= JT_NOVICE_H + 20)
	{
		job -= JT_NOVICE_H;
		int sp = m_maxSPValue[job][level];
		return sp + sp / 4;
	}
	else if (job >= JT_NOVICE_B && job < JT_SUPERNOVICE_B)
	{
		job -= JT_NOVICE_B;
		return m_maxSPValue[job][level] * 70 / 100;
	}
	else if (job == JT_SUPERNOVICE_B)
	{
		job = JT_NOVICE;
		return m_maxSPValue[job][level] * 70 / 100;
	}
	else if (job == JT_SUPERNOVICE2_B)
	{
		job = JT_NOVICE;
		return m_maxSPValue[job][level] * 70 / 100;
	}
	else if (IsThirdJob(job))
	{
		int group = GetThirdJobGroup(job);
		int sp = m_maxSPValue[group][level];
		if (IsThirdJobBaby(job))
			return (int)(sp * 0.7);
		if (job != group)
			sp += sp / 4;
		return sp;
	}

	if (IsBaby((short)job))  // the babies of the expanded classes
		return m_maxSPValue[GetPureJob(job)][level] * 70 / 100;

	if (m_maxSPValue.find(job) == m_maxSPValue.end())
		return 0;
	return m_maxSPValue[job][level];
}

// OFFSET: 0x0044A263
// FUNCTION: fn_02407
int CMaxHpSp::GetHp2(int job, int level)
{
	if (job == JT_SUPERNOVICE2 || job == JT_SUPERNOVICE)
	{
		job = JT_NOVICE;
		if (level >= 99)
			return m_maxHPValue[JT_NOVICE][level] + 2000;
	}

	if (job >= JT_NOVICE_H && job <= JT_NOVICE_H + 20)
	{
		job -= JT_NOVICE_H;
		int hp = m_maxHPValue[job][level];
		return hp + hp / 4;
	}
	else if (job >= JT_NOVICE_B && job < JT_SUPERNOVICE_B)
	{
		job -= JT_NOVICE_B;
		return m_maxHPValue[job][level] * 70 / 100;
	}
	else if (job == JT_SUPERNOVICE_B)
	{
		int hp = m_maxHPValue[JT_NOVICE][level];
		if (level == 99)
			hp += 2000;
		return hp * 70 / 100;
	}
	else if (job == JT_SUPERNOVICE2_B)
	{
		int hp = m_maxHPValue[JT_NOVICE][level];
		if (level >= 99)
			hp += 2000;
		return hp * 70 / 100;
	}
	else if (IsThirdJob(job))
	{
		int group = GetThirdJobGroup(job);
		int hp = m_maxHPValue[group][level];
		if (IsThirdJobBaby(job))
			return (int)(hp * 0.7);
		if (job != group)
			hp += hp / 4;
		return hp;
	}

	if (IsBaby((short)job))  // the babies of the expanded classes
		return m_maxHPValue[GetPureJob(job)][level] * 70 / 100;

	if (m_maxHPValue.find(job) == m_maxHPValue.end())
		return 0;
	return m_maxHPValue[job][level];
}
