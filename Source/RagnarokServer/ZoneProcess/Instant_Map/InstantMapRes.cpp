// CInstantMapRes: an instant map's map (base build: InstantMapRes.obj).
#include "stdafx.h"
#include "InstantMapRes.h"
#include "InstantMapLib.h"

// OFFSET: 0x0073AC32
// FUNCTION: fn_20841
CInstantMapRes::CInstantMapRes(int mapType)
	: CMapRes(mapType)
{
	m_bOK = true;
}

// OFFSET: 0x0073AC6A
// FUNCTION: fn_20842
CInstantMapRes::~CInstantMapRes()
{
}

// OFFSET: 0x0073ACD1
// FUNCTION: fn_20844
std::string CInstantMapRes::GetLoadFileName()
{
	return InstantMap::GetPhysicalMapName(m_mapName);
}

// FOLDED: fn_00608
const bool CInstantMapRes::isInstantMap()
{
	return true;
}
