// The map list's loader of ASB6, included by CMapInfoMgr.cpp: it reads through
// NODBCSessionHandler, on a pooled "ipinfo" session. The base build's stand in CMapInfoMgr.cpp.

// OFFSET: 0x0075925D
// FUNCTION: fn_22047
std::pair<bool, std::string> CMapInfoMgr::LoadMapInfo()
{
	NODBCSessionHandler Handler(DBNAME::ipinfo);
	std::string Query = "select ZSID, MapName, MapID, type from MapInfo";
	SQLRETURN ret = Handler.ExecDirect(Query);
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\shared\\cmapinfomgr.cpp", 141, NULL);
			Handler.Disconnect();
		}
		return std::make_pair(false, std::string("ExecDirect:") + Query);
	}

	int MapID = 0;
	char MapName[24] = { 0 };
	int ZSID = 0;
	int type = 0;
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbChar = SQL_NTS;
	Handler.BindCol(1, SQL_C_SLONG, &ZSID, 0, &cbInt);
	Handler.BindCol(2, SQL_C_CHAR, MapName, sizeof(MapName), &cbChar);
	Handler.BindCol(3, SQL_C_SLONG, &MapID, 0, &cbInt);
	Handler.BindCol(4, SQL_C_SLONG, &type, 0, &cbInt);

	while (true)
	{
		ret = Handler.Fetch();
		if (SQL_NO_DATA == ret)
			break;

		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\shared\\cmapinfomgr.cpp", 167, NULL);
			Handler.Disconnect();
			return std::make_pair(false, std::string("Fetch"));
		}

		CMapInfo info;
		info.MapID = MapID;
		info.ZSID = ZSID;
		info.type = type;
		strncpy_s(info.Name, sizeof(info.Name), MapName, _TRUNCATE);
		info.bPlayerEnter = true;

		std::pair<std::map<unsigned int, CMapInfo>::iterator, bool> infoRet =
			m_MapInfoTbl.insert(std::pair<const unsigned int, CMapInfo>(MapID, info));
		if (!infoRet.second)
		{
			char buffer[260] = { 0 };
			_snprintf_s(buffer, sizeof(buffer), _TRUNCATE, "m_MapInfoTbl insert fail\n %s(%d)", info.Name, info.MapID);
			return std::make_pair(false, buffer);
		}

		std::pair<std::map<std::string, unsigned int>::iterator, bool> mapRet =
			m_MappingTbl.insert(std::pair<const std::string, unsigned int>(info.Name, info.MapID));
		if (!mapRet.second)
		{
			char buffer[260] = { 0 };
			_snprintf_s(buffer, sizeof(buffer), _TRUNCATE, "m_MappingTbl insert fail\n %s(%d)", info.Name, info.MapID);
			return std::make_pair(false, buffer);
		}
	}

	return std::make_pair(true, "good");
}
