// CCharacterNameDictionary: characters' names by ID, a bounded cache of name cards (lcNameCard) loaded through the
// async DB (CLoadCharNameADBWork); the least used card is recycled once the dictionary is full or hits often
// enough. A singleton. Members and names from the base build's PDB.
#pragma once
#include "AsyncDBWork/LoadCharNameADBWork.h"
#include <map>
#include <set>
#include <string>

class CCharacterNameDictionary
{
public:
	class lcNameCard
	{
	public:
		unsigned int m_ActorID;
		char m_ActorName[25];
		unsigned int m_CreateAppUniqueCnt;
		unsigned int m_AccessCnt;
		bool m_LoadingComplete;
		bool m_isExist;  // +0x29, name ours: false for a character that isn't in the database (any more)

	public:
		lcNameCard(const unsigned int in_ActorID, const unsigned int in_CreateAppUniqueCnt);
	};

	class lcPriority
	{
	public:
		lcNameCard* m_cpNameCard;

	public:
		bool operator()(const lcPriority& in_Left, const lcPriority& in_Right) const
		{
			return in_Left.m_cpNameCard->m_AccessCnt + in_Left.m_cpNameCard->m_CreateAppUniqueCnt
				< in_Right.m_cpNameCard->m_AccessCnt + in_Right.m_cpNameCard->m_CreateAppUniqueCnt;
		}

	public:
		lcPriority(lcNameCard* const in_cpNameCard) : m_cpNameCard(in_cpNameCard) {}
		lcPriority() : m_cpNameCard(&m_DefaultNameCard) {}
		~lcPriority() {}
	};

	class lcAppUniqueCntGenerator
	{
	private:
		unsigned int m_Cnt;

	public:
		operator unsigned int() { return m_Cnt++; }

	public:
		lcAppUniqueCntGenerator() : m_Cnt(1) {}
	};
private:
	static CCharacterNameDictionary* m_cpSelf;
	static lcNameCard m_DefaultNameCard;

	bool m_bOK;
	const int m_FinalMaxNameCardNum;
	const float m_DesireHitRate;
	int m_CurMaxNameCardNum;
	unsigned int m_TotalSuccessCnt;
	unsigned int m_TotalRefCnt;
	std::map<unsigned int, lcNameCard*> m_Dictionary;
	std::multiset<lcPriority, lcPriority> m_PriorityTree;
	lcAppUniqueCntGenerator m_AppUniqueCntGenerator;
public:
	const char* GetActorName(const unsigned int in_ActorID);
	void LoadingRequest(const unsigned int in_ActorID);
	void LoadingComplete(const unsigned int in_ActorID, std::string in_ActorName,
		const CLoadCharNameADBWork::enumResult in_Result);
	void LoadingReplay(const unsigned int in_ActorID);
	enum enumState
	{
		STATE_NOT_REQUESTED = 1,
		STATE_LOADING = 2,
		STATE_LOADED = 3,
		STATE_NOT_EXIST = 4
	};
	unsigned short GetState(const unsigned int in_ActorID) const;  // 0x686da4
	void OnDeleted(const unsigned int in_ActorID);  // 0x687100
	float GetHitRate() const;
	void shutdownlog() const;
	static bool CreateInstance();
	static void DestroyInstance();
	static CCharacterNameDictionary* GetObj() { return m_cpSelf; }
private:
	CCharacterNameDictionary(const int in_MinNameCardNum, const int in_MaxNameCardNum, const float in_DesireHitRate);
	virtual ~CCharacterNameDictionary();
	bool Create(const int in_MinNameCardNum);
	void Destroy();
	void LoadingRequestAsyncDBWork(const unsigned long in_ActorID);
};
