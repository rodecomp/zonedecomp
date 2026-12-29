// The loads of a log-on that ASB7 added (part of LogonPermitADBWork.cpp; ZoneProcess_level200.exe, 2020-03-23).
// The names of the functions are ours, the procedures' names and columns are the exe's.

int GetMaxStatusValue(short in_Job);  // PC.cpp (0x488e1d)
int GetPureJob(int job);

// 0x6da47b
// OFFSET: 0x006DA47B
// FUNCTION: fn_18392
NAsyncDBWork::enumRETURN CLogonPermitADBWork::LoadCharacterInfoEx2(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 0, &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{ call usp_get_charinfoex2( ? ) } ");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString(LP_FILE, 1734,NULL);
		return RETURN_ERROR_ODBC;
	}
	auto& info = m_CharacterInfoEx2;
	Handler.BindCol(1, SQL_C_SLONG, &info.m_Column1, 0, &cbInt);
	Handler.BindCol(2, SQL_C_SLONG, &info.m_Value, 0, &cbInt);
	Handler.BindCol(3, SQL_C_SLONG, &info.m_BodyItemExtendSize, 0, &cbInt);
	if (SQL_NO_DATA == Handler.Fetch())  // the procedure adds the row that isn't there
		return RETURN_ERROR;
	return RETURN_SUCCESS;
}

// 0x6d9274
// OFFSET: 0x006D9274
// FUNCTION: fn_18378
NAsyncDBWork::enumRETURN CLogonPermitADBWork::LoadPartyID(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	m_PartyID = 0;  // 0x6d92a9
	Handler.BindParameter(1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_PartyID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 0, &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{?=call usp_party_getid(?) } ");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret && SQL_NO_DATA != ret)
	{
		Handler.OutputErrorString(LP_FILE, 1788,NULL);
		return RETURN_ERROR_ODBC;
	}
	switch (Handler.MoreResults())  // 0x6d9323: the number comes with the end of the results
	{
	case SQL_SUCCESS:
	case SQL_SUCCESS_WITH_INFO:
	case SQL_NO_DATA:
		return RETURN_SUCCESS;
	default:
		return RETURN_ERROR;
	}
}

// 0x6dc97a
// OFFSET: 0x006DC97A
// FUNCTION: fn_18416
NAsyncDBWork::enumRETURN CLogonPermitADBWork::Skill3rd_LoadCoolTime(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 0, &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{call usp_Skill_CoolTime_get(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString(LP_FILE, 2611,NULL);
		return RETURN_ERROR_ODBC;
	}
	SKILL_COOLTIME CoolTime;
	SQLINTEGER cbLen = 0;
	int SKID = 0;
	Handler.BindCol(1, SQL_C_SLONG, &SKID, 0, &cbLen);
	Handler.BindCol(2, SQL_C_SLONG, &CoolTime.RemainMS, 0, &cbLen);
	Handler.BindCol(3, SQL_C_SLONG, &CoolTime.TotalMS, 0, &cbLen);
	for (ret = Handler.Fetch(); ret != SQL_NO_DATA; ret = Handler.Fetch())
	{
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
			return RETURN_ERROR;
		if (CoolTime.RemainMS > 0)
			m_Skill3rdData.m_CoolTime[SKID] = CoolTime;
	}
	if (m_Skill3rdData.m_CoolTime.empty())
		return RETURN_NO_DATA;
	return RETURN_SUCCESS;
}

#include "QuestHuntIdent.h"

// 0x6dbb60. A hunt's target without the byte that says what kind of number it is gets the quest's own number and the
// hunt's place instead (the byte is the low one of the upper half)
// OFFSET: 0x006DBB60
// FUNCTION: fn_18407
NAsyncDBWork::enumRETURN CLogonPermitADBWork::LoadQuestEventInfoEx(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	m_questExData.m_List.clear();
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 0, &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{call usp_selectQuest_ex(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString(LP_FILE, 3850,NULL);
		return RETURN_ERROR_ODBC;
	}
	SQLINTEGER cb = SQL_NTS;
	SQLINTEGER cbTime = SQL_NTS;
	CQuestExData::tQuest quest;
	TIMESTAMP_STRUCT PlayTime;
	Handler.BindCol(1, SQL_C_SLONG, &quest.m_qid, 0, &cb);
	Handler.BindCol(2, SQL_C_BIT, &quest.m_complete, 0, &cb);
	Handler.BindCol(3, SQL_C_BIT, &quest.m_active, 0, &cb);
	Handler.BindCol(4, SQL_C_SBIGINT, &quest.m_hunt_1_target, 0, &cb);
	Handler.BindCol(5, SQL_C_SLONG, &quest.m_hunt_1_count, 0, &cb);
	Handler.BindCol(6, SQL_C_SBIGINT, &quest.m_hunt_2_target, 0, &cb);
	Handler.BindCol(7, SQL_C_SLONG, &quest.m_hunt_2_count, 0, &cb);
	Handler.BindCol(8, SQL_C_SBIGINT, &quest.m_hunt_3_target, 0, &cb);
	Handler.BindCol(9, SQL_C_SLONG, &quest.m_hunt_3_count, 0, &cb);
	Handler.BindCol(10, SQL_C_TYPE_TIMESTAMP, &PlayTime, 8, &cbTime);
	while (SQL_NO_DATA != (ret = Handler.Fetch()))
	{
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
			return RETURN_ERROR;
		CDateTime Time(PlayTime.year, PlayTime.month, PlayTime.day, PlayTime.hour, PlayTime.minute, PlayTime.second, 0);
		quest.m_playTime = Time;
		if (quest.m_hunt_1_target != 0 && (unsigned char)(quest.m_hunt_1_target >> 32) == 0)
			quest.m_hunt_1_target = MakeQuestHuntIdent(quest.m_qid, 0);
		if (quest.m_hunt_2_target != 0 && (unsigned char)(quest.m_hunt_2_target >> 32) == 0)
			quest.m_hunt_2_target = MakeQuestHuntIdent(quest.m_qid, 1);
		if (quest.m_hunt_3_target != 0 && (unsigned char)(quest.m_hunt_3_target >> 32) == 0)
			quest.m_hunt_3_target = MakeQuestHuntIdent(quest.m_qid, 2);
		m_questExData.m_List.push_back(quest);
	}
	return RETURN_SUCCESS;
}

// 0x6dc03d
// OFFSET: 0x006DC03D
// FUNCTION: fn_18410
NAsyncDBWork::enumRETURN CLogonPermitADBWork::LoadShortCutKey(NODBCCtrl& in_ODBCCtrl, const unsigned long in_GID, int& out_Rotate,
	unsigned char* const out_pData)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_GID, 0, &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{call usp_shortcutkey_get(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString(LP_FILE, 582, NULL);
		return RETURN_ERROR_ODBC;
	}
	SQLINTEGER cbKey = SQL_NTS;
	SecureZeroMemory(out_pData, 0x10a);
	int Unused = 0;  // the first column; the save writes 1 there
	out_Rotate = 0;
	Handler.BindCol(1, SQL_C_SLONG, &Unused, 0, &cbInt);
	Handler.BindCol(2, SQL_C_SLONG, &out_Rotate, 0, &cbInt);
	Handler.BindCol(3, SQL_C_BINARY, out_pData, 0x10a, &cbKey);
	switch (Handler.Fetch())
	{
	case SQL_SUCCESS:
	case SQL_SUCCESS_WITH_INFO:
	case SQL_NO_DATA:
		return RETURN_SUCCESS;
	}
	Handler.OutputErrorString(LP_FILE, 604, NULL);
	return RETURN_ERROR_ODBC;
}

// 0x6d88ba: the mails (RODEX) whose time is over go before the player can see the mailbox
// OFFSET: 0x006D88BA
// FUNCTION: fn_18371
NAsyncDBWork::enumRETURN CLogonPermitADBWork::DeleteExpiredRodex(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 4, &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{call Usp_DeleteExpiredRoDex(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		NCriticalErrorLog::GetObj()->WriteFmt(LP_FILE, 4217, "%s", Handler.GetErrorString().c_str());
		return RETURN_ERROR_ODBC;
	}
	return RETURN_SUCCESS;
}

// 0x6d97b2
// OFFSET: 0x006D97B2
// FUNCTION: fn_18388
NAsyncDBWork::enumRETURN CLogonPermitADBWork::LoadAchievement(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	m_AchievementData.m_List.clear();  // 0x6d97d7
	m_FriendCount = 0;
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 0, &cbInt);
	SQLRETURN ret = Handler.ExecDirect(" { call usp_get_achievement( ? ) } ");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString(LP_FILE, 4264,NULL);
		return RETURN_ERROR_ODBC;
	}
	tagAchievement Data;
	memset(&Data, 0, sizeof(Data));
	TIMESTAMP_STRUCT Time;
	SQLINTEGER cbTime = 0;
	SQLUSMALLINT Column = 1;
	Handler.BindCol(Column++, SQL_C_SLONG, &Data.ID, 0, &cbInt);
	for (int i = 0; i < 10; ++i)
		Handler.BindCol(Column++, SQL_C_SLONG, &Data.Count[i], 0, &cbInt);
	Handler.BindCol(Column++, SQL_C_BIT, &Data.bComplete, 0, &cbInt);
	Handler.BindCol(Column++, SQL_C_BIT, &Data.bReward, 0, &cbInt);
	Handler.BindCol(Column++, SQL_C_TYPE_TIMESTAMP, &Time, 8, &cbTime);
	while ((ret = Handler.Fetch()) != SQL_NO_DATA)
	{
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
			return RETURN_ERROR;
		struct tm When;
		memset(&When, 0, sizeof(When));
		When.tm_year = Time.year - 1900;
		When.tm_mon = Time.month - 1;
		When.tm_mday = Time.day;
		When.tm_hour = Time.hour;
		When.tm_min = Time.minute;
		When.tm_sec = Time.second;
		Data.CompleteTime = (long)mktime(&When);
		m_AchievementData.m_List.push_back(Data);
	}
	return RETURN_SUCCESS;
}

// 0x6dad61
// OFFSET: 0x006DAD61
// FUNCTION: fn_18398
NAsyncDBWork::enumRETURN CLogonPermitADBWork::LoadFriendCount(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 0, &cbInt);
	SQLRETURN ret = Handler.ExecDirect(" { call GetFriends( ? ) } ");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString(LP_FILE, 4314, NULL);
		return RETURN_ERROR_ODBC;
	}
	struct { unsigned long AID; unsigned long GID; } Friends[40];
	Friends[0].AID = 0;
	Friends[0].GID = 0;
	SQLINTEGER cbFriends = SQL_NTS;
	Handler.BindCol(1, SQL_C_BINARY, Friends, sizeof(Friends), &cbFriends);
	ret = Handler.Fetch();
	unsigned long Count;
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		Count = 0;
	else if (cbFriends == SQL_NULL_DATA)
		Count = 0;
	else
		Count = (unsigned long)cbFriends / sizeof(Friends[0]);
	m_FriendCount = Count;
	return RETURN_SUCCESS;
}

// 0x6dbf03
// OFFSET: 0x006DBF03
// FUNCTION: fn_18409
NAsyncDBWork::enumRETURN CLogonPermitADBWork::LoadSwapEquipItem(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 0, &cbInt);
	SQLRETURN ret = Handler.ExecDirect(" { call usp_SwapEquipItemInfo_get2( ? ) } ");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString(LP_FILE, 4363,NULL);
		return RETURN_ERROR_ODBC;
	}
	__int64 UniqueNumber = 0;
	int Position = 0;
	SQLINTEGER cbLen = 0;
	Handler.BindCol(1, SQL_C_SBIGINT, &UniqueNumber, 0, &cbLen);
	Handler.BindCol(2, SQL_C_SLONG, &Position, 0, &cbLen);
	while (SQL_NO_DATA != (ret = Handler.Fetch()))
	{
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			Handler.OutputErrorString(LP_FILE, 4380, NULL);
			return RETURN_ERROR;
		}
		tagSwapEquipItem Item;
		Item.UniqueNumber = UniqueNumber;
		Item.Position = Position;
		m_SwapEquipItemData.m_List.push_back(Item);
	}
	return RETURN_SUCCESS;
}

// 0x6da56b: the account's attendance check, on a session of its own; a failure is only logged
// OFFSET: 0x006DA56B
// FUNCTION: fn_18393
bool CLogonPermitADBWork::LoadAttendance()
{
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_AID, 0, &cbInt);
	SQLRETURN ret = Handler.ExecDirect(" { call usp_check_attendance_get( ? ) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			NCriticalErrorLog::GetObj()->WriteFmt(LP_FILE, 4544, "%s", Handler.GetErrorString().c_str());
			Handler.Disconnect();
		}
		return false;
	}
	Handler.BindCol(1, SQL_C_SLONG, &m_CheckAttendance.m_Date, 0, &cbInt);
	Handler.BindCol(2, SQL_C_SLONG, &m_CheckAttendance.m_Count, 0, &cbInt);
	ret = Handler.Fetch();
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			NCriticalErrorLog::GetObj()->WriteFmt(LP_FILE, 4558, "%s", Handler.GetErrorString().c_str());
			Handler.Disconnect();
		}
		return false;
	}
	return true;
}
