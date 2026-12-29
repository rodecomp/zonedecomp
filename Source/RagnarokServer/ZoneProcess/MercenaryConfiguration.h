// CMercenaryConfiguration: the mercenary summon scrolls (MercenaryConfiguration.cpp, base build PDB), read from
// mercenary.lua's scroll_list table (item name = ITID). A singleton made by the zone's startup.
#pragma once
#include <map>
#include <string>

class CMercenaryConfiguration
{
public:
	typedef std::map<int, std::string> SCROLL_CONTAINER;
	typedef SCROLL_CONTAINER::iterator SCROLL_CONTAINER_ITER;
private:
	bool Create();
public:
	bool isOK() const { return m_bOK; }
	bool isScroll(int in_ITID);
	static bool CreateInstance();
	static void DestroyInstance();
private:
	static CMercenaryConfiguration* m_cpSelf;
	const char* m_ConfigurationFileName;
	bool m_bOK;
	SCROLL_CONTAINER m_ScrollContainer;
public:
	static CMercenaryConfiguration* GetObj() { return m_cpSelf; }
private:
	CMercenaryConfiguration();
	virtual ~CMercenaryConfiguration();
};
