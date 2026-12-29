// CEffect3rdDeleteADBWork: deletes a character's third job effect (AsyncDBWork/Effect3rdDeleteADBWork.cpp, base build
// PDB).
#pragma once
#include "NAsyncDBWork.h"

class CEffect3rdDeleteADBWork : public NAsyncDBWork
{
public:
	enum enumResult
	{
		RESULT_SUCCESS = 0,
		RESULT_ERROR_UNKNOWN = 1,
	};

private:
	enumResult m_Result;
	const unsigned long m_GID;
	const unsigned long m_AID;
	const int m_EffectID;

private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);
	enumRETURN Effect3rd_Delete(NODBCCtrl& in_ODBCCtrl, const int in_GID, const int in_EffectID);

public:
	CEffect3rdDeleteADBWork(const unsigned long in_AID, const unsigned long in_GID, const int in_EffectID);
	virtual ~CEffect3rdDeleteADBWork();
};
