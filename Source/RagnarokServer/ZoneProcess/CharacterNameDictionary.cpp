// CCharacterNameDictionary (decompiled from the base build).
#include "stdafx.h"
#include "CharacterNameDictionary.h"
#include "AsyncDBWork/NAsyncDBMgr.h"
#include "NCriticalErrorLog.h"
#include "AegisChanges.h"
#include <stdio.h>
#include <string.h>
#include <new>

// SystemAIDgenerator (no source): the AID the system's async DB works run under, 1 to 100 in turn
struct SystemAIDgenerator_T
{
	unsigned int m_AID;

	operator unsigned int()
	{
		if (++m_AID > 100)
			m_AID = 1;
		return m_AID;
	}
};
// CIL's .data has it between the ID generators (01000000); CharacterNameDictionary is its only user
SystemAIDgenerator_T SystemAIDgenerator = { 1 };

CCharacterNameDictionary* CCharacterNameDictionary::m_cpSelf;
// OFFSET: 0x00401131
// FUNCTION: fn_00011
CCharacterNameDictionary::lcNameCard CCharacterNameDictionary::m_DefaultNameCard(1, 1);

// OFFSET: 0x00686D5C
// FUNCTION: fn_16229
inline float CCharacterNameDictionary::GetHitRate() const
{
	return static_cast<float>(m_TotalSuccessCnt) / static_cast<float>(m_TotalRefCnt);
}

// OFFSET: 0x006868F9
// FUNCTION: fn_16218
inline CCharacterNameDictionary::lcNameCard::lcNameCard(const unsigned int in_ActorID, const unsigned int in_CreateAppUniqueCnt)
	: m_ActorID(in_ActorID)
{
	_snprintf(m_ActorName, 24, "UNKNOWN");
	m_CreateAppUniqueCnt = in_CreateAppUniqueCnt;
	m_AccessCnt = 0;
	m_LoadingComplete = false;
	m_isExist = false;
}

// OFFSET: 0x00686889
// FUNCTION: fn_16217
CCharacterNameDictionary::CCharacterNameDictionary(const int in_MinNameCardNum, const int in_MaxNameCardNum,
	const float in_DesireHitRate)
	: m_FinalMaxNameCardNum(in_MaxNameCardNum), m_DesireHitRate(in_DesireHitRate), m_CurMaxNameCardNum(1),
	  m_TotalSuccessCnt(1), m_TotalRefCnt(1)
{
	m_bOK = false;
	if (Create(in_MinNameCardNum))
		m_bOK = true;
}

// OFFSET: 0x006869FF
// FUNCTION: fn_16222
CCharacterNameDictionary::~CCharacterNameDictionary()
{
	Destroy();
}

// OFFSET: 0x006873E4
// FUNCTION: fn_16242
void CCharacterNameDictionary::shutdownlog() const
{
	NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\characternamedictionary.cpp", 35, "[character name dictionary]");
	NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\characternamedictionary.cpp", 36,
		"CurMaxNameCardNum / FinalMaxNameCardNum = %d / %d   TotalSuccessCnt / TotalRefCnt = %d / %d HitRate = %f",
		m_CurMaxNameCardNum, m_FinalMaxNameCardNum, m_TotalSuccessCnt, m_TotalRefCnt, GetHitRate());
}

// OFFSET: 0x00686C5B
// FUNCTION: fn_16226
void CCharacterNameDictionary::Destroy()
{
	for (std::map<unsigned int, lcNameCard*>::iterator iter = m_Dictionary.begin(); iter != m_Dictionary.end(); ++iter)
	{
		if (iter->second != NULL)
			delete iter->second;
	}

	m_Dictionary.clear();
	m_PriorityTree.clear();
}

// OFFSET: 0x00686A91
// FUNCTION: fn_16224
bool CCharacterNameDictionary::Create(const int in_MinNameCardNum)
{
	for (int ActorID = 1; ActorID <= in_MinNameCardNum; ++ActorID)
	{
		lcNameCard* cpNameCard = new (std::nothrow) lcNameCard(ActorID, m_AppUniqueCntGenerator);
		if (cpNameCard == NULL)
			return false;

		std::map<unsigned int, lcNameCard*>::value_type value(cpNameCard->m_ActorID, cpNameCard);
		if (m_Dictionary.insert(value).second == false)
			return false;

		std::multiset<lcPriority, lcPriority>::iterator iter = m_PriorityTree.insert(lcPriority(cpNameCard));
		if (iter == m_PriorityTree.end())
			return false;
	}

	m_CurMaxNameCardNum = in_MinNameCardNum;
	m_TotalSuccessCnt = in_MinNameCardNum;
	return true;
}

// OFFSET: 0x00686CBD
// FUNCTION: fn_16228
const char* CCharacterNameDictionary::GetActorName(const unsigned int in_ActorID)
{
	++m_TotalRefCnt;
	std::map<unsigned int, lcNameCard*>::iterator iter = m_Dictionary.find(in_ActorID);
	if (iter != m_Dictionary.end())
	{
		lcNameCard* cpNameCard = iter->second;
		std::multiset<lcPriority, lcPriority>::iterator priorityIter = m_PriorityTree.find(lcPriority(cpNameCard));
		if (priorityIter != m_PriorityTree.end() && in_ActorID == priorityIter->m_cpNameCard->m_ActorID
			&& cpNameCard == priorityIter->m_cpNameCard)
		{
			++cpNameCard->m_AccessCnt;
			m_PriorityTree.erase(priorityIter);
			m_PriorityTree.insert(lcPriority(cpNameCard));
		}

		++m_TotalSuccessCnt;
		return cpNameCard->m_LoadingComplete ? cpNameCard->m_ActorName : NULL;
	}

	LoadingRequest(in_ActorID);
	return NULL;
}

// OFFSET: 0x00686DEB
// FUNCTION: fn_16231
void CCharacterNameDictionary::LoadingComplete(const unsigned int in_ActorID, std::string in_ActorName,
	const CLoadCharNameADBWork::enumResult in_Result)
{
	switch (in_Result)
	{
	case CLoadCharNameADBWork::RESULT_SUCCESS:
		{
			std::map<unsigned int, lcNameCard*>::iterator iter = m_Dictionary.find(in_ActorID);
			if (iter == m_Dictionary.end())
				break;

			lcNameCard* cpNameCard = iter->second;
			in_ActorName.resize(24);
			memcpy_s(cpNameCard->m_ActorName, sizeof(cpNameCard->m_ActorName), in_ActorName.c_str(), 24);
			cpNameCard->m_ActorName[24] = '\0';
			cpNameCard->m_LoadingComplete = true;
			cpNameCard->m_isExist = true;
		}
		break;
	case CLoadCharNameADBWork::RESULT_ERROR_NOT_EXIST:
		{
			std::map<unsigned int, lcNameCard*>::iterator iter = m_Dictionary.find(in_ActorID);
			if (m_Dictionary.end() != iter)
			{
				lcNameCard* cpNameCard = iter->second;
				cpNameCard->m_LoadingComplete = true;
				cpNameCard->m_isExist = false;
			}
		}
		break;
	case CLoadCharNameADBWork::RESULT_ERROR_UNKNOWN:
		LoadingRequestAsyncDBWork(in_ActorID);
		break;
	}
}

// OFFSET: 0x00686EAD
// FUNCTION: fn_16232
void CCharacterNameDictionary::LoadingReplay(const unsigned int in_ActorID)
{
	std::map<unsigned int, lcNameCard*>::iterator iter = m_Dictionary.find(in_ActorID);
	if (iter != m_Dictionary.end())
		LoadingRequestAsyncDBWork(in_ActorID);
}

// OFFSET: 0x00686DA4
// FUNCTION: fn_16230
unsigned short CCharacterNameDictionary::GetState(const unsigned int in_ActorID) const
{
	std::map<unsigned int, lcNameCard*>::const_iterator iter = m_Dictionary.find(in_ActorID);
	if (m_Dictionary.end() == iter)
		return STATE_NOT_REQUESTED;
	if (iter->second->m_LoadingComplete != true)
		return STATE_LOADING;
	return iter->second->m_isExist ? STATE_LOADED : STATE_NOT_EXIST;
}

// OFFSET: 0x00687100
// FUNCTION: fn_16235
void CCharacterNameDictionary::OnDeleted(const unsigned int in_ActorID)
{
	short state = GetState(in_ActorID);
	switch (state)
	{
	case STATE_NOT_REQUESTED:  // a full dictionary doesn't keep it
		{
			if (m_CurMaxNameCardNum >= m_FinalMaxNameCardNum)
				break;
			lcNameCard* cpNameCard = new (std::nothrow) lcNameCard(in_ActorID, m_AppUniqueCntGenerator);
			if (cpNameCard == NULL)
				break;
			cpNameCard->m_LoadingComplete = true;
			cpNameCard->m_isExist = false;
			std::map<unsigned int, lcNameCard*>::value_type value(cpNameCard->m_ActorID, cpNameCard);
			std::pair<std::map<unsigned int, lcNameCard*>::iterator, bool> ret = m_Dictionary.insert(value);
			if (ret.second)
			{
				std::multiset<lcPriority, lcPriority>::iterator iter = m_PriorityTree.insert(lcPriority(cpNameCard));
				if (iter != m_PriorityTree.end())
				{
					++m_CurMaxNameCardNum;
					break;
				}
				m_Dictionary.erase(ret.first);
			}
			delete cpNameCard;
		}
		break;
	case STATE_LOADING:
		LoadingReplay(in_ActorID);
		break;
	case STATE_LOADED:
		{
			std::map<unsigned int, lcNameCard*>::iterator iter = m_Dictionary.find(in_ActorID);
			if (m_Dictionary.end() != iter)
				iter->second->m_isExist = false;
		}
		break;
	}
}

// OFFSET: 0x00687088
// FUNCTION: fn_16234
void CCharacterNameDictionary::LoadingRequestAsyncDBWork(const unsigned long in_ActorID)
{
	CLoadCharNameADBWork* cpWork = new (std::nothrow) CLoadCharNameADBWork(SystemAIDgenerator, in_ActorID);
	if (cpWork == NULL)
		return;

	if (NAsyncDBMgr::GetObj()->RequestWork(cpWork) != true)
		delete cpWork;
}

// OFFSET: 0x00686EE2
// FUNCTION: fn_16233
void CCharacterNameDictionary::LoadingRequest(const unsigned int in_ActorID)
{
	if (m_CurMaxNameCardNum < m_FinalMaxNameCardNum && GetHitRate() < m_DesireHitRate)
	{
		lcNameCard* cpNameCard = new (std::nothrow) lcNameCard(in_ActorID, m_AppUniqueCntGenerator);
		if (cpNameCard != NULL)
		{
			std::map<unsigned int, lcNameCard*>::value_type value(cpNameCard->m_ActorID, cpNameCard);
			std::pair<std::map<unsigned int, lcNameCard*>::iterator, bool> ret = m_Dictionary.insert(value);
			if (ret.second)
			{
				std::multiset<lcPriority, lcPriority>::iterator priorityIter = m_PriorityTree.insert(lcPriority(cpNameCard));
				if (priorityIter != m_PriorityTree.end())
				{
					++m_CurMaxNameCardNum;
					LoadingRequestAsyncDBWork(in_ActorID);
					return;
				}

				m_Dictionary.erase(ret.first);
			}

			delete cpNameCard;
		}
	}

	std::multiset<lcPriority, lcPriority>::iterator priorityIter = m_PriorityTree.begin();
	if (priorityIter == m_PriorityTree.end())
		return;

	lcNameCard* cpNameCard = priorityIter->m_cpNameCard;
	std::map<unsigned int, lcNameCard*>::iterator iter = m_Dictionary.find(cpNameCard->m_ActorID);
	if (iter != m_Dictionary.end())
		m_Dictionary.erase(iter);
	m_PriorityTree.erase(priorityIter);

	unsigned int AppUniqueCnt = m_AppUniqueCntGenerator;
	cpNameCard->m_ActorID = in_ActorID;
	_snprintf(cpNameCard->m_ActorName, 24, "UNKNOWN");
	cpNameCard->m_AccessCnt = 0;
	cpNameCard->m_CreateAppUniqueCnt = AppUniqueCnt;
	cpNameCard->m_LoadingComplete = false;
	cpNameCard->m_isExist = false;
	std::map<unsigned int, lcNameCard*>::value_type value(cpNameCard->m_ActorID, cpNameCard);
	m_Dictionary.insert(value);
	m_PriorityTree.insert(lcPriority(cpNameCard));
	LoadingRequestAsyncDBWork(in_ActorID);
}

// OFFSET: 0x00686B63
// FUNCTION: fn_16225
bool CCharacterNameDictionary::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;

	int MinNameCardNum = GetPrivateProfileIntA("character name dictionary", "minimum name card number", 1000, ".\\RO.inf");
	int MaxNameCardNum = GetPrivateProfileIntA("character name dictionary", "maximum name card number", 10000,
		".\\RO.inf");
	float DesireHitRate = static_cast<float>(GetPrivateProfileIntA("character name dictionary", "desire hit rate percent",
		100, ".\\RO.inf")) / 100.0f;
	if (DesireHitRate > 1.0f)
		DesireHitRate = 1.0f;

	m_cpSelf = new (std::nothrow) CCharacterNameDictionary(MinNameCardNum, MaxNameCardNum, DesireHitRate);
	if (m_cpSelf == NULL)
		return false;

	if (m_cpSelf->m_bOK == false)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}

	return true;
}

// OFFSET: 0x00686CA5
// FUNCTION: fn_16227
void CCharacterNameDictionary::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}
