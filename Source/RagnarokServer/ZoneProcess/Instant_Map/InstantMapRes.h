// CInstantMapRes (InstantMapRes.cpp, base build PDB): an instant map's map; its physical map name comes from the
// shared library's InstantMap functions.
#pragma once
#include <string>
#include "MapRes.h"

class CInstantMapRes : public CMapRes
{
	virtual std::string GetLoadFileName();
public:
	virtual const bool isInstantMap();
	bool isOK() const { return m_bOK; }
	CInstantMapRes(int mapType);
	virtual ~CInstantMapRes();
private:

	bool m_bOK;  // +0x76c: set by the constructor (base build: sizeof 0x770, InstantMapCtrl tests it after new)
};
