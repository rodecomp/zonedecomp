// CCharMTInfo: LTCG folds g_charMTInfo, the one object (CProcessMgr.cpp's in the base build), in for `this`. The
// table's first line lists the item classes (ITEMCLASS ...), each further line a job (by name, through
// g_monParameter) and its motion time per item class. LoadAttackedMTInfo and GetAttackedMT have no caller left in
// the base build.
#include "MonParameterMgr.h"  // first: ODBC.h before windows.h
#include "CharMTInfo.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Path.h"
#include "AegisBuilds.h"
#include "AegisChanges.h"
#include "../../common/packet.h"

extern CPathData g_pathData;
short GetThirdJobGroup(short job);


static inline bool IsThirdJob(unsigned short job)
{
	return job >= JT_RUNE_KNIGHT && job <= JT_MADOGEAR_B;
}

// OFFSET: 0x0042EB80
// FUNCTION: fn_01486
CCharMTInfo::CCharMTInfo()
{
	m_attackedMTInfo = 0;
}

// OFFSET: 0x0042ECAA
// FUNCTION: fn_01490
CCharMTInfo::~CCharMTInfo()
{
}

// OFFSET: 0x0042F07D
// FUNCTION: fn_01494
void CCharMTInfo::Init()
{
	m_attackMotionTime.clear();
	std::pair<bool, std::string> ret = this->LoadAttackMTInfo();
	if (!ret.first)
	{
		MessageBoxA(NULL, ret.second.c_str(), "LoadAttackMTInfo", MB_OK);
		ExitProcess(0);
	}
}

// OFFSET: 0x0042F0DB
// FUNCTION: fn_01495
std::pair<bool, std::string> CCharMTInfo::LoadAttackMTInfo()
{
	FILE* fp = fopen(g_pathData.SetFileName("AttackMotionTimeInfo.scp"), "r");
	if (fp == NULL)
		return std::make_pair(false, "[AttackMotionTimeInfo.scp]\nfile open error");

	while (!feof(fp))
	{
		char buf[1024] = { 0 };
		if (fgets(buf, sizeof(buf), fp) == NULL)
			continue;
		if (strlen(buf) == 0)
			continue;

		char* token = strtok(buf, " \t\n\0");
		if (token == NULL)
			continue;
		if (strstr(token, "//") != NULL)
			continue;

		if (strcmp(token, "ITEMCLASS") == 0)
		{
			while ((token = strtok(NULL, " \t\n\0")) != NULL)
				m_itemClassList.push_back(atoi(token));
			continue;
		}

		if (m_itemClassList.size() == 0)
			return std::make_pair(false, "[AttackMotionTimeInfo.scp]\n need ITEMCLASS");

		int job = g_monParameter.GetJobID(token);
		if (job == -1)
			return std::make_pair(false,
				std::string("[AttackMotionTimeInfo.scp]\nInvalid Job :") + std::string(token));

		token = strtok(NULL, " \t\n\0");
		int i = 0;
		while (token != NULL)
		{
			m_attackMotionTime[job][m_itemClassList[i++]] = atoi(token);
			token = strtok(NULL, " \t\n\0");
		}
	}

	fclose(fp);
	return std::make_pair(true, "good");
}

void CCharMTInfo::LoadAttackedMTInfo()
{
}

// OFFSET: 0x0042ED31
// FUNCTION: fn_01492
int CCharMTInfo::GetAttackMT(unsigned long job, unsigned long itemClass)
{
	std::map<unsigned long, std::map<int, int> >::iterator iter = m_attackMotionTime.find(this->GetJobType(job));
	if (iter == m_attackMotionTime.end())
		return -1;

	std::map<int, int>& motionTime = iter->second;
	std::map<int, int>::iterator mt = motionTime.find(itemClass);
	if (mt == motionTime.end())
		return -1;
	return mt->second;
}

int CCharMTInfo::GetAttackedMT(unsigned long job)
{
	return m_attackedMTInfo;
}

// OFFSET: 0x0042EDA0
// FUNCTION: fn_01493
unsigned long CCharMTInfo::GetJobType(unsigned long job)
{
	switch (job)
	{
	case JT_SWORDMAN:
	case JT_SWORDMAN_H:
	case JT_SWORDMAN_B:
		return JT_SWORDMAN;
	case JT_MAGICIAN:
	case JT_MAGICIAN_H:
	case JT_MAGICIAN_B:
		return JT_MAGICIAN;
	case JT_ARCHER:
	case JT_ARCHER_H:
	case JT_ARCHER_B:
		return JT_ARCHER;
	case JT_ACOLYTE:
	case JT_ACOLYTE_H:
	case JT_ACOLYTE_B:
		return JT_ACOLYTE;
	case JT_MERCHANT:
	case JT_MERCHANT_H:
	case JT_MERCHANT_B:
		return JT_MERCHANT;
	case JT_THIEF:
	case JT_THIEF_H:
	case JT_THIEF_B:
		return JT_THIEF;
	case JT_KNIGHT:
	case JT_KNIGHT_H:
	case JT_KNIGHT_B:
		return JT_KNIGHT;
	case JT_PRIEST:
	case JT_PRIEST_H:
	case JT_PRIEST_B:
		return JT_PRIEST;
	case JT_WIZARD:
	case JT_WIZARD_H:
	case JT_WIZARD_B:
		return JT_WIZARD;
	case JT_BLACKSMITH:
	case JT_BLACKSMITH_H:
	case JT_BLACKSMITH_B:
		return JT_BLACKSMITH;
	case JT_HUNTER:
	case JT_HUNTER_H:
	case JT_HUNTER_B:
		return JT_HUNTER;
	case JT_ASSASSIN:
	case JT_ASSASSIN_H:
	case JT_ASSASSIN_B:
		return JT_ASSASSIN;
	case JT_CRUSADER:
	case JT_CRUSADER_H:
	case JT_CRUSADER_B:
		return JT_CRUSADER;
	case JT_MONK:
	case JT_MONK_H:
	case JT_MONK_B:
		return JT_MONK;
	case JT_SAGE:
	case JT_SAGE_H:
	case JT_SAGE_B:
		return JT_SAGE;
	case JT_ROGUE:
	case JT_ROGUE_H:
	case JT_ROGUE_B:
		return JT_ROGUE;
	case JT_ALCHEMIST:
	case JT_ALCHEMIST_H:
	case JT_ALCHEMIST_B:
		return JT_ALCHEMIST;
	case JT_BARD:
	case JT_BARD_H:
	case JT_BARD_B:
		return JT_BARD;
	case JT_DANCER:
	case JT_DANCER_H:
	case JT_DANCER_B:
		return JT_DANCER;
	case JT_NOVICE:
	case JT_SUPERNOVICE:
	case JT_NOVICE_H:
	case JT_NOVICE_B:
	case JT_SUPERNOVICE_B:
	case JT_SUPERNOVICE2:
	case JT_SUPERNOVICE2_B:
		return JT_NOVICE;
	case JT_DO_SUMMONER:
	case JT_DO_SUMMONER_B:
		return JT_DO_SUMMONER;
	case JT_GUNSLINGER:
	case JT_GUNSLINGER_B:
		return JT_GUNSLINGER;
	case JT_2004_JOB_LAST:
	case JT_REBELLION_B:
		return JT_2004_JOB_LAST;
	case JT_TAEKWON:
	case JT_TAEKWON_B:
		return JT_TAEKWON;
	case JT_STAR:
	case JT_STAR_B:
		return JT_STAR;
	case JT_LINKER:
	case JT_LINKER_B:
		return JT_LINKER;
	case JT_NINJA:
	case JT_NINJA_B:
		return JT_NINJA;
	case JT_KAGEROU:
	case JT_KAGEROU_B:
		return JT_KAGEROU;
	case JT_OBORO:
	case JT_OBORO_B:
		return JT_OBORO;
	case JT_STAR_EMPEROR:
	case JT_STAR_EMPEROR_B:
		return JT_STAR_EMPEROR;
	case JT_SOUL_REAPER:
	case JT_SOUL_REAPER_B:
		return JT_SOUL_REAPER;
	}

	if (IsThirdJob(job))
		return GetThirdJobGroup(job);
	return job;
}

