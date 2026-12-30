// CStatusPlusInfoByJLV: LTCG folds g_StatusPlusnfoByJLV (ZoneProcess2nd's), the one object, in for `this`. The
// stats are the script's VAR_STR..VAR_LUK (13..18). Baby jobs use their normal job's table, transcendent first jobs
// the normal first job's, the third jobs their group's; a level outside the job's range gives novice level 1.
#include "MonParameterMgr.h"  // first: ODBC.h before windows.h
#include "StatusPlusInfoByJLV.h"
#include "AegisChanges.h"
#include "AegisBuilds.h"
#include <stdio.h>
#include <string.h>
#include "Path.h"
#include "ZoneProcessStuff.h"
#include "ThreadText.h"

extern CPathData g_pathData;
short GetThirdJobGroup(short job);


static inline bool IsThirdJob(unsigned short job)
{
	return job >= JT_RUNE_KNIGHT && job <= JT_MADOGEAR_B;
}

CStatusPlusInfoByJLV::CStatusPlusInfoByJLV()
{
}

// OFFSET: 0x0046F361
// FUNCTION: fn_03253
CStatusPlusInfoByJLV::~CStatusPlusInfoByJLV()
{
}

// OFFSET: 0x0046FA02
// FUNCTION: fn_03258
void CStatusPlusInfoByJLV::Init()
{
	m_statID["0"] = 9999;
	m_statID["STR"] = 13;
	m_statID["AGI"] = 14;
	m_statID["VIT"] = 15;
	m_statID["INT"] = 16;
	m_statID["DEX"] = 17;
	m_statID["LUK"] = 18;
	m_statusInfo.clear();
	m_TotalStatusInfo.clear();
	LoadScript();
	CalculateResult();
}

// OFFSET: 0x0046F9AE
// FUNCTION: fn_03257
int CStatusPlusInfoByJLV::GetStatEnum(const char* name)
{
	std::map<std::string, unsigned short>::iterator iter;
	if ((iter = m_statID.find(name)) != m_statID.end())
		return iter->second;
	return -1;
}

// OFFSET: 0x0046F61B
// FUNCTION: fn_03256
STATUS* CStatusPlusInfoByJLV::GetResultPlusStatusInfo(unsigned long job, unsigned char level, const int isNotSuper)
{
	// function statics: the base build keeps them in this unit's data (other globals go to LTCG's CIL), the PDB
	// names them undecorated; bss in reverse order of declaration
	static STATUS superStatusInfo = { 15, 15, 15, 15, 15, 15 };
	static STATUS ZeroStatus;
	static STATUS superStatusInfo2;

	if (job >= JT_NOVICE_B && job <= JT_CHICKEN2_B)
		job -= JT_NOVICE_B;
	else if (job == JT_SUPERNOVICE_B)
		job = JT_SUPERNOVICE;
	else if (job == JT_SUPERNOVICE2_B)
		job = JT_SUPERNOVICE2;
	else
	{
		switch (job)
		{
		case JT_DO_SUMMONER_B:
			job = JT_DO_SUMMONER;
			break;
		case JT_TAEKWON_B:
			job = JT_TAEKWON;
			break;
		case JT_STAR_B:
			job = JT_STAR;
			break;
		case JT_LINKER_B:
			job = JT_LINKER;
			break;
		case JT_GUNSLINGER_B:
			job = JT_GUNSLINGER;
			break;
		case JT_REBELLION_B:
			job = JT_REBELLION;
			break;
		case JT_NINJA_B:
			job = JT_NINJA;
			break;
		case JT_KAGEROU_B:
			job = JT_KAGEROU;
			break;
		case JT_OBORO_B:
			job = JT_OBORO;
			break;
		case JT_STAR_EMPEROR_B:
			job = JT_STAR_EMPEROR;
			break;
		case JT_SOUL_REAPER_B:
			job = JT_SOUL_REAPER;
			break;
		}
	}

	if (job == JT_SUPERNOVICE && level >= 70 && isNotSuper == 0)
		return &superStatusInfo;

	if (job < 1 || level < 1)
	{
		job = 0;
		level = 1;
	}
	else if ((job >= JT_KNIGHT_H && job <= JT_DANCER_H) || job == JT_GUNSLINGER || job == JT_NINJA)
	{
		if (level > 70)
		{
			job = 0;
			level = 1;
		}
	}
	else if (job == JT_SUPERNOVICE)
	{
		if (level > 99)
		{
			job = 0;
			level = 1;
		}
		else if (level > 70)
			level = 70;
	}
	else if (IsThirdJob((unsigned short)job))
	{
		if (level >= 71)
		{
			job = 0;
			level = 1;
		}
	}
	else if (job == JT_KAGEROU || job == JT_OBORO || job == JT_REBELLION)
	{
		if (level >= 71)
		{
			job = 0;
			level = 1;
		}
	}
	else if (job >= JT_STAR_EMPEROR && job <= JT_SOUL_REAPER_B)
	{
		if (level >= 71)
		{
			job = 0;
			level = 1;
		}
	}
	else if (level > 60)
	{
		job = 0;
		level = 1;
	}

	if (IsThirdJob((unsigned short)job))
		job = GetThirdJobGroup((short)job);
	else if (job >= JT_NOVICE_H && job <= JT_THIEF_H)
		job -= JT_NOVICE_H;

	if (m_TotalStatusInfo.end() == m_TotalStatusInfo.find(job))
		return &ZeroStatus;

	if (job == JT_SUPERNOVICE2 && isNotSuper == 0)
	{
		int index = level - 1;
		superStatusInfo2.Agi = m_TotalStatusInfo[job][index].Agi + 10;
		superStatusInfo2.Dex = m_TotalStatusInfo[job][index].Dex + 10;
		superStatusInfo2.Int = m_TotalStatusInfo[job][index].Int + 10;
		superStatusInfo2.Luk = m_TotalStatusInfo[job][index].Luk + 10;
		superStatusInfo2.Str = m_TotalStatusInfo[job][index].Str + 10;
		superStatusInfo2.Vit = m_TotalStatusInfo[job][index].Vit + 10;
		return &superStatusInfo2;
	}

	return &m_TotalStatusInfo[job][level - 1];
}

// OFFSET: 0x0046FBC1
// FUNCTION: fn_03259
void CStatusPlusInfoByJLV::LoadScript()
{
	FILE* fp = fopen(g_pathData.SetFileName("StatPlusInfo.scp"), "rt");
	if (fp == NULL)
		ExitProcess(0);

	int count = 0;
	int version;
	fscanf(fp, "%d\n", &version);
	if (version != 20021001)
		MessageBoxA(NULL, "statplusinfo.scp old version?", "error", MB_OK);

	char buf[256];
	while (fscanf(fp, "%s", buf) != EOF)
	{
		if (strstr(buf, "//") != NULL)
		{
			char c;
			do
			{
				c = getc(fp);
				if (c == EOF)
				{
					fclose(fp);
					return;
				}
			} while (c != '\n');
			continue;
		}
		if (strstr(buf, "/*") != NULL)
		{
			do
			{
				if (fscanf(fp, "%s", buf) == EOF)
				{
					fclose(fp);
					return;
				}
			} while (strstr(buf, "*/") == NULL);
			continue;
		}

		int job = g_monParameter.GetJobID(buf);
		if (job != -1)
		{
			int level = 0;
			for (; level < 70; ++level)
			{
				fscanf(fp, "%s", buf);
				m_statusInfo[job][level] = GetStatEnum(buf);
				if (m_statusInfo[job][level] != -1)
					++count;
			}
			if (level != count)
				ExitProcess(0);
			count = 0;
		}
		else
		{
			MessageBoxA(NULL, ThreadText("loading fail\n unknown job found %s", buf), "StatPlusInfo.scp", MB_OK);
			ExitProcess(0);
		}
	}

	fclose(fp);
}

// OFFSET: 0x0046F3FD
// FUNCTION: fn_03255
void CStatusPlusInfoByJLV::CalculateResult()
{
	for (std::map<unsigned long, std::map<int, int> >::iterator iter = m_statusInfo.begin(); iter != m_statusInfo.end(); ++iter)
	{
		unsigned long job = iter->first;
		for (std::map<int, int>::iterator iterLevel = iter->second.begin(); iterLevel != iter->second.end(); ++iterLevel)
		{
			std::map<int, int>::iterator iterStat = iter->second.begin();
			int level = iterLevel->first;
			memset(&m_TotalStatusInfo[job][level], 0, sizeof(STATUS));
			for (; iterStat != iter->second.end(); ++iterStat)
			{
				if (iterStat->first > iterLevel->first)
					break;
				switch (iterStat->second)
				{
				case 13: ++m_TotalStatusInfo[job][level].Str; break;
				case 14: ++m_TotalStatusInfo[job][level].Agi; break;
				case 15: ++m_TotalStatusInfo[job][level].Vit; break;
				case 16: ++m_TotalStatusInfo[job][level].Int; break;
				case 17: ++m_TotalStatusInfo[job][level].Dex; break;
				case 18: ++m_TotalStatusInfo[job][level].Luk; break;
				}
			}
		}
	}
}

