// LTCG passes the constructor's `this` in ebx. The log names this file as Gravity's build saw it ("Instant
// map\IMWTWork_LoadMap.cpp", relative to the ZoneProcess project), which __FILE__ can't give here.
#include "IMWTWork_LoadMap.h"
#include "InstantMapRes.h"
#include "NCriticalErrorLog.h"
#include "AegisChanges.h"
#include "AegisBuilds.h"

// OFFSET: 0x007395DB
// FUNCTION: fn_20799
CIMWTWork_LoadMap::CIMWTWork_LoadMap(const int in_MapID, const std::string in_MapName, const int in_MapType,
	CInstantMapRes* const in_cpInstantMapRes)
	: CIMWTWork(TYPE_LOADMAP), m_cpInstantMapRes(in_cpInstantMapRes), m_MapName(in_MapName), m_MapID(in_MapID),
	  m_MapType(in_MapType), m_Result(RESULT_NONE)
{
	m_bOK = true;
}

// OFFSET: 0x00739649
// FUNCTION: fn_20800
CIMWTWork_LoadMap::~CIMWTWork_LoadMap()
{
}

// OFFSET: 0x007396BF
// FUNCTION: fn_20802
void CIMWTWork_LoadMap::Run()
{
	if (!m_cpInstantMapRes->Load(m_MapName.c_str(), m_MapID, m_MapType))
	{
		NCriticalErrorLog::GetObj()->WriteFmt("Instant map\\IMWTWork_LoadMap.cpp", 37,
			"instnat map = mapfile loading error %s", m_MapName.c_str());
		m_Result = RESULT_ERROR;
		return;
	}

	m_cpInstantMapRes->m_sectionMgr.Init(m_cpInstantMapRes->m_mapName, m_cpInstantMapRes->m_width,
		m_cpInstantMapRes->m_height, 40, m_cpInstantMapRes);
	m_Result = RESULT_SUCCESS;
}
