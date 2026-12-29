// The cash shop's queries of ASB6, included by CashItemShopDB.cpp: they run through NODBCSessionHandler, on a pooled
// "cash" session. The base build's stand in CashItemShopDB.cpp.

bool CCashItemShopDB::MinusUpdateCash(int in_AID, const char* in_ID, int in_Cash, int in_FreeCash, int in_ItemID,
	int& out_Cash, int& out_FreeCash, int& out_Result)
{
	char ID[24] = { 0 };
	_snprintf_s(ID, sizeof(ID), _TRUNCATE, "%s", in_ID);
	NODBCSessionHandler Handler(DBNAME::cash);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbChar = SQL_NTS;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_AID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, max(1, strlen(ID)), 0, ID, 0,
		&cbChar);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_Cash, 0, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_FreeCash, 0, &cbInt);
	Handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_ItemID, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{call usp_cash_minus_v2(?,?,?,?,?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("CashItemShopDB.cpp", 99, NULL);
			Handler.Disconnect();
		}
		return false;
	}

	Handler.BindCol(1, SQL_C_SLONG, &out_Cash, 0, &cbInt);
	Handler.BindCol(2, SQL_C_SLONG, &out_FreeCash, 0, &cbInt);
	Handler.BindCol(3, SQL_C_SLONG, &out_Result, 0, &cbInt);
	ret = Handler.Fetch();
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("CashItemShopDB.cpp", 114, NULL);
			Handler.Disconnect();
		}
		return false;
	}

	return true;
}

bool CCashItemShopDB::GetCash(int in_AID, const char* in_pAccountName, int& out_Error_code, int& out_Cash)
{
	NODBCSessionHandler Handler(DBNAME::cash);
	char ID[24] = { 0 };
	_snprintf_s(ID, sizeof(ID), _TRUNCATE, "%s", in_pAccountName);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbChar = SQL_NTS;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_AID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, max(1, strlen(ID)), 0, ID, 0,
		&cbChar);

	SQLRETURN ret = Handler.ExecDirect("{call usp_cash_get(?,?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("CashItemShopDB.cpp", 150, NULL);
			Handler.Disconnect();
		}
		return false;
	}

	Handler.BindCol(1, SQL_C_SLONG, &out_Cash, 0, &cbInt);
	Handler.BindCol(2, SQL_C_SLONG, &out_Error_code, 0, &cbInt);
	ret = Handler.Fetch();
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("CashItemShopDB.cpp", 164, NULL);
			Handler.Disconnect();
		}
		return false;
	}

	return true;
}

bool CCashItemShopDB::InsertLog(CCashItemShopLogRecord& in_Record)
{
	NODBCSessionHandler Handler(DBNAME::cash);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbChar = SQL_NTS;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_Record.m_Action, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_Record.m_ServerID, 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, max(1, strlen(in_Record.m_MapName)), 0,
		in_Record.m_MapName, 0, &cbChar);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_Record.m_AccountID, 0, &cbInt);
	Handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, max(1, strlen(in_Record.m_AccountName)), 0,
		in_Record.m_AccountName, 0, &cbChar);
	Handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_Record.m_CharacterID, 0, &cbInt);
	Handler.BindParameter(7, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, max(1, strlen(in_Record.m_CharacterName)), 0,
		in_Record.m_CharacterName, 0, &cbChar);
	Handler.BindParameter(8, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, max(1, strlen(in_Record.m_AcceptIPaddr)), 0,
		in_Record.m_AcceptIPaddr, 0, &cbChar);
	Handler.BindParameter(9, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_Record.m_PosX, 0, &cbInt);
	Handler.BindParameter(10, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_Record.m_PosY, 0, &cbInt);
	Handler.BindParameter(11, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, max(1, strlen(in_Record.m_NPCName)), 0,
		in_Record.m_NPCName, 0, &cbChar);
	Handler.BindParameter(12, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_Record.m_ItemID, 0, &cbInt);
	Handler.BindParameter(13, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, max(1, strlen(in_Record.m_ItemName)), 0,
		in_Record.m_ItemName, 0, &cbChar);
	Handler.BindParameter(14, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_Record.m_ItemCount, 0, &cbInt);
	Handler.BindParameter(15, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT, 0, 0, &in_Record.m_ItemSerial, 0, NULL);
	Handler.BindParameter(16, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_Record.m_ItemSlotInfo.info[0], 0,
		&cbInt);
	Handler.BindParameter(17, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_Record.m_ItemSlotInfo.info[1], 0,
		&cbInt);
	Handler.BindParameter(18, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_Record.m_ItemSlotInfo.info[2], 0,
		&cbInt);
	Handler.BindParameter(19, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_Record.m_ItemSlotInfo.info[3], 0,
		&cbInt);
	Handler.BindParameter(20, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_Record.m_RefingLevel, 0, &cbInt);
	Handler.BindParameter(21, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_Record.m_ItemCashPrice, 0, &cbInt);
	Handler.BindParameter(22, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_Record.m_ViewCash, 0, &cbInt);
	Handler.BindParameter(23, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_Record.m_BeforeCash, 0, &cbInt);
	Handler.BindParameter(24, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_Record.m_AfterCash, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect(
		"{call usp_insertcashitemshoplog(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("CashItemShopDB.cpp", 237, NULL);
			Handler.Disconnect();
		}
		return false;
	}

	return true;
}
