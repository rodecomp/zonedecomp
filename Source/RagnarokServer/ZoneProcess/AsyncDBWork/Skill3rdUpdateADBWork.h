// CSkill3rdUpdateADBWork: saves a third job skill's state (AsyncDBWork/Skill3rdUpdateADBWork.cpp, base build PDB).
// Insert is declared in the PDB but the base build has no code for it: left out.
#pragma once
#include "NAsyncDBWork.h"

class CSkill3rdUpdateADBWork : public NAsyncDBWork
{
public:
	enum enumAferAction
	{
		AFTER_ACTION_NONE = 0,
		AFTER_ACTION_LEVELUP = 1,
	};

	enum enumResult
	{
		RESULT_SUCCESS = 0,
		RESULT_ERROR_UNKNOWN = 1,
	};
private:
	enumResult m_Result;
	const enumAferAction m_AfterAction;
	const unsigned long m_GID;
	const unsigned long m_AID;
	int m_ID;
	int m_Level;
	int m_TotalMS;  // +0x2c, name ours
	int m_RemainMS;
	int m_Attr;
	int m_Data;
public:
	void Init(const int in_ID, const int in_Level, const int in_TotalMS, const int in_RemainMS, const int in_Attr,
		const int in_Data);
	const unsigned long GetAID() const { return m_AID; }
	const unsigned long GetGID() const { return m_GID; }
	const enumAferAction GetAfterAction() const { return m_AfterAction; }
	const int GetSkillID() const { return m_ID; }
	const enumResult GetResult() const { return m_Result; }
private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);
public:
	CSkill3rdUpdateADBWork(const unsigned long in_AID, const unsigned long in_GID, enumAferAction in_AfterAction);
	virtual ~CSkill3rdUpdateADBWork();
};
