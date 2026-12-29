// CMonParameterMgr: LTCG folds g_monParameter, the one object (ZoneProcess2nd.cpp's in the base build), in for
// `this`. Init reads the monsters' parameters (usp_getmonparameter, through MySTMTHandler, a statement that frees
// itself), their drops (Getmonmakingitem; item names through g_itpMgr), the event monsters' when g_isEventMonsterOn,
// and SpawnSetInfo.scp. The error log names the file and line.
#include "AegisChanges.h"
#include "MonParameterMgr.h"  // first: ODBC.h before windows.h
#include <stdio.h>
#include <string.h>
#include <memory>
#include "ITPMgr.h"
#include "FSMMgr.h"
#include "Path.h"
#include "DSNFiles.h"
#include "NCriticalErrorLog.h"
#include "CMonParameterFlagger.h"

extern char g_GlobaldbPWD[];
extern CPathData g_pathData;
extern int g_isEventMonsterOn;




// OFFSET: 0x0044B5E1
// FUNCTION: fn_02435
CMonParameterMgr::CMonParameterMgr()
{
	this->CMonsterParameterTable::SetTable();  // 0x44b61b: the names are there before Init (CExpParameter needs them)
}

// OFFSET: 0x0044B63B
// FUNCTION: fn_02436
CMonParameterMgr::~CMonParameterMgr()
{
	this->Destroy();
}

// OFFSET: 0x0044B868
// FUNCTION: fn_02445
void CMonParameterMgr::Init()
{
	if (!this->LoadMonParameter())
		MessageBoxA(NULL, "LoadMonParameter()", "ERROR", MB_OK);
	this->LoadMonMakingItem();
	if (g_isEventMonsterOn)
	{
		this->LoadEventMonParameter();
		this->LoadEventMonMakingItem();
	}
	this->LoadSpawnInfo();
}

// OFFSET: 0x0044B720
// FUNCTION: fn_02439
int CMonParameterMgr::GetJobID(const std::string in_name) const
{
	if (in_name.empty())
		return -1;
	std::map<std::string, unsigned long>::const_iterator iter = m_spriteName.find(in_name);
	if (iter != m_spriteName.end())
		return iter->second;
	iter = m_mobName.find(in_name);
	if (iter != m_mobName.end())
		return iter->second;
	return -1;
}

// OFFSET: 0x0044B6D8
// FUNCTION: fn_02438
void CMonParameterMgr::Destroy()
{
	std::map<unsigned long, MONPARAMETER*>::iterator iter = m_parameter.begin();
	while (iter != m_parameter.end())
	{
		if (iter->second != NULL)
			delete iter->second;
		iter = m_parameter.erase(iter);
	}
	CMonsterParameterTable::Clear();
}

// OFFSET: 0x0044B785
// FUNCTION: fn_02440
MONPARAMETER* CMonParameterMgr::GetMonParameter(unsigned long monsterType)
{
	std::map<unsigned long, MONPARAMETER*>::const_iterator iter = m_parameter.find(monsterType);
	if (iter != m_parameter.end())
		return iter->second;
	return NULL;
}


// OFFSET: 0x0044B7B7
// FUNCTION: fn_02441
MONSPAWN_SETINFO* CMonParameterMgr::GetMonSpawnInfo(unsigned long spriteType)
{
	std::map<unsigned long, MONSPAWN_SETINFO>::iterator iter = m_spawnSetData.find(spriteType);
	if (iter != m_spawnSetData.end())
		return &iter->second;
	return NULL;
}

// OFFSET: 0x0044CDD9
// FUNCTION: fn_02450
void CMonParameterMgr::LoadSpawnInfo()
{
	// the PDB's locals, all at function scope
	char masterName[24];
	int date;
	char slaveName[24];
	char npcTypeName[24];
	FILE* fp;
	int count;
	char buf[1024];
	MONSPAWN_SETINFO info;

	fp = fopen(g_pathData.SetFileName("SpawnSetInfo.scp"), "r");
	if (fp == NULL)
		return;

	fscanf(fp, "%d\n", &date);
	if (date != 20020627)
		MessageBoxA(NULL, "spawnsetinfo.scp old version?", "error", MB_OK);

	fgets(buf, 1024, fp);
	while ((strstr(buf, "//") != NULL || strlen(buf) < 5) && !feof(fp))
		fgets(buf, 1024, fp);

	while (!feof(fp))
	{
		sscanf(buf, "%s%s%s%d", masterName, slaveName, npcTypeName, &count);

		unsigned long masterType = this->GetJobID(masterName);
		if (masterType == -1)
		{
			char message[128] = { 0 };
			sprintf_s(message, sizeof(message), "wrong monster mastername [%s] ", masterName);
			MessageBoxA(NULL, message, "SpawnSetInfo.scp  error", MB_OK);
		}
		unsigned long slaveType = this->GetJobID(slaveName);
		if (slaveType == -1)
		{
			char message[128] = { 0 };
			sprintf_s(message, sizeof(message), "wrong monster slavename [%s] -> master[%s] ", slaveName, masterName);
			MessageBoxA(NULL, message, "SpawnSetInfo.scp  error", MB_OK);
		}
		int npcType = g_fsmMgr.GetKeyWord(npcTypeName);
		if (npcType == -1)
		{
			char message[128] = { 0 };
			sprintf_s(message, sizeof(message), "wrong monster type [%s] -> master[%s] slave[%s] ", npcTypeName,
				masterName, slaveName);
			MessageBoxA(NULL, message, "SpawnSetInfo.scp  error", MB_OK);
		}
		info.spriteType = slaveType;
		info.npcType = npcType;
		if (count >= 1 && count <= 15)
			info.count = count;
		else
			info.count = 3;
		m_spawnSetData[masterType] = info;

		fgets(buf, 256, fp);
		while ((strstr(buf, "//") != NULL || strlen(buf) < 5) && !feof(fp))
			fgets(buf, 256, fp);
	}

	fclose(fp);
}

// OFFSET: 0x0044B7E7
// FUNCTION: fn_02442
std::string CMonParameterMgr::GetMonsterNameString(unsigned long monsterType)
{
	const MONPARAMETER* parameter = this->GetMonParameter(monsterType);
	return parameter != NULL ? parameter->name : "";
}

// OFFSET: 0x0044B82E
// FUNCTION: fn_02443
const char* CMonParameterMgr::GetMonsterName(unsigned long monsterType)
{
	MONPARAMETER* par = this->GetMonParameter(monsterType);
	if (par != NULL)
		return par->name;
	return NULL;
}

// OFFSET: 0x0044B84A
// FUNCTION: fn_02444
int CMonParameterMgr::GetMonsterType(unsigned long monsterType)
{
	MONPARAMETER* par = this->GetMonParameter(monsterType);
	if (par != NULL)
		return par->aiType;
	return -1;
}

// OFFSET: 0x0044D0E2
// FUNCTION: fn_02451
bool CMonParameterMgr::SetMonsterNameAndAIType(unsigned long monsterType, const char* name, int aiType)
{
	if (name == NULL)
		return false;

	std::map<unsigned long, MONPARAMETER*>::iterator iter = m_parameter.find(monsterType);
	if (m_parameter.end() == iter)
		return false;

	MONPARAMETER* par = iter->second;
	if (par == NULL)
		return false;

	memcpy(par->name, name, sizeof(par->name));
	par->name[sizeof(par->name) - 1] = '\0';
	par->aiType = aiType;
	CMonParameterFlagger::GetObj()->SetMonsterFlag(monsterType, par->property, par->scale, par->race);
	return true;
}


#include "MonParameterMgrAsb6.inl"
