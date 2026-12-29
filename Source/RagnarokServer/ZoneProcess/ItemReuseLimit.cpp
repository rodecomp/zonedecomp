#include <stdio.h>
#include <string.h>
#include "ItemReuseLimit.h"
#include "EStateTypeInfoMgr.h"
#include "Path.h"
#include "../shared/ThreadText.h"

extern CPathData g_pathData;

CItemReuseLimit g_itemReuseLimit;

static const char g_irlFile[] = "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\itemreuselimit.cpp";

// OFFSET: 0x005A227C
// FUNCTION: fn_09009
FUNC_RESULT CItemReuseLimit::Init()
{
	FILE* fp = fopen(g_pathData.SetFileName("ItemReuseLimit.txt"), "r");
	if (fp == NULL)
	{
		return FUNC_RESULT(true, "good", g_irlFile, 0x15);
	}
	while (!feof(fp))
	{
		char line[1024];
		memset(line, 0, sizeof(line));
		if (fgets(line, sizeof(line), fp) == NULL)
		{
			break;
		}
		char buf[256] = { 0 };
		sscanf(line, "%s", buf);
		if (strstr(buf, "//") == NULL && strlen(buf) != 0)
		{
			int itemID = 0;
			int sec = 0;
			char name[256] = { 0 };
			sscanf(line, "%d%s%d", &itemID, name, &sec);
			int estateID = EStateTypeInfoMgr::GetObj()->GetEStateID(name);
			int time;
			if (sec == 0)
				time = 9999;
			else
				time = sec * 1000;
			if (estateID == -1)
			{
				fclose(fp);
				return FUNC_RESULT(false, ThreadText("ItemReuseLimit.txt\n%s", name), g_irlFile, 0x3e);
			}
			ITEMREUSE reuse;
			reuse.estateID = estateID;
			reuse.time = time;
			m_map.insert(std::make_pair(itemID, reuse));
		}
	}
	fclose(fp);
	return FUNC_RESULT(true, "good", g_irlFile, 0x45);
}

// OFFSET: 0x005A2240
// FUNCTION: fn_09008
bool CItemReuseLimit::GetItemReuseLimit(unsigned long in_ItemID, ITEMREUSE& out_Reuse)
{
	std::map<unsigned long, ITEMREUSE>::iterator iter = m_map.find(in_ItemID);
	if (iter == m_map.end())
	{
		return false;
	}
	out_Reuse = iter->second;
	return true;
}
