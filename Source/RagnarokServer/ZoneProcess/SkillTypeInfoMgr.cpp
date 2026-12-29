// CSkillTypeInfoMgr (SkillTypeInfoMgr.obj): the skill types by skill ID, the skill trees (SkillTree.txt,
// SkillTree_ThirdJob.txt, GDSkillTree.txt, SKTree_Homun.txt, SKTree_Merce.txt) and the skill delay tables. Written from
// the base build's code; names of locals and parameters are ours.
#include "AegisChanges.h"
#include <winsock2.h>
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <map>
#include "SkillTypeInfoMgr.h"
#include "ThreadText.h"
#include "BuffInfoMgr.h"
#include "SkillTypeInfo.h"
#include "SkillTypeInfo2.h"
#include "SkillID.h"
#include "SKILLINFO.h"
#include "HomunDataStuff.h"
#include "SkillScriptHandler.h"
#include "ScriptFileName.h"
#include "Path.h"
#include "MonParameterMgr.h"
#include "CharacterMgr.h"
#include "ZoneEnums.h"
#include "Skills/SK_SC_AUTOSHADOWSPELL.h"

extern CPathData g_pathData;

CSkillTypeInfoMgr g_skillTypeInfoMgr;



// OFFSET: 0x00679973
// FUNCTION: fn_15847
CSkillTypeInfoMgr::CSkillTypeInfoMgr()
{
}

// OFFSET: 0x006799D7
// FUNCTION: fn_15848
CSkillTypeInfoMgr::~CSkillTypeInfoMgr()
{
	Reset();
}

// OFFSET: 0x0067A1EF
// FUNCTION: fn_15870
void CSkillTypeInfoMgr::Init()
{
	Reset();
	SetSKTyepBase();
	LoadSKInfoFromDB();
	const FUNC_RESULT skillTree = LoadSkillTree(g_pathData.SetFileName("SkillTree.txt"));
	if (std::get<0>(skillTree) != true)
	{
		MessageBoxA(NULL, FuncResultText(skillTree), "CSkillTypeInfoMgr::Init", MB_OK);
		ExitProcess(0);
		return;
	}
	const FUNC_RESULT thirdJobTree = LoadSkillTree(g_pathData.SetFileName("SkillTree_ThirdJob.txt"));
	if (std::get<0>(thirdJobTree) != true)
	{
		MessageBoxA(NULL, FuncResultText(thirdJobTree), "CSkillTypeInfoMgr::Init", MB_OK);
		ExitProcess(0);
		return;
	}
	if (!LoadGDSkillTree())
		ExitProcess(0);
	if (!LoadSKTree_Homun(g_pathData.SetFileName("SKTree_Homun.txt")))
		ExitProcess(0);
	if (!LoadSKTree_Merce(g_pathData.SetFileName("SKTree_Merce.txt")))
		ExitProcess(0);
	LoadSkillDelay(g_pathData.SetFileName(".\\Skill\\SkillSinglePostDelay.txt"), &CSkillTypeInfo::SetSinglePostDelay);
	LoadSkillDelay(g_pathData.SetFileName(".\\Skill\\SkillGlobalPostDelay.txt"), &CSkillTypeInfo::SetGlobalPostDelay);
	LoadSkillDelay(g_pathData.SetFileName(".\\Skill\\SkillCastFixedDelay.txt"), &CSkillTypeInfo::SetCastFixedDelay);
	LoadSkillDelay(g_pathData.SetFileName(".\\Skill\\SkillCastStatDelay.txt"), &CSkillTypeInfo::SetCastStatDelay);
	SK_SC_AUTOSHADOWSPELL* autoShadowSpell = (SK_SC_AUTOSHADOWSPELL*)SearchSkillTypeInfo(SKID_SC_AUTOSHADOWSPELL);
	if (autoShadowSpell == NULL)
	{
		MessageBoxA(NULL, "SC_AUTOSHADOWSPELL error!! Check fileName", "SC_AUTOSHADOWSPELL", MB_OK);
		ExitProcess(0);
		return;
	}
	autoShadowSpell->LoadAllowSkillListFile();
}

// OFFSET: 0x0067C0D0
// FUNCTION: fn_15888
void CSkillTypeInfoMgr::Reset()
{
	std::map<unsigned short, CSkillTypeInfo*>::iterator iter = m_skillMap.begin();
	while (iter != m_skillMap.end())
	{
		delete iter->second;
		iter = m_skillMap.erase(iter);
	}

	for (std::map<short, std::map<unsigned short, std::map<unsigned short, int> > >::iterator job = m_skillTreeInfo.begin();
		job != m_skillTreeInfo.end(); ++job)
	{
		job->second.erase(job->second.begin(), job->second.end());
		job->second.clear();
	}
	m_skillTreeInfo.erase(m_skillTreeInfo.begin(), m_skillTreeInfo.end());

	for (std::map<unsigned short, std::map<unsigned short, int> >::iterator skill = m_GDSkillTreeInfo.begin();
		skill != m_GDSkillTreeInfo.end(); ++skill)
		skill->second.clear();
	m_GDSkillTreeInfo.clear();

	for (std::map<short, std::map<unsigned short, std::map<unsigned short, int> > >::iterator job = m_SKTree_Homun.begin();
		job != m_SKTree_Homun.end(); ++job)
		job->second.clear();
	m_SKTree_Homun.clear();
}

// OFFSET: 0x00679DCD
// FUNCTION: fn_15859
unsigned short CSkillTypeInfoMgr::GetSKID(const char* name) const
{
	std::map<std::string, unsigned short>::const_iterator iter = m_skillNameMap.find(name);
	if (iter != m_skillNameMap.end())
		return iter->second;
	return 0;
}

// OFFSET: 0x0067AD27
// FUNCTION: fn_15883
void CSkillTypeInfoMgr::LoadSKInfoFromDB()
{
	for (std::map<std::string, unsigned short>::iterator iter = m_skillNameMap.begin(); iter != m_skillNameMap.end(); ++iter)
	{
		CSkillTypeInfo* info = SearchSkillTypeInfo(iter->second);
		if (info != NULL)
			info->SetName(iter->first.c_str());
	}
}

// OFFSET: 0x0067C1D4
// FUNCTION: fn_15890
int CSkillTypeInfoMgr::SendMsg(CCharacter* sender, int SKID, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo* info = SearchSkillTypeInfo((unsigned short)SKID);
	if (info != NULL)
		return info->OnMsg(sender, (unsigned short)SKID, MsgID, skLevel, targetID, par3 , par4);
	return 0;
}

// OFFSET: 0x0067C1AA
// FUNCTION: fn_15889
CSkillTypeInfo* CSkillTypeInfoMgr::SearchSkillTypeInfo(unsigned short SKID) const
{
	std::map<unsigned short, CSkillTypeInfo*>::const_iterator iter = m_skillMap.find(SKID);
	if (iter != m_skillMap.end())
		return iter->second;
	return NULL;
}

// OFFSET: 0x00679F1B
// FUNCTION: fn_15864
short CSkillTypeInfoMgr::GetSkillSPCost(unsigned short SKID, short level)
{
	CSkillTypeInfo* info = SearchSkillTypeInfo(SKID);
	if (info != NULL)
		return info->GetSPCost(level);
	return 0;
}

// OFFSET: 0x00679EE1
// FUNCTION: fn_15862
char* CSkillTypeInfoMgr::GetSkillName(unsigned short SKID)
{
	CSkillTypeInfo* info = SearchSkillTypeInfo(SKID);
	if (info != NULL)
		return info->GetName();
	return NULL;
}

// OFFSET: 0x0067A634
// FUNCTION: fn_15879
bool CSkillTypeInfoMgr::IsNextLevelUpgradable(unsigned short SKID, short level, short job)
{
	CSkillTypeInfo* info = SearchSkillTypeInfo(SKID);
	if (info != NULL)
	{
		if (IsGuildSkill(SKID))
		{
			if (info->IsAvailableJob(job))
				return info->IsNextLevelUpgradable(level, (char)job);
		}
		else if (IsAvailableJob(job, SKID))
			return info->IsNextLevelUpgradable(level, (char)job);
	}
	return false;
}

// OFFSET: 0x00679EFD
// FUNCTION: fn_15863
int CSkillTypeInfoMgr::GetSkillPattern(unsigned short SKID)
{
	CSkillTypeInfo* info = SearchSkillTypeInfo(SKID);
	if (info != NULL)
		return info->GetPattern();
	return -1;
}

// OFFSET: 0x0067A435
// FUNCTION: fn_15872
bool CSkillTypeInfoMgr::IsThirdSkill(int in_SKID) const
{
	// the Star Emperor's, the Soul Reaper's and 5072, 5073 too
	if ((in_SKID > 2000 && in_SKID < 2532) || (in_SKID > 5000 && in_SKID < 5016) || (in_SKID >= 2574 && in_SKID <= 2595)
		|| (in_SKID >= 2596 && in_SKID <= 2612) || in_SKID == SKID_AB_VITUPERATUM || in_SKID == SKID_AB_CONVENIO)
		return true;
	return false;
}

// OFFSET: 0x0067A48B
// FUNCTION: fn_15873
bool CSkillTypeInfoMgr::IsFourthSkill(int in_SKID) const
{
	return in_SKID >= 5201 && in_SKID <= 5388;
}

// FOLDED: fn_01348
bool CSkillTypeInfoMgr::IsSpellConditionSkill(int in_SKID) const
{
	return false;
}

// OFFSET: 0x0067AA91
// FUNCTION: fn_15881
bool CSkillTypeInfoMgr::IsWarlockSkill(int in_SKID) const
{
	if (in_SKID >= 2201 && in_SKID <= 2232)
		return true;
	if (in_SKID == SKID_WL_TELEKINESIS_INTENSE)
		return true;
	return false;
}

// OFFSET: 0x00679D86
// FUNCTION: fn_15858
int CSkillTypeInfoMgr::GetSKClass(int SKID) const
{
	if (SKID >= 8001 && SKID <= 8044)
		return 1;  // homunculus
	if (SKID >= 8201 && SKID <= 8241)
		return 3;  // mercenary
	if (SKID >= 8401 && SKID <= 8457)
		return 4;  // elemental
	if (SKID >= 10000)
		return 2;  // guild
	return 0;
}

// OFFSET: 0x00679AAD
// FUNCTION: fn_15850
void CSkillTypeInfoMgr::AddSkill(CCharacter* ch, short job)
{
	for (std::map<unsigned short, CSkillTypeInfo*>::iterator iter = m_skillMap.begin(); iter != m_skillMap.end(); ++iter)
	{
		const unsigned short skid = iter->first;
		if (skid >= 5390 || !IsAvailableJob(job, skid))  // 0x679aad
			continue;

		SKILLINFO info;
		info.SKID = skid;
		char* name = GetSkillName(skid);
		if (name == NULL)
			continue;
		memcpy_s(info.skillName, sizeof(info.skillName), name, sizeof(info.skillName));
		info.level = 0;
		info.spcost = GetSkillSPCost(info.SKID, info.level);
		info.upgradable = IsNextLevelUpgradable(info.SKID, info.level, job);
		info.type = g_skillTypeInfoMgr.GetType(info.SKID);
		info.attackRange = g_skillTypeInfoMgr.GetAttackRange(info.SKID, info.level);
		CCharacterMgr::GetObj()->SendMsg(NULL, ch, CM_ADDSKILL, (int)&info, 0, 0 , MSGpar::CVar());
	}
}

// OFFSET: 0x00679BA6
// FUNCTION: fn_15851
void CSkillTypeInfoMgr::AddSkill_Homun(CCharacter* ch, short job)
{
	std::map<unsigned short, CSkillTypeInfo*>::iterator iter;
	for (iter = m_skillMap.begin(); iter != m_skillMap.end(); ++iter)
	{
		if (iter->first > 8000 && iter->first < 8045 && IsAvailableJob(job, iter->first))
		{
			HO_SKINFO info;
			info.level = 0;
			info.type = 0;
			CCharacterMgr::GetObj()->SendMsg(NULL, ch, CM_ADDSKILL, iter->first, (int)&info, 0 , MSGpar::CVar());
		}
	}
}

// OFFSET: 0x00679FC1
// FUNCTION: fn_15867
int CSkillTypeInfoMgr::GetType(unsigned short SKID)
{
	CSkillTypeInfo* info = SearchSkillTypeInfo(SKID);
	if (info != NULL)
		return info->GetType();
	return 0;
}

// OFFSET: 0x00679C4C
// FUNCTION: fn_15853
short CSkillTypeInfoMgr::GetAttackRange(unsigned short SKID, int level)
{
	CSkillTypeInfo* info = SearchSkillTypeInfo(SKID);
	if (info != NULL)
		return info->GetAttackRange(level);
	return 0;
}

// OFFSET: 0x00679D68
// FUNCTION: fn_15857
int CSkillTypeInfoMgr::GetProperty(unsigned short SKID)
{
	CSkillTypeInfo* info = SearchSkillTypeInfo(SKID);
	if (info != NULL)
		return info->GetProperty();
	return 0;
}

// OFFSET: 0x00679CB5
// FUNCTION: fn_15855
unsigned long CSkillTypeInfoMgr::GetFlag(unsigned short SKID)
{
	CSkillTypeInfo* info = SearchSkillTypeInfo(SKID);
	if (info != NULL)
		return info->GetFlag();
	return 0;
}

// SkillTree.txt: per job `NAME { SKID begin [JOBLEVEL n] [LOWERSKID level]... end ... }`, or `Inherit JOB FIRSTJOB`
static const char g_stimFile[] = "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skilltypeinfomgr.cpp";

// OFFSET: 0x0067B70E
// FUNCTION: fn_15887
FUNC_RESULT CSkillTypeInfoMgr::LoadSkillTree(const char* fileName)
{
	FILE* fp = fopen(fileName, "r");
	if (fp == NULL)
	{
		return FUNC_RESULT(false, ThreadText("error!! Check fileName : %s", fileName), g_stimFile, 0x1d4);
	}

	char buf[256] = { 0 };
	std::map<unsigned short, std::map<unsigned short, int> > skillTree;
	std::map<unsigned short, int> lowerSkill;

	while (!feof(fp))
	{
		fscanf(fp, "%s", buf);
		if (strstr(buf, "//") != NULL)
		{
			fgets(buf, 256, fp);
			continue;
		}
		if (strcmp(buf, "#END") == 0)
			break;

		if (strcmp(buf, "Inherit") == 0)
		{
			fscanf(fp, "%s", buf);
			short job = (short)g_monParameter.GetJobID(buf);
			fscanf(fp, "%s", buf);
			short firstJob = (short)g_monParameter.GetJobID(buf);
			if (job == -1 || firstJob == -1)
			{
				fclose(fp);
				return FUNC_RESULT(false, ThreadText("error!! Skill Tree!! Inherit!! (Name:%s)", buf), g_stimFile, 0x1fe);
			}
			InheritFirstJobSkill(job, firstJob);
			fgets(buf, 256, fp);
			continue;
		}

		short job = (short)g_monParameter.GetJobID(buf);
		if (job == -1)
		{
			fclose(fp);
			return FUNC_RESULT(false, ThreadText("error!! Skill Tree!! (Name:%s)", buf), g_stimFile, 0x211);
		}
		skillTree.erase(skillTree.begin(), skillTree.end());

		fscanf(fp, "%s", buf);
		while (strstr(buf, "//") != NULL && !feof(fp))
		{
			fgets(buf, 256, fp);
			fscanf(fp, "%s", buf);
		}

		if (strcmp(buf, "{") == 0)
		{
			while (!feof(fp))
			{
				fscanf(fp, "%s", buf);
				while (strstr(buf, "//") != NULL && !feof(fp))
				{
					fgets(buf, 256, fp);
					fscanf(fp, "%s", buf);
				}
				if (strcmp(buf, "}") == 0)
					break;

				unsigned short SKID = GetSKID(buf);
				if (SKID == 0)
				{
					fclose(fp);
					return FUNC_RESULT(false, ThreadText("error!! Skill Tree!! (Name:%s)", buf), g_stimFile, 0x241);
				}

				fscanf(fp, "%s", buf);
				while (strstr(buf, "//") != NULL && !feof(fp))
				{
					fgets(buf, 256, fp);
					fscanf(fp, "%s", buf);
				}
				if (strcmp(buf, "begin") != 0)
				{
					fclose(fp);
					return FUNC_RESULT(false, ThreadText("error!! Skill Tree!! (Name:%s)", buf), g_stimFile, 0x252);
				}

				lowerSkill.erase(lowerSkill.begin(), lowerSkill.end());
				CSkillTypeInfo* info = SearchSkillTypeInfo(SKID);
				while (!feof(fp))
				{
					fscanf(fp, "%s", buf);
					while (strstr(buf, "//") != NULL && !feof(fp))
					{
						fgets(buf, 256, fp);
						fscanf(fp, "%s", buf);
					}
					if (strcmp(buf, "end") == 0)
						break;

					if (strcmp(buf, "JOBLEVEL") == 0)
					{
						fscanf(fp, "%s", buf);
						const int joblevel = atoi(buf);
						info->SetAvailableJobLevel(joblevel, job);
					}
					else
					{
						unsigned short lowerSKID = GetSKID(buf);
						if (lowerSKID == 0)
						{
							fclose(fp);
							return FUNC_RESULT(false, ThreadText("error!! Skill Tree!! (Name:%s)", buf), g_stimFile, 0x272);
						}
						fscanf(fp, "%s", buf);
						std::map<unsigned short, int>::value_type lower(lowerSKID, atoi(buf));
						lowerSkill.insert(lower);
					}
				}

				if (SKID < 572 || SKID > 575)
					skillTree.insert(std::make_pair(SKID, lowerSkill));
			}
		}

		m_skillTreeInfo.insert(std::make_pair(job, skillTree));
	}

	fclose(fp);
	return FUNC_RESULT(true, std::string("sucess"), g_stimFile, 0x285);
}

// GDSkillTree.txt: `SKID begin [LOWERSKID level]... end`
// OFFSET: 0x0067AAB4
// FUNCTION: fn_15882
int CSkillTypeInfoMgr::LoadGDSkillTree()
{
	FILE* fp = fopen(g_pathData.SetFileName("GDSkillTree.txt"), "r");
	if (fp == NULL)
	{
		MessageBoxA(NULL, "File not found! (GDSkillTree.txt)", "error", MB_OK);
		return 0;
	}

	int depth = 0;
	unsigned short SKID;
	std::map<unsigned short, int> lowerSkill;
	char msg[256];
	char buf[256];

	while (fscanf(fp, "%s", buf) != EOF)
	{
		if (strstr(buf, "//") != NULL)
		{
			fgets(buf, 256, fp);
		}
		else if (strcmp(buf, "begin") == 0)
		{
			if (depth > 0)
			{
				MessageBoxA(NULL, "syntax error!", "GuildSkill Tree", MB_OK);
				return 0;
			}
			++depth;
			lowerSkill.clear();
		}
		else if (strcmp(buf, "end") == 0)
		{
			if (depth <= 0)
			{
				MessageBoxA(NULL, "syntax error!", "GuildSkill Tree", MB_OK);
				return 0;
			}
			--depth;
			m_GDSkillTreeInfo.insert(std::make_pair(SKID, lowerSkill));
		}
		else if (depth == 0)
		{
			SKID = GetSKID(buf);
			if (SKID == 0)
			{
				sprintf_s(msg, 256, "not exist SKID!! (%s)", buf);
				MessageBoxA(NULL, msg, "GuildSkill Tree", MB_OK);
				return 0;
			}
		}
		else
		{
			unsigned short id = GetSKID(buf);
			if (id == 0)
			{
				sprintf_s(msg, 256, "not exist lowerSKID!! (%s)", buf);
				MessageBoxA(NULL, msg, "GuildSkill Tree", MB_OK);
				return 0;
			}
			fscanf(fp, "%s", buf);
			std::map<unsigned short, int>::value_type lower(id, atoi(buf));
			lowerSkill.insert(lower);
		}
	}

	fclose(fp);
	return 1;
}

// SKTree_Homun.txt: per homunculus `JOB { SKID begin [LEVEL n] [LOWERSKID level]... end ... }`, `inherit JOB PREJOB`
// OFFSET: 0x0067AD72
// FUNCTION: fn_15884
int CSkillTypeInfoMgr::LoadSKTree_Homun(const char* fileName)
{
	FILE* fp = fopen(fileName, "r");
	if (fp == NULL)
	{
		char msg[256];
		sprintf_s(msg, 256, "File not found! (%s)", fileName);
		MessageBoxA(NULL, msg, "BOOL CSkillTypeInfoMgr :: LoadSKTree_Homun()", MB_OK);
		return FALSE;
	}

	BOOL result = TRUE;
	int braceDepth = 0;
	int beginDepth = 0;
	short job;
	unsigned short SKID = 0;  // 0x67ae01
	std::map<unsigned short, std::map<unsigned short, int> > skillTree;
	std::map<unsigned short, int> lowerSkill;
	char msg[256];
	char buf[256];

	while (fscanf(fp, "%s", buf) != EOF)
	{
		if (strstr(buf, "//") != NULL)
		{
			fgets(buf, 256, fp);
			continue;
		}

		if (strcmp(buf, "{") == 0)
		{
			++braceDepth;
			skillTree.clear();
		}
		else if (strcmp(buf, "}") == 0)
		{
			--braceDepth;
			m_SKTree_Homun.insert(std::make_pair(job, skillTree));
		}
		else if (strcmp(buf, "begin") == 0)
		{
			++beginDepth;
			lowerSkill.clear();
		}
		else if (strcmp(buf, "end") == 0)
		{
			--beginDepth;
			skillTree.insert(std::make_pair(SKID, lowerSkill));
		}
		else
		{
			if (strcmp(buf, "inherit") == 0)
			{
				if (fscanf(fp, "%s", buf) == EOF)
				{
					result = FALSE;
					break;
				}
				int inheritJob = g_monParameter.GetJobID(buf);
				if (inheritJob == -1)
				{
					sprintf_s(msg, 256, "not exist this job! (%s)", buf);
					MessageBoxA(NULL, msg, "HOMUN_SKTree", MB_OK);
					result = FALSE;
					break;
				}
				if (fscanf(fp, "%s", buf) == EOF)
				{
					result = FALSE;
					break;
				}
				int preJob = g_monParameter.GetJobID(buf);
				if (preJob == -1)
				{
					sprintf_s(msg, 256, "not exist this job! (%s)", buf);
					MessageBoxA(NULL, msg, "HOMUN_SKTree", MB_OK);
					result = FALSE;
					break;
				}
				InheritPreJobSkill_HO(inheritJob, preJob);
			}

			if (braceDepth == 0)
			{
				job = (short)g_monParameter.GetJobID(buf);
				if (job == -1)
				{
					sprintf_s(msg, 256, "not exist this job! (%s)", buf);
					MessageBoxA(NULL, msg, "HOMUN_SKTree", MB_OK);
					result = FALSE;
					break;
				}
			}
			else if (beginDepth == 0)
			{
				SKID = GetSKID(buf);
				if (SKID == 0)
				{
					sprintf_s(msg, 256, "not exist SKID!! (%s)", buf);
					MessageBoxA(NULL, msg, "HOMUN_SKTree", MB_OK);
					result = FALSE;
					break;
				}
			}
			else if (strcmp(buf, "LEVEL") == 0)
			{
				fscanf(fp, "%s", buf);
				const unsigned short cLevel = (unsigned short)atoi(buf);
				SKID_CLEVEL value;
				value.SKID = SKID;
				value.cLevel = cLevel;
				std::multimap<short, SKID_CLEVEL>::iterator it = m_SKTree_Homun_ByCLevel.insert(std::make_pair(job, value));
				if (it == m_SKTree_Homun_ByCLevel.end())
				{
					sprintf_s(msg, 256, "cannot Make SKTree SKID!! (%d)", SKID);
					MessageBoxA(NULL, msg, "HOMUN_SKTree", MB_OK);
					result = FALSE;
				}
			}
			else
			{
				unsigned short lowerSKID = GetSKID(buf);
				if (lowerSKID == 0)
				{
					sprintf_s(msg, 256, "not exist lowerSKID!! (%s)", buf);
					MessageBoxA(NULL, msg, "HOMUN_SKTree", MB_OK);
					result = FALSE;
					break;
				}
				fscanf(fp, "%s", buf);
				std::map<unsigned short, int>::value_type lower(lowerSKID, atoi(buf));
				lowerSkill.insert(lower);
			}
		}
	}

	fclose(fp);
	return result;
}

// SKTree_Merce.txt: per mercenary `JOB { [SKID level]... }`
// OFFSET: 0x0067B2F0
// FUNCTION: fn_15885
int CSkillTypeInfoMgr::LoadSKTree_Merce(const char* fileName)
{
	FILE* fp = fopen(fileName, "r");
	if (fp == NULL)
	{
		char msg[256];
		sprintf_s(msg, 256, "File not found! (%s)", fileName);
		MessageBoxA(NULL, msg, "BOOL CSkillTypeInfoMgr :: LoadSKTree_Merce()", MB_OK);
		return FALSE;
	}

	BOOL result = TRUE;
	short depth = 0;
	short job;
	std::map<unsigned short, int> skillTree;
	char msg[256];
	char buf[256];

	while (fscanf(fp, "%s", buf) != EOF)
	{
		if (strstr(buf, "//") != NULL)
		{
			fgets(buf, 256, fp);
			continue;
		}

		if (strcmp(buf, "{") == 0)
		{
			++depth;
			skillTree.clear();
		}
		else if (strcmp(buf, "}") == 0)
		{
			--depth;
			m_SKTree_Merce.insert(std::make_pair(job, skillTree));
		}
		else if (depth == 0)
		{
			job = (short)g_monParameter.GetJobID(buf);
			if (job == -1)
			{
				sprintf_s(msg, 256, "not exist this job! (%s)", buf);
				MessageBoxA(NULL, msg, "Merce_SKTree", MB_OK);
				result = FALSE;
				break;
			}
		}
		else
		{
			unsigned short SKID = GetSKID(buf);
			if (SKID == 0)
			{
				sprintf_s(msg, 256, "not exist lowerSKID!! (%s)", buf);
				MessageBoxA(NULL, msg, "Merce_SKTree", MB_OK);
				result = FALSE;
				break;
			}
			fscanf(fp, "%s", buf);
			std::map<unsigned short, int>::value_type skill(SKID, atoi(buf));
			skillTree.insert(skill);
		}
	}

	fclose(fp);
	return result;
}

// OFFSET: 0x0067A4A5
// FUNCTION: fn_15874
int CSkillTypeInfoMgr::IsAvailableJob(short job, unsigned short SKID)
{
	switch (GetSKClass(SKID))
	{
	case 0:
		{
			std::map<short, std::map<unsigned short, std::map<unsigned short, int> > >::iterator tree = m_skillTreeInfo.find(job);
			if (tree == m_skillTreeInfo.end())
				return FALSE;
			std::map<unsigned short, std::map<unsigned short, int> >::iterator node = tree->second.find(SKID);
			if (node != tree->second.end())
				return TRUE;
			break;
		}
	case 1:
		{
			std::map<short, std::map<unsigned short, std::map<unsigned short, int> > >::iterator tree = m_SKTree_Homun.find(job);
			if (tree == m_SKTree_Homun.end())
				return FALSE;
			std::map<unsigned short, std::map<unsigned short, int> >& skills = tree->second;
			std::map<unsigned short, std::map<unsigned short, int> >::iterator node = skills.find(SKID);
			if (node != skills.end())
				return TRUE;
			break;
		}
	}
	return FALSE;
}

// OFFSET: 0x0067A572
// FUNCTION: fn_15876
int CSkillTypeInfoMgr::IsConditionalSkill(short job, unsigned short SKID)
{
	if (IsGuildSkill(SKID))
	{
		std::map<unsigned short, std::map<unsigned short, int> >::iterator skill = m_GDSkillTreeInfo.find(SKID);
		if (skill != m_GDSkillTreeInfo.end())
			return skill->second.size() != 0;
	}
	else
	{
		CSkillTypeInfo* info = SearchSkillTypeInfo(SKID);
		if (info->GetAvailableJobLevel() != 0)
			return TRUE;
		std::map<short, std::map<unsigned short, std::map<unsigned short, int> > >::iterator tree = m_skillTreeInfo.find(job);
		if (tree != m_skillTreeInfo.end())
		{
			std::map<unsigned short, std::map<unsigned short, int> >::iterator skill = tree->second.find(SKID);
			if (skill != tree->second.end() && skill->second.size() != 0)
				return TRUE;
		}
	}
	return FALSE;
}

// OFFSET: 0x0067A515
// FUNCTION: fn_15875
int CSkillTypeInfoMgr::IsConditionSkill_HO(short job, unsigned short SKID)
{
	std::map<short, std::map<unsigned short, std::map<unsigned short, int> > >::iterator tree = m_SKTree_Homun.find(job);
	if (tree != m_SKTree_Homun.end())
	{
		std::map<unsigned short, std::map<unsigned short, int> >& skills = tree->second;
		std::map<unsigned short, std::map<unsigned short, int> >::iterator skill = skills.find(SKID);
		if (skill != skills.end() && skill->second.size() != 0)
			return TRUE;
	}
	if (GetCLevel_SKTreeHomun(job, SKID) != 0)
		return 1;
	return 0;
}

// OFFSET: 0x0067A601
// FUNCTION: fn_15877
int CSkillTypeInfoMgr::IsGuildSkill(int SKID)
{
	return SKID >= 10000;
}

// OFFSET: 0x00679CD2
// FUNCTION: fn_15856
std::map<unsigned short, int>* CSkillTypeInfoMgr::GetLowerSkillTreeInfo(short job, unsigned short SKID)
{
	if (IsGuildSkill(SKID))
	{
		std::map<unsigned short, std::map<unsigned short, int> >::iterator skill = m_GDSkillTreeInfo.find(SKID);
		if (skill != m_GDSkillTreeInfo.end())
			return &skill->second;
		return NULL;
	}

	switch (GetSKClass(SKID))
	{
	case 0:
		{
			std::map<short, std::map<unsigned short, std::map<unsigned short, int> > >::iterator tree = m_skillTreeInfo.find(job);
			if (tree != m_skillTreeInfo.end())
			{
				std::map<unsigned short, std::map<unsigned short, int> >& skills = tree->second;
				std::map<unsigned short, std::map<unsigned short, int> >::iterator skill = skills.find(SKID);
				if (skill != skills.end())
					return &skill->second;
			}
			break;
		}
	case 1:
		{
			std::map<short, std::map<unsigned short, std::map<unsigned short, int> > >::iterator tree = m_SKTree_Homun.find(job);
			if (tree != m_SKTree_Homun.end())
			{
				std::map<unsigned short, std::map<unsigned short, int> >& skills = tree->second;
				std::map<unsigned short, std::map<unsigned short, int> >::iterator skill = skills.find(SKID);
				if (skill != skills.end())
					return &skill->second;
			}
			break;
		}
	}
	return NULL;
}

// copies the first job's skills the job's own tree does not list
// OFFSET: 0x00679FDE
// FUNCTION: fn_15868
void CSkillTypeInfoMgr::InheritFirstJobSkill(short job, short firstJob)
{
	std::map<short, std::map<unsigned short, std::map<unsigned short, int> > >::iterator own = m_skillTreeInfo.find(job);
	std::map<short, std::map<unsigned short, std::map<unsigned short, int> > >::iterator first = m_skillTreeInfo.find(firstJob);
	if (first == m_skillTreeInfo.end())
		return;

	if (own == m_skillTreeInfo.end())
	{
		std::map<unsigned short, std::map<unsigned short, int> > skillTree;
		skillTree.erase(skillTree.begin(), skillTree.end());
		m_skillTreeInfo.insert(std::make_pair(job, skillTree));
		own = m_skillTreeInfo.find(job);
	}

	std::map<unsigned short, std::map<unsigned short, int> >::iterator skill = first->second.begin();
	while (skill != first->second.end())
	{
		if (own->second.find(skill->first) == own->second.end())
			own->second.insert(*skill);
		++skill;
	}
}

// OFFSET: 0x0067A0F0
// FUNCTION: fn_15869
void CSkillTypeInfoMgr::InheritPreJobSkill_HO(short job, short preJob)
{
	std::map<short, std::map<unsigned short, std::map<unsigned short, int> > >::iterator pre = m_SKTree_Homun.find(preJob);
	std::map<short, std::map<unsigned short, std::map<unsigned short, int> > >::iterator own = m_SKTree_Homun.find(job);
	if (pre == m_SKTree_Homun.end())
		return;

	if (own == m_SKTree_Homun.end())
	{
		std::map<unsigned short, std::map<unsigned short, int> > skillTree;
		skillTree.clear();
		m_SKTree_Homun.insert(std::make_pair(job, skillTree));
		own = m_SKTree_Homun.find(job);
	}

	std::map<unsigned short, std::map<unsigned short, int> >& ownTree = own->second;
	for (std::map<unsigned short, std::map<unsigned short, int> >::iterator skill = pre->second.begin();
		skill != pre->second.end(); ++skill)
	{
		if (ownTree.find(skill->first) == ownTree.end())
			ownTree.insert(*skill);
	}
}

// OFFSET: 0x00679C22
// FUNCTION: fn_15852
std::map<unsigned short, std::map<unsigned short, int> >* CSkillTypeInfoMgr::GetAllAvailableSkill(short job)
{
	std::map<short, std::map<unsigned short, std::map<unsigned short, int> > >::iterator tree = m_skillTreeInfo.find(job);
	if (tree != m_skillTreeInfo.end())
		return &tree->second;
	return NULL;
}

// the Ranger's warg skills (category 10)
// OFFSET: 0x00679E1F
// FUNCTION: fn_15860
std::map<int, int> GetSkillCategoryTbl()
{
	std::map<int, int> tbl;
	tbl.insert(std::pair<int, int>(SKID_RA_WUGSTRIKE, 10));
	tbl.insert(std::pair<int, int>(SKID_RA_WUGDASH, 10));
	tbl.insert(std::pair<int, int>(SKID_RA_WUGBITE, 10));
	return tbl;
}

// OFFSET: 0x0067A68D
// FUNCTION: fn_15880
int CSkillTypeInfoMgr::IsSkillCategory(unsigned short SKID, int category)
{
	switch (category)
	{
	case 0:
		if (SKID == SKID_HT_ANKLESNARE || SKID == SKID_HT_SKIDTRAP || SKID == SKID_HT_SANDMAN || SKID == SKID_HT_CLAYMORETRAP || SKID == SKID_HT_FREEZINGTRAP || SKID == SKID_HT_LANDMINE || SKID == SKID_HT_SHOCKWAVE
			|| SKID == SKID_HT_FLASHER || SKID == SKID_HT_TALKIEBOX || SKID == SKID_HT_BLASTMINE || SKID == SKID_MA_SKIDTRAP || SKID == SKID_MA_SANDMAN || SKID == SKID_MA_FREEZINGTRAP
			|| SKID == SKID_RA_MAGENTATRAP || SKID == SKID_RA_COBALTTRAP || SKID == SKID_RA_MAIZETRAP || SKID == SKID_RA_VERDURETRAP || SKID == SKID_RA_ELECTRICSHOCKER || SKID == SKID_RA_CLUSTERBOMB
			|| SKID == SKID_RA_FIRINGTRAP || SKID == SKID_RA_ICEBOUNDTRAP || SKID == SKID_GN_THORNS_TRAP)
			return TRUE;
		break;
	case 8:
		if (SKID == SKID_HT_BLASTMINE || SKID == SKID_HT_CLAYMORETRAP || SKID == SKID_HT_SANDMAN || SKID == SKID_HT_TALKIEBOX || SKID == SKID_RA_CLUSTERBOMB || SKID == SKID_RA_FIRINGTRAP || SKID == SKID_RA_ICEBOUNDTRAP)
			return TRUE;
		break;
	case 1:
		if (SKID == SKID_MG_COLDBOLT || SKID == SKID_MG_FIREBOLT || SKID == SKID_MG_LIGHTNINGBOLT)
			return TRUE;
		break;
	case 2:
		if (SKID == SKID_CG_MOONLIT)
			return TRUE;
		break;
	case 3:
		switch (SKID)
		{
		case SKID_BS_HILTBINDING:
		case SKID_BS_SKINTEMPER:
		case SKID_CR_TRUST:
		case SKID_SA_DRAGONOLOGY:
		case SKID_HP_MEDITATIO:
		case SKID_HW_SOULDRAIN:
		case SKID_HP_MANARECHARGE:
			return TRUE;
		}
		break;
	case 4:
		if ((SKID >= 0x163 && SKID <= 0x177) || (SKID >= 0x18d && SKID <= 0x195) || (SKID >= 0x198 && SKID <= 0x1d8)
			|| (SKID >= 0x1e0 && SKID <= 0x1e4) || (SKID >= 0xf8 && SKID <= 0x12f) || (SKID >= 0x1ed && SKID <= 0x150d))
			return TRUE;
		break;
	case 5:
		if ((SKID >= 0x178 && SKID <= 0x18c) || (SKID >= 0x196 && SKID <= 0x197) || (SKID >= 0x1db && SKID <= 0x1df)
			|| (SKID >= 0x1e5 && SKID <= 0x1eb) || (SKID >= 0xd2 && SKID <= 0xf7) || (SKID >= 0x130 && SKID <= 0x14a))
			return TRUE;
		break;
	case 6:
		if (SKID >= 0x8cf && SKID <= 0x8e3)
			return TRUE;
		break;
	case 7:
		switch (SKID)
		{
		case SKID_WZ_QUAGMIRE:
		case SKID_HT_SKIDTRAP:
		case SKID_HT_LANDMINE:
		case SKID_HT_ANKLESNARE:
		case SKID_HT_SHOCKWAVE:
		case SKID_HT_SANDMAN:
		case SKID_HT_FLASHER:
		case SKID_HT_FREEZINGTRAP:
		case SKID_HT_BLASTMINE:
		case SKID_HT_CLAYMORETRAP:
		case SKID_SA_VOLCANO:
		case SKID_SA_DELUGE:
		case SKID_SA_VIOLENTGALE:
		case SKID_HW_GRAVITATION:
		case SKID_NJ_SUITON:
		case SKID_SO_FIREWALK:
		case SKID_SO_ELECTRICWALK:
		case SKID_SO_VACUUM_EXTREME:
			return TRUE;
		}
		break;
	case 9:
		switch (SKID)
		{
		case 0x88:
		case 0x17b:
		case 0x7e6:
		case 0x7ed:
			return TRUE;
		}
		break;
	case 10:
		{
			static const std::map<int, int> Tbl = GetSkillCategoryTbl();
			std::map<int, int>::const_iterator iter = Tbl.find(SKID);
			if (iter != Tbl.end())
				return iter->second == 10;
		}
		break;
	case 11:  // 0x67aa1b
		if (SKID == SKID_RK_CRUSHSTRIKE)
			return TRUE;
		break;
	}
	return FALSE;
}

// OFFSET: 0x0067A3A3
// FUNCTION: fn_15871
bool CSkillTypeInfoMgr::InitSkillScript()
{
	CBinBuf binBuf;
	if (!binBuf.Load(GetScriptFileName(SCRIPT_FILE_SKILL_BIN)))
		return false;
	CSkillScriptHandler handler;
	if (!handler.Run(&binBuf))
		return false;
	if (!CSkillScriptHandler::RunLua())  // 0x67a404
		return false;
	return true;
}

// a delay table: per line a skill name, then the delay of each level; the last one stands for the levels after it
// OFFSET: 0x0067B592
// FUNCTION: fn_15886
void CSkillTypeInfoMgr::LoadSkillDelay(const char* fileName, void (CSkillTypeInfo::*setDelay)(short level, int delay))
{
	FILE* fp = fopen(fileName, "r");
	if (fp == NULL)
		return;

	char buf[1024] = { 0 };
	while (!feof(fp))
	{
		memset(buf, 0, sizeof(buf));
		fgets(buf, sizeof(buf), fp);
		char* token = strtok(buf, " \t\n");
		if (token == NULL)
			continue;
		unsigned short SKID = GetSKID(token);
		if (SKID == 0)
			continue;
		CSkillTypeInfo* info = SearchSkillTypeInfo(SKID);
		if (info == NULL)
			continue;

		int level = 1;
		int delay = 0;
		while ((token = strtok(NULL, " \t\n")) != NULL)
		{
			delay = atoi(token);
			(info->*setDelay)(level, delay);
			++level;
		}
		for (; level <= info->GetMaxLevel(); ++level)
			(info->*setDelay)(level, delay);
	}
	fclose(fp);
}

// OFFSET: 0x00679F3C
// FUNCTION: fn_15865
int CSkillTypeInfoMgr::GetSkillSinglePostDelay(unsigned short SKID, int level)
{
	CSkillTypeInfo* info = SearchSkillTypeInfo(SKID);
	if (info == NULL)
		return 0;
	return info->GetSinglePostDelay(level);
}

// OFFSET: 0x00679EC4
// FUNCTION: fn_15861
int CSkillTypeInfoMgr::GetSkillGlobalPostDelay(unsigned short SKID, int level)
{
	CSkillTypeInfo* info = SearchSkillTypeInfo(SKID);
	if (info == NULL)
		return 0;
	return info->GetGlobalPostDelay(level);
}

// OFFSET: 0x00679F58
// FUNCTION: fn_15866
bool CSkillTypeInfoMgr::GetSkillTypeInfo2_SkillData(unsigned short SKID, unsigned long infoType, short level, int& value)
{
	value = 0;
	CSkillTypeInfo* info = SearchSkillTypeInfo(SKID);
	if (info == NULL || info->GetVersion() != 2)
		return false;
	if (level < 1 || level > info->GetMaxLevel())
		return false;
	STRUCT_SK_INTVALUE* data = (STRUCT_SK_INTVALUE*)static_cast<CSkillTypeInfo2*>(info)->GetInfo(infoType);
	if (data == NULL)
		return false;
	value = (data)->value.GetValue(level - 1);  // 0x679f9b
	return true;
}

// OFFSET: 0x00679C6D
// FUNCTION: fn_15854
int CSkillTypeInfoMgr::GetCLevel_SKTreeHomun(short job, unsigned short SKID)
{
	std::pair<std::multimap<short, SKID_CLEVEL>::iterator, std::multimap<short, SKID_CLEVEL>::iterator> range
		= m_SKTree_Homun_ByCLevel.equal_range(job);
	for (std::multimap<short, SKID_CLEVEL>::iterator iter = range.first; iter != range.second; ++iter)
	{
		if (SKID == iter->second.SKID)
			return iter->second.cLevel;
	}
	return 0;
}

