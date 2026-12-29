// CDGNpcMgr: the memorial dungeons' NPC scripts (CDGNpcBin) by instant map name. Members as the base build's PDB
// declares them.
#pragma once
#include <map>
#include <string>

class CDGNpcBin;

class CDGNpcMgr
{
public:
	CDGNpcMgr();
	virtual ~CDGNpcMgr();

public:
	void Clear();
	static CDGNpcMgr* GetObj();
	bool AddInstantMap(const char* name);
	void DeleteDunGeon(const char* name);
	CDGNpcBin* FindDunGeonBin(const char* name);

private:
	static CDGNpcMgr* m_cpSelf;
	std::map<std::string, CDGNpcBin*> m_map;
};
