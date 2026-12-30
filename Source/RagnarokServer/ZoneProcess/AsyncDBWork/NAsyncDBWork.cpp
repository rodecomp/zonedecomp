// NAsyncDBWork: the base of the asynchronous DB works and the queries they share (AsyncDBWork/NAsyncDBWork.cpp,
// base build PDB; line numbers from the base build's log calls). Every work passes its NAsyncDBThread's connection.
// LTCG drops the unused `this` of the Save... functions and passes their last pointer or length in ecx.
#include "NAsyncDBWork.h"
#include "NAsyncWork.h"  // only its flag header in the base build
#include "NCriticalErrorLog.h"
#include "ZLib.h"
#include "GVar.h"
#include "AegisChanges.h"
#include <psapi.h>

// OFFSET: 0x006D2957
// FUNCTION: fn_18169
NAsyncDBWork::NAsyncDBWork(const enumType in_Type)
	: m_Type(in_Type), m_ID(0), m_StartTM(timeGetTime()), m_Identity(0)
{
}

// OFFSET: 0x006D2981
// FUNCTION: fn_18170
NAsyncDBWork::~NAsyncDBWork()
{
}

// OFFSET: 0x006D2A4B
// FUNCTION: fn_18173
void NAsyncDBWork::Init(const unsigned int in_ID)
{
	m_ID = in_ID;
	m_StartTM = timeGetTime();
	m_Identity = CAsyncWorkIdentityMgr::GetObj()->GetID();
}

// OFFSET: 0x006D2A73
// FUNCTION: fn_18174
NAsyncDBWork::enumRETURN NAsyncDBWork::SaveBodyItem(NODBCCtrl& in_ODBCCtrl, const unsigned long in_GID,
	const unsigned char* in_pData, const int in_Length)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLRETURN ret;

	if (in_Length > 0)
	{
		if (in_pData == NULL)
			return RETURN_ERROR;

		unsigned char Buffer[ITEM_DB_BUFFER_SIZE] = { 0 };
		unsigned long BufferSize = sizeof(Buffer) - 2;
		CZLib zlib;
		int err = zlib.Compress(&Buffer[2], &BufferSize, &in_pData[2], in_Length - 2);
		if (err != Z_OK)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbwork.cpp", 90, "item compress: error %d\n", err);
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbwork.cpp", 92, "GID=%d Length = %d", in_GID,
				in_Length);

			PROCESS_MEMORY_COUNTERS pmc = { 0 };
			HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, GetCurrentProcessId());
			if (hProcess != NULL)
			{
				if (GetProcessMemoryInfo(hProcess, &pmc, sizeof(pmc)))
					NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbwork.cpp", 118, "used memory = %u\n",
						pmc.PagefileUsage);
				CloseHandle(hProcess);
			}
			return RETURN_ERROR;
		}

		int Length = BufferSize + 2;
		int ColumnSize = CGVar::GetObj()->GetDBColumnSizeBodyItem();
		if (Length > ColumnSize * 0.8)
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbwork.cpp", 129,
				"body item db column size %d/%d warning", Length, ColumnSize);

		*reinterpret_cast<short*>(&Buffer[0]) = ITEM_DB_VERSION;
		SQLINTEGER cbGID = 0;
		SQLINTEGER cbequipbin = Length;
		Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_BINARY, SQL_VARBINARY, Length, 0, Buffer, 0, &cbequipbin);
		Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_GID, 0, &cbGID);
		ret = Handler.ExecDirect("{call usp_UpdateItemBody(?, ?)}");
	}
	else
	{
		SQLINTEGER cbGID = 0;
		Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_GID, 0, &cbGID);
		ret = Handler.ExecDirect("{call usp_UpdateItemBody(NULL, ?)}");
	}

	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbwork.cpp", 155, NULL);
		return RETURN_ERROR_ODBC;
	}
	return RETURN_SUCCESS;
}

// OFFSET: 0x006D2FCB
// FUNCTION: fn_18176
NAsyncDBWork::enumRETURN NAsyncDBWork::SaveCharacterInfo(NODBCCtrl& in_ODBCCtrl, const unsigned long in_GID,
	const char* in_pCharName, CHARINFO_TO_CHARACTERDB& in_CharInfo)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbChar = SQL_NTS;
	SQLINTEGER cbBinary = 4;

	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &in_CharInfo.job, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &in_CharInfo.clevel, 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &in_CharInfo.sppoint, 0, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT, 0, 0, &in_CharInfo.exp, 0, &cbInt);
	Handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &in_CharInfo.jobpoint, 0, &cbInt);
	Handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_INTEGER, 0, 0, &in_CharInfo.Str, 0, &cbInt);
	Handler.BindParameter(7, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_INTEGER, 0, 0, &in_CharInfo.Agi, 0, &cbInt);
	Handler.BindParameter(8, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_INTEGER, 0, 0, &in_CharInfo.Vit, 0, &cbInt);
	Handler.BindParameter(9, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_INTEGER, 0, 0, &in_CharInfo.Int, 0, &cbInt);
	Handler.BindParameter(10, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_INTEGER, 0, 0, &in_CharInfo.Dex, 0, &cbInt);
	Handler.BindParameter(11, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_INTEGER, 0, 0, &in_CharInfo.Luk, 0, &cbInt);
	Handler.BindParameter(12, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_CharInfo.hp, 0, &cbInt);
	Handler.BindParameter(13, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &in_CharInfo.maxhp, 0, &cbInt);
	Handler.BindParameter(14, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &in_CharInfo.sp, 0, &cbInt);
	Handler.BindParameter(15, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &in_CharInfo.maxsp, 0, &cbInt);
	Handler.BindParameter(16, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 16, 0, in_CharInfo.mapname, 0, &cbChar);
	Handler.BindParameter(17, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &in_CharInfo.xPos, 0, &cbInt);
	Handler.BindParameter(18, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &in_CharInfo.yPos, 0, &cbInt);
	Handler.BindParameter(19, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &in_CharInfo.speed, 0, &cbInt);
	Handler.BindParameter(20, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_CharInfo.money, 0, &cbInt);
	Handler.BindParameter(21, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT, 0, 0, &in_CharInfo.jobexp, 0, &cbInt);
	Handler.BindParameter(22, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_CharInfo.virtue, 0, &cbInt);
	Handler.BindParameter(23, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_CharInfo.honor, 0, &cbInt);
	Handler.BindParameter(24, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_INTEGER, 0, 0, &in_CharInfo.haircolor, 0, &cbInt);
	Handler.BindParameter(25, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_CharInfo.joblevel, 0, &cbInt);
	Handler.BindParameter(26, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_CharInfo.bodystate, 0, &cbInt);
	Handler.BindParameter(27, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_CharInfo.healthstate, 0, &cbInt);
	Handler.BindParameter(28, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_GID, 0, &cbInt);
	Handler.BindParameter(29, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &in_CharInfo.sxPos, 0, &cbInt);
	Handler.BindParameter(30, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &in_CharInfo.syPos, 0, &cbInt);
	Handler.BindParameter(31, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 16, 0, in_CharInfo.restartMapName, 0, &cbChar);
	Handler.BindParameter(32, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_CharInfo.effectstate, 0, &cbInt);
	Handler.BindParameter(33, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &in_CharInfo.head, 0, &cbInt);
	Handler.BindParameter(34, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &in_CharInfo.weapon, 0, &cbInt);
	Handler.BindParameter(35, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &in_CharInfo.accessory, 0, &cbInt);
	Handler.BindParameter(36, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &in_CharInfo.headpalette, 0, &cbInt);
	Handler.BindParameter(37, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &in_CharInfo.bodypalette, 0, &cbInt);
	Handler.BindParameter(38, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &in_CharInfo.accessory2, 0, &cbInt);
	Handler.BindParameter(39, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &in_CharInfo.accessory3, 0, &cbInt);
	Handler.BindParameter(40, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &in_CharInfo.cookMastery, 0, &cbInt);
	Handler.BindParameter(41, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 24, 0, (SQLPOINTER)in_pCharName, 0, &cbChar);
	Handler.BindParameter(42, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_INTEGER, 0, 0, &in_CharInfo.Party, 0, &cbInt);
	Handler.BindParameter(43, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_INTEGER, 0, 0, &in_CharInfo.bOpenEquipmentWin, 0,
		&cbInt);
	Handler.BindParameter(44, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &in_CharInfo.font, 0, &cbInt);
	Handler.BindParameter(45, SQL_PARAM_INPUT, SQL_C_BINARY, SQL_BINARY, 4, 0, in_CharInfo.ZenyCheckSum, 0, &cbBinary);
	Handler.BindParameter(46, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &in_CharInfo.robe, 0, &cbInt);
	Handler.BindParameter(47, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_CharInfo.chrSlotChange, 0, &cbInt);
	Handler.BindParameter(48, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_CharInfo.charNameChangeCnt, 0,
		&cbInt);

	Handler.BindParameter(49, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &in_CharInfo.body, 0, &cbInt);
	Handler.BindParameter(50, SQL_PARAM_INPUT, SQL_C_BIT, SQL_BIT, 0, 0, &in_CharInfo.bCallConfig, 0, &cbInt);
	Handler.BindParameter(51, SQL_PARAM_INPUT, SQL_C_BIT, SQL_BIT, 0, 0, &in_CharInfo.bPetAutoFeeding, 0, &cbInt);
	Handler.BindParameter(52, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_CharInfo.memorialZSID, 0, &cbInt);
	Handler.BindParameter(53, SQL_PARAM_INPUT, SQL_C_BIT, SQL_BIT, 0, 0, &in_CharInfo.bHomunAutoFeeding, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{call usp_chr_update6( ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, "
		"?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbwork.cpp", 653, NULL);
		return RETURN_ERROR_ODBC;
	}
	return RETURN_SUCCESS;
}

// OFFSET: 0x006D3642
// FUNCTION: fn_18177
NAsyncDBWork::enumRETURN NAsyncDBWork::SaveCharacterInfoEx2(NODBCCtrl& in_ODBCCtrl, const unsigned long in_GID,
	const CHARINFO_EX2& in_Info)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	std::string Query = "{ call usp_update_charinfoex2( ?";
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_GID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_Info.titleID, 0, &cbInt);
	Query += ", ?";
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_SMALLINT, 0, 0, (SQLPOINTER)&in_Info.BodyItemExtendSize, 0,
		&cbInt);
	Query += ", ?";
	Query += " )}";
	SQLRETURN ret = Handler.ExecDirect(Query);
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbwork.cpp", 832, NULL);
		return RETURN_ERROR_ODBC;
	}
	return RETURN_SUCCESS;
}

// OFFSET: 0x006D40E6
// FUNCTION: fn_18183
NAsyncDBWork::enumRETURN NAsyncDBWork::SaveSwapEquipItem(NODBCCtrl& in_ODBCCtrl, const unsigned long in_GID,
	std::vector<tagSwapEquipItem> in_List)
{
	{
		NODBCHandler Handler(in_ODBCCtrl);
		SQLINTEGER cbInt = 0;
		Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_GID, 0, &cbInt);
		SQLRETURN ret = Handler.ExecDirect("{call usp_SwapEquipItemInfo_clear( ? )}");
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret && SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbwork.cpp", 1894, NULL);
			return RETURN_ERROR_ODBC;
		}
	}
	if (in_List.empty())
		return RETURN_SUCCESS;

	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	__int64 UniqueNumber = 0;
	int Position = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_GID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT, 0, 0, &UniqueNumber, 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &Position, 0, &cbInt);
	for (std::vector<tagSwapEquipItem>::iterator iter = in_List.begin(); iter != in_List.end(); ++iter)
	{
		UniqueNumber = iter->UniqueNumber;
		Position = iter->Position;
		SQLRETURN ret = Handler.ExecDirect("{call usp_SwapEquipItemInfo_update2(?, ?,?)}");
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbwork.cpp", 1917, Handler.GetErrorString().c_str());
			return RETURN_ERROR_ODBC;
		}
	}
	return RETURN_SUCCESS;
}

// OFFSET: 0x006D43B6
// FUNCTION: fn_18185
NAsyncDBWork::enumRETURN NAsyncDBWork::Skill3rd_UpdateCoolTime(NODBCCtrl& in_ODBCCtrl, const int in_GID,
	const int in_SKID, const int in_RemainMS, const int in_TotalMS)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_GID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_SKID, 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_RemainMS, 0, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_TotalMS, 0, &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{call usp_Skill_CoolTime_update(?, ?, ?, ?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbwork.cpp", 1339, NULL);
		return RETURN_ERROR_ODBC;
	}
	return RETURN_SUCCESS;
}

// OFFSET: 0x006D3775
// FUNCTION: fn_18178
NAsyncDBWork::enumRETURN NAsyncDBWork::SaveEffect3rd(NODBCCtrl& in_ODBCCtrl, const unsigned long in_GID,
	std::vector<Effect3rd::tagEffect3rdDBFmt> in_List)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	Effect3rd::tagEffect3rdDBFmt Data;

	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_GID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &Data.ID, 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &Data.TotalMS, 0, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &Data.TimeMS, 0, &cbInt);
	Handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &Data.Data1, 0, &cbInt);
	Handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &Data.Data2, 0, &cbInt);
	Handler.BindParameter(7, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &Data.Data3, 0, &cbInt);

	for (std::vector<Effect3rd::tagEffect3rdDBFmt>::iterator iter = in_List.begin(); iter != in_List.end(); ++iter)
	{
		Data = *iter;
		SQLRETURN ret = Handler.ExecDirect("{call usp_effect_Rebuild_update2(?, ?, ?, ?, ?, ?,?)}");
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbwork.cpp", 1176, NULL);
			return RETURN_ERROR_ODBC;
		}
	}
	return RETURN_SUCCESS;
}

// OFFSET: 0x006D42B3
// FUNCTION: fn_18184
NAsyncDBWork::enumRETURN NAsyncDBWork::Skill3rd_Update(NODBCCtrl& in_ODBCCtrl, const int in_GID, const int in_SKID,
	const int in_Level, const int in_Attr, const int in_Data)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;

	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_GID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_SKID, 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_Level, 0, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_Attr, 0, &cbInt);
	Handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_Data, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{call usp_Skill_Rebuild_update3(?, ?, ?, ?, ?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbwork.cpp", 1370, NULL);
		return RETURN_ERROR_ODBC;
	}
	return RETURN_SUCCESS;
}

// OFFSET: 0x006D3E78
// FUNCTION: fn_18182
NAsyncDBWork::enumRETURN NAsyncDBWork::SaveStoreItem(NODBCCtrl& in_ODBCCtrl, const unsigned long in_AID,
	const unsigned char* in_pData, const int in_Length, const int in_StoreNumber)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLRETURN ret;

	if (in_Length > 0)
	{
		unsigned char Buffer[ITEM_DB_BUFFER_SIZE] = { 0 };
		unsigned long BufferSize = sizeof(Buffer) - 2;
		CZLib zlib;
		int err = zlib.Compress(&Buffer[2], &BufferSize, &in_pData[2], in_Length - 2);
		if (err != Z_OK)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbwork.cpp", 1460, "item compress: error %d\n", err);
			return RETURN_ERROR;
		}


		// ASB6 0x6458b7: a long column, and the whole zeroed buffer goes out (the length is the buffer's, not the data's)
		SQLINTEGER cbAID = 0;
		SQLINTEGER cbstoredbin = ITEM_DB_BUFFER_SIZE;
		*reinterpret_cast<short*>(&Buffer[0]) = ITEM_DB_VERSION;
		const SQLULEN ColumnSize = BufferSize + 2;
		Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_BINARY, SQL_LONGVARBINARY, ColumnSize, 0, Buffer, 0, &cbstoredbin);
		Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_AID, 0, &cbAID);
		Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_StoreNumber, 0, &cbAID);
		ret = Handler.ExecDirect("{call usp_updatestore2(?, ?, ?)}");
	}
	else
	{
		SQLINTEGER cbAID = 0;
		Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_AID, 0, &cbAID);
		Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_StoreNumber, 0, &cbAID);
		ret = Handler.ExecDirect("{call usp_updatestore(NULL, ?, ?)}");
	}

	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbwork.cpp", 1485, NULL);
		return RETURN_ERROR_ODBC;
	}
	return RETURN_SUCCESS;
}

// OFFSET: 0x006D2D66
// FUNCTION: fn_18175
NAsyncDBWork::enumRETURN NAsyncDBWork::SaveCartItem(NODBCCtrl& in_ODBCCtrl, const unsigned long in_GID,
	const unsigned char* in_pData, const int in_Length)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLRETURN ret;
	SQLINTEGER cbGID = 0;
	SQLINTEGER cbBuffer;

	if (in_Length > 0)
	{
		unsigned char Buffer[ITEM_DB_BUFFER_SIZE] = { 0 };
		unsigned long BufferSize = sizeof(Buffer) - 2;
		CZLib zlib;
		int err = zlib.Compress(&Buffer[2], &BufferSize, &in_pData[2], in_Length - 2);
		if (err != Z_OK)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbwork.cpp", 1613, "item compress: error %d\n", err);
			return RETURN_ERROR;
		}

		int Length = BufferSize + 2;
		int ColumnSize = CGVar::GetObj()->GetDBColumnSizeCartItem();
		if (Length > ColumnSize * 0.8)
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbwork.cpp", 1618,
				"cart item db column size %d/%d warning", Length, ColumnSize);

		*reinterpret_cast<short*>(&Buffer[0]) = ITEM_DB_VERSION;
		cbBuffer = Length;
		Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_BINARY, SQL_VARBINARY, Length, 0, Buffer, 0, &cbBuffer);
		Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_GID, 0, &cbGID);
		ret = Handler.ExecDirect("{call usp_UpdateItemCart(?, ?)}");
	}
	else
	{
		Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_GID, 0, &cbGID);
		ret = Handler.ExecDirect("{call usp_UpdateItemCart(NULL, ?)}");
	}

	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbwork.cpp", 1644, NULL);
		return RETURN_ERROR_ODBC;
	}
	return RETURN_SUCCESS;
}

// OFFSET: 0x006D3A52
// FUNCTION: fn_18181
NAsyncDBWork::enumRETURN NAsyncDBWork::SaveQuestEvent(NODBCCtrl& in_ODBCCtrl, const unsigned long in_GID,
	const unsigned char* in_pQuestEvent, const int in_QuestEventLength,
	const unsigned char* in_pHuntMission, const int in_HuntMissionLength,
	const unsigned char* in_pTimeMission, const int in_TimeMissionLength,
	const unsigned char* in_pCompleteQuest, const int in_CompleteQuestLength)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbGID = 0;
	SQLINTEGER cbQuestEvent = SQL_NULL_DATA;
	SQLINTEGER cbHuntMission = SQL_NULL_DATA;
	SQLINTEGER cbTimeMission = SQL_NULL_DATA;
	SQLINTEGER cbCompleteQuest = SQL_NULL_DATA;

	unsigned char QuestEventBuffer[8000] = { 0 };
	unsigned char HuntMissionBuffer[8000] = { 0 };
	unsigned char TimeMissionBuffer[8000] = { 0 };
	unsigned char CompleteQuestBuffer[4000] = { 0 };
	unsigned long QuestEventSize = sizeof(QuestEventBuffer);
	unsigned long HuntMissionSize = sizeof(HuntMissionBuffer);
	unsigned long TimeMissionSize = sizeof(TimeMissionBuffer);
	unsigned long CompleteQuestSize = sizeof(CompleteQuestBuffer);
	CZLib zlib;

	if (in_GID < 1)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbwork.cpp", 1695, "QuestEvent GID Is %d\n", in_GID);
		return RETURN_ERROR;
	}

	if (in_QuestEventLength > 0)
	{
		int err = zlib.Compress(QuestEventBuffer, &QuestEventSize, in_pQuestEvent, in_QuestEventLength);
		if (err != Z_OK)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbwork.cpp", 1702, "QuestEvent compress: error %d\n",
				err);
			return RETURN_ERROR;
		}
		cbQuestEvent = QuestEventSize;
		if (QuestEventSize > 8000)
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbwork.cpp", 1708, "Quest Event Over Size = %d\n",
				QuestEventSize);
	}

	if (in_HuntMissionLength > 0)
	{
		int err = zlib.Compress(HuntMissionBuffer, &HuntMissionSize, in_pHuntMission, in_HuntMissionLength);
		if (err != Z_OK)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbwork.cpp", 1716,
				"Hunt Mission compress: error %d\n", err);
			return RETURN_ERROR;
		}
		cbHuntMission = HuntMissionSize;
		if (HuntMissionSize > 8000)
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbwork.cpp", 1722,
				"Hunt Mission Over Size = %d\n", HuntMissionSize);
	}

	if (in_TimeMissionLength > 0)
	{
		int err = zlib.Compress(TimeMissionBuffer, &TimeMissionSize, in_pTimeMission, in_TimeMissionLength);
		if (err != Z_OK)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbwork.cpp", 1730,
				"Time Mission compress: error %d\n", err);
			return RETURN_ERROR;
		}
		cbTimeMission = TimeMissionSize;
		if (TimeMissionSize > 8000)
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbwork.cpp", 1736, "Time Mission Over Siz = %d\n",
				TimeMissionSize);
	}

	if (in_CompleteQuestLength > 0)
	{
		int err = zlib.Compress(CompleteQuestBuffer, &CompleteQuestSize, in_pCompleteQuest, in_CompleteQuestLength);
		if (err != Z_OK)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbwork.cpp", 1744,
				"Complete Quest compress: error %d\n", err);
			return RETURN_ERROR;
		}
		cbCompleteQuest = CompleteQuestSize;
		if (CompleteQuestSize > 8000)
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbwork.cpp", 1750, "Complete Quest Over Size %d\n",
				CompleteQuestSize);
	}

	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_GID, 0, &cbGID);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_BINARY, SQL_VARBINARY, QuestEventSize, 0, QuestEventBuffer, 0,
		&cbQuestEvent);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_BINARY, SQL_VARBINARY, HuntMissionSize, 0, HuntMissionBuffer, 0,
		&cbHuntMission);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_BINARY, SQL_VARBINARY, TimeMissionSize, 0, TimeMissionBuffer, 0,
		&cbTimeMission);
	Handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_BINARY, SQL_VARBINARY, CompleteQuestSize, 0, CompleteQuestBuffer,
		0, &cbCompleteQuest);

	SQLRETURN ret = Handler.ExecDirect("{call UpdateQuestEvent(?, ?, ?, ?, ?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbwork.cpp", 1763, NULL);
		return RETURN_ERROR_ODBC;
	}
	return RETURN_SUCCESS;
}

// OFFSET: 0x006D44A0
// FUNCTION: fn_18186
NAsyncDBWork::enumRETURN NAsyncDBWork::UpdateHomunEffect(NODBCCtrl& in_ODBCCtrl, const unsigned long in_GID,
	const std::vector<Effect3rd::tagEffect3rdDBFmt>& in_List)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	Effect3rd::tagEffect3rdDBFmt Data;

	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_GID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &Data.ID, 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &Data.TimeMS, 0, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &Data.Data1, 0, &cbInt);
	Handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &Data.Data2, 0, &cbInt);
	Handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &Data.Data3, 0, &cbInt);

	for (std::vector<Effect3rd::tagEffect3rdDBFmt>::const_iterator iter = in_List.begin(); iter != in_List.end();
		++iter)
	{
		Data = *iter;
		SQLRETURN ret = Handler.ExecDirect("{call usp_homun_update_effect(?, ?, ?, ?, ?, ?)}");
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbwork.cpp", 1791, NULL);
			return RETURN_ERROR_ODBC;
		}
	}
	return RETURN_SUCCESS;
}

// OFFSET: 0x006D29AA
// FUNCTION: fn_18172
NAsyncDBWork::enumRETURN NAsyncDBWork::DeleteHomunEffectAll(NODBCCtrl& in_ODBCCtrl, const unsigned long in_GID)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;

	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_GID, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{call usp_homun_delete_effect(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret && SQL_NO_DATA != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbwork.cpp", 1806, NULL);
		return RETURN_ERROR_ODBC;
	}
	return RETURN_SUCCESS;
}


// OFFSET: 0x006D392F
// FUNCTION: fn_18180
NAsyncDBWork::enumRETURN NAsyncDBWork::SaveHomunSkill(NODBCCtrl& in_ODBCCtrl, const unsigned long in_GID,
	const std::map<unsigned short, HO_SKINFO>& in_Skill)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	int SKID = 0;
	int Level = 0;
	unsigned long BlockUseTM = 0;

	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_GID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &SKID, 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &Level, 0, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &BlockUseTM, 0, &cbInt);

	for (std::map<unsigned short, HO_SKINFO>::const_iterator iter = in_Skill.begin(); iter != in_Skill.end(); ++iter)
	{
		SKID = iter->first;
		Level = iter->second.level;
		BlockUseTM = iter->second.BlockUseTM;
		SQLRETURN ret = Handler.ExecDirect("{call usp_homun_update_skill(?, ?, ?, ?)}");
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbwork.cpp", 1830, NULL);
			return RETURN_ERROR_ODBC;
		}
	}
	return RETURN_SUCCESS;
}

// OFFSET: 0x006D38DA
// FUNCTION: fn_18179
NAsyncDBWork::enumRETURN NAsyncDBWork::SaveHomunData(NODBCCtrl& in_ODBCCtrl, const unsigned long in_GID,
	const HomunDataStuff::CHomunData& in_HomunData)
{
	if (!in_HomunData.isExist())
		return RETURN_SUCCESS;

	enumRETURN ret = this->DeleteHomunEffectAll(in_ODBCCtrl, in_GID);
	switch (ret)
	{
	case RETURN_SUCCESS:
		ret = this->UpdateHomunEffect(in_ODBCCtrl, in_GID, in_HomunData.m_EfstList);
		switch (ret)
		{
		case RETURN_ERROR_ODBC:
		case RETURN_ERROR:
			return ret;
		}
		break;
	case RETURN_ERROR_ODBC:
	case RETURN_ERROR:
		return ret;
	}

	return this->SaveHomunSkill(in_ODBCCtrl, in_GID, in_HomunData.m_Skill);
}
