// CLoadWarpInfoADBWork: reads a character's memorized warp portals (AsyncDBWork/CLoadWarpInfoADBWork.cpp, base build
// PDB). Its destructor is inline: the base build has it only inside the scalar deleting destructor. WARPPORTAL_INFO's
// header isn't identified: it is here.
#pragma once
#include "NAsyncDBWork.h"

struct WARPPORTAL_INFO
{
	char mapName[3][16];
	short xPos[3];
	short yPos[3];
};

class CLoadWarpInfoADBWork : public NAsyncDBWork
{
public:
	enum enumResult
	{
		RESULT_SUCCESS = 0,
		RESULT_ERROR_UNKNOWN = 1,
	};

public:
	const enumResult GetResult() const { return m_Result; }
	const unsigned long GetGID() const { return m_GID; }
	const WARPPORTAL_INFO* GetWarpInfo() const { return &m_WarpInfo; }
	const int GetLoadType() { return m_LoadType; }

private:
	enumResult m_Result;
	int m_LoadType;
	const unsigned long m_GID;
	WARPPORTAL_INFO m_WarpInfo;

private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);

public:
	CLoadWarpInfoADBWork(const unsigned long in_AID, const unsigned long in_GID, const int in_LoadType);
	virtual ~CLoadWarpInfoADBWork()
	{
	}
};
