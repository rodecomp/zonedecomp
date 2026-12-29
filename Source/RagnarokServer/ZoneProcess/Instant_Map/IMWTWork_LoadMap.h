// CIMWTWork_LoadMap (IMWTWork_LoadMap.cpp, base build PDB): loads an instant map's map on the worker thread.
#pragma once
#include <string>
#include "IMWTWork.h"

class CInstantMapRes;

class CIMWTWork_LoadMap : public CIMWTWork
{
public:
	enum enumResult
	{
		RESULT_NONE = 0,
		RESULT_SUCCESS = 1,
		RESULT_ERROR = 2,
	};
	const bool isOK() const { return m_bOK; }
	CInstantMapRes* GetMapResPtr() const { return m_cpInstantMapRes; }
	const enumResult GetResult() const { return m_Result; }
	virtual void Run();
	CIMWTWork_LoadMap(const int in_MapID, const std::string in_MapName, const int in_MapType,
		CInstantMapRes* const in_cpInstantMapRes);
	virtual ~CIMWTWork_LoadMap();
private:
	CInstantMapRes* m_cpInstantMapRes;
	bool m_bOK;
	const std::string m_MapName;
	const int m_MapID;
	const int m_MapType;
	enumResult m_Result;
};
