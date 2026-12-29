// CInstantMapConfiguration: the [Instant Map] settings of RO.inf, a singleton (Instant Map\InstantMapConfiguration.cpp,
// base build PDB).
#pragma once

class CInstantMapConfiguration
{
	// --- isvr63 additions ---
	friend class CISvrIOPacketHandler;
	// --- end isvr63 additions ---
	bool m_bOK;
	int m_FirstScriptEventRunSecond;
	bool m_Allow;
	int m_expect_maximum_life_minute;
	static CInstantMapConfiguration* m_cpSelf;
	bool Create();
public:
	static CInstantMapConfiguration* GetObj() { return m_cpSelf; }
	int GetFirstScriptEventRunSecond() const { return m_FirstScriptEventRunSecond; }
	int GetExpectMaximumLifeMinute() const { return m_expect_maximum_life_minute; }  // ours: CAgitMapRes reads it
	bool IsAllow() const { return m_Allow; }
	static bool CreateInstance();
	static void DestroyInstance();
private:
	CInstantMapConfiguration();
	virtual ~CInstantMapConfiguration();
};
