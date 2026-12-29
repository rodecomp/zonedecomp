// ASB6 only (AEGIS_ASB6): the maps whose play time is logged (PlayTimeMapDBLogConfig.lua). The class name is in ASB6's
// message box; the methods' names are ours.
#pragma once
#include <map>
#include <string>

class CPlayTimeMapLogMgr
{
private:
	static CPlayTimeMapLogMgr* m_cpSelf;  // ASB6 0x8607cc
	bool m_bOK;  // +0x4
	std::map<unsigned long, std::string> m_Maps;  // +0x8: by map ID

	CPlayTimeMapLogMgr();
	virtual ~CPlayTimeMapLogMgr();
	bool Load();

public:
	static bool CreateInstance();
	static void DestroyInstance();
	static CPlayTimeMapLogMgr* GetObj() { return m_cpSelf; }

	bool LoadLuaFile();
	void AddMap(const std::string in_MapName, const unsigned long in_MapID);
	bool IsLogMap(const unsigned long in_MapID);
};
