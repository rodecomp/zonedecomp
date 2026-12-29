// CImportantItem (base build PDB): the items whose every move is logged (LoadImportantItem: CProcessMgr.cpp). Its one
// object, g_importantItem, is ZoneProcess2nd.cpp's. IsImportantItem is inline: the base build keeps its copy in
// PCItemInventoryMgr.obj.
#pragma once
#include <map>

class CImportantItem
{
public:
	CImportantItem() {}
	~CImportantItem() {}

	void LoadImportantItem();
	// OFFSET: 0x0040B068
	// FUNCTION: fn_00467
	int IsImportantItem(unsigned long ITID)
	{
		std::map<unsigned long, unsigned long>::iterator iter = m_mapImportantItem.find(ITID);
		return iter != m_mapImportantItem.end() ? 1 : 0;
	}

private:
	std::map<unsigned long, unsigned long> m_mapImportantItem;
};

extern CImportantItem g_importantItem;
