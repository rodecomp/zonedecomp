// CZoneProcessLocalConfigMgr: the zone's local settings (CZoneProcessLocalConfigMgr.cpp, base build PDB): its zone
// server ID and its maximum character count, set by ZoneProcess.Local.Config.lua's main() through SetZsvrID and
// SetCharacterCount. Members as the PDB declares them; a singleton.
#pragma once

class CZoneProcessLocalConfigMgr
{
public:
	bool isOK() { return m_bOK; }
	bool Init();
	int GetZSID() { return m_ZSID; }
	void SetZSID(const int in_ZSID) { m_ZSID = in_ZSID; }
	int GetMaxCharacterCount() { return m_MaxCharacterCount; }
	void SetMaxCharacterCount(const int in_Count) { m_MaxCharacterCount = in_Count; }

public:
	static bool CreateInstance();
	static void DestroyInstance();

private:
	CZoneProcessLocalConfigMgr(const CZoneProcessLocalConfigMgr&);
	CZoneProcessLocalConfigMgr();
	virtual ~CZoneProcessLocalConfigMgr();
	CZoneProcessLocalConfigMgr& operator=(const CZoneProcessLocalConfigMgr&);

public:

private:
	friend CZoneProcessLocalConfigMgr* InstanceCZoneProcessLocalConfigMgr();
	static CZoneProcessLocalConfigMgr* m_cpSelf;  // private: the base build's PDB mangles it so

private:
	bool m_bOK;
	int m_ZSID;
	int m_MaxCharacterCount;
};

// the singleton, as its users read it (an inline friend: LTCG sees a call, not the global, when it picks the
// conventions, so the callee keeps `this` as a parameter)
inline CZoneProcessLocalConfigMgr* InstanceCZoneProcessLocalConfigMgr() { return CZoneProcessLocalConfigMgr::m_cpSelf; }
