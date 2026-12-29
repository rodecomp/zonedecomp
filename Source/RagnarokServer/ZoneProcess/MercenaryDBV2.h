// CMercenaryDBV2: the mercenaries' database connection (CODBCV2), a singleton CProcessMgr creates at startup (types
// and names from the base build's PDB). DBINFO is the mercenary record CNpcMercenary converts to and from.
#pragma once
#include "ODBCV2.h"

class CMercenaryDBV2 : public CODBCV2
{
public:
	struct DBINFO
	{
		int TypicalJob;
		int Job;
		int RemainLifeSECOND;
		int Property;
		int BodyState;
		int HealthState;
		int EffectState;
		int approval_monster_kill_counter;
		int hp;
		int sp;
	};

private:
	bool m_bOK;

public:
	bool isOK() const;

private:
	static CMercenaryDBV2* m_cpSelf;

public:
	static CMercenaryDBV2* GetObj() { return m_cpSelf; }
	static bool CreateInstance(const std::string in_strFileDSN, const std::string in_strPWD,
		const enum CODBCV2Connector::enumConncetType in_eConnectType);
	static void DestoryInstance();

private:
	CMercenaryDBV2(const std::string in_strFileDSN, const std::string in_strPWD,
		const enum CODBCV2Connector::enumConncetType in_eConnectType);
	virtual ~CMercenaryDBV2();
};
