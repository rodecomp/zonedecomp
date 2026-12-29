#pragma once
#include <list>
#include <string>

// CList (base build: LoadDGScriptList.obj): the script lines of one dungeon in DungeonList.txt
class CList
{
public:
	CList();
	virtual ~CList();

	bool AddScript(const char* script);
	bool GetList(std::list<std::string>& out);

private:
	std::list<std::string> m_list;
};
