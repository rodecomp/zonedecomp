#pragma once
#include <list>
#include <string>
#include "DungeonScript.h"
#include "AegisBuilds.h"

// CLoadDGScriptList (base build: LoadDGScriptList.obj): reads .\npcdata\DungeonList.txt
class CLoadDGScriptList
{
public:
	CLoadDGScriptList();
	virtual ~CLoadDGScriptList();

	bool Load(const char* file);
	bool Parsing(const std::string in_text);
	const char* GetList(std::list<std::string>& out);
	void GetNext();
	int GetCount() { return m_script.GetCount(); }

private:
	CDungeonScript m_script;
};
