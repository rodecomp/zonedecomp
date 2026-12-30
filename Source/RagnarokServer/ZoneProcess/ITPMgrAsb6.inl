// The item database's loaders of ASB6, included by ITPMgr.cpp: they query through NODBCSessionHandler, on a pooled
// "script" session. The base build's stand in ITPMgr.cpp.

// OFFSET: 0x006F96A4
// FUNCTION: fn_19089
void CITPMgr::GetHeal()
{
	NODBCSessionHandler handler(DBNAME::script);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbStr = SQL_NTS;
	CITPHeal itp;
	handler.BindCol(1, SQL_C_ITEMID, &itp.m_ITID, 0, &cbInt);
	handler.BindCol(2, SQL_C_CHAR, itp.m_name, sizeof(itp.m_name), &cbStr);
	handler.BindCol(3, SQL_C_SLONG, &itp.m_minHp, 0, &cbInt);
	handler.BindCol(4, SQL_C_SLONG, &itp.m_maxHp, 0, &cbInt);
	handler.BindCol(5, SQL_C_SLONG, &itp.m_minSp, 0, &cbInt);
	handler.BindCol(6, SQL_C_SLONG, &itp.m_maxSp, 0, &cbInt);
	handler.BindCol(7, SQL_C_SLONG, &itp.m_states, 0, &cbInt);
	handler.BindCol(8, SQL_C_SLONG, &itp.m_price, 0, &cbInt);
	handler.BindCol(9, SQL_C_SLONG, &itp.m_weight, 0, &cbInt);
	handler.BindCol(10, SQL_C_SLONG, &itp.m_abuse_gause, 0, &cbInt);
	handler.BindCol(11, SQL_C_SSHORT, &itp.m_minLevel, 0, &cbInt);
	handler.BindCol(12, SQL_C_SSHORT, &itp.m_maxLevel, 0, &cbInt);

	SQLRETURN ret = handler.ExecDirect("{call usp_getheal2}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\item\\itpmgr.cpp", 570, NULL);
			handler.Disconnect();
		}
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\item\\itpmgr.cpp", 573, "CITPMgr::GetHeal, {call usp_getheal2}, RET = %d\n", ret);
		FailLoadItemDB("CITPMgr::GetHeal, usp_getheal2 failed", "DB Load Error");
	}

	while ((ret = handler.Fetch()) != SQL_NO_DATA)
	{
		if (SQL_ERROR == ret)
		{
			handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\item\\itpmgr.cpp", 583, NULL);
			handler.Disconnect();
			FailLoadItemDB("CITPMgr::GetHeal, ::SQLFetch failed", "DB Load Error");
		}

		CITPHeal* item = new (std::nothrow) CITPHeal();
		if (item == NULL)
			FailLoadItemDB("CITPMgr::GetHeal, new CITPHeal failed", "DB Load Error");

		item->m_ITID = itp.m_ITID;
		strcpy(item->m_name, itp.m_name);
		item->m_minHp = itp.m_minHp;
		item->m_maxHp = itp.m_maxHp;
		item->m_minSp = itp.m_minSp;
		item->m_maxSp = itp.m_maxSp;
		item->m_states = itp.m_states;
		item->m_price = itp.m_price;
		item->m_weight = itp.m_weight;
		item->m_abuse_gause = itp.m_abuse_gause;
		item->m_minLevel = itp.m_minLevel;
		item->m_maxLevel = itp.m_maxLevel;

		if (!this->AddITP(item))
		{
			delete item;
			FailLoadItemDB("CITPMgr::GetHeal, AddITP failed", "DB Load Error");
		}
	}
}

// OFFSET: 0x006F9FC9
// FUNCTION: fn_19105
void CITPMgr::GetSpecial()
{
	NODBCSessionHandler handler(DBNAME::script);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbStr = SQL_NTS;
	CITPSpecial itp;
	char effectName[32];
	handler.BindCol(1, SQL_C_ITEMID, &itp.m_ITID, 0, &cbInt);
	handler.BindCol(2, SQL_C_CHAR, itp.m_name, sizeof(itp.m_name), &cbStr);
	handler.BindCol(3, SQL_C_CHAR, effectName, sizeof(effectName), &cbStr);
	handler.BindCol(4, SQL_C_SLONG, &itp.m_price, 0, &cbInt);
	handler.BindCol(5, SQL_C_SLONG, &itp.m_weight, 0, &cbInt);
	handler.BindCol(6, SQL_C_SSHORT, &itp.m_minLevel, 0, &cbInt);
	handler.BindCol(7, SQL_C_SSHORT, &itp.m_maxLevel, 0, &cbInt);

	SQLRETURN ret = handler.ExecDirect("{call usp_getspecial2}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\item\\itpmgr.cpp", 642, NULL);
			handler.Disconnect();
		}
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\item\\itpmgr.cpp", 645, "CITPMgr::GetSpecial, {call usp_getspecial2}, RET = %d\n", ret);
		FailLoadItemDB("CITPMgr::GetSpecial, usp_getspecial2 failed", "DB Load Error");
	}

	while ((ret = handler.Fetch()) != SQL_NO_DATA)
	{
		if (SQL_ERROR == ret)
		{
			handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\item\\itpmgr.cpp", 655, NULL);
			handler.Disconnect();
			FailLoadItemDB("CITPMgr::GetSpecial, ::SQLFetch failed", "DB Load Error");
		}

		CITPSpecial* item = new (std::nothrow) CITPSpecial();
		if (item == NULL)
			FailLoadItemDB("CITPMgr::GetSpecial, new CITPSpecial failed", "DB Load Error");

		item->m_ITID = itp.m_ITID;
		strcpy(item->m_name, itp.m_name);
		item->m_effect = this->GetEffectID(effectName);
		item->m_price = itp.m_price;
		item->m_weight = itp.m_weight;
		item->m_minLevel = itp.m_minLevel;
		item->m_maxLevel = itp.m_maxLevel;

		if (!this->AddITP(item))
		{
			delete item;
			FailLoadItemDB("CITPMgr::GetSpecial, AddITP failed", "DB Load Error");
		}
	}
}

// OFFSET: 0x006F89AD
// FUNCTION: fn_19081
void CITPMgr::GetCard()
{
	NODBCSessionHandler handler(DBNAME::script);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbStr = SQL_NTS;
	CITPCard itp;
	handler.BindCol(1, SQL_C_ITEMID, &itp.m_ITID, 0, &cbInt);
	handler.BindCol(2, SQL_C_CHAR, itp.m_name, sizeof(itp.m_name), &cbStr);
	handler.BindCol(3, SQL_C_SLONG, &itp.m_price, 0, &cbInt);
	handler.BindCol(4, SQL_C_SLONG, &itp.m_weight, 0, &cbInt);
	handler.BindCol(5, SQL_C_SLONG, &itp.m_compositionType, 0, &cbInt);
	handler.BindCol(6, SQL_C_SLONG, &itp.m_compositionPos, 0, &cbInt);
	handler.BindCol(7, SQL_C_SLONG, &itp.m_class, 0, &cbInt);
	handler.BindCol(8, SQL_C_SLONG, &itp.m_property, 0, &cbInt);

	SQLRETURN ret = handler.ExecDirect("{call usp_getcard2}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\item\\itpmgr.cpp", 711, NULL);
			handler.Disconnect();
		}
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\item\\itpmgr.cpp", 715, "CITPMgr::GetCard, {call usp_getcard2}, RET = %d\n", ret);
		FailLoadItemDB("CITPMgr::GetCard, usp_getcard2 failed", "DB Load Error");
	}

	while ((ret = handler.Fetch()) != SQL_NO_DATA)
	{
		if (SQL_ERROR == ret)
		{
			handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\item\\itpmgr.cpp", 725, NULL);
			handler.Disconnect();
			FailLoadItemDB("CITPMgr::GetCard, ::SQLFetch failed", "DB Load Error");
		}

		CITPCard* item = new (std::nothrow) CITPCard();
		if (item == NULL)
			FailLoadItemDB("CITPMgr::GetCard, new CITPCard failed", "DB Load Error");

		item->m_ITID = itp.m_ITID;
		strcpy(item->m_name, itp.m_name);
		item->m_price = itp.m_price;
		item->m_weight = itp.m_weight;
		item->m_compositionType = itp.m_compositionType;
		item->m_compositionPos = itp.m_compositionPos;
		item->m_class = itp.m_class;
		item->m_property = itp.m_property;

		if (!this->AddITP(item))
		{
			delete item;
			FailLoadItemDB("CITPMgr::GetCard, AddITP failed", "DB Load Error");
		}
	}
}

// OFFSET: 0x006F8F4A
// FUNCTION: fn_19087
void CITPMgr::GetEvent()
{
	NODBCSessionHandler handler(DBNAME::script);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbStr = SQL_NTS;
	CITPEvent itp;
	handler.BindCol(1, SQL_C_ITEMID, &itp.m_ITID, 0, &cbInt);
	handler.BindCol(2, SQL_C_CHAR, itp.m_name, sizeof(itp.m_name), &cbStr);
	handler.BindCol(3, SQL_C_SLONG, &itp.m_price, 0, &cbInt);
	handler.BindCol(4, SQL_C_SLONG, &itp.m_weight, 0, &cbInt);

	SQLRETURN ret = handler.ExecDirect("{call usp_getevent2}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\item\\itpmgr.cpp", 774, NULL);
			handler.Disconnect();
		}
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\item\\itpmgr.cpp", 777, "CITPMgr::GetEvent, {call usp_getevent2}, RET = %d\n", ret);
		FailLoadItemDB("CITPMgr::GetEvent, usp_getevent2 failed", "DB Load Error");
	}

	while ((ret = handler.Fetch()) != SQL_NO_DATA)
	{
		if (SQL_ERROR == ret)
		{
			handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\item\\itpmgr.cpp", 786, NULL);
			handler.Disconnect();
			FailLoadItemDB("CITPMgr::GetEvent, ::SQLFetch failed", "DB Load Error");
		}

		CITPEvent* item = new (std::nothrow) CITPEvent();
		if (item == NULL)
			FailLoadItemDB("CITPMgr::GetEvent, new CITPEvent failed", "DB Load Error");

		item->m_ITID = itp.m_ITID;
		strcpy(item->m_name, itp.m_name);
		item->m_price = itp.m_price;
		item->m_weight = itp.m_weight;

		if (!this->AddITP(item))
		{
			delete item;
			FailLoadItemDB("CITPMgr::GetEvent, AddITP failed", "DB Load Error");
		}
	}
}

// OFFSET: 0x006F9DCF
// FUNCTION: fn_19104
void CITPMgr::GetQuest()
{
	NODBCSessionHandler handler(DBNAME::script);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbStr = SQL_NTS;
	CITPQuest itp;
	handler.BindCol(1, SQL_C_ITEMID, &itp.m_ITID, 0, &cbInt);
	handler.BindCol(2, SQL_C_CHAR, itp.m_name, sizeof(itp.m_name), &cbStr);

	SQLRETURN ret = handler.ExecDirect("{call usp_getguest2}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\item\\itpmgr.cpp", 828, NULL);
			handler.Disconnect();
		}
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\item\\itpmgr.cpp", 831, "CITPMgr::GetQuest, {call usp_getguest2}, RET = %d\n", ret);
		FailLoadItemDB("CITPMgr::GetQuest, usp_getguest2 failed", "DB Load Error");
	}

	while ((ret = handler.Fetch()) != SQL_NO_DATA)
	{
		if (SQL_ERROR == ret)
		{
			handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\item\\itpmgr.cpp", 841, NULL);
			handler.Disconnect();
			FailLoadItemDB("CITPMgr::GetQuest, ::SQLFetch failed", "DB Load Error");
		}

		CITPQuest* item = new (std::nothrow) CITPQuest();
		if (item == NULL)
			FailLoadItemDB("CITPMgr::GetQuest, new CITPQuest failed", "DB Load Error");

		item->m_ITID = itp.m_ITID;
		strcpy(item->m_name, itp.m_name);
		item->m_price = itp.m_price;
		item->m_weight = itp.m_weight;

		if (!this->AddITP(item))
		{
			delete item;
			FailLoadItemDB("CITPMgr::GetQuest, AddITP failed", "DB Load Error");
		}
	}
}

// OFFSET: 0x006F8714
// FUNCTION: fn_19080
void CITPMgr::GetCannonball()
{
	NODBCSessionHandler handler(DBNAME::script);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbStr = SQL_NTS;
	CITPCannonball itp;
	handler.BindCol(1, SQL_C_ITEMID, &itp.m_ITID, 0, &cbInt);
	handler.BindCol(2, SQL_C_CHAR, itp.m_name, sizeof(itp.m_name), &cbStr);
	handler.BindCol(3, SQL_C_SLONG, &itp.m_ATK, 0, &cbInt);
	handler.BindCol(4, SQL_C_SLONG, &itp.m_property, 0, &cbInt);
	handler.BindCol(5, SQL_C_SLONG, &itp.m_price, 0, &cbInt);
	handler.BindCol(6, SQL_C_SLONG, &itp.m_weight, 0, &cbInt);
	handler.BindCol(7, SQL_C_SSHORT, &itp.m_minLevel, 0, &cbInt);
	handler.BindCol(8, SQL_C_SSHORT, &itp.m_maxLevel, 0, &cbInt);

	SQLRETURN ret = handler.ExecDirect("{call usp_getcannonball2}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\item\\itpmgr.cpp", 892, NULL);
			handler.Disconnect();
		}
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\item\\itpmgr.cpp", 895, "CITPMgr::GetCannonball, {call usp_getcannonball2}, RET = %d\n", ret);
		FailLoadItemDB("CITPMgr::GetCannonball, usp_getcannonball2 failed", "DB Load Error");
	}

	while ((ret = handler.Fetch()) != SQL_NO_DATA)
	{
		if (SQL_ERROR == ret)
		{
			handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\item\\itpmgr.cpp", 905, NULL);
			handler.Disconnect();
			FailLoadItemDB("CITPMgr::GetCannonball, ::SQLFetch failed", "DB Load Error");
		}

		CITPCannonball* item = new (std::nothrow) CITPCannonball();
		if (item == NULL)
			FailLoadItemDB("CITPMgr::GetCannonball, new CITPCannonball failed", "DB Load Error");

		item->m_ITID = itp.m_ITID;
		strcpy(item->m_name, itp.m_name);
		item->m_ATK = itp.m_ATK;
		item->m_property = itp.m_property;
		item->m_price = itp.m_price;
		item->m_weight = itp.m_weight;
		item->m_minLevel = itp.m_minLevel;
		item->m_maxLevel = itp.m_maxLevel;

		if (!this->AddITP(item))
		{
			delete item;
			FailLoadItemDB("CITPMgr::GetCannonball, AddITP failed", "DB Load Error");
		}
	}
}

// OFFSET: 0x006F79DA
// FUNCTION: fn_19075
void CITPMgr::GetArrow()
{
	NODBCSessionHandler handler(DBNAME::script);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbStr = SQL_NTS;
	CITPArrow itp;
	handler.BindCol(1, SQL_C_ITEMID, &itp.m_ITID, 0, &cbInt);
	handler.BindCol(2, SQL_C_CHAR, itp.m_name, sizeof(itp.m_name), &cbStr);
	handler.BindCol(3, SQL_C_SLONG, &itp.m_ATK, 0, &cbInt);
	handler.BindCol(4, SQL_C_SLONG, &itp.m_property, 0, &cbInt);
	handler.BindCol(5, SQL_C_SLONG, &itp.m_price, 0, &cbInt);
	handler.BindCol(6, SQL_C_SLONG, &itp.m_weight, 0, &cbInt);
	handler.BindCol(7, SQL_C_SSHORT, &itp.m_minLevel, 0, &cbInt);
	handler.BindCol(8, SQL_C_SSHORT, &itp.m_maxLevel, 0, &cbInt);

	SQLRETURN ret = handler.ExecDirect("{call usp_getarrow2}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\item\\itpmgr.cpp", 960, NULL);
			handler.Disconnect();
		}
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\item\\itpmgr.cpp", 963, "CITPMgr::GetArrow, {call usp_getarrow2}, RET = %d\n", ret);
		FailLoadItemDB("CITPMgr::GetArrow, usp_getarrow2 failed", "DB Load Error");
	}

	while ((ret = handler.Fetch()) != SQL_NO_DATA)
	{
		if (SQL_ERROR == ret)
		{
			handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\item\\itpmgr.cpp", 973, NULL);
			handler.Disconnect();
			FailLoadItemDB("CITPMgr::GetArrow, ::SQLFetch failed", "DB Load Error");
		}

		CITPArrow* item = new (std::nothrow) CITPArrow();
		if (item == NULL)
			FailLoadItemDB("CITPMgr::GetArrow, new CITPArrow failed", "DB Load Error");

		item->m_ITID = itp.m_ITID;
		strcpy(item->m_name, itp.m_name);
		item->m_ATK = itp.m_ATK;
		item->m_property = itp.m_property;
		item->m_price = itp.m_price;
		item->m_weight = itp.m_weight;
		item->m_minLevel = itp.m_minLevel;
		item->m_maxLevel = itp.m_maxLevel;

		if (!this->AddITP(item))
		{
			delete item;
			FailLoadItemDB("CITPMgr::GetArrow, AddITP failed", "DB Load Error");
		}
	}
}

// OFFSET: 0x006F70F9
// FUNCTION: fn_19073
void CITPMgr::GetAmmo()
{
	NODBCSessionHandler handler(DBNAME::script);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbStr = SQL_NTS;
	CITPAmmo itp;
	handler.BindCol(1, SQL_C_ITEMID, &itp.m_ITID, 0, &cbInt);
	handler.BindCol(2, SQL_C_CHAR, itp.m_name, sizeof(itp.m_name), &cbStr);
	handler.BindCol(3, SQL_C_SLONG, &itp.m_ATK, 0, &cbInt);
	handler.BindCol(4, SQL_C_SLONG, &itp.m_property, 0, &cbInt);
	handler.BindCol(5, SQL_C_SLONG, &itp.m_price, 0, &cbInt);
	handler.BindCol(6, SQL_C_SLONG, &itp.m_weight, 0, &cbInt);
	handler.BindCol(7, SQL_C_SSHORT, &itp.m_minLevel, 0, &cbInt);
	handler.BindCol(8, SQL_C_SSHORT, &itp.m_maxLevel, 0, &cbInt);

	SQLRETURN ret = handler.ExecDirect("{call usp_getammo2}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\item\\itpmgr.cpp", 1027, NULL);
			handler.Disconnect();
		}
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\item\\itpmgr.cpp", 1030, "CITPMgr::GetAmmo, {call usp_getammo2}, RET = %d\n", ret);
		FailLoadItemDB("CITPMgr::GetAmmo, usp_getammo2 failed", "DB Load Error");
	}

	while ((ret = handler.Fetch()) != SQL_NO_DATA)
	{
		if (SQL_ERROR == ret)
		{
			handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\item\\itpmgr.cpp", 1040, NULL);
			handler.Disconnect();
			FailLoadItemDB("CITPMgr::GetAmmo, ::SQLFetch failed", "DB Load Error");
		}

		CITPAmmo* item = new (std::nothrow) CITPAmmo();
		if (item == NULL)
			FailLoadItemDB("CITPMgr::GetAmmo, new CITPAmmo failed", "DB Load Error");

		item->m_ITID = itp.m_ITID;
		strcpy(item->m_name, itp.m_name);
		item->m_ATK = itp.m_ATK;
		item->m_property = itp.m_property;
		item->m_price = itp.m_price;
		item->m_weight = itp.m_weight;
		item->m_minLevel = itp.m_minLevel;
		item->m_maxLevel = itp.m_maxLevel;

		if (!this->AddITP(item))
		{
			delete item;
			FailLoadItemDB("CITPMgr::GetAmmo, AddITP failed", "DB Load Error");
		}
	}
}

// OFFSET: 0x006FA52D
// FUNCTION: fn_19111
void CITPMgr::GetWeapon()
{
	NODBCSessionHandler handler(DBNAME::script);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbStr = SQL_NTS;
	CITPWeapon itp;
	char effectName[32];
	handler.BindCol(1, SQL_C_ITEMID, &itp.m_ITID, 0, &cbInt);
	handler.BindCol(2, SQL_C_CHAR, itp.m_name, sizeof(itp.m_name), &cbStr);
	handler.BindCol(3, SQL_C_SLONG, &itp.m_ATK, 0, &cbInt);
	handler.BindCol(4, SQL_C_SLONG, &itp.m_MATK, 0, &cbInt);
	handler.BindCol(5, SQL_C_SLONG, &itp.m_AR, 0, &cbInt);
	handler.BindCol(6, SQL_C_SLONG, &itp.m_maxSlot, 0, &cbInt);
	handler.BindCol(7, SQL_C_SLONG, &itp.m_str, 0, &cbInt);
	handler.BindCol(8, SQL_C_SLONG, &itp.m_int, 0, &cbInt);
	handler.BindCol(9, SQL_C_SLONG, &itp.m_vit, 0, &cbInt);
	handler.BindCol(10, SQL_C_SLONG, &itp.m_dex, 0, &cbInt);
	handler.BindCol(11, SQL_C_SLONG, &itp.m_agi, 0, &cbInt);
	handler.BindCol(12, SQL_C_SLONG, &itp.m_luk, 0, &cbInt);
	handler.BindCol(13, SQL_C_SSHORT, &itp.m_class, 0, &cbInt);
	handler.BindCol(14, SQL_C_CHAR, effectName, sizeof(effectName), &cbStr);
	handler.BindCol(15, SQL_C_SLONG, &itp.m_price, 0, &cbInt);
	handler.BindCol(16, SQL_C_SLONG, &itp.m_weight, 0, &cbInt);
	handler.BindCol(17, SQL_C_SLONG, &itp.m_sex, 0, &cbInt);
	handler.BindCol(18, SQL_C_SLONG, &itp.m_availableJob, 0, &cbInt);
	handler.BindCol(19, SQL_C_SLONG, &itp.m_level, 0, &cbInt);
	handler.BindCol(20, SQL_C_SLONG, &itp.m_location, 0, &cbInt);
	handler.BindCol(21, SQL_C_SLONG, &itp.m_property, 0, &cbInt);
	handler.BindCol(22, SQL_C_SLONG, &itp.m_isRefinable, 0, &cbInt);
	handler.BindCol(23, SQL_C_SLONG, &itp.m_isDamagable, 0, &cbInt);
	handler.BindCol(24, SQL_C_SSHORT, &itp.m_minLevel, 0, &cbInt);
	handler.BindCol(25, SQL_C_SSHORT, &itp.m_maxLevel, 0, &cbInt);

	SQLRETURN ret = handler.ExecDirect("{call usp_getweapon2}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\item\\itpmgr.cpp", 1126, NULL);
			handler.Disconnect();
		}
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\item\\itpmgr.cpp", 1129, "CITPMgr::GetWeapon, {call usp_getweapon2}, RET = %d\n", ret);
		FailLoadItemDB("CITPMgr::GetWeapon, usp_getweapon2 failed", "DB Load Error");
	}

	while ((ret = handler.Fetch()) != SQL_NO_DATA)
	{
		if (SQL_ERROR == ret)
		{
			handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\item\\itpmgr.cpp", 1139, NULL);
			handler.Disconnect();
			FailLoadItemDB("CITPMgr::GetWeapon, ::SQLFetch failed", "DB Load Error");
		}

		CITPWeapon* item = new (std::nothrow) CITPWeapon();
		if (item == NULL)
			FailLoadItemDB("CITPMgr::GetWeapon, new CITPWeapon failed", "DB Load Error");

		item->m_ITID = itp.m_ITID;
		strcpy(item->m_name, itp.m_name);
		item->m_ATK = itp.m_ATK;
		item->m_MATK = itp.m_MATK;
		item->m_AR = itp.m_AR;
		item->m_maxSlot = itp.m_maxSlot;
		item->m_str = itp.m_str;
		item->m_int = itp.m_int;
		item->m_vit = itp.m_vit;
		item->m_dex = itp.m_dex;
		item->m_agi = itp.m_agi;
		item->m_luk = itp.m_luk;
		item->m_class = itp.m_class;
		item->m_effect = this->GetEffectID(effectName);
		item->m_price = itp.m_price;
		item->m_weight = itp.m_weight;
		item->m_sex = itp.m_sex;
		item->m_availableJob = itp.m_availableJob;
		item->m_level = itp.m_level;
		item->m_location = itp.m_location;
		item->m_property = itp.m_property;
		item->m_isRefinable = itp.m_isRefinable;
		item->m_isDamagable = itp.m_isDamagable;
		item->m_minLevel = itp.m_minLevel;
		item->m_maxLevel = itp.m_maxLevel;

		if (!this->AddITP(item))
		{
			delete item;
			FailLoadItemDB("CITPMgr::GetWeapon, AddITP failed", "DB Load Error");
		}
	}
}

// OFFSET: 0x006F7C7D
// FUNCTION: fn_19078
void CITPMgr::GetBothhand()
{
	NODBCSessionHandler handler(DBNAME::script);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbStr = SQL_NTS;
	CITPBothhand itp;
	char effectName[32];
	handler.BindCol(1, SQL_C_ITEMID, &itp.m_ITID, 0, &cbInt);
	handler.BindCol(2, SQL_C_CHAR, itp.m_name, sizeof(itp.m_name), &cbStr);
	handler.BindCol(3, SQL_C_SLONG, &itp.m_ATK, 0, &cbInt);
	handler.BindCol(4, SQL_C_SLONG, &itp.m_MATK, 0, &cbInt);
	handler.BindCol(5, SQL_C_SLONG, &itp.m_AR, 0, &cbInt);
	handler.BindCol(6, SQL_C_SLONG, &itp.m_maxSlot, 0, &cbInt);
	handler.BindCol(7, SQL_C_SLONG, &itp.m_str, 0, &cbInt);
	handler.BindCol(8, SQL_C_SLONG, &itp.m_int, 0, &cbInt);
	handler.BindCol(9, SQL_C_SLONG, &itp.m_vit, 0, &cbInt);
	handler.BindCol(10, SQL_C_SLONG, &itp.m_dex, 0, &cbInt);
	handler.BindCol(11, SQL_C_SLONG, &itp.m_agi, 0, &cbInt);
	handler.BindCol(12, SQL_C_SLONG, &itp.m_luk, 0, &cbInt);
	handler.BindCol(13, SQL_C_SSHORT, &itp.m_class, 0, &cbInt);
	handler.BindCol(14, SQL_C_CHAR, effectName, sizeof(effectName), &cbStr);
	handler.BindCol(15, SQL_C_SLONG, &itp.m_price, 0, &cbInt);
	handler.BindCol(16, SQL_C_SLONG, &itp.m_weight, 0, &cbInt);
	handler.BindCol(17, SQL_C_SLONG, &itp.m_sex, 0, &cbInt);
	handler.BindCol(18, SQL_C_SLONG, &itp.m_availableJob, 0, &cbInt);
	handler.BindCol(19, SQL_C_SLONG, &itp.m_level, 0, &cbInt);
	handler.BindCol(20, SQL_C_SLONG, &itp.m_location, 0, &cbInt);
	handler.BindCol(21, SQL_C_SLONG, &itp.m_property, 0, &cbInt);
	handler.BindCol(22, SQL_C_SLONG, &itp.m_isRefinable, 0, &cbInt);
	handler.BindCol(23, SQL_C_SLONG, &itp.m_isDamagable, 0, &cbInt);
	handler.BindCol(24, SQL_C_SSHORT, &itp.m_minLevel, 0, &cbInt);
	handler.BindCol(25, SQL_C_SSHORT, &itp.m_maxLevel, 0, &cbInt);

	SQLRETURN ret = handler.ExecDirect("{call usp_getbothhand2}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\item\\itpmgr.cpp", 1247, NULL);
			handler.Disconnect();
		}
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\item\\itpmgr.cpp", 1250, "CITPMgr::GetBothhand, {call usp_getbothhand2}, RET = %d\n", ret);
		FailLoadItemDB("CITPMgr::GetBothhand, usp_getbothhand2 failed", "DB Load Error");
	}

	while ((ret = handler.Fetch()) != SQL_NO_DATA)
	{
		if (SQL_ERROR == ret)
		{
			handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\item\\itpmgr.cpp", 1259, NULL);
			handler.Disconnect();
			FailLoadItemDB("CITPMgr::GetBothhand, ::SQLFetch failed", "DB Load Error");
		}

		CITPBothhand* item = new (std::nothrow) CITPBothhand();
		if (item == NULL)
			FailLoadItemDB("CITPMgr::GetBothhand, new CITPBothhand failed", "DB Load Error");

		item->m_ITID = itp.m_ITID;
		strcpy(item->m_name, itp.m_name);
		item->m_ATK = itp.m_ATK;
		item->m_MATK = itp.m_MATK;
		item->m_AR = itp.m_AR;
		item->m_maxSlot = itp.m_maxSlot;
		item->m_str = itp.m_str;
		item->m_int = itp.m_int;
		item->m_vit = itp.m_vit;
		item->m_dex = itp.m_dex;
		item->m_agi = itp.m_agi;
		item->m_luk = itp.m_luk;
		item->m_class = itp.m_class;
		item->m_effect = this->GetEffectID(effectName);
		item->m_price = itp.m_price;
		item->m_weight = itp.m_weight;
		item->m_sex = itp.m_sex;
		item->m_availableJob = itp.m_availableJob;
		item->m_level = itp.m_level;
		item->m_location = itp.m_location;
		item->m_property = itp.m_property;
		item->m_isRefinable = itp.m_isRefinable;
		item->m_isDamagable = itp.m_isDamagable;
		item->m_minLevel = itp.m_minLevel;
		item->m_maxLevel = itp.m_maxLevel;

		if (!this->AddITP(item))
		{
			delete item;
			FailLoadItemDB("CITPMgr::GetBothhand, AddITP failed", "DB Load Error");
		}
	}
}

// OFFSET: 0x006F81DE
// FUNCTION: fn_19079
void CITPMgr::GetBow()
{
	NODBCSessionHandler handler(DBNAME::script);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbStr = SQL_NTS;
	CITPBow itp;
	char effectName[32];
	handler.BindCol(1, SQL_C_ITEMID, &itp.m_ITID, 0, &cbInt);
	handler.BindCol(2, SQL_C_CHAR, itp.m_name, sizeof(itp.m_name), &cbStr);
	handler.BindCol(3, SQL_C_SLONG, &itp.m_ATK, 0, &cbInt);
	handler.BindCol(4, SQL_C_SLONG, &itp.m_AR, 0, &cbInt);
	handler.BindCol(5, SQL_C_SLONG, &itp.m_maxSlot, 0, &cbInt);
	handler.BindCol(6, SQL_C_SLONG, &itp.m_str, 0, &cbInt);
	handler.BindCol(7, SQL_C_SLONG, &itp.m_int, 0, &cbInt);
	handler.BindCol(8, SQL_C_SLONG, &itp.m_vit, 0, &cbInt);
	handler.BindCol(9, SQL_C_SLONG, &itp.m_dex, 0, &cbInt);
	handler.BindCol(10, SQL_C_SLONG, &itp.m_agi, 0, &cbInt);
	handler.BindCol(11, SQL_C_SLONG, &itp.m_luk, 0, &cbInt);
	handler.BindCol(12, SQL_C_SSHORT, &itp.m_class, 0, &cbInt);
	handler.BindCol(13, SQL_C_CHAR, effectName, sizeof(effectName), &cbStr);
	handler.BindCol(14, SQL_C_SLONG, &itp.m_price, 0, &cbInt);
	handler.BindCol(15, SQL_C_SLONG, &itp.m_weight, 0, &cbInt);
	handler.BindCol(16, SQL_C_SLONG, &itp.m_sex, 0, &cbInt);
	handler.BindCol(17, SQL_C_SLONG, &itp.m_availableJob, 0, &cbInt);
	handler.BindCol(18, SQL_C_SLONG, &itp.m_level, 0, &cbInt);
	handler.BindCol(19, SQL_C_SLONG, &itp.m_location, 0, &cbInt);
	handler.BindCol(20, SQL_C_SLONG, &itp.m_property, 0, &cbInt);
	handler.BindCol(21, SQL_C_SLONG, &itp.m_isRefinable, 0, &cbInt);
	handler.BindCol(22, SQL_C_SLONG, &itp.m_isDamagable, 0, &cbInt);
	handler.BindCol(23, SQL_C_SSHORT, &itp.m_minLevel, 0, &cbInt);
	handler.BindCol(24, SQL_C_SSHORT, &itp.m_maxLevel, 0, &cbInt);

	SQLRETURN ret = handler.ExecDirect("{call usp_getbow2}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\item\\itpmgr.cpp", 1366, NULL);
			handler.Disconnect();
		}
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\item\\itpmgr.cpp", 1369, "CITPMgr::GetBow, {call usp_getbow2}, RET = %d\n", ret);
		FailLoadItemDB("CITPMgr::GetBow, usp_getbow2 failed", "DB Load Error");
	}

	while ((ret = handler.Fetch()) != SQL_NO_DATA)
	{
		if (SQL_ERROR == ret)
		{
			handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\item\\itpmgr.cpp", 1378, NULL);
			handler.Disconnect();
			FailLoadItemDB("CITPMgr::GetBow, ::SQLFetch failed", "DB Load Error");
		}

		CITPBow* item = new (std::nothrow) CITPBow();
		if (item == NULL)
			FailLoadItemDB("CITPMgr::GetBow, new CITPBow failed", "DB Load Error");

		item->m_ITID = itp.m_ITID;
		strcpy(item->m_name, itp.m_name);
		item->m_ATK = itp.m_ATK;
		item->m_AR = itp.m_AR;
		item->m_maxSlot = itp.m_maxSlot;
		item->m_str = itp.m_str;
		item->m_int = itp.m_int;
		item->m_vit = itp.m_vit;
		item->m_dex = itp.m_dex;
		item->m_agi = itp.m_agi;
		item->m_luk = itp.m_luk;
		item->m_class = itp.m_class;
		item->m_effect = this->GetEffectID(effectName);
		item->m_price = itp.m_price;
		item->m_weight = itp.m_weight;
		item->m_sex = itp.m_sex;
		item->m_availableJob = itp.m_availableJob;
		item->m_level = itp.m_level;
		item->m_location = itp.m_location;
		item->m_property = itp.m_property;
		item->m_isRefinable = itp.m_isRefinable;
		item->m_isDamagable = itp.m_isDamagable;
		item->m_minLevel = itp.m_minLevel;
		item->m_maxLevel = itp.m_maxLevel;

		if (!this->AddITP(item))
		{
			delete item;
			FailLoadItemDB("CITPMgr::GetBow, AddITP failed", "DB Load Error");
		}
	}
}

// OFFSET: 0x006F916E
// FUNCTION: fn_19088
void CITPMgr::GetGun()
{
	NODBCSessionHandler handler(DBNAME::script);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbStr = SQL_NTS;
	CITPGun itp;
	char effectName[32];
	handler.BindCol(1, SQL_C_ITEMID, &itp.m_ITID, 0, &cbInt);
	handler.BindCol(2, SQL_C_CHAR, itp.m_name, sizeof(itp.m_name), &cbStr);
	handler.BindCol(3, SQL_C_SLONG, &itp.m_ATK, 0, &cbInt);
	handler.BindCol(4, SQL_C_SLONG, &itp.m_AR, 0, &cbInt);
	handler.BindCol(5, SQL_C_SLONG, &itp.m_maxSlot, 0, &cbInt);
	handler.BindCol(6, SQL_C_SLONG, &itp.m_str, 0, &cbInt);
	handler.BindCol(7, SQL_C_SLONG, &itp.m_int, 0, &cbInt);
	handler.BindCol(8, SQL_C_SLONG, &itp.m_vit, 0, &cbInt);
	handler.BindCol(9, SQL_C_SLONG, &itp.m_dex, 0, &cbInt);
	handler.BindCol(10, SQL_C_SLONG, &itp.m_agi, 0, &cbInt);
	handler.BindCol(11, SQL_C_SLONG, &itp.m_luk, 0, &cbInt);
	handler.BindCol(12, SQL_C_SSHORT, &itp.m_class, 0, &cbInt);
	handler.BindCol(13, SQL_C_CHAR, effectName, sizeof(effectName), &cbStr);
	handler.BindCol(14, SQL_C_SLONG, &itp.m_price, 0, &cbInt);
	handler.BindCol(15, SQL_C_SLONG, &itp.m_weight, 0, &cbInt);
	handler.BindCol(16, SQL_C_SLONG, &itp.m_sex, 0, &cbInt);
	handler.BindCol(17, SQL_C_SLONG, &itp.m_availableJob, 0, &cbInt);
	handler.BindCol(18, SQL_C_SLONG, &itp.m_level, 0, &cbInt);
	handler.BindCol(19, SQL_C_SLONG, &itp.m_location, 0, &cbInt);
	handler.BindCol(20, SQL_C_SLONG, &itp.m_property, 0, &cbInt);
	handler.BindCol(21, SQL_C_SLONG, &itp.m_isRefinable, 0, &cbInt);
	handler.BindCol(22, SQL_C_SLONG, &itp.m_isDamagable, 0, &cbInt);
	handler.BindCol(23, SQL_C_SSHORT, &itp.m_minLevel, 0, &cbInt);
	handler.BindCol(24, SQL_C_SSHORT, &itp.m_maxLevel, 0, &cbInt);

	SQLRETURN ret = handler.ExecDirect("{call usp_getgun2}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\item\\itpmgr.cpp", 1485, NULL);
			handler.Disconnect();
		}
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\item\\itpmgr.cpp", 1488, "CITPMgr::GetGun, {call usp_getgun2}, RET = %d\n", ret);
		FailLoadItemDB("CITPMgr::GetGun, usp_getgun2 failed", "DB Load Error");
	}

	while ((ret = handler.Fetch()) != SQL_NO_DATA)
	{
		if (SQL_ERROR == ret)
		{
			handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\item\\itpmgr.cpp", 1498, NULL);
			handler.Disconnect();
			FailLoadItemDB("CITPMgr::GetGun, ::SQLFetch failed", "DB Load Error");
		}

		CITPGun* item = new (std::nothrow) CITPGun();
		if (item == NULL)
			FailLoadItemDB("CITPMgr::GetGun, new CITPGun failed", "DB Load Error");

		item->m_ITID = itp.m_ITID;
		strcpy(item->m_name, itp.m_name);
		item->m_ATK = itp.m_ATK;
		item->m_AR = itp.m_AR;
		item->m_maxSlot = itp.m_maxSlot;
		item->m_str = itp.m_str;
		item->m_int = itp.m_int;
		item->m_vit = itp.m_vit;
		item->m_dex = itp.m_dex;
		item->m_agi = itp.m_agi;
		item->m_luk = itp.m_luk;
		item->m_class = itp.m_class;
		item->m_effect = this->GetEffectID(effectName);
		item->m_price = itp.m_price;
		item->m_weight = itp.m_weight;
		item->m_sex = itp.m_sex;
		item->m_availableJob = itp.m_availableJob;
		item->m_level = itp.m_level;
		item->m_location = itp.m_location;
		item->m_property = itp.m_property;
		item->m_isRefinable = itp.m_isRefinable;
		item->m_isDamagable = itp.m_isDamagable;
		item->m_minLevel = itp.m_minLevel;
		item->m_maxLevel = itp.m_maxLevel;

		if (!this->AddITP(item))
		{
			delete item;
			FailLoadItemDB("CITPMgr::GetGun, AddITP failed", "DB Load Error");
		}
	}
}

// OFFSET: 0x006F8C4F
// FUNCTION: fn_19082
void CITPMgr::GetCashPointItem()
{
	NODBCSessionHandler handler(DBNAME::script);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbStr = SQL_NTS;
	CITPCashPointItem itp;
	handler.BindCol(1, SQL_C_ITEMID, &itp.m_ITID, 0, &cbInt);
	handler.BindCol(2, SQL_C_CHAR, itp.m_name, sizeof(itp.m_name), &cbStr);
	handler.BindCol(3, SQL_C_SLONG, &itp.m_price, 0, &cbInt);
	handler.BindCol(4, SQL_C_SLONG, &itp.m_weight, 0, &cbInt);
	handler.BindCol(5, SQL_C_SLONG, &itp.m_ChangeItemID, 0, &cbInt);
	handler.BindCol(6, SQL_C_SLONG, &itp.m_Count, 0, &cbInt);

	SQLRETURN ret = handler.ExecDirect("{call usp_getcashpointitem2}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\item\\itpmgr.cpp", 2724, NULL);
			handler.Disconnect();
		}
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\item\\itpmgr.cpp", 2728, "CITPMgr::GetCashPointItem, {call usp_getcashpointitem2}, RET = %d\n", ret);
		FailLoadItemDB("CITPMgr::GetCashPointItem, usp_getcashpointitem2 failed", "DB Load Error");
	}

	while ((ret = handler.Fetch()) != SQL_NO_DATA)
	{
		if (SQL_ERROR == ret)
		{
			handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\item\\itpmgr.cpp", 2738, NULL);
			handler.Disconnect();
			FailLoadItemDB("CITPMgr::GetCashPointItem, ::SQLFetch failed", "DB Load Error");
		}

		CITPCashPointItem* item = new (std::nothrow) CITPCashPointItem;
		if (item == NULL)
			FailLoadItemDB("CITPMgr::GetCashPointItem, new CITPCashPointItem failed", "DB Load Error");

		item->m_ITID = itp.m_ITID;
		strcpy(item->m_name, itp.m_name);
		item->m_price = itp.m_price;
		item->m_weight = itp.m_weight;
		item->m_ChangeItemID = itp.m_ChangeItemID;
		item->m_Count = itp.m_Count;

		if (!this->AddITP(item))
		{
			delete item;
			FailLoadItemDB("CITPMgr::GetCashPointItem, AddITP failed", "DB Load Error");
		}
	}
}

// OFFSET: 0x006F7392
// FUNCTION: fn_19074
void CITPMgr::GetArmor(unsigned long type)
{
	NODBCSessionHandler handler(DBNAME::script);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbStr = SQL_NTS;
	CITPArmor itp;
	char effectName[32];
	handler.BindCol(1, SQL_C_ITEMID, &itp.m_ITID, 0, &cbInt);
	handler.BindCol(2, SQL_C_CHAR, itp.m_name, sizeof(itp.m_name), &cbStr);
	handler.BindCol(3, SQL_C_SLONG, &itp.m_defencePower, 0, &cbInt);
	handler.BindCol(4, SQL_C_SLONG, &itp.m_maxSlot, 0, &cbInt);
	handler.BindCol(5, SQL_C_SLONG, &itp.m_str, 0, &cbInt);
	handler.BindCol(6, SQL_C_SLONG, &itp.m_int, 0, &cbInt);
	handler.BindCol(7, SQL_C_SLONG, &itp.m_vit, 0, &cbInt);
	handler.BindCol(8, SQL_C_SLONG, &itp.m_dex, 0, &cbInt);
	handler.BindCol(9, SQL_C_SLONG, &itp.m_agi, 0, &cbInt);
	handler.BindCol(10, SQL_C_SLONG, &itp.m_luk, 0, &cbInt);
	handler.BindCol(11, SQL_C_SLONG, &itp.m_maxHp, 0, &cbInt);
	handler.BindCol(12, SQL_C_SLONG, &itp.m_maxSp, 0, &cbInt);
	handler.BindCol(13, SQL_C_CHAR, effectName, sizeof(effectName), &cbStr);
	handler.BindCol(14, SQL_C_SLONG, &itp.m_price, 0, &cbInt);
	handler.BindCol(15, SQL_C_SLONG, &itp.m_weight, 0, &cbInt);
	handler.BindCol(16, SQL_C_SLONG, &itp.m_sex, 0, &cbInt);
	handler.BindCol(17, SQL_C_SLONG, &itp.m_availableJob, 0, &cbInt);
	handler.BindCol(18, SQL_C_SLONG, &itp.m_location, 0, &cbInt);
	handler.BindCol(19, SQL_C_SLONG, &itp.m_mdef, 0, &cbInt);
	handler.BindCol(20, SQL_C_SSHORT, &itp.m_class, 0, &cbInt);
	handler.BindCol(21, SQL_C_SLONG, &itp.m_isRefinable, 0, &cbInt);
	handler.BindCol(22, SQL_C_SLONG, &itp.m_isDamagable, 0, &cbInt);
	handler.BindCol(23, SQL_C_SSHORT, &itp.m_minLevel, 0, &cbInt);
	handler.BindCol(24, SQL_C_SSHORT, &itp.m_maxLevel, 0, &cbInt);

	char query[128] = { 0 };
	sprintf_s(query, sizeof(query), "{call %s}", GetITPArmorUSP(type));
	SQLRETURN ret = handler.ExecDirect(query);
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			handler.OutputErrorString(g_itpFile, 2528, NULL);
			handler.Disconnect();
		}
		NCriticalErrorLog::GetObj()->WriteFmt(g_itpFile, 2532, "CITPMgr::GetArmor, %s, RET = %d\n", query, ret);
		char message[128] = { 0 };
		sprintf_s(message, sizeof(message), "CITPMgr::GetArmor, %s failed", query);
		FailLoadItemDB(message, "DB Load Error");
	}

	while ((ret = handler.Fetch()) != SQL_NO_DATA)
	{
		if (SQL_ERROR == ret)
		{
			handler.OutputErrorString(g_itpFile, 2544, NULL);
			handler.Disconnect();
			FailLoadItemDB("CITPMgr::GetArmor, ::SQLFetch failed", "DB Load Error");
		}

		std::tr1::tuple<CITPArmor*, std::string> object = GetITPAmorObject(type);
		CITPArmor* item = std::tr1::get<0>(object);
		if (item == NULL)
		{
			char message[128] = { 0 };
			sprintf_s(message, sizeof(message), "CITPMgr::GetArmor, new %s failed", std::tr1::get<1>(object).c_str());
			FailLoadItemDB(message, "DB Load Error");
			return;
		}

		item->m_ITID = itp.m_ITID;
		strcpy(item->m_name, itp.m_name);
		item->m_defencePower = itp.m_defencePower;
		item->m_maxSlot = itp.m_maxSlot;
		item->m_str = itp.m_str;
		item->m_int = itp.m_int;
		item->m_vit = itp.m_vit;
		item->m_dex = itp.m_dex;
		item->m_agi = itp.m_agi;
		item->m_luk = itp.m_luk;
		item->m_maxHp = itp.m_maxHp;
		item->m_maxSp = itp.m_maxSp;
		item->m_effect = this->GetEffectID(effectName);
		item->m_price = itp.m_price;
		item->m_weight = itp.m_weight;
		item->m_sex = itp.m_sex;
		item->m_availableJob = itp.m_availableJob;
		item->m_location = itp.m_location;
		item->m_mdef = itp.m_mdef;
		item->m_class = itp.m_class;
		item->m_isRefinable = itp.m_isRefinable;
		item->m_isDamagable = itp.m_isDamagable;
		item->m_minLevel = itp.m_minLevel;
		item->m_maxLevel = itp.m_maxLevel;

		if (!this->AddITP(item))
		{
			delete item;
			FailLoadItemDB("CITPMgr::GetArmor, AddITP failed", "DB Load Error");
			return;
		}
	}
}

// OFFSET: 0x006FA297
// FUNCTION: fn_19106
bool CITPMgr::GetThrow()
{
	NODBCSessionHandler handler(DBNAME::script);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbStr = SQL_NTS;
	CITPThrow itp;
	handler.BindCol(1, SQL_C_ITEMID, &itp.m_ITID, 0, &cbInt);
	handler.BindCol(2, SQL_C_CHAR, itp.m_name, sizeof(itp.m_name), &cbStr);
	handler.BindCol(3, SQL_C_SLONG, &itp.m_ATK, 0, &cbInt);
	handler.BindCol(4, SQL_C_SLONG, &itp.m_property, 0, &cbInt);
	handler.BindCol(5, SQL_C_SLONG, &itp.m_price, 0, &cbInt);
	handler.BindCol(6, SQL_C_SLONG, &itp.m_weight, 0, &cbInt);
	handler.BindCol(7, SQL_C_SLONG, &itp.m_availableJob, 0, &cbInt);
	handler.BindCol(8, SQL_C_SSHORT, &itp.m_minLevel, 0, &cbInt);
	handler.BindCol(9, SQL_C_SSHORT, &itp.m_maxLevel, 0, &cbInt);

	SQLRETURN ret = handler.ExecDirect("{call usp_getthrow2}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\item\\itpmgr.cpp", 3227, NULL);
			handler.Disconnect();
		}
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\item\\itpmgr.cpp", 3230, "CITPMgr::GetThrow, {call usp_getthrow2}, RET = %d\n", ret);
		return false;
	}

	while ((ret = handler.Fetch()) != SQL_NO_DATA)
	{
		if (SQL_ERROR == ret)
		{
			handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\item\\itpmgr.cpp", 3239, NULL);
			handler.Disconnect();
			return false;
		}

		CITPThrow* item = new (std::nothrow) CITPThrow();
		if (item == NULL)
			return false;

		item->m_ITID = itp.m_ITID;
		strcpy(item->m_name, itp.m_name);
		item->m_price = itp.m_price;
		item->m_ATK = itp.m_ATK;
		item->m_property = itp.m_property;
		item->m_weight = itp.m_weight;
		item->m_availableJob = itp.m_availableJob;
		item->m_minLevel = itp.m_minLevel;
		item->m_maxLevel = itp.m_maxLevel;

		if (!this->AddITP(item))
		{
			delete item;
			return false;
		}
	}
	return true;
}
