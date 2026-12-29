// CEraseQuestDBWork: erases a character's quest (AsyncDBWork/EraseQuestDBWork.cpp, base build PDB). Made and recycled
// by CObjectRecycleMgr<CEraseQuestDBWork> (no source), its friend (the PDB has no friend records: assumed).
#pragma once
#include "NAsyncDBWork.h"

template <class T> class CObjectRecycleMgr;

class CEraseQuestDBWork : public NAsyncDBWork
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
	enumResult m_Result;

public:
	const enumResult GetResult() const { return m_Result; }
	const unsigned long GetGID() const { return m_GID; }
	const unsigned long GetQID() const { return m_QID; }

private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);
	enumRETURN EraseQuest(NODBCCtrl& in_ODBCCtrl, const int in_GID, const int in_QID);

public:
	void Init(const unsigned long in_AID, const unsigned long in_GID, const unsigned long in_QID);

private:
	CEraseQuestDBWork();
	virtual ~CEraseQuestDBWork();
	friend class CObjectRecycleMgr<CEraseQuestDBWork>;
};

// for a quest in the extended table; RTTI's name (0x6e0031)
class CEraseQuestDBWorkEX : public NAsyncDBWork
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
	enumResult m_Result;

public:
	const enumResult GetResult() const { return m_Result; }
	const unsigned long GetGID() const { return m_GID; }
	const unsigned long GetQID() const { return m_QID; }

private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);
	enumRETURN EraseQuest(NODBCCtrl& in_ODBCCtrl, const int in_GID, const int in_QID);

public:
	void Init(const unsigned long in_AID, const unsigned long in_GID, const unsigned long in_QID);

private:
	CEraseQuestDBWorkEX();
	virtual ~CEraseQuestDBWorkEX();
	friend class CObjectRecycleMgr<CEraseQuestDBWorkEX>;
};
