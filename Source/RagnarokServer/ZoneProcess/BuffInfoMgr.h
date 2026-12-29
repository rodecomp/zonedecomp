// CBuffInfo, CBuffInfoMgr: the buffs' properties by ID and by name, and their script (g_buffInfoMgr). Members as the
// base build's PDB declares them; the functions that LTCG inlined into every caller aren't written yet.
#pragma once
#include <map>
#include <string>
#include "../ScriptLib/BinBuf.h"

class CBuffInfo
{
public:
	CBuffInfo() : m_type(0), m_isResetDead(false), m_isResetDispel(false), m_isSave(false), m_isSend(false),
		m_isIgnorePretendDead(false), m_isDeBuff(false), m_isResetCLEARANCE(false), m_isGC_NEWPOISON(false) {}
	virtual void Init() {}

public:
	int GetType() const { return m_type; }
	const char* GetName() const { return m_name.c_str(); }

private:
	int m_type;
	bool m_isResetDead;
	bool m_isResetDispel;
	bool m_isSave;
	bool m_isSend;
	bool m_isIgnorePretendDead;
	bool m_isDeBuff;
	bool m_isResetCLEARANCE;
	bool m_isGC_NEWPOISON;
	std::string m_name;
};

class CBuffInfoMgr
{
public:
	~CBuffInfoMgr();
private:
	void Reset();
public:
	// OFFSET: 0x0068E2C2
	// FUNCTION: fn_16439
	CBuffInfoMgr() {}
private:
	std::map<int, CBuffInfo*> m_buffInfoMap;
	std::map<std::string, int> m_buffInfoNames;
	CBinBuf m_binBuf;
};

extern CBuffInfoMgr g_buffInfoMgr;
