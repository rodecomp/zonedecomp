// CExpParameter in ASB6, included by ExpParameter.cpp: the tables are read through NODBCSessionHandler, on a pooled
// "script" session (the base build's loaders stand in ExpParameter.cpp); and the job experience by job, new in ASB6.

#define SQL_C_PARAMVALUE SQL_C_SBIGINT





// OFFSET: 0x0044349E
// FUNCTION: fn_02199
void CExpParameter::GetGuildExpParameter()
{
	NODBCSessionHandler handler(DBNAME::script);
	SQLRETURN ret = handler.ExecDirect("{call GetGuildexp}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\expparameter_old.cpp", 464, NULL);
			handler.Disconnect();
		}
		return;
	}

	int exp;
	SQLINTEGER cbInt = 0;
	short level;
	handler.BindCol(1, SQL_C_SSHORT, &level, 0, &cbInt);
	handler.BindCol(2, SQL_C_SLONG, &exp, 0, &cbInt);
	while ((ret = handler.Fetch()) != SQL_NO_DATA)
	{
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\expparameter_old.cpp", 481, NULL);
			handler.Disconnect();
			return;
		}
		m_guildexpValue[level] = exp;
	}
}






// OFFSET: 0x00442F40
// FUNCTION: fn_02195
void CExpParameter::GetExpParameter3()
{
	NODBCSessionHandler handler(DBNAME::script);
	SQLRETURN ret = handler.ExecDirect("{call GetExp3}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\expparameter_old.cpp", 1664, NULL);
			handler.Disconnect();
		}
		return;
	}

	PARAMVALUE exp;
	SQLINTEGER cbInt = 0;
	short level;
	handler.BindCol(1, SQL_C_SSHORT, &level, 0, &cbInt);
	handler.BindCol(2, SQL_C_PARAMVALUE, &exp, 0, &cbInt);
	while ((ret = handler.Fetch()) != SQL_NO_DATA)
	{
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\expparameter_old.cpp", 1685, NULL);
			handler.Disconnect();
			return;
		}
		m_expValue3[level] = exp;
	}
}


namespace
{
	std::map<int, int> GetMaxJobLevelTable()
	{
		std::map<int, int> table;
		table[JT_SUPERNOVICE] = 99;
		table[JT_SUPERNOVICE_B] = 99;
		table[JT_STAR] = 50;
		table[JT_KAGEROU] = 50;
		table[JT_OBORO] = 50;
		table[4215] = 50;  // rebellion
		table[JT_SUPERNOVICE2] = 50;
		table[JT_SUPERNOVICE2_B] = 50;
		return table;
	}
}


