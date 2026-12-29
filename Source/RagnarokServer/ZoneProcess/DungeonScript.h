#pragma once
#include <list>
#include <map>
#include <string>

class CList;

// CDungeonScript (base build: LoadDGScriptList.obj): dungeon name -> its script lines
class CDungeonScript
{
public:
	CDungeonScript();
	virtual ~CDungeonScript();

	bool Insert(const char* name);
	bool AddScript(const char* name, const char* script);
	const char* GetDungeonName();
	bool GetList(const char* name, std::list<std::string>& out);
	void GetNext();
	int GetCount() { return (int)m_map.size(); }

private:
	std::map<std::string, CList*> m_map;
};
