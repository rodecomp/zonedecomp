// CLogonPermitADBWork: loads a character when its account logs on (AsyncDBWork/LogonPermitADBWork.cpp, base build PDB;
// line numbers from the base build's log calls). ExecQuery runs the loads in a fixed order and names the first step that
// failed in m_Result. A false return means the DB connection broke, true means the work ran (and may carry an error).
#define _USE_32BIT_TIME_T  // time_t as the zone has it (CDateTime(long))
#include "LogonPermitADBWork.h"
#include "CDateTime.h"
#include "NCriticalErrorLog.h"
#include "ZLib.h"
#include "PCSkill.h"
#include "ChangeJobADBWork.h"
#include <time.h>
#include "ODBCV2Handler.h"
#include "AegisChanges.h"
#include "SkillTypeInfo.h"

// OFFSET: 0x006D949D
// FUNCTION: fn_18382
void CLogonPermitADBWork::CHomunLogonData::Init()
{
	this->HomunDataStuff::CHomunData::Init();
	memset(&m_Data, 0, sizeof(m_Data));
	m_bLowerVersion = false;
}

// OFFSET: 0x006D8144
// FUNCTION: fn_18346
CLogonPermitADBWork::CLogonPermitADBWork()
	: NAsyncDBWork(TYPE_LOGON_PERMIT), m_AID(0), m_GID(0), m_SelectedCharNum(0), m_Asb7Unknown2b(false),
	  m_TotalUsingTime(0), m_Result(RESULT_ERROR_UNKNOWN)
{
}

// OFFSET: 0x006D85FC
// FUNCTION: fn_18362
CLogonPermitADBWork::~CLogonPermitADBWork()
{
}

// OFFSET: 0x006D94C8
// FUNCTION: fn_18383
void CLogonPermitADBWork::Init(const unsigned long in_AID, const unsigned long in_GID, const int in_SelectedCharNum,
	const char* in_IDstr, const unsigned long in_TotalUsingTime, const bool in_Unknown2a, const bool in_Unknown2b)
{
	this->NAsyncDBWork::Init(in_AID);
	m_Asb6Unknown1e = in_Unknown2a;
	m_AID = in_AID;
	m_GID = in_GID;
	m_SelectedCharNum = (short)in_SelectedCharNum;
	m_TotalUsingTime = in_TotalUsingTime;
	m_Asb7Unknown2b = in_Unknown2b;
	m_Result = RESULT_ERROR_UNKNOWN;
	memcpy_s(m_IDstr, sizeof(m_IDstr), in_IDstr, sizeof(m_IDstr));
	m_BodyItemInfo.Init();
	m_Skill3rdData.Init();
	m_MercenaryData.m_EffectLength = 0;
	m_MercenaryData.m_StateLength = 0;
	m_Effect3rd.Init();
	m_StateData.Init();
	m_HomunData.Init();
	m_questData.Init();
	m_CoupleInfo.Init();
	m_FamilyInfo.Init();
	m_battleFieldData.Init();
	m_Elemental.m_Kind = 0;
	m_Elemental.m_Scale = 0;
	m_AchievementData.Init();
	m_SwapEquipItemData.Init();
	m_CheckAttendance.m_Count = 0;
	m_CheckAttendance.m_Date = 0;
}

// OFFSET: 0x006D9352
// FUNCTION: fn_18379
int CLogonPermitADBWork::CSkill3rdData::GetTotalFirstJobSkillLevel(int in_Job)
{
	int sum = 0;
	for (std::vector<tagSkill>::iterator it = m_List.begin(); it != m_List.end(); ++it)
	{
		if (CPCSkill::IsFirstSkill(it->ID, in_Job))
			sum += it->Level;
	}
	return sum;
}

// OFFSET: 0x006D9384
// FUNCTION: fn_18380
int CLogonPermitADBWork::CSkill3rdData::GetTotalSecondJobSkillLevel(int in_Job)
{
	int sum = 0;
	for (std::vector<tagSkill>::iterator it = m_List.begin(); it != m_List.end(); ++it)
	{
		if (CPCSkill::IsSecondSkill(it->ID, in_Job))
			sum += it->Level;
	}
	return sum;
}

#define LP_FILE AEGIS_FILE("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\logonpermitadbwork.cpp")
#include "LogonPermitADBWorkAsb7.inl"

// OFFSET: 0x006D9AEA
// FUNCTION: fn_18390
NAsyncDBWork::enumRETURN CLogonPermitADBWork::LoadBodyItemInfo(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	m_BodyItemInfo.m_length = -1;
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{call usp_GetItemInBody(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString(LP_FILE, 237, NULL);
		return RETURN_ERROR_ODBC;
	}

	unsigned char Buffer[ITEM_DB_BUFFER_SIZE] = { 0 };
	SQLINTEGER cbBuffer = SQL_NTS;
	Handler.BindCol(1, SQL_C_BINARY, Buffer, sizeof(Buffer), &cbBuffer);

	switch (Handler.Fetch())
	{
	case SQL_SUCCESS:
	case SQL_SUCCESS_WITH_INFO:
		{
			if (cbBuffer == SQL_NULL_DATA)
			{
				*reinterpret_cast<int*>(m_BodyItemInfo.m_Data) = ITEM_DB_VERSION;
				m_BodyItemInfo.m_length = 2;
				return RETURN_SUCCESS;
			}

			short Type = *reinterpret_cast<short*>(&Buffer[0]);
			if (cbBuffer > 2 && (Type >= 3 && Type <= 6))
			{
				CZLib zlib;
				unsigned long DataLength = sizeof(m_BodyItemInfo.m_Data) - 2;
				int err = zlib.Uncompress(&m_BodyItemInfo.m_Data[2], &DataLength, &Buffer[2], cbBuffer - 2);
				if (err != Z_OK)
				{
					NCriticalErrorLog::GetObj()->WriteFmt(LP_FILE, 267,
						"item uncompress: error %d, AID:%d,GID:%d\n", err, m_AID, m_GID);
					return RETURN_ERROR;
				}
				*reinterpret_cast<short*>(&m_BodyItemInfo.m_Data[0]) = Type;
				m_BodyItemInfo.m_length = DataLength + 2;
				return RETURN_SUCCESS;
			}

			m_BodyItemInfo.m_length = cbBuffer;
			memcpy_s(m_BodyItemInfo.m_Data, sizeof(m_BodyItemInfo.m_Data), Buffer, cbBuffer);
			return RETURN_SUCCESS;
		}
	case SQL_NO_DATA:
		m_BodyItemInfo.m_length = 0;
		return RETURN_NO_DATA;
	default:
		Handler.OutputErrorString(LP_FILE, 289, NULL);
		return RETURN_ERROR_ODBC;
	}
}

// OFFSET: 0x006D9646
// FUNCTION: fn_18386
NAsyncDBWork::enumRETURN CLogonPermitADBWork::InsertBodyItem(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{call usp_InsertItem(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString(LP_FILE, 3193, NULL);
		NCriticalErrorLog::GetObj()->WriteFmt(LP_FILE, 3194, "error call usp_InsertItem(%d)", m_GID);
		return RETURN_ERROR_ODBC;
	}
	return RETURN_SUCCESS;
}

// OFFSET: 0x006DC1EA
// FUNCTION: fn_18412
NAsyncDBWork::enumRETURN CLogonPermitADBWork::Skill3rd_InsertAll(NODBCCtrl& in_ODBCCtrl)
{
	if (m_Skill3rdData.m_List.empty())
		return RETURN_SUCCESS;

	NODBCHandler Handler(in_ODBCCtrl);
	int GID = m_GID;
	int ID = 0, Level = 0, Attr = 0, Data = 0;
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&GID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&ID, 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&Level, 0, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&Attr, 0, &cbInt);
	Handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&Data, 0, &cbInt);

	for (std::vector<CSkill3rdData::tagSkill>::iterator it = m_Skill3rdData.m_List.begin(); it != m_Skill3rdData.m_List.end(); ++it)
	{
		ID = it->ID;
		Level = it->Level;
		Attr = Skill3rd::GetAttr(it->ID);
		Data = it->Data;
		SQLRETURN ret = Handler.ExecDirect("{call usp_Skill_Rebuild_update3(?, ?, ?, ?, ?)}");
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			Handler.OutputErrorString(LP_FILE, 0x902, NULL);
			return RETURN_ERROR_ODBC;
		}
	}
	return RETURN_SUCCESS;
}

// OFFSET: 0x006D91DE
// FUNCTION: fn_18377
std::pair<bool, bool> CLogonPermitADBWork::ExecQuery_Homun(NODBCCtrl& in_ODBCCtrl)
{
	switch (LoadHomunData(in_ODBCCtrl))
	{
	case RETURN_SUCCESS:
		if (m_HomunData.m_bExist)
		{
			switch (LoadHomunData_Effect(in_ODBCCtrl))
			{
			case RETURN_ERROR_ODBC:
				m_Result = RESULT_ERROR_LOAD_HOMUN_EFFECT;
				return std::make_pair(false, false);
			case RETURN_ERROR:
				m_Result = RESULT_ERROR_LOAD_HOMUN_EFFECT;
				return std::make_pair(false, true);
			}
			switch (LoadHomunData_Skill(in_ODBCCtrl))
			{
			case RETURN_ERROR_ODBC:
				m_Result = RESULT_ERROR_LOAD_HOMUN_SKILL;
				return std::make_pair(false, false);
			case RETURN_ERROR:
				m_Result = RESULT_ERROR_LOAD_HOMUN_SKILL;
				return std::make_pair(false, true);
			}
		}
		break;
	case RETURN_ERROR_ODBC:
		m_Result = RESULT_ERROR_LOAD_HOMUN;
		return std::make_pair(false, false);
	default:
		m_Result = RESULT_ERROR_LOAD_HOMUN;
		return std::make_pair(false, true);
	}
	return std::make_pair(true, true);
}

// OFFSET: 0x006D9D54
// FUNCTION: fn_18391
NAsyncDBWork::enumRETURN CLogonPermitADBWork::LoadCharacterInfo(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbCol = 0;
	SQLINTEGER cbNts = SQL_NTS;
	SQLINTEGER cbBinary = 4;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 0, &cbCol);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_SMALLINT, 0, 0, (SQLPOINTER)&m_SelectedCharNum, 0, &cbCol);
	SQLRETURN ret = Handler.ExecDirect("{ call usp_chr_get5( ?, ? ) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString(LP_FILE, 1424, NULL);
		return RETURN_ERROR_ODBC;
	}
	CHARINFO_FROM_CHARACTERDB& d = m_CharacterInfo.m_data;
	Handler.BindCol(1, SQL_C_SLONG, &d.GID, 0, &cbCol);
	Handler.BindCol(2, SQL_C_CHAR, d.name, 24, &cbNts);
	Handler.BindCol(3, SQL_C_SSHORT, &d.job, 0, &cbCol);
	Handler.BindCol(4, SQL_C_SSHORT, &d.clevel, 0, &cbCol);
	Handler.BindCol(5, SQL_C_SSHORT, &d.sppoint, 0, &cbCol);
		Handler.BindCol(6, SQL_C_SBIGINT, &d.exp, 0, &cbCol);
	Handler.BindCol(7, SQL_C_SSHORT, &d.jobpoint, 0, &cbCol);
	Handler.BindCol(8, SQL_C_UTINYINT, &d.Str, 0, &cbCol);
	Handler.BindCol(9, SQL_C_UTINYINT, &d.Agi, 0, &cbCol);
	Handler.BindCol(10, SQL_C_UTINYINT, &d.Vit, 0, &cbCol);
	Handler.BindCol(11, SQL_C_UTINYINT, &d.Int, 0, &cbCol);
	Handler.BindCol(12, SQL_C_UTINYINT, &d.Dex, 0, &cbCol);
	Handler.BindCol(13, SQL_C_UTINYINT, &d.Luk, 0, &cbCol);
	Handler.BindCol(14, SQL_C_SLONG, &d.hp, 0, &cbCol);
	Handler.BindCol(15, SQL_C_SSHORT, &d.maxhp, 0, &cbCol);
	Handler.BindCol(16, SQL_C_SSHORT, &d.sp, 0, &cbCol);
	Handler.BindCol(17, SQL_C_SSHORT, &d.maxsp, 0, &cbCol);
	Handler.BindCol(18, SQL_C_SLONG, &d.AID, 0, &cbCol);
	Handler.BindCol(19, SQL_C_CHAR, d.mapname, 16, &cbNts);
	Handler.BindCol(20, SQL_C_SSHORT, &d.xPos, 0, &cbCol);
	Handler.BindCol(21, SQL_C_SSHORT, &d.yPos, 0, &cbCol);
	Handler.BindCol(22, SQL_C_SLONG, &d.GuildID, 0, &cbCol);
	Handler.BindCol(23, SQL_C_UTINYINT, &d.CharNum, 0, &cbCol);
	Handler.BindCol(24, SQL_C_SSHORT, &d.speed, 0, &cbCol);
	Handler.BindCol(25, SQL_C_SLONG, &d.money, 0, &cbCol);
		Handler.BindCol(26, SQL_C_SBIGINT, &d.jobexp, 0, &cbCol);
	Handler.BindCol(27, SQL_C_SLONG, &d.virtue, 0, &cbCol);
	Handler.BindCol(28, SQL_C_SLONG, &d.honor, 0, &cbCol);
	Handler.BindCol(29, SQL_C_UTINYINT, &d.haircolor, 0, &cbCol);
	Handler.BindCol(30, SQL_C_SLONG, &d.joblevel, 0, &cbCol);
	Handler.BindCol(31, SQL_C_SLONG, &d.bodystate, 0, &cbCol);
	Handler.BindCol(32, SQL_C_SLONG, &d.healthstate, 0, &cbCol);
	Handler.BindCol(33, SQL_C_SSHORT, &d.sxPos, 0, &cbCol);
	Handler.BindCol(34, SQL_C_SSHORT, &d.syPos, 0, &cbCol);
	Handler.BindCol(35, SQL_C_CHAR, d.restartMapName, 16, &cbNts);
	Handler.BindCol(36, SQL_C_SLONG, &d.effectstate, 0, &cbCol);
	Handler.BindCol(37, SQL_C_SSHORT, &d.head, 0, &cbCol);
	Handler.BindCol(38, SQL_C_SSHORT, &d.weapon, 0, &cbCol);
	Handler.BindCol(39, SQL_C_SSHORT, &d.accessory, 0, &cbCol);
	Handler.BindCol(40, SQL_C_SSHORT, &d.headpalette, 0, &cbCol);
	Handler.BindCol(41, SQL_C_SSHORT, &d.bodypalette, 0, &cbCol);
	Handler.BindCol(42, SQL_C_SSHORT, &d.accessory2, 0, &cbCol);
	Handler.BindCol(43, SQL_C_SSHORT, &d.accessory3, 0, &cbCol);
	Handler.BindCol(44, SQL_C_SSHORT, &d.cookMastery, 0, &cbCol);
	Handler.BindCol(45, SQL_C_UTINYINT, &d.Party.Config, 0, &cbCol);
	Handler.BindCol(46, SQL_C_UTINYINT, &d.bOpenEquipmentWin, 0, &cbCol);
	Handler.BindCol(47, SQL_C_SSHORT, &d.font, 0, &cbCol);
	memset(d.ZenyCheckSum, 0, 4);
	Handler.BindCol(48, SQL_C_BINARY, d.ZenyCheckSum, 4, &cbBinary);
	Handler.BindCol(49, SQL_C_SSHORT, &d.robe, 0, &cbCol);
	Handler.BindCol(50, SQL_C_SLONG, &d.chrSlotChangeCnt, 0, &cbCol);
	Handler.BindCol(51, SQL_C_SLONG, &d.charNameChangeCnt, 0, &cbCol);
		Handler.BindCol(52, SQL_C_SSHORT, &d.body, 0, &cbCol);
		Handler.BindCol(53, SQL_C_UTINYINT, &d.sex, 0, &cbCol);
		Handler.BindCol(54, SQL_C_BIT, &d.bCallConfig, 0, &cbCol);
		Handler.BindCol(55, SQL_C_BIT, &d.bPetAutoFeeding, 0, &cbCol);
		Handler.BindCol(56, SQL_C_BIT, &d.bHomunAutoFeeding, 0, &cbCol);
	if (SQL_NO_DATA != Handler.Fetch())
	{
			const int MaxStatus = GetMaxStatusValue(d.job);
			if ((unsigned char)d.Str > MaxStatus)
				NCriticalErrorLog::GetObj()->WriteFmt(LP_FILE, 1526,
					"Error !! LoadCharacterInfo() AID:%u,GID:%u  MaxStatus:%d < Str:%d \n", d.AID, d.GID, MaxStatus,
					(unsigned char)d.Str);
			if ((unsigned char)d.Agi > MaxStatus)
				NCriticalErrorLog::GetObj()->WriteFmt(LP_FILE, 1531,
					"Error !! LoadCharacterInfo() AID:%u,GID:%u  MaxStatus:%d < Agi:%d \n", d.AID, d.GID, MaxStatus,
					(unsigned char)d.Agi);
			if ((unsigned char)d.Vit > MaxStatus)
				NCriticalErrorLog::GetObj()->WriteFmt(LP_FILE, 1536,
					"Error !! LoadCharacterInfo() AID:%u,GID:%u  MaxStatus:%d < Vit:%d \n", d.AID, d.GID, MaxStatus,
					(unsigned char)d.Vit);
			if ((unsigned char)d.Int > MaxStatus)
				NCriticalErrorLog::GetObj()->WriteFmt(LP_FILE, 1541,
					"Error !! LoadCharacterInfo() AID:%u,GID:%u  MaxStatus:%d < Int:%d \n", d.AID, d.GID, MaxStatus,
					(unsigned char)d.Int);
			if ((unsigned char)d.Dex > MaxStatus)
				NCriticalErrorLog::GetObj()->WriteFmt(LP_FILE, 1546,
					"Error !! LoadCharacterInfo() AID:%u,GID:%u  MaxStatus:%d < Dex:%d \n", d.AID, d.GID, MaxStatus,
					(unsigned char)d.Dex);
			if ((unsigned char)d.Luk > MaxStatus)
				NCriticalErrorLog::GetObj()->WriteFmt(LP_FILE, 1551,
					"Error !! LoadCharacterInfo() AID:%u,GID:%u  MaxStatus:%d < Luk:%d \n", d.AID, d.GID, MaxStatus,
					(unsigned char)d.Luk);
		if (d.sppoint > 0x78 || d.sppoint < 0) d.sppoint = 0;
		return RETURN_SUCCESS;
	}
	return RETURN_ERROR;
}

// OFFSET: 0x006D8985
// FUNCTION: fn_18372
NAsyncDBWork::enumRETURN CLogonPermitADBWork::Effect3rd_Delete_LowerVer(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 0, &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{call usp_effectiveinfo_delete(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString(LP_FILE, 2438, NULL);
		return RETURN_ERROR_ODBC;
	}
	return RETURN_SUCCESS;
}

// OFFSET: 0x006DC150
// FUNCTION: fn_18411
NAsyncDBWork::enumRETURN CLogonPermitADBWork::Skill3rd_Delete_LowerVer(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 0, &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{call DeleteSkill(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString(LP_FILE, 2455, NULL);
		return RETURN_ERROR_ODBC;
	}
	return RETURN_SUCCESS;
}

// OFFSET: 0x006DC4C9
// FUNCTION: fn_18414
NAsyncDBWork::enumRETURN CLogonPermitADBWork::Skill3rd_Load_LowerVer(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	union SKILLDATA
	{
		int value;
		struct
		{
			short SKID;
			char level;
			char reserved;
		};
		SKILLDATA() : SKID(0), level(0), reserved(0) {}
		SKILLDATA(int in_SKID, int in_Level) : SKID(in_SKID), level(in_Level), reserved(0) {}
	};
	unsigned char Buffer[0x100] = {0};
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 0, &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{call GetSkill(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\logonpermitadbwork.cpp", 2474, NULL);
		return RETURN_ERROR_ODBC;
	}

	SQLINTEGER cbBuffer = SQL_NTS;
	Handler.BindCol(1, SQL_C_BINARY, Buffer, sizeof(Buffer), &cbBuffer);
	switch (Handler.Fetch())
	{
	case SQL_NO_DATA:
		return RETURN_NO_DATA;
	case SQL_SUCCESS:
	case SQL_SUCCESS_WITH_INFO:
	{
		if (cbBuffer == SQL_NULL_DATA)
			return RETURN_NO_DATA;
		if (cbBuffer < 4 || cbBuffer % 4 != 0)
			return RETURN_ERROR;

		int Count = cbBuffer / 4;
		for (int i = 0; i < Count; ++i)
		{
			CSkill3rdData::tagSkill Skill;
			Skill.ID = *reinterpret_cast<short*>(&Buffer[i * 4]);
			Skill.Level = *reinterpret_cast<short*>(&Buffer[i * 4 + 2]);
			Skill.Data = 0;
			m_Skill3rdData.m_List.push_back(Skill);
		}

		if (m_Skill3rdData.m_List.empty())
			return RETURN_NO_DATA;

		if (IsSecondJob(m_CharacterInfo.m_data.job))
		{
			const int joblevel = m_CharacterInfo.m_data.joblevel;
			const short sppoint = m_CharacterInfo.m_data.sppoint;
			const int total = m_Skill3rdData.GetTotalSecondJobSkillLevel(m_CharacterInfo.m_data.job) + m_Skill3rdData.GetTotalFirstJobSkillLevel(m_CharacterInfo.m_data.job);
			const int data = sppoint - joblevel + 2 + total;
			CSkill3rdData::tagSkill Skill(0x2774, 0, data);
			m_Skill3rdData.m_List.push_back(Skill);
		}

		for (std::vector<CSkill3rdData::tagSkill>::iterator it = m_Skill3rdData.m_List.begin(); it != m_Skill3rdData.m_List.end(); ++it)
		{
			if (it->ID == 0xe1 && it->Level > 0)
			{
				tagWARPPORTALINFO Info;
				switch (Skill3rd_Load_WarpInfo(in_ODBCCtrl, m_GID, Info))
				{
				case RETURN_SUCCESS:
					it->Data = SKILLDATA(Info.Warp[0].x, Info.Warp[1].x).value;
					break;
				case RETURN_ERROR:
					return RETURN_ERROR;
				case RETURN_NO_DATA:
					it->Data = SKILLDATA().value;
					break;
				}
			}
		}

		return RETURN_SUCCESS;
	}
	}
	return RETURN_ERROR;
}

// OFFSET: 0x006DC7DD
// FUNCTION: fn_18415
NAsyncDBWork::enumRETURN CLogonPermitADBWork::Skill3rd_Load_WarpInfo(NODBCCtrl& in_ODBCCtrl, const unsigned long in_GID, tagWARPPORTALINFO& out_Info)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_GID, 0, &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{call GetWarpInfo(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString(LP_FILE, 2569, NULL);
		return RETURN_ERROR_ODBC;
	}

	int Dummy = 0;
	SQLINTEGER cbLen = 0;
	SQLINTEGER cbCol = SQL_NTS;
	Handler.BindCol(1, SQL_C_SLONG, &Dummy, 0, &cbLen);
	Handler.BindCol(2, SQL_C_CHAR, out_Info.Warp[0].map, 0x18, &cbCol);
	Handler.BindCol(3, SQL_C_SSHORT, &out_Info.Warp[0].x, 0, &cbLen);
	Handler.BindCol(4, SQL_C_SSHORT, &out_Info.Warp[0].y, 0, &cbLen);
	Handler.BindCol(5, SQL_C_CHAR, out_Info.Warp[1].map, 0x18, &cbCol);
	Handler.BindCol(6, SQL_C_SSHORT, &out_Info.Warp[1].x, 0, &cbLen);
	Handler.BindCol(7, SQL_C_SSHORT, &out_Info.Warp[1].y, 0, &cbLen);
	Handler.BindCol(8, SQL_C_CHAR, out_Info.Warp[2].map, 0x18, &cbCol);
	Handler.BindCol(9, SQL_C_SSHORT, &out_Info.Warp[2].x, 0, &cbLen);
	Handler.BindCol(10, SQL_C_SSHORT, &out_Info.Warp[2].y, 0, &cbLen);
	switch (Handler.Fetch())
	{
	case SQL_NO_DATA:
		return RETURN_NO_DATA;
	case SQL_SUCCESS:
	case SQL_SUCCESS_WITH_INFO:
		return RETURN_SUCCESS;
	default:
		return RETURN_ERROR;
	}
}

// OFFSET: 0x006DC348
// FUNCTION: fn_18413
NAsyncDBWork::enumRETURN CLogonPermitADBWork::Skill3rd_Load(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 0, &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{call usp_Skill_Rebuild_get3(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString(LP_FILE, 2649, NULL);
		return RETURN_ERROR_ODBC;
	}

	CSkill3rdData::tagSkill Skill = { 0, 0, 0 };
	SQLINTEGER cbCol = 0;
	Handler.BindCol(1, SQL_C_SLONG, &Skill.ID, 0, &cbCol);
	Handler.BindCol(2, SQL_C_SLONG, &Skill.Level, 0, &cbCol);
	Handler.BindCol(3, SQL_C_SLONG, &Skill.Data, 0, &cbCol);
	std::vector<CSkill3rdData::tagSkill> Last;  // these three go to the list's end
	while ((ret = Handler.Fetch()) != SQL_NO_DATA)
	{
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
			return RETURN_ERROR;
		switch (Skill.ID)
		{
		case 0x13a1:
		case 0x13a7:
		case 0x13ad:
			Last.push_back(Skill);
			break;
		default:
		m_Skill3rdData.m_List.push_back(Skill);
			break;
	}
	}
	m_Skill3rdData.m_List.insert(m_Skill3rdData.m_List.end(), Last.begin(), Last.end());
	if (m_Skill3rdData.m_List.empty())
		return RETURN_NO_DATA;
	return RETURN_SUCCESS;
}

// OFFSET: 0x006D8A1F
// FUNCTION: fn_18373
NAsyncDBWork::enumRETURN CLogonPermitADBWork::Effect3rd_Load(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 0, &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{call usp_effect_Rebuild_get2(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString(LP_FILE, 2911, NULL);
		return RETURN_ERROR_ODBC;
	}

	Effect3rd::tagEffect3rdDBFmt Effect;
	SQLINTEGER cbLen = 0;
	Handler.BindCol(1, SQL_C_SLONG, &Effect.ID, 0, &cbLen);
	Handler.BindCol(2, SQL_C_SLONG, &Effect.TotalMS, 0, &cbLen);
	Handler.BindCol(3, SQL_C_SLONG, &Effect.TimeMS, 0, &cbLen);
	Handler.BindCol(4, SQL_C_SLONG, &Effect.Data1, 0, &cbLen);
	Handler.BindCol(5, SQL_C_SLONG, &Effect.Data2, 0, &cbLen);
	Handler.BindCol(6, SQL_C_SLONG, &Effect.Data3, 0, &cbLen);
	while ((ret = Handler.Fetch()) != SQL_NO_DATA)
	{
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
			return RETURN_ERROR;
		m_Effect3rd.m_List.push_back(Effect);
	}
	return RETURN_SUCCESS;
}

// OFFSET: 0x006D8B7B
// FUNCTION: fn_18374
NAsyncDBWork::enumRETURN CLogonPermitADBWork::Effect3rd_Load_LowerVer(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	struct tagEffectLowerVer
	{
		/* 0000 */ unsigned short ID;
		/* 0002 */ unsigned short Time;
		/* 0004 */ unsigned short Data;
	};
	unsigned char Buffer[0x200];
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 0, &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{call GetEffectiveInfo(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString(LP_FILE, 2981, NULL);
		return RETURN_ERROR_ODBC;
	}

	SQLINTEGER cbBuffer = SQL_NTS;
	Handler.BindCol(1, SQL_C_BINARY, Buffer, sizeof(Buffer), &cbBuffer);
	switch (Handler.Fetch())
	{
	case SQL_NO_DATA:
		return RETURN_SUCCESS;
	case SQL_SUCCESS:
	case SQL_SUCCESS_WITH_INFO:
		{
			if (cbBuffer == SQL_NULL_DATA)
				return RETURN_SUCCESS;
			if (cbBuffer % 6 != 0)
				return RETURN_ERROR;

			const int Count = cbBuffer / 6;
			const tagEffectLowerVer* List = reinterpret_cast<const tagEffectLowerVer*>(Buffer);
			for (int i = 1; i <= Count; ++i)
			{
				const int ID = List[i - 1].ID;
				const int Data = List[i - 1].Data;
				const int Time = List[i - 1].Time * 1000;
				Effect3rd::tagEffect3rdDBFmt Effect;
				Effect.TotalMS = -1;
				Effect.Data1 = Data;
				Effect.Data2 = 0;
				Effect.Data3 = 0;
				Effect.ID = ID;
				Effect.TimeMS = Time;
				m_Effect3rd.m_List.push_back(Effect);
			}
			return RETURN_SUCCESS;
		}
	default:
		return RETURN_ERROR;
	}
}

// OFFSET: 0x006DBDED
// FUNCTION: fn_18408
NAsyncDBWork::enumRETURN CLogonPermitADBWork::LoadStateData(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 0, &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{call GetStateInfo(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		m_StateData.m_Length = -1;
		Handler.OutputErrorString(LP_FILE, 3112, NULL);
		NCriticalErrorLog::GetObj()->WriteFmt(LP_FILE, 3113, "error call GetStateInfo(%d)", m_GID);
		return RETURN_ERROR_ODBC;
	}

	SQLINTEGER cbState = SQL_NTS;
	Handler.BindCol(1, SQL_C_BINARY, m_StateData.m_Data, sizeof(m_StateData.m_Data), &cbState);
	switch (Handler.Fetch())
	{
	case SQL_NO_DATA:
		m_StateData.m_Length = 0;
		return RETURN_NO_DATA;
	case SQL_SUCCESS:
	case SQL_SUCCESS_WITH_INFO:
		m_StateData.m_Length = cbState;
		if (m_StateData.m_Length == -1)
			m_StateData.m_Length = 0;
		return RETURN_SUCCESS;
	default:
		return RETURN_ERROR;
	}
}

// OFFSET: 0x006D96FC
// FUNCTION: fn_18387
NAsyncDBWork::enumRETURN CLogonPermitADBWork::InsertStateData(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 0, &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{call InsertStateInfo(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString(LP_FILE, 3148, NULL);
		NCriticalErrorLog::GetObj()->WriteFmt(LP_FILE, 3149, "error call InsertStateInfo(%d)", m_GID);
		return RETURN_ERROR_ODBC;
	}
	return RETURN_SUCCESS;
}

// OFFSET: 0x006DAE80
// FUNCTION: fn_18399
NAsyncDBWork::enumRETURN CLogonPermitADBWork::LoadHomunData(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 0, &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{call usp_homun_get_info(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString(LP_FILE, 3286, NULL);
		NCriticalErrorLog::GetObj()->WriteFmt(LP_FILE, 3287, "error call usp_homun_get_info(%d)", m_GID);
		return RETURN_ERROR_ODBC;
	}
	int skipped = 0;
	int relation = 0;
	SQLINTEGER cbNts = SQL_NTS;
	HOMUN_DBINFO& d = m_HomunData.m_Data;
	Handler.BindCol(1, SQL_C_SLONG, &skipped, 0, &cbInt);
	Handler.BindCol(2, SQL_C_CHAR, d.name, 24, &cbNts);
	Handler.BindCol(3, SQL_C_SLONG, &d.modified, 0, &cbInt);
	Handler.BindCol(4, SQL_C_SSHORT, &d.clevel, 0, &cbInt);
	Handler.BindCol(5, SQL_C_SSHORT, &d.job, 0, &cbInt);
	Handler.BindCol(6, SQL_C_SLONG, &d.exp, 0, &cbInt);
	Handler.BindCol(7, SQL_C_SSHORT, &d.SKPoint, 0, &cbInt);
	Handler.BindCol(8, SQL_C_SLONG, &d.hp, 0, &cbInt);
	Handler.BindCol(9, SQL_C_SLONG, &d.maxhp, 0, &cbInt);
	Handler.BindCol(10, SQL_C_SSHORT, &d.sp, 0, &cbInt);
	Handler.BindCol(11, SQL_C_SSHORT, &d.maxsp, 0, &cbInt);
	Handler.BindCol(12, SQL_C_SSHORT, &d.accessory, 0, &cbInt);
	Handler.BindCol(13, SQL_C_UTINYINT, &d.Str, 0, &cbInt);
	Handler.BindCol(14, SQL_C_UTINYINT, &d.Agi, 0, &cbInt);
	Handler.BindCol(15, SQL_C_UTINYINT, &d.Vit, 0, &cbInt);
	Handler.BindCol(16, SQL_C_UTINYINT, &d.Int, 0, &cbInt);
	Handler.BindCol(17, SQL_C_UTINYINT, &d.Dex, 0, &cbInt);
	Handler.BindCol(18, SQL_C_UTINYINT, &d.Luk, 0, &cbInt);
	Handler.BindCol(19, SQL_C_SLONG, &d.bodystate, 0, &cbInt);
	Handler.BindCol(20, SQL_C_SLONG, &d.healthstate, 0, &cbInt);
	Handler.BindCol(21, SQL_C_SLONG, &d.effectstate, 0, &cbInt);
	Handler.BindCol(22, SQL_C_SSHORT, &d.property, 0, &cbInt);
	Handler.BindCol(23, SQL_C_SLONG, &d.fullness, 0, &cbInt);
	Handler.BindCol(24, SQL_C_SLONG, &relation, 0, &cbInt);
	switch (Handler.Fetch())
	{
	case SQL_NO_DATA:
		m_HomunData.m_bExist = false;
		return RETURN_SUCCESS;
	case SQL_SUCCESS:
	case SQL_SUCCESS_WITH_INFO:
		m_HomunData.m_bExist = true;
		if (d.Str > 200) d.Str = 200;
		if (d.Agi > 200) d.Agi = 200;
		if (d.Vit > 200) d.Vit = 200;
		if (d.Int > 200) d.Int = 200;
		if (d.Dex > 200) d.Dex = 200;
		if (d.Luk > 200) d.Luk = 200;
		d.relation = (float)((float)relation / AEGIS_F7(100.0));
		return RETURN_SUCCESS;
	default:
		return RETURN_ERROR;
	}
}

// OFFSET: 0x006DB1E3
// FUNCTION: fn_18400
NAsyncDBWork::enumRETURN CLogonPermitADBWork::LoadHomunData_Effect(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 0, &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{call usp_homun_load_effect(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString(LP_FILE, 3373, NULL);
		return RETURN_ERROR_ODBC;
	}

	Effect3rd::tagEffect3rdDBFmt Effect;
	SQLINTEGER cbCol = 0;
	Handler.BindCol(1, SQL_C_SLONG, &Effect.ID, 0, &cbCol);
	Handler.BindCol(2, SQL_C_SLONG, &Effect.TimeMS, 0, &cbCol);
	Handler.BindCol(3, SQL_C_SLONG, &Effect.Data1, 0, &cbCol);
	Handler.BindCol(4, SQL_C_SLONG, &Effect.Data2, 0, &cbCol);
	Handler.BindCol(5, SQL_C_SLONG, &Effect.Data3, 0, &cbCol);
	while (true)
	{
		ret = Handler.Fetch();
		if (ret == SQL_NO_DATA)
			break;
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
			return RETURN_ERROR;
		m_HomunData.m_EfstList.push_back(Effect);
	}
	return RETURN_SUCCESS;
}

// OFFSET: 0x006DB32A
// FUNCTION: fn_18401
NAsyncDBWork::enumRETURN CLogonPermitADBWork::LoadHomunData_Skill(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 0, &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{call usp_homun_load_skill(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString(LP_FILE, 3404, NULL);
		return RETURN_ERROR_ODBC;
	}

	int SKID = 0;
	HO_SKINFO Info;
	SQLINTEGER cbCol = 0;
	Handler.BindCol(1, SQL_C_SLONG, &SKID, 0, &cbCol);
	Handler.BindCol(2, SQL_C_SLONG, &Info.level, 0, &cbCol);
	Handler.BindCol(3, SQL_C_SLONG, &Info.BlockUseTM, 0, &cbCol);
	while (true)
	{
		memset(&Info, 0, sizeof(Info));
		ret = Handler.Fetch();
		if (ret == SQL_NO_DATA)
			break;
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
			return RETURN_ERROR;
		const unsigned short skillID = (unsigned short)SKID;
		m_HomunData.m_Skill[skillID] = Info;
	}
	if (m_HomunData.m_Skill.size() == 0)
		return RETURN_NO_DATA;
	return RETURN_SUCCESS;
}

// OFFSET: 0x006DB70E
// FUNCTION: fn_18404
NAsyncDBWork::enumRETURN CLogonPermitADBWork::LoadMercenaryData_Owner(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 4, &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{call usp_mercenary_owner_load(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString(LP_FILE, 3492, NULL);
		return RETURN_ERROR_ODBC;
	}

	Handler.BindCol(1, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&m_MercenaryData.m_Owner.m_Call), 4, &cbInt);
	SQLBindCol(Handler, 2, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&m_MercenaryData.m_Owner.m_arch.tatal_call_number), 4, &cbInt);
	SQLBindCol(Handler, 3, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&m_MercenaryData.m_Owner.m_arch.faith), 4, &cbInt);
	SQLBindCol(Handler, 4, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&m_MercenaryData.m_Owner.m_spear.tatal_call_number), 4, &cbInt);
	SQLBindCol(Handler, 5, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&m_MercenaryData.m_Owner.m_spear.faith), 4, &cbInt);
	SQLBindCol(Handler, 6, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&m_MercenaryData.m_Owner.m_sword.tatal_call_number), 4, &cbInt);
	SQLBindCol(Handler, 7, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&m_MercenaryData.m_Owner.m_sword.faith), 4, &cbInt);
	switch (Handler.Fetch())
	{
	case SQL_NO_DATA:
		return RETURN_ERROR;
	case SQL_SUCCESS:
	case SQL_SUCCESS_WITH_INFO:
		return RETURN_SUCCESS;
	default:
		Handler.OutputErrorString(LP_FILE, 3523, NULL);
		return RETURN_ERROR_ODBC;
	}
}

// OFFSET: 0x006DB583
// FUNCTION: fn_18403
NAsyncDBWork::enumRETURN CLogonPermitADBWork::LoadMercenaryData_Info(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 4, &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{call usp_mercenary_info_loadV2(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString(LP_FILE, 3547, NULL);
		return RETURN_ERROR_ODBC;
	}

	Handler.BindCol(1, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&m_MercenaryData.m_Info.RemainLifeSECOND), 4, &cbInt);
	Handler.BindCol(2, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&m_MercenaryData.m_Info.Job), 4, &cbInt);
	Handler.BindCol(3, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&m_MercenaryData.m_Info.BodyState), 4, &cbInt);
	Handler.BindCol(4, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&m_MercenaryData.m_Info.HealthState), 4, &cbInt);
	Handler.BindCol(5, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&m_MercenaryData.m_Info.EffectState), 4, &cbInt);
	Handler.BindCol(6, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&m_MercenaryData.m_Info.Property), 4, &cbInt);
	Handler.BindCol(7, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&m_MercenaryData.m_Info.approval_monster_kill_counter), 4, &cbInt);
	Handler.BindCol(8, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&m_MercenaryData.m_Info.hp), 4, &cbInt);
	Handler.BindCol(9, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&m_MercenaryData.m_Info.sp), 4, &cbInt);
	switch (Handler.Fetch())
	{
	case SQL_NO_DATA:
		return RETURN_ERROR;
	case SQL_SUCCESS:
	case SQL_SUCCESS_WITH_INFO:
		return RETURN_SUCCESS;
	default:
		return RETURN_ERROR;
	}
}

// OFFSET: 0x006DB877
// FUNCTION: fn_18405
NAsyncDBWork::enumRETURN CLogonPermitADBWork::LoadMercenaryData_State(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 4, &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{call usp_mercenary_state_load(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString(LP_FILE, 3600, NULL);
		return RETURN_ERROR_ODBC;
	}

	SQLINTEGER cbData = SQL_NTS;
	Handler.BindCol(1, SQL_C_BINARY, m_MercenaryData.m_StateData, 512, &cbData);
	
	if ((SQLUSMALLINT)Handler.Fetch() <= 1)
	{
		m_MercenaryData.m_StateLength = cbData;
		if (cbData == -1)
			m_MercenaryData.m_StateLength = 0;
		return RETURN_SUCCESS;
	}
	return RETURN_ERROR;
}

// OFFSET: 0x006DB4A3
// FUNCTION: fn_18402
NAsyncDBWork::enumRETURN CLogonPermitADBWork::LoadMercenaryData_Effect(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 4, &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{call usp_mercenary_effect_load(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString(LP_FILE, 3633, NULL);
		return RETURN_ERROR_ODBC;
	}

	SQLINTEGER cbData = SQL_NTS;
	Handler.BindCol(1, SQL_C_BINARY, m_MercenaryData.m_EffectData, 512, &cbData);
	
	if ((SQLUSMALLINT)Handler.Fetch() <= 1)
	{
		m_MercenaryData.m_EffectLength = cbData;
		if (cbData == -1)
			m_MercenaryData.m_EffectLength = 0;
		return RETURN_SUCCESS;
	}
	return RETURN_ERROR;
}

// OFFSET: 0x006DB957
// FUNCTION: fn_18406
NAsyncDBWork::enumRETURN CLogonPermitADBWork::LoadQuestEventInfo(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	m_questData.m_List.clear();
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 0, &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{call usp_selectQuest(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString(LP_FILE, 3796, NULL);
		return RETURN_ERROR_ODBC;
	}
	SQLINTEGER cb = SQL_NTS;
	SQLINTEGER cbTime = SQL_NTS;
	CQuestEventData::tQuest quest;
	TIMESTAMP_STRUCT PlayTime;
	Handler.BindCol(1, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&quest.m_qid), 0, &cb);
	Handler.BindCol(2, SQL_C_BIT, reinterpret_cast<SQLINTEGER*>(&quest.m_complete), 0, &cb);
	Handler.BindCol(3, SQL_C_BIT, reinterpret_cast<SQLINTEGER*>(&quest.m_active), 0, &cb);
	Handler.BindCol(4, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&quest.m_hunt_1_mob), 0, &cb);
	Handler.BindCol(5, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&quest.m_hunt_1_count), 0, &cb);
	Handler.BindCol(6, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&quest.m_hunt_2_mob), 0, &cb);
	Handler.BindCol(7, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&quest.m_hunt_2_count), 0, &cb);
	Handler.BindCol(8, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&quest.m_hunt_3_mob), 0, &cb);
	Handler.BindCol(9, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&quest.m_hunt_3_count), 0, &cb);
	Handler.BindCol(10, SQL_C_TYPE_TIMESTAMP, reinterpret_cast<SQLINTEGER*>(&PlayTime), 8, &cbTime);
	while (true)
	{
		ret = Handler.Fetch();
		if (ret == SQL_NO_DATA)
			break;
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
			return RETURN_ERROR;
		CDateTime Time(PlayTime.year, PlayTime.month, PlayTime.day, PlayTime.hour, PlayTime.minute, PlayTime.second, 0);
		quest.m_playTime = Time;
		m_questData.m_List.push_back(quest);
	}
	return RETURN_SUCCESS;
}

// OFFSET: 0x006D99B7
// FUNCTION: fn_18389
NAsyncDBWork::enumRETURN CLogonPermitADBWork::LoadBattleFieldInfo(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 4, &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{call GetBattleFieldInfo(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString(LP_FILE, 4031, NULL);
		return RETURN_ERROR_ODBC;
	}
	char campID[2] = { 0 };
	short x = 0;
	short y = 0;
	SQLINTEGER cb = SQL_NTS;
	Handler.BindCol(1, SQL_C_CHAR, reinterpret_cast<SQLINTEGER*>(campID), 2, &cb);
	Handler.BindCol(2, SQL_C_SSHORT, reinterpret_cast<SQLINTEGER*>(&x), 0, &cbInt);
	Handler.BindCol(3, SQL_C_SSHORT, reinterpret_cast<SQLINTEGER*>(&y), 0, &cbInt);
	switch (Handler.Fetch())
	{
	case SQL_SUCCESS:
	case SQL_SUCCESS_WITH_INFO:
		m_battleFieldData.m_campID = campID[0];
		m_battleFieldData.m_x = x;
		m_battleFieldData.m_y = y;
		return RETURN_SUCCESS;
	default:
		return RETURN_ERROR;
	case SQL_NO_DATA:
		return RETURN_SUCCESS;
	}
}

namespace
{
// OFFSET: 0x006DA86F
// FUNCTION: fn_18395
NAsyncDBWork::enumRETURN LoadElementalData(NODBCCtrl& in_ODBCCtrl, unsigned long in_GID, CLogonPermitADBWork::CElementalData& out_data)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cb = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_GID, 4, &cb);
	SQLRETURN ret = Handler.ExecDirect("{call usp_elemental_load(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString(LP_FILE, 304, NULL);
		return NAsyncDBWork::RETURN_ERROR_ODBC;
	}
	Handler.BindCol(1, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&out_data.m_Kind), 4, &cb);
	Handler.BindCol(2, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&out_data.m_Scale), 4, &cb);
	Handler.BindCol(3, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&out_data.m_SummaryData.m_hp), 4, &cb);
	Handler.BindCol(4, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&out_data.m_SummaryData.m_maxhp), 4, &cb);
	Handler.BindCol(5, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&out_data.m_SummaryData.m_sp), 4, &cb);
	Handler.BindCol(6, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&out_data.m_SummaryData.m_maxsp), 4, &cb);
	Handler.BindCol(7, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&out_data.m_SummaryData.m_atk), 4, &cb);
	Handler.BindCol(8, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&out_data.m_SummaryData.m_matk), 4, &cb);
	Handler.BindCol(9, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&out_data.m_SummaryData.m_attackMT), 4, &cb);
	Handler.BindCol(10, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&out_data.m_SummaryData.m_def), 4, &cb);
	Handler.BindCol(11, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&out_data.m_SummaryData.m_mdef), 4, &cb);
	Handler.BindCol(12, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&out_data.m_SummaryData.m_flee), 4, &cb);
	Handler.BindCol(13, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&out_data.m_SummaryData.m_hit), 4, &cb);
	switch (Handler.Fetch())
	{
	case SQL_SUCCESS:
	case SQL_SUCCESS_WITH_INFO:
	case SQL_NO_DATA:
		return NAsyncDBWork::RETURN_SUCCESS;
	default:
		Handler.OutputErrorString(LP_FILE, 327, NULL);
		return NAsyncDBWork::RETURN_ERROR_ODBC;
	}
}

}

// OFFSET: 0x006DAA38
// FUNCTION: fn_18396
NAsyncDBWork::enumRETURN LoadElementalData_Effect(NODBCCtrl& in_ODBCCtrl, unsigned long in_GID, CLogonPermitADBWork::CElementalData& out_data)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cb = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_GID, 0, &cb);
	SQLRETURN ret = Handler.ExecDirect("{call usp_elemental_load_effect(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString(LP_FILE, 345, NULL);
		return NAsyncDBWork::RETURN_ERROR_ODBC;
	}
	SQLINTEGER cbCol = 0;
	Effect3rd::tagEffect3rdDBFmt data;
	Handler.BindCol(1, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&data.ID), 0, &cbCol);
	Handler.BindCol(2, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&data.TimeMS), 0, &cbCol);
	Handler.BindCol(3, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&data.Data1), 0, &cbCol);
	Handler.BindCol(4, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&data.Data2), 0, &cbCol);
	Handler.BindCol(5, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&data.Data3), 0, &cbCol);
	while (true)
	{
		ret = Handler.Fetch();
		if (ret == SQL_NO_DATA)
			break;
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
			return NAsyncDBWork::RETURN_ERROR;
		out_data.m_EfstList.push_back(data);
	}
	return NAsyncDBWork::RETURN_SUCCESS;
}

namespace
{
// OFFSET: 0x006D93B6
// FUNCTION: fn_18381
NAsyncDBWork::enumRETURN GetcharName(NODBCCtrl& in_ODBCCtrl, unsigned long in_GID, char* out_name)
{
	NODBCHandler Handler(in_ODBCCtrl);
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_GID, 0, NULL);
	SQLRETURN ret = Handler.ExecDirect("{call GetCharName(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString(LP_FILE, 4074, NULL);
		return NAsyncDBWork::RETURN_ERROR_ODBC;
	}
	SQLINTEGER cb = SQL_NTS;
	Handler.BindCol(1, SQL_C_CHAR, reinterpret_cast<SQLINTEGER*>(out_name), 24, &cb);
	switch (Handler.Fetch())
	{
	case SQL_NO_DATA:
		return NAsyncDBWork::RETURN_NO_DATA;
	case SQL_SUCCESS:
	case SQL_SUCCESS_WITH_INFO:
		break;
	default:
		Handler.OutputErrorString(LP_FILE, 4086, NULL);
		return NAsyncDBWork::RETURN_ERROR;
	}
	out_name[23] = '\0';
	return NAsyncDBWork::RETURN_SUCCESS;
}
}

// OFFSET: 0x006DA6D7
// FUNCTION: fn_18394
NAsyncDBWork::enumRETURN CLogonPermitADBWork::LoadCoupleInfo(NODBCCtrl& in_ODBCCtrl)
{
	{
		NODBCHandler Handler(in_ODBCCtrl);
		Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 0, NULL);
		SQLRETURN ret = Handler.ExecDirect("{call Usp_GetCouple(?)}");
		if (ret == SQL_NO_DATA)
			return RETURN_SUCCESS;
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			Handler.OutputErrorString(LP_FILE, 4105, NULL);
			return RETURN_ERROR_ODBC;
		}
		SQLINTEGER cb = 0;
		FILETIME WeddingTime = { 0 };
		Handler.BindCol(1, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&m_CoupleInfo.MaleGID), 0, &cb);
		Handler.BindCol(2, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&m_CoupleInfo.FemaleGID), 0, &cb);
		Handler.BindCol(3, SQL_C_BINARY, reinterpret_cast<SQLINTEGER*>(&WeddingTime), 8, &cb);
		switch (Handler.Fetch())
		{
		case SQL_NO_DATA:
			return RETURN_NO_DATA;
		case SQL_SUCCESS:
		case SQL_SUCCESS_WITH_INFO:
			break;
		default:
			Handler.OutputErrorString(LP_FILE, 4121, NULL);
			return RETURN_ERROR;
		}
		FileTimeToSystemTime(&WeddingTime, &m_CoupleInfo.WeddingTime);
	}
	if (m_CoupleInfo.MaleGID != 0 && GetcharName(in_ODBCCtrl, m_CoupleInfo.MaleGID, m_CoupleInfo.MaleName) == RETURN_ERROR_ODBC)
		return RETURN_ERROR_ODBC;
	if (m_CoupleInfo.FemaleGID != 0 && GetcharName(in_ODBCCtrl, m_CoupleInfo.FemaleGID, m_CoupleInfo.FemaleName) == RETURN_ERROR_ODBC)
		return RETURN_ERROR_ODBC;
	return RETURN_SUCCESS;
}

// OFFSET: 0x006DAB81
// FUNCTION: fn_18397
NAsyncDBWork::enumRETURN CLogonPermitADBWork::LoadFamilyInfo(NODBCCtrl& in_ODBCCtrl)
{
	{
	NODBCHandler Handler(in_ODBCCtrl);
	FILETIME FamilyTime = { 0 };
	SQLINTEGER cb = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 0, NULL);
	SQLRETURN ret = Handler.ExecDirect("{call Usp_GetFamilyInfo(?)}");
	Handler.BindCol(1, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&m_FamilyInfo.index), 0, &cb);
	Handler.BindCol(2, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&m_FamilyInfo.father_GID), 0, &cb);
	Handler.BindCol(3, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&m_FamilyInfo.mother_GID), 0, &cb);
	Handler.BindCol(4, SQL_C_SLONG, reinterpret_cast<SQLINTEGER*>(&m_FamilyInfo.baby_GID), 0, &cb);
	Handler.BindCol(5, SQL_C_BINARY, reinterpret_cast<SQLINTEGER*>(&FamilyTime), 8, &cb);
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString(LP_FILE, 4163, NULL);
		return RETURN_ERROR_ODBC;
	}
	switch (Handler.Fetch())
	{
	case SQL_NO_DATA:
		return RETURN_NO_DATA;
	case SQL_SUCCESS:
	case SQL_SUCCESS_WITH_INFO:
		break;
	default:
		Handler.OutputErrorString(LP_FILE, 4172, NULL);
		return RETURN_ERROR;
	}
	FileTimeToSystemTime(&FamilyTime, &m_FamilyInfo.Time);
	}
	if (m_FamilyInfo.father_GID != 0 && GetcharName(in_ODBCCtrl, m_FamilyInfo.father_GID, m_FamilyInfo.FatherName) == RETURN_ERROR_ODBC)
		return RETURN_ERROR_ODBC;
	if (m_FamilyInfo.mother_GID != 0 && GetcharName(in_ODBCCtrl, m_FamilyInfo.mother_GID, m_FamilyInfo.motherName) == RETURN_ERROR_ODBC)
		return RETURN_ERROR_ODBC;
	if (m_FamilyInfo.baby_GID != 0 && GetcharName(in_ODBCCtrl, m_FamilyInfo.baby_GID, m_FamilyInfo.babyName) == RETURN_ERROR_ODBC)
		return RETURN_ERROR_ODBC;
	return RETURN_SUCCESS;
}

namespace
{
NAsyncDBWork::enumRETURN LoadShortCutKey(NODBCCtrl& in_ODBCCtrl, const unsigned long in_GID, unsigned char* const out_pData)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_GID, 4, &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{call GetShortCutKey(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString(LP_FILE, 407, NULL);
		return NAsyncDBWork::RETURN_ERROR_ODBC;
	}
	SQLINTEGER cbKey = SQL_NTS;
	SecureZeroMemory(out_pData, 0x10a);
	Handler.BindCol(1, SQL_C_BINARY, out_pData, 0x10a, &cbKey);
	switch (Handler.Fetch())
	{
	case SQL_SUCCESS:
	case SQL_SUCCESS_WITH_INFO:
	case SQL_NO_DATA:
		return NAsyncDBWork::RETURN_SUCCESS;
	}
	Handler.OutputErrorString(LP_FILE, 424, NULL);
	return NAsyncDBWork::RETURN_ERROR_ODBC;
}
}  // namespace

// OFFSET: 0x006D918C
// FUNCTION: fn_18376
std::pair<bool, bool> LoadElementalData_All(NODBCCtrl& in_ODBCCtrl, const unsigned long in_GID,
	CLogonPermitADBWork::CElementalData& out_data)
{
	switch (LoadElementalData(in_ODBCCtrl, in_GID, out_data))
	{
	case NAsyncDBWork::RETURN_SUCCESS:
		break;
	case NAsyncDBWork::RETURN_ERROR_ODBC:
		return std::make_pair(false, true);
	default:
		return std::make_pair(false, false);
	}
	switch (LoadElementalData_Effect(in_ODBCCtrl, in_GID, out_data))
	{
	case NAsyncDBWork::RETURN_SUCCESS:
		break;
	case NAsyncDBWork::RETURN_ERROR_ODBC:
		return std::make_pair(false, true);
	default:
		return std::make_pair(false, false);
	}
	return std::make_pair(true, false);
}

// OFFSET: 0x006D8CF6
// FUNCTION: fn_18375
bool CLogonPermitADBWork::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	m_Result = RESULT_SUCCESS;

	switch (LoadCharacterInfo(in_ODBCCtrl))
	{
	case RETURN_SUCCESS:
		break;
	case RETURN_ERROR_ODBC:
		m_Result = RESULT_ERROR_LOAD_CHARACTERINFO;
		return false;
	default:
		m_Result = RESULT_ERROR_LOAD_CHARACTERINFO;
		return true;
	}

	switch (LoadCharacterInfoEx2(in_ODBCCtrl))
	{
	case RETURN_SUCCESS:
		break;
	case RETURN_ERROR_ODBC:
		m_Result = RESULT_ERROR_LOAD_CHARACTERINFO;
		return false;
	default:
		m_Result = RESULT_ERROR_LOAD_CHARACTERINFO;
		return true;
	}

	switch (LoadPartyID(in_ODBCCtrl))
	{
	case RETURN_SUCCESS:
		break;
	case RETURN_ERROR_ODBC:
		m_Result = RESULT_ERROR_LOAD_CHARACTERINFO;
		return false;
	default:
		m_Result = RESULT_ERROR_LOAD_CHARACTERINFO;
		return true;
	}

	switch (LoadBodyItemInfo(in_ODBCCtrl))
	{
	case RETURN_SUCCESS:
		break;
	case RETURN_NO_DATA:
		switch (InsertBodyItem(in_ODBCCtrl))
		{
		case RETURN_SUCCESS:
			break;
		case RETURN_ERROR_ODBC:
			m_Result = RESULT_ERROR_LOAD_BODYITEM_INSERT;
			return false;
		default:
			m_Result = RESULT_ERROR_LOAD_BODYITEM_INSERT;
			return true;
		}
		break;
	case RETURN_ERROR_ODBC:
		m_Result = RESULT_ERROR_LOAD_BODYITEM;
		return false;
	default:
		m_Result = RESULT_ERROR_LOAD_BODYITEM;
		return true;
	}

	switch (Skill3rd_LoadCoolTime(in_ODBCCtrl))
	{
	case RETURN_ERROR_ODBC:
		m_Result = RESULT_ERROR_LOAD_SKILL;
		return false;
	}

	switch (Skill3rd_Load(in_ODBCCtrl))
	{
	case RETURN_SUCCESS:
		break;
	case RETURN_ERROR_ODBC:
		m_Result = RESULT_ERROR_LOAD_SKILL;
		return false;
	case RETURN_NO_DATA:
		switch (Skill3rd_Load_LowerVer(in_ODBCCtrl))
		{
		case RETURN_NO_DATA:
			{
				CSkill3rdData::tagSkill Skill;
				Skill.ID = GetPureJob(m_CharacterInfo.m_data.job) == JT_DO_SUMMONER ? 0x139a : 1;
				Skill.Level = 0;
				m_Skill3rdData.m_List.push_back(Skill);
				if (m_Skill3rdData.m_List.empty())
				{
					m_Result = RESULT_ERROR_LOAD_SKILL_INSERT;
					return true;
				}
				switch (Skill3rd_Update(in_ODBCCtrl, m_GID, Skill.ID, Skill.Level, 1, 0))
				{
				case RETURN_SUCCESS:
					break;
				case RETURN_ERROR_ODBC:
					m_Result = RESULT_ERROR_LOAD_SKILL;
					return false;
				default:
					m_Result = RESULT_ERROR_LOAD_SKILL_INSERT;
					return true;
				}
				break;
			}
		case RETURN_SUCCESS:
			switch (Skill3rd_InsertAll(in_ODBCCtrl))
			{
			case RETURN_SUCCESS:
				break;
			case RETURN_ERROR_ODBC:
				m_Result = RESULT_ERROR_LOAD_SKILL;
				return false;
			default:
				m_Result = RESULT_ERROR_LOAD_SKILL_INSERT;
				return true;
			}
			Skill3rd_Delete_LowerVer(in_ODBCCtrl);
			m_Effect3rd.m_bConvertLowerVer = true;
			break;
		case RETURN_ERROR_ODBC:
			m_Result = RESULT_ERROR_LOAD_SKILL_INSERT;
			return false;
		case RETURN_ERROR:
		default:
			m_Result = RESULT_ERROR_LOAD_SKILL_INSERT;
			return true;
		}
		break;
	case RETURN_ERROR:
	default:
		m_Result = RESULT_ERROR_LOAD_SKILL;
		return true;
	}

	if (m_Effect3rd.m_bConvertLowerVer)
	{
		switch (Effect3rd_Load_LowerVer(in_ODBCCtrl))
		{
		case RETURN_SUCCESS:
		case RETURN_NO_DATA:
			break;
		case RETURN_ERROR_ODBC:
			m_Result = RESULT_ERROR_LOAD_EFFECITVE;
			return false;
		case RETURN_ERROR:
		default:
			m_Result = RESULT_ERROR_LOAD_EFFECITVE;
			return true;
		}
		if (!m_Effect3rd.m_List.empty())
			SaveEffect3rd(in_ODBCCtrl, m_GID, m_Effect3rd.m_List);
		Effect3rd_Delete_LowerVer(in_ODBCCtrl);
	}
	else
	{
		switch (Effect3rd_Load(in_ODBCCtrl))
		{
		case RETURN_SUCCESS:
		case RETURN_NO_DATA:
			break;
		case RETURN_ERROR_ODBC:
			m_Result = RESULT_ERROR_LOAD_EFFECITVE;
			return false;
		case RETURN_ERROR:
		default:
			m_Result = RESULT_ERROR_LOAD_EFFECITVE;
			return true;
		}
	}

	switch (LoadStateData(in_ODBCCtrl))
	{
	case RETURN_SUCCESS:
		break;
	case RETURN_ERROR_ODBC:
		m_Result = RESULT_ERROR_LOAD_STATE;
		return false;
	case RETURN_NO_DATA:
		switch (InsertStateData(in_ODBCCtrl))
		{
		case RETURN_SUCCESS:
			break;
		case RETURN_ERROR_ODBC:
			m_Result = RESULT_ERROR_LOAD_STATE_INSERT;
			return false;
		default:
			m_Result = RESULT_ERROR_LOAD_STATE_INSERT;
			return true;
		}
		break;
	case RETURN_ERROR:
	default:
		m_Result = RESULT_ERROR_LOAD_STATE;
		return true;
	}

	switch (LoadMercenaryData_Owner(in_ODBCCtrl))
	{
	case RETURN_SUCCESS:
		break;
	case RETURN_ERROR_ODBC:
		m_Result = RESULT_ERROR_LOAD_MERCENARY_OWNER;
		return false;
	default:
		m_Result = RESULT_ERROR_LOAD_MERCENARY_OWNER;
		return true;
	}

	if (m_MercenaryData.m_Owner.m_Call != 0)
	{
		switch (LoadMercenaryData_Info(in_ODBCCtrl))
		{
		case RETURN_SUCCESS:
			break;
		case RETURN_ERROR_ODBC:
			m_Result = RESULT_ERROR_LOAD_MERCENARY_INFO;
			return false;
		default:
			m_Result = RESULT_ERROR_LOAD_MERCENARY_INFO;
			return true;
		}
		switch (LoadMercenaryData_Effect(in_ODBCCtrl))
		{
		case RETURN_SUCCESS:
			break;
		case RETURN_ERROR_ODBC:
			m_Result = RESULT_ERROR_LOAD_MERCENARY_EFFECT;
			return false;
		default:
			m_Result = RESULT_ERROR_LOAD_MERCENARY_EFFECT;
			return true;
		}
		switch (LoadMercenaryData_State(in_ODBCCtrl))
		{
		case RETURN_SUCCESS:
			break;
		case RETURN_ERROR_ODBC:
			m_Result = RESULT_ERROR_LOAD_MERCENARY_STATE;
			return false;
		default:
			m_Result = RESULT_ERROR_LOAD_MERCENARY_STATE;
			return true;
		}
	}

	const std::pair<bool, bool> Homun = ExecQuery_Homun(in_ODBCCtrl);
	if (!Homun.first)
		return Homun.second;

	switch (LoadQuestEventInfo(in_ODBCCtrl))
	{
	case RETURN_ERROR_ODBC:
		m_Result = RESULT_ERROR_LOAD_QUESTEVENT;
		return false;
	case RETURN_ERROR:
		m_Result = RESULT_ERROR_LOAD_QUESTEVENT;
		break;
	}

	switch (LoadQuestEventInfoEx(in_ODBCCtrl))
	{
	case RETURN_ERROR_ODBC:
		m_Result = RESULT_ERROR_LOAD_QUESTEVENT_EX;
		return false;
	case RETURN_ERROR:
		m_Result = RESULT_ERROR_LOAD_QUESTEVENT_EX;
		break;
	}

	switch (LoadCoupleInfo(in_ODBCCtrl))
	{
	case RETURN_ERROR_ODBC:
		m_Result = RESULT_ERROR_UNKNOWN;
		return false;
	}

	switch (LoadFamilyInfo(in_ODBCCtrl))
	{
	case RETURN_ERROR_ODBC:
		m_Result = RESULT_ERROR_UNKNOWN;
		return false;
	}

	switch (LoadBattleFieldInfo(in_ODBCCtrl))
	{
	case RETURN_SUCCESS:
		break;
	case RETURN_ERROR_ODBC:
		m_Result = RESULT_ERROR_LOAD_BATTLEFIELD;
		return false;
	default:
		m_Result = RESULT_ERROR_LOAD_BATTLEFIELD;
		return true;
	}

	const std::pair<bool, bool> Elemental = LoadElementalData_All(in_ODBCCtrl, m_GID, m_Elemental);
	if (!Elemental.first)
	{
		m_Result = RESULT_ERROR_LOAD_ELEMENTAL;
		return !Elemental.second;
	}

	switch (LoadShortCutKey(in_ODBCCtrl, m_GID, m_UserConfigData.m_ShortCutKeyRotate, (unsigned char*)m_UserConfigData.m_ShortCutKeyData))
	{
	case RETURN_SUCCESS:
		break;
	case RETURN_ERROR_ODBC:
		m_Result = RESULT_ERROR_LOAD_USERCONFIGDATA;
		return false;
	default:
		m_Result = RESULT_ERROR_LOAD_USERCONFIGDATA;
		return true;
	}

	switch (DeleteExpiredRodex(in_ODBCCtrl))
	{
	case RETURN_SUCCESS:
		break;
	case RETURN_ERROR_ODBC:
		m_Result = RESULT_ERROR_DELETE_EXPIRED_RODEX;
		return false;
	default:
		m_Result = RESULT_ERROR_DELETE_EXPIRED_RODEX;
		return true;
	}

	switch (LoadAchievement(in_ODBCCtrl))
	{
	case RETURN_SUCCESS:
		break;
	case RETURN_ERROR_ODBC:
		m_Result = RESULT_ERROR_LOAD_FRIENDS;
		return false;
	default:
		m_Result = RESULT_ERROR_LOAD_FRIENDS;
		return true;
	}

	switch (LoadFriendCount(in_ODBCCtrl))
	{
	case RETURN_SUCCESS:
		break;
	case RETURN_ERROR_ODBC:
		m_Result = RESULT_ERROR_LOAD_FRIENDS;
		return false;
	default:
		m_Result = RESULT_ERROR_LOAD_FRIENDS;
		return true;
	}

	switch (LoadSwapEquipItem(in_ODBCCtrl))
	{
	case RETURN_SUCCESS:
		break;
	case RETURN_ERROR_ODBC:
		m_Result = RESULT_ERROR_LOAD_SWAPEQUIPITEM;
		return false;
	default:
		m_Result = RESULT_ERROR_LOAD_SWAPEQUIPITEM;
		return true;
	}

	LoadAttendance();
	return true;
}

