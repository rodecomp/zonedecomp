// CInsertQuestDBWork: inserts a character's quest (AsyncDBWork/InsertQuestDBWork.cpp, base build PDB). Made and
// recycled by CObjectRecycleMgr<CInsertQuestDBWork> (no source), its friend (the PDB has no friend records: assumed).
#pragma once
#include "NAsyncDBWork.h"

template <class T> class CObjectRecycleMgr;

class CInsertQuestDBWork : public NAsyncDBWork
{
public:
	enum enumResult
	{
		RESULT_SUCCESS = 0,
		RESULT_ERROR_UNKNOWN = 1,
		RESULT_ERROR_SAVE_QUESTEVENT = 2,
	};

private:
	unsigned long m_GID;
	unsigned long m_QID;
	short m_Complete;
	short m_Active;
	unsigned long m_Mob_1_Id;
	unsigned long m_Mob_2_Id;
	unsigned long m_Mob_3_Id;
	short m_Mob_1_Count;
	short m_Mob_2_Count;
	short m_Mob_3_Count;
	long m_PlayTime;
	enumResult m_Result;

public:
	const enumResult GetResult() const { return m_Result; }
	const unsigned long GetGID() const { return m_GID; }
	const unsigned long GetQID() const { return m_QID; }

private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);
	enumRETURN InsertQuest(NODBCCtrl& in_ODBCCtrl, const int in_GID, const int in_QID, const short in_Complete,
		const short in_Active, const int in_Mob_1_Id, const short in_Mob_1_Count, const int in_Mob_2_Id,
		const short in_Mob_2_Count, const int in_Mob_3_Id, const short in_Mob_3_Count, const long in_PlayTime);

public:
	void Init(const unsigned int in_AID, const int in_GID, const int in_QID, const short in_Complete, const short in_Active,
		const int in_Mob_1_Id, const short in_Mob_1_Count, const int in_Mob_2_Id, const short in_Mob_2_Count,
		const int in_Mob_3_Id, const short in_Mob_3_Count, const long in_PlayTime);

private:
	CInsertQuestDBWork();
	virtual ~CInsertQuestDBWork();
	friend class CObjectRecycleMgr<CInsertQuestDBWork>;
};

// the hunts by their numbers (64 bits) instead of the monsters; RTTI's name (0x6e0385)
class CInsertQuestDBWorkEX : public NAsyncDBWork
{
public:
	enum enumResult
	{
		RESULT_SUCCESS = 0,
		RESULT_ERROR_UNKNOWN = 1,
		RESULT_ERROR_SAVE_QUESTEVENT = 2,
	};

private:
	unsigned long m_GID;
	unsigned long m_QID;
	short m_Complete;
	short m_Active;
	__int64 m_Hunt_1_Ident;
	__int64 m_Hunt_2_Ident;
	__int64 m_Hunt_3_Ident;
	short m_Hunt_1_Count;
	short m_Hunt_2_Count;
	short m_Hunt_3_Count;
	long m_PlayTime;
	enumResult m_Result;

public:
	const enumResult GetResult() const { return m_Result; }
	const unsigned long GetGID() const { return m_GID; }
	const unsigned long GetQID() const { return m_QID; }

private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);
	enumRETURN InsertQuest(NODBCCtrl& in_ODBCCtrl, const int in_GID, const int in_QID, const short in_Complete,
		const short in_Active, const __int64 in_Hunt_1_Ident, const short in_Hunt_1_Count, const __int64 in_Hunt_2_Ident,
		const short in_Hunt_2_Count, const __int64 in_Hunt_3_Ident, const short in_Hunt_3_Count, const long in_PlayTime);

public:
	void Init(const unsigned int in_AID, const int in_GID, const int in_QID, const short in_Complete, const short in_Active,
		const __int64 in_Hunt_1_Ident, const short in_Hunt_1_Count, const __int64 in_Hunt_2_Ident, const short in_Hunt_2_Count,
		const __int64 in_Hunt_3_Ident, const short in_Hunt_3_Count, const long in_PlayTime);

private:
	CInsertQuestDBWorkEX();
	virtual ~CInsertQuestDBWorkEX();
	friend class CObjectRecycleMgr<CInsertQuestDBWorkEX>;
};
