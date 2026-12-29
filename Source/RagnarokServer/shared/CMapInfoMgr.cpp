// CMapInfoMgr: decompiled. LoadMapInfo reads the map list through its own connection; its errors log the line of
// this file (N3ODBCHandler::OutputErrorString).
#include "stdafx.h"
#include "CMapInfoMgr.h"
#include "N3ODBCCtrl.h"
#include "N3ODBCHandler.h"
#include "ODBC.h"
#include <new>

CMapInfoMgr* CMapInfoMgr::m_cpSelf;

CMapInfoMgr::CMapInfoMgr()
{
	m_bOK = false;
	if (this->Create())
		m_bOK = true;
}

CMapInfoMgr::~CMapInfoMgr()
{
}

// OFFSET: 0x00758CDE
// FUNCTION: fn_22034
bool CMapInfoMgr::Create()
{
	std::pair<bool, std::string> ret = this->LoadMapInfo();
	if (!ret.first)
	{
		MessageBoxA(NULL, ret.second.c_str(), "CMapInfoMgr", MB_OK);
		return false;
	}
	return true;
}

// OFFSET: 0x00758D2E
// FUNCTION: fn_22035
bool CMapInfoMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;

	m_cpSelf = new(std::nothrow) CMapInfoMgr();
	if (m_cpSelf == NULL)
		return false;

	if (!m_cpSelf->m_bOK)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}

	return true;
}

// OFFSET: 0x00758D98
// FUNCTION: fn_22036
void CMapInfoMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

#include "CMapInfoMgrAsb6.inl"

// OFFSET: 0x00758FEB
// FUNCTION: fn_22042
int CMapInfoMgr::GetServerID(std::string in_MapName) const
{
	std::map<std::string, unsigned int>::const_iterator mapIter = m_MappingTbl.find(in_MapName);
	if (mapIter == m_MappingTbl.end())
		return -1;

	unsigned int MapID = mapIter->second;
	std::map<unsigned int, CMapInfo>::const_iterator infoIter = m_MapInfoTbl.find(MapID);
	if (infoIter == m_MapInfoTbl.end())
		return -1;

	return infoIter->second.ZSID;
}

// OFFSET: 0x00758DB0
// FUNCTION: fn_22037
int CMapInfoMgr::GetMapID(std::string in_MapName) const
{
	std::map<std::string, unsigned int>::const_iterator mapIter = m_MappingTbl.find(in_MapName);
	if (mapIter == m_MappingTbl.end())
		return -1;
	const unsigned int MapID = mapIter->second;
	std::map<unsigned int, CMapInfo>::const_iterator infoIter = m_MapInfoTbl.find(MapID);
	if (infoIter == m_MapInfoTbl.end())
		return -1;
	return infoIter->second.MapID;
}

// OFFSET: 0x00758F11
// FUNCTION: fn_22040
int CMapInfoMgr::GetMapType(std::string in_MapName) const
{
	std::map<std::string, unsigned int>::const_iterator mapIter = m_MappingTbl.find(in_MapName);
	if (mapIter == m_MappingTbl.end())
		return -1;

	const unsigned int MapID = mapIter->second;
	std::map<unsigned int, CMapInfo>::const_iterator infoIter = m_MapInfoTbl.find(MapID);
	if (infoIter == m_MapInfoTbl.end())
		return -1;

	return infoIter->second.type;
}

// OFFSET: 0x007591EA
// FUNCTION: fn_22046
bool CMapInfoMgr::IsSiege(std::string in_MapName) const
{
	std::map<std::string, unsigned int>::const_iterator mapIter = m_MappingTbl.find(in_MapName);
	if (mapIter == m_MappingTbl.end())
		return false;

	unsigned int MapID = mapIter->second;
	std::map<unsigned int, CMapInfo>::const_iterator infoIter = m_MapInfoTbl.find(MapID);
	if (infoIter == m_MapInfoTbl.end())
		return false;

	return infoIter->second.type == 8;
}

// OFFSET: 0x007590D7
// FUNCTION: fn_22044
bool CMapInfoMgr::InstantMapAdd2(const CMapInfo& in_MapInfo)
{
	std::pair<std::map<unsigned int, CMapInfo>::iterator, bool> ret =
		m_MapInfoTbl.insert(std::pair<const unsigned int, CMapInfo>(in_MapInfo.MapID, in_MapInfo));
	if (!ret.second)
		return false;

	m_MappingTbl.insert(std::pair<const std::string, unsigned int>(in_MapInfo.Name, in_MapInfo.MapID));
	return true;
}

// OFFSET: 0x00759166
// FUNCTION: fn_22045
void CMapInfoMgr::InstantMapRemove(std::string in_MapName)
{
	std::map<std::string, unsigned int>::iterator mapIter;
	if ((mapIter = m_MappingTbl.find(in_MapName)) == m_MappingTbl.end())
		return;

	unsigned int MapID = mapIter->second;
	std::map<unsigned int, CMapInfo>::iterator infoIter;
	if ((infoIter = m_MapInfoTbl.find(MapID)) == m_MapInfoTbl.end())
		return;

	m_MappingTbl.erase(mapIter);
	m_MapInfoTbl.erase(infoIter);
}

// OFFSET: 0x00758F7C
// FUNCTION: fn_22041
bool CMapInfoMgr::GetPlayerEnter(std::string in_MapName) const
{
	std::map<std::string, unsigned int>::const_iterator mapIter = m_MappingTbl.find(in_MapName);
	if (mapIter == m_MappingTbl.end())
		return false;

	unsigned int MapID = mapIter->second;
	std::map<unsigned int, CMapInfo>::const_iterator infoIter = m_MapInfoTbl.find(MapID);
	if (infoIter == m_MapInfoTbl.end())
		return false;

	return infoIter->second.bPlayerEnter;
}

// OFFSET: 0x00759732
// FUNCTION: fn_22048
void CMapInfoMgr::SetPlayerEnter(unsigned int in_MapID, bool in_bPlayerEnter)
{
	std::map<unsigned int, CMapInfo>::iterator infoIter = m_MapInfoTbl.find(in_MapID);
	if (infoIter == m_MapInfoTbl.end())
		return;

	infoIter->second.bPlayerEnter = in_bPlayerEnter;
}

// OFFSET: 0x00759763
// FUNCTION: fn_22049
void CMapInfoMgr::SetPlayerEnter(std::string in_MapName, bool in_bPlayerEnter)
{
	std::map<std::string, unsigned int>::iterator mapIter;
	if ((mapIter = m_MappingTbl.find(in_MapName)) == m_MappingTbl.end())
		return;

	std::map<unsigned int, CMapInfo>::iterator infoIter = m_MapInfoTbl.find((int)mapIter->second);
	if (infoIter == m_MapInfoTbl.end())
		return;

	infoIter->second.bPlayerEnter = in_bPlayerEnter;
}

// OFFSET: 0x00758E77
// FUNCTION: fn_22039
std::pair<bool, CMapInfo> CMapInfoMgr::GetMapInfo(int in_MapID) const
{
	std::map<unsigned int, CMapInfo>::const_iterator infoIter = m_MapInfoTbl.find(in_MapID);
	if (infoIter == m_MapInfoTbl.end())
		return std::make_pair(false, CMapInfo());

	return std::make_pair(true, infoIter->second);
}

// OFFSET: 0x00758E1B
// FUNCTION: fn_22038
std::vector<int> CMapInfoMgr::GetMapIDList() const
{
	std::vector<int> list;
	for (std::map<unsigned int, CMapInfo>::const_iterator iter = m_MapInfoTbl.begin(); iter != m_MapInfoTbl.end(); ++iter)
		list.push_back(iter->second.MapID);
	return list;
}

// OFFSET: 0x00759056
// FUNCTION: fn_22043
std::pair<int, bool> CMapInfoMgr::GetZSVRandPlayerEnter(std::string in_MapName)
{
	std::map<std::string, unsigned int>::iterator mapIter;
	if ((mapIter = m_MappingTbl.find(in_MapName)) == m_MappingTbl.end())
		return std::pair<int, bool>(-1, false);

	std::map<unsigned int, CMapInfo>::iterator infoIter = m_MapInfoTbl.find((int)mapIter->second);
	if (infoIter == m_MapInfoTbl.end())
		return std::pair<int, bool>(-1, false);

	return std::pair<int, bool>(infoIter->second.ZSID, infoIter->second.bPlayerEnter);
}
