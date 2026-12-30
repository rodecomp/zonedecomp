// The monster tables' loaders of ASB6, included by MonParameterMgr.cpp: they query through NODBCSessionHandler, on a
// pooled "script" session. The base build's stand in MonParameterMgr.cpp.

// OFFSET: 0x0044C7E4
// FUNCTION: fn_02449
bool CMonParameterMgr::LoadMonParameter()
{
	NODBCSessionHandler Handler(DBNAME::script);
	SQLRETURN ret = Handler.ExecDirect("{call usp_getmonparameter}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\monparametermgr.cpp", 250, NULL);
			Handler.Disconnect();
		}
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\monparametermgr.cpp", 253, "SQLExecDirect()");
		return false;
	}

	MONPARAMETER par;
	SQLLEN cbInt = 0;
	SQLLEN cbChar = SQL_NTS;
	Handler.BindCol(1, SQL_C_CHAR, par.name, sizeof(par.name), &cbChar);
	Handler.BindCol(2, SQL_C_SLONG, &par.aRan, 0, &cbInt);
	Handler.BindCol(3, SQL_C_SLONG, &par.LV, 0, &cbInt);
	Handler.BindCol(4, SQL_C_SLONG, &par.HP, 0, &cbInt);
	Handler.BindCol(5, SQL_C_SLONG, &par.SP, 0, &cbInt);
	Handler.BindCol(6, SQL_C_SLONG, &par.str, 0, &cbInt);
	Handler.BindCol(7, SQL_C_SLONG, &par.Int, 0, &cbInt);
	Handler.BindCol(8, SQL_C_SLONG, &par.vit, 0, &cbInt);
	Handler.BindCol(9, SQL_C_SLONG, &par.dex, 0, &cbInt);
	Handler.BindCol(10, SQL_C_SLONG, &par.agi, 0, &cbInt);
	Handler.BindCol(11, SQL_C_SLONG, &par.luk, 0, &cbInt);
	Handler.BindCol(12, SQL_C_SLONG, &par.atk1, 0, &cbInt);
	Handler.BindCol(13, SQL_C_SLONG, &par.atk2, 0, &cbInt);
	Handler.BindCol(14, SQL_C_SLONG, &par.def, 0, &cbInt);
	Handler.BindCol(15, SQL_C_SLONG, &par.exp, 0, &cbInt);
	Handler.BindCol(16, SQL_C_SLONG, &par.jexp, 0, &cbInt);
	Handler.BindCol(17, SQL_C_SLONG, &par.inc, 0, &cbInt);
	Handler.BindCol(18, SQL_C_SLONG, &par.as, 0, &cbInt);
	Handler.BindCol(19, SQL_C_SLONG, &par.es, 0, &cbInt);
	Handler.BindCol(20, SQL_C_SLONG, &par.mSpeed, 0, &cbInt);
	Handler.BindCol(21, SQL_C_SLONG, &par.rechargeTime, 0, &cbInt);
	Handler.BindCol(22, SQL_C_SLONG, &par.attackedMT, 0, &cbInt);
	Handler.BindCol(23, SQL_C_SLONG, &par.attackMT, 0, &cbInt);
	Handler.BindCol(24, SQL_C_SLONG, &par.property, 0, &cbInt);
	Handler.BindCol(25, SQL_C_SLONG, &par.scale, 0, &cbInt);
	Handler.BindCol(26, SQL_C_SLONG, &par._class, 0, &cbInt);
	Handler.BindCol(27, SQL_C_SLONG, &par.race, 0, &cbInt);
	Handler.BindCol(28, SQL_C_SLONG, &par.mdef, 0, &cbInt);
	Handler.BindCol(29, SQL_C_SLONG, &par.attr, 0, &cbInt);

	while (true)
	{
		memset(&par, 0, sizeof(par));
		ret = Handler.Fetch();
		if (SQL_NO_DATA == ret)
			break;
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\monparametermgr.cpp", 302, NULL);
			Handler.Disconnect();
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\monparametermgr.cpp", 304, "Fetch()");
			return false;
		}

		par.name[sizeof(par.name) - 1] = '\0';
		int job = this->GetJobID(par.name);
		if (job == -1)
			continue;

		std::auto_ptr<MONPARAMETER> newPar(new MONPARAMETER());
		if (newPar.get() == NULL)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\monparametermgr.cpp", 322, "new MONPARAMETER()");
			return false;
		}
		*newPar = par;

		if (!m_parameter.insert(std::make_pair(job, newPar.get())).second)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\monparametermgr.cpp", 327, "LoadMonParameter duplicate: %d", job);
			return false;
		}
		newPar.release();
	}

	return true;
}

// OFFSET: 0x0044C258
// FUNCTION: fn_02448
void CMonParameterMgr::LoadMonMakingItem()
{
	NODBCSessionHandler Handler(DBNAME::script);
	SQLRETURN ret = Handler.ExecDirect("{call usp_Getmonmakingitem2}");  // 0x44c258: with an option group for every item
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\monparametermgr.cpp", 561, "%s", Handler.GetErrorString().c_str());
			Handler.Disconnect();
		}
		return;
	}

	SQLLEN cbInt = 0;
	SQLLEN cbChar = SQL_NTS;
	char name[25];
	TEMP_MONITEMINFO item;
	Handler.BindCol(1, SQL_C_CHAR, name, sizeof(name), &cbChar);
	Handler.BindCol(2, SQL_C_CHAR, item.item[0].name, sizeof(item.item[0].name), &cbChar);
	Handler.BindCol(3, SQL_C_SLONG, &item.item[0].percent, 0, &cbInt);
	Handler.BindCol(4, SQL_C_CHAR, item.item[0].optGroup, sizeof(item.item[0].optGroup), &cbInt);
	Handler.BindCol(5, SQL_C_CHAR, item.item[1].name, sizeof(item.item[1].name), &cbChar);
	Handler.BindCol(6, SQL_C_SLONG, &item.item[1].percent, 0, &cbInt);
	Handler.BindCol(7, SQL_C_CHAR, item.item[1].optGroup, sizeof(item.item[1].optGroup), &cbInt);
	Handler.BindCol(8, SQL_C_CHAR, item.item[2].name, sizeof(item.item[2].name), &cbChar);
	Handler.BindCol(9, SQL_C_SLONG, &item.item[2].percent, 0, &cbInt);
	Handler.BindCol(10, SQL_C_CHAR, item.item[2].optGroup, sizeof(item.item[2].optGroup), &cbInt);
	Handler.BindCol(11, SQL_C_CHAR, item.item[3].name, sizeof(item.item[3].name), &cbChar);
	Handler.BindCol(12, SQL_C_SLONG, &item.item[3].percent, 0, &cbInt);
	Handler.BindCol(13, SQL_C_CHAR, item.item[3].optGroup, sizeof(item.item[3].optGroup), &cbInt);
	Handler.BindCol(14, SQL_C_CHAR, item.item[4].name, sizeof(item.item[4].name), &cbChar);
	Handler.BindCol(15, SQL_C_SLONG, &item.item[4].percent, 0, &cbInt);
	Handler.BindCol(16, SQL_C_CHAR, item.item[4].optGroup, sizeof(item.item[4].optGroup), &cbInt);
	Handler.BindCol(17, SQL_C_CHAR, item.item[5].name, sizeof(item.item[5].name), &cbChar);
	Handler.BindCol(18, SQL_C_SLONG, &item.item[5].percent, 0, &cbInt);
	Handler.BindCol(19, SQL_C_CHAR, item.item[5].optGroup, sizeof(item.item[5].optGroup), &cbInt);
	Handler.BindCol(20, SQL_C_CHAR, item.item[6].name, sizeof(item.item[6].name), &cbChar);
	Handler.BindCol(21, SQL_C_SLONG, &item.item[6].percent, 0, &cbInt);
	Handler.BindCol(22, SQL_C_CHAR, item.item[6].optGroup, sizeof(item.item[6].optGroup), &cbInt);
	Handler.BindCol(23, SQL_C_CHAR, item.item[7].name, sizeof(item.item[7].name), &cbChar);
	Handler.BindCol(24, SQL_C_SLONG, &item.item[7].percent, 0, &cbInt);
	Handler.BindCol(25, SQL_C_CHAR, item.item[7].optGroup, sizeof(item.item[7].optGroup), &cbInt);

	while ((ret = Handler.Fetch()) != SQL_NO_DATA)
	{
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\monparametermgr.cpp", 602, NULL);
			Handler.Disconnect();
			return;
		}

		const unsigned long nKeyWord = this->GetJobID(name);
		std::map<unsigned long, MONPARAMETER*>::iterator iter = m_parameter.find(nKeyWord);
		if (iter == m_parameter.end())
			continue;

		for (int i = 0; i < 8; ++i)
		{
			MONITEMPERCENT& drop = iter->second->itemInfo[i];
			drop.percent = drop.ITID = 0;
			const int ITID = g_itpMgr.GetITID(item.item[i].name);
			if (ITID >= 500)
			{
				drop.ITID = ITID;
				drop.percent = item.item[i].percent;
				memcpy_s(drop.optGroup, sizeof(drop.optGroup), item.item[i].optGroup, sizeof(drop.optGroup));
			}
			else
			{
				char buffer[260] = { 0 };
				sprintf_s(buffer, sizeof(buffer), "monster[%s] drop unregistered item[%s] ", name, item.item[i].name);
				MessageBoxA(NULL, buffer, "database monmakingitem error", MB_OK);
			}
		}
	}
}

// OFFSET: 0x0044BC57
// FUNCTION: fn_02447
void CMonParameterMgr::LoadEventMonParameter()
{
	NODBCSessionHandler Handler(DBNAME::script);
	SQLLEN cbInt = 0;
	char name[24] = { 0 };
	SQLLEN cbChar = SQL_NTS;
	unsigned long nKeyWord;
	SQLRETURN ret = Handler.ExecDirect("{call GetEventMonParameter}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\monparametermgr.cpp", 0x3d3, NULL);
			Handler.Disconnect();
		}
		return;
	}

	MONPARAMETER par;
	Handler.BindCol(1, SQL_C_CHAR, name, sizeof(name), &cbChar);
	Handler.BindCol(2, SQL_C_CHAR, par.name, sizeof(par.name), &cbChar);
	Handler.BindCol(3, SQL_C_SLONG, &par.aiType, 0, &cbInt);
	Handler.BindCol(4, SQL_C_SLONG, &par.aRan, 0, &cbInt);
	Handler.BindCol(5, SQL_C_SLONG, &par.LV, 0, &cbInt);
	Handler.BindCol(6, SQL_C_SLONG, &par.HP, 0, &cbInt);
	Handler.BindCol(7, SQL_C_SLONG, &par.SP, 0, &cbInt);
	Handler.BindCol(8, SQL_C_SLONG, &par.str, 0, &cbInt);
	Handler.BindCol(9, SQL_C_SLONG, &par.Int, 0, &cbInt);
	Handler.BindCol(10, SQL_C_SLONG, &par.vit, 0, &cbInt);
	Handler.BindCol(11, SQL_C_SLONG, &par.dex, 0, &cbInt);
	Handler.BindCol(12, SQL_C_SLONG, &par.agi, 0, &cbInt);
	Handler.BindCol(13, SQL_C_SLONG, &par.luk, 0, &cbInt);
	Handler.BindCol(14, SQL_C_SLONG, &par.atk1, 0, &cbInt);
	Handler.BindCol(15, SQL_C_SLONG, &par.atk2, 0, &cbInt);
	Handler.BindCol(16, SQL_C_SLONG, &par.def, 0, &cbInt);
	Handler.BindCol(17, SQL_C_SLONG, &par.exp, 0, &cbInt);
	Handler.BindCol(18, SQL_C_SLONG, &par.jexp, 0, &cbInt);
	Handler.BindCol(19, SQL_C_SLONG, &par.inc, 0, &cbInt);
	Handler.BindCol(20, SQL_C_SLONG, &par.as, 0, &cbInt);
	Handler.BindCol(21, SQL_C_SLONG, &par.es, 0, &cbInt);
	Handler.BindCol(22, SQL_C_SLONG, &par.mSpeed, 0, &cbInt);
	Handler.BindCol(23, SQL_C_SLONG, &par.rechargeTime, 0, &cbInt);
	Handler.BindCol(24, SQL_C_SLONG, &par.attackedMT, 0, &cbInt);
	Handler.BindCol(25, SQL_C_SLONG, &par.attackMT, 0, &cbInt);
	Handler.BindCol(26, SQL_C_SLONG, &par.property, 0, &cbInt);
	Handler.BindCol(27, SQL_C_SLONG, &par.scale, 0, &cbInt);
	Handler.BindCol(28, SQL_C_SLONG, &par._class, 0, &cbInt);
	Handler.BindCol(29, SQL_C_SLONG, &par.race, 0, &cbInt);
	Handler.BindCol(30, SQL_C_SLONG, &par.mdef, 0, &cbInt);

	while ((ret = Handler.Fetch()) != SQL_NO_DATA)
	{
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\monparametermgr.cpp", 1022, NULL);
			Handler.Disconnect();
			return;
		}

		nKeyWord = this->GetJobID(name);
		if (nKeyWord == -1)
			continue;

		MONPARAMETER* newPar = new MONPARAMETER;
		memcpy_s(newPar->name, sizeof(newPar->name), name, sizeof(name));
		memcpy_s(newPar->name, sizeof(newPar->name), par.name, sizeof(par.name));
		newPar->aiType = par.aiType + 5;
		newPar->aRan = par.aRan;
		newPar->LV = par.LV;
		newPar->HP = par.HP;
		newPar->SP = par.SP;
		newPar->str = par.str;
		newPar->Int = par.Int;
		newPar->vit = par.vit;
		newPar->dex = par.dex;
		newPar->agi = par.agi;
		newPar->luk = par.luk;
		newPar->atk1 = par.atk1;
		newPar->atk2 = par.atk2;
		newPar->def = par.def;
		newPar->exp = par.exp;
		newPar->jexp = par.jexp;
		newPar->inc = par.inc;
		newPar->as = par.as;
		newPar->es = par.es;
		newPar->rechargeTime = par.rechargeTime;
		newPar->attackedMT = par.attackedMT;
		newPar->mSpeed = par.mSpeed;
		newPar->attackMT = par.attackMT;
		newPar->property = par.property;
		newPar->scale = par.scale;
		newPar->_class = par._class;
		newPar->race = par.race;
		newPar->mdef = par.mdef;
		m_parameter[nKeyWord] = newPar;
	}
}

// OFFSET: 0x0044B8AE
// FUNCTION: fn_02446
void CMonParameterMgr::LoadEventMonMakingItem()
{
	NODBCSessionHandler Handler(DBNAME::script);
	SQLLEN cbInt = 0;
	SQLLEN cbChar = SQL_NTS;
	SQLRETURN ret = Handler.ExecDirect("{call GetEventMonMakingItem}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\monparametermgr.cpp", 1233, NULL);
			Handler.Disconnect();
		}
		return;
	}

	char name[25];
	TEMP_MONITEMINFO item;
	Handler.BindCol(1, SQL_C_CHAR, name, sizeof(name), &cbChar);
	Handler.BindCol(2, SQL_C_CHAR, item.item[0].name, sizeof(item.item[0].name), &cbChar);
	Handler.BindCol(3, SQL_C_SLONG, &item.item[0].percent, 0, &cbInt);
	Handler.BindCol(4, SQL_C_CHAR, item.item[1].name, sizeof(item.item[1].name), &cbChar);
	Handler.BindCol(5, SQL_C_SLONG, &item.item[1].percent, 0, &cbInt);
	Handler.BindCol(6, SQL_C_CHAR, item.item[2].name, sizeof(item.item[2].name), &cbChar);
	Handler.BindCol(7, SQL_C_SLONG, &item.item[2].percent, 0, &cbInt);
	Handler.BindCol(8, SQL_C_CHAR, item.item[3].name, sizeof(item.item[3].name), &cbChar);
	Handler.BindCol(9, SQL_C_SLONG, &item.item[3].percent, 0, &cbInt);
	Handler.BindCol(10, SQL_C_CHAR, item.item[4].name, sizeof(item.item[4].name), &cbChar);
	Handler.BindCol(11, SQL_C_SLONG, &item.item[4].percent, 0, &cbInt);
	Handler.BindCol(12, SQL_C_CHAR, item.item[5].name, sizeof(item.item[5].name), &cbChar);
	Handler.BindCol(13, SQL_C_SLONG, &item.item[5].percent, 0, &cbInt);
	Handler.BindCol(14, SQL_C_CHAR, item.item[6].name, sizeof(item.item[6].name), &cbChar);
	Handler.BindCol(15, SQL_C_SLONG, &item.item[6].percent, 0, &cbInt);
	Handler.BindCol(16, SQL_C_CHAR, item.item[7].name, sizeof(item.item[7].name), &cbChar);
	Handler.BindCol(17, SQL_C_SLONG, &item.item[7].percent, 0, &cbInt);

	while ((ret = Handler.Fetch()) != SQL_NO_DATA)
	{
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\monparametermgr.cpp", 1265, NULL);
			Handler.Disconnect();
			return;
		}

		const unsigned long nKeyWord = this->GetJobID(name);
		std::map<unsigned long, MONPARAMETER*>::const_iterator iter = m_parameter.find(nKeyWord);
		if (iter == m_parameter.end())
			continue;

		for (int i = 0; i < 8; ++i)
		{
			ITEMID ITID = g_itpMgr.GetITID(item.item[i].name);
			if ((int)ITID >= 500)
			{
				iter->second->itemInfo[i].ITID = ITID;
				iter->second->itemInfo[i].percent = item.item[i].percent;
			}
		}
	}
}
