// The MVP table's loader of ASB6, included by MVPInfo.cpp: it queries through
// NODBCSessionHandler, on a pooled "script" session. The base build's stand in MVPInfo.cpp.

#include "../shared/ThreadText.h"
// OFFSET: 0x0044DC24
// FUNCTION: fn_02475
void CMVPInfo::LoadInfoFromDB()
{
	NODBCSessionHandler Handler(DBNAME::script);
	SQLRETURN ret = Handler.ExecDirect("select name, expPercent, itemName1, itemPercent1, itemName2, itemPercent2, itemName3, itemPercent3 from MVP");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\mvpinfo.cpp", 68, NULL);
			Handler.Disconnect();
		}
		return;
	}

	MVPINFO data;
	SQLLEN cbInt = 0;
	SQLLEN cbChar = SQL_NTS;
	Handler.BindCol(1, SQL_C_CHAR, data.name, sizeof(data.name), &cbChar);
	Handler.BindCol(2, SQL_C_SLONG, &data.expPercent, 0, &cbInt);
	Handler.BindCol(3, SQL_C_CHAR, data.itemName[0], sizeof(data.itemName[0]), &cbChar);
	Handler.BindCol(4, SQL_C_SLONG, &data.itemPercent[0], 0, &cbInt);
	Handler.BindCol(5, SQL_C_CHAR, data.itemName[1], sizeof(data.itemName[1]), &cbChar);
	Handler.BindCol(6, SQL_C_SLONG, &data.itemPercent[1], 0, &cbInt);
	Handler.BindCol(7, SQL_C_CHAR, data.itemName[2], sizeof(data.itemName[2]), &cbChar);
	Handler.BindCol(8, SQL_C_SLONG, &data.itemPercent[2], 0, &cbInt);

	while ((ret = Handler.Fetch()) != SQL_NO_DATA)
	{
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\mvpinfo.cpp", 91, NULL);
			Handler.Disconnect();
			return;
		}

		unsigned long job = g_monParameter.GetJobID(data.name);
		if (job == (unsigned long)-1)  // 0x44ddea
			MessageBoxA(NULL, ThreadText("unknown npc found!(%s)\nThe latest version update is needed\nNPCIdentity.lua\nNPCIdentitySvr.lua", data.name), "ERROR", MB_OK);
		MVPINFO* info = new (std::nothrow) MVPINFO;
		memcpy_s(info->name, sizeof(info->name), data.name, sizeof(data.name));
		info->expPercent = data.expPercent;
		memcpy_s(info->itemName[0], sizeof(info->itemName[0]), data.itemName[0], sizeof(data.itemName[0]));
		info->itemPercent[0] = data.itemPercent[0];
		memcpy_s(info->itemName[1], sizeof(info->itemName[1]), data.itemName[1], sizeof(data.itemName[1]));
		info->itemPercent[1] = data.itemPercent[1];
		memcpy_s(info->itemName[2], sizeof(info->itemName[2]), data.itemName[2], sizeof(data.itemName[2]));
		info->itemPercent[2] = data.itemPercent[2];
		this->AddInfo(job, info);
	}
}
