// CSaveAllADBWork: saves a character whole, a query for each part (AsyncDBWork/SaveAllADBWork.cpp, base build PDB;
// line numbers from the base build's log calls). Its constructor, destructor, Init and the parts' helpers are here;
// ExecQuery stops at the first part that fails and says which in m_Result.
#include "NAsyncDBWork.h"  // first: its stdafx.h includes winsock2.h before windows.h
#include "SaveAllADBWork.h"
#include "AegisChanges.h"
#include "NCriticalErrorLog.h"
#include <stdio.h>
#include <string.h>
#define SAVEALL_FILE "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\savealladbwork.cpp"
#define SAVEALL_LOG NCriticalErrorLog::GetObj()->WriteFmt

namespace std {
// OFFSET: 0x006DDA6B
// FUNCTION: fn_18456
template<>
vector<NAsyncDBWork::tagSwapEquipItem>::vector(const vector& _Right)
	: _Mybase(_Alty_traits::select_on_container_copy_construction(_Right._Getal()))
{
	if (_Buy(_Right.size()))
	{
		_TRY_BEGIN
		this->_Mylast() = _Ucopy(_Right._Myfirst(), _Right._Mylast(), this->_Myfirst());
		_CATCH_ALL
		_Tidy();
		_RERAISE;
		_CATCH_END
	}
}
}

// OFFSET: 0x006DDE50
// FUNCTION: fn_18464
inline CSaveAllADBWork::CUserConfigData::~CUserConfigData()
{
}

namespace Skill3rd
{
	int GetAttr(int in_SKID);  // PCSkill.cpp
}

namespace
{
// OFFSET: 0x006DEFE2
// FUNCTION: fn_18481
NAsyncDBWork::enumRETURN SaveShortCutKey(NODBCCtrl& in_ODBCCtrl, const unsigned long in_GID, int in_Rotate,
	unsigned char* const in_pData)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbBin = 0x10a;
	int One = 1;  // 0x6defe2 always sends 1 here
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_GID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &One, 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_Rotate, 0, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_BINARY, SQL_VARBINARY, 0x10a, 0, in_pData, 0, &cbBin);
	SQLRETURN ret = Handler.ExecDirect("{call usp_shortcutkey_update( ?, ?, ?, ? )}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString(SAVEALL_FILE, 370, NULL);
		return NAsyncDBWork::RETURN_ERROR_ODBC;
	}
	return NAsyncDBWork::RETURN_SUCCESS;
}

	// OFFSET: 0x006DEDC1
	// FUNCTION: fn_18479
	NAsyncDBWork::enumRETURN UpdateElemental(NODBCCtrl& in_ODBCCtrl, const unsigned long in_GID,
		const ElementalStuff::ESummaryData& in_SummaryData)
	{
		NODBCHandler Handler(in_ODBCCtrl);
		SQLINTEGER cbInt = 0;

		Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_GID, 4, &cbInt);
		Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_SummaryData.m_hp, 4,
			&cbInt);
		Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_SummaryData.m_sp, 4,
			&cbInt);

		SQLRETURN ret = Handler.ExecDirect("{call usp_elemental_update(?,?,?)}");
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			Handler.OutputErrorString(SAVEALL_FILE, 145, NULL);
			return NAsyncDBWork::RETURN_ERROR_ODBC;
		}
		return NAsyncDBWork::RETURN_SUCCESS;
	}

	// OFFSET: 0x006DEE8F
	// FUNCTION: fn_18480
	NAsyncDBWork::enumRETURN UpdateElementalEffect(NODBCCtrl& in_ODBCCtrl, const unsigned long in_GID,
		const std::vector<Effect3rd::tagEffect3rdDBFmt>& in_List)
	{
		if (in_List.empty())
			return NAsyncDBWork::RETURN_SUCCESS;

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
			SQLRETURN ret = Handler.ExecDirect("{call usp_elemental_update_effect(?, ?, ?, ?, ?, ?)}");
			if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
			{
				Handler.OutputErrorString(SAVEALL_FILE, 175, NULL);
				return NAsyncDBWork::RETURN_ERROR_ODBC;
			}
		}
		return NAsyncDBWork::RETURN_SUCCESS;
	}

	// OFFSET: 0x006DE2B2
	// FUNCTION: fn_18468
	std::pair<bool, bool> ExecQuery_Elemental(NODBCCtrl& in_ODBCCtrl, const unsigned long in_GID,
		CSaveAllADBWorkStuff::CElementalData& in_Data)
	{
		if (!in_Data.m_bExist)
			return std::make_pair(true, false);
		switch (UpdateElemental(in_ODBCCtrl, in_GID, in_Data.m_SummaryData))
		{
		case NAsyncDBWork::RETURN_SUCCESS:
			break;
		case NAsyncDBWork::RETURN_ERROR_ODBC:
			return std::make_pair(false, true);
		default:
			return std::make_pair(false, false);
		}
		switch (UpdateElementalEffect(in_ODBCCtrl, in_GID, in_Data.m_EfstList))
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

	// OFFSET: 0x006DF0D6
	// FUNCTION: fn_18482
	NAsyncDBWork::enumRETURN UpdateWarpInfoData(NODBCCtrl& in_ODBCCtrl, const unsigned long in_GID,
		const std::vector<WARP_POSITION>& in_WarpList)
	{
		if (in_WarpList.size() > 3)
		{
			NCriticalErrorLog::GetObj()->WriteFmt(SAVEALL_FILE, 499,
				"UpdateWarpInfoData() in_WarpList.size() = %d", in_WarpList.size());
			return NAsyncDBWork::RETURN_SUCCESS;
		}

		SQLINTEGER cbInt = 0;
		SQLINTEGER cbMap = SQL_NTS;
		NODBCHandler Handler(in_ODBCCtrl);
		int idx = 1;

		Handler.BindParameter(idx, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&in_GID, 0, &cbInt);
		++idx;
		for (std::vector<WARP_POSITION>::const_iterator iter = in_WarpList.begin(); iter != in_WarpList.end(); ++iter)
		{
			Handler.BindParameter(idx, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 16, 0, (SQLPOINTER)iter->mapName, 0,
				&cbMap);
			++idx;
			Handler.BindParameter(idx, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, (SQLPOINTER)&iter->xPos, 0,
				&cbInt);
			++idx;
			Handler.BindParameter(idx, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, (SQLPOINTER)&iter->yPos, 0,
				&cbInt);
			++idx;
		}

		int ret = Handler.ExecDirect("{call UpdateWarpInfo(?, ?, ?, ?,\t?, ?, ?, ?, ?, ?)}");
		if (ret < SQL_SUCCESS || (ret > SQL_SUCCESS_WITH_INFO && ret != SQL_NO_DATA))
		{
			char buffer[256] = { 0 };
			sprintf_s(buffer, sizeof(buffer), "ParameterIdx(%d)", idx);
			Handler.OutputErrorString(SAVEALL_FILE, 531, buffer);
			return NAsyncDBWork::RETURN_ERROR_ODBC;
		}
		return NAsyncDBWork::RETURN_SUCCESS;
	}
}

// OFFSET: 0x006DDB00
// FUNCTION: fn_18458
CSaveAllADBWork::CSaveAllADBWork()
	: NAsyncDBWork(TYPE_SAVE_ALL), m_AID(0), m_GID(0), m_Result(RESULT_ERROR_UNKNOWN), m_AfterAction(AFTER_ACTION_NONE)
{
}

// OFFSET: 0x006DDD50
// FUNCTION: fn_18463
CSaveAllADBWork::~CSaveAllADBWork()
{
}

// OFFSET: 0x006DE30F
// FUNCTION: fn_18469
void CSaveAllADBWork::Init(const enumAfterAction in_AfterAction, const unsigned long in_AID,
	const unsigned long in_GID)
{
	this->NAsyncDBWork::Init(in_AID);
	m_AfterAction = in_AfterAction;
	m_AID = in_AID;
	m_GID = in_GID;
	m_Result = RESULT_ERROR_UNKNOWN;

	m_CharacterData.Init();
	m_MapMoveOtherSvr.Init();
	m_BodyItemData.Init();
	m_StoreItemData.Init();
	m_Effect3rd.m_List.clear();
	m_CartItemData.Init();
	m_StateData.Init();
	m_MercenaryData.m_Owner.m_bActive = false;
	m_MercenaryData.m_Character.m_bActive = false;
	m_MercenaryData.m_Character.m_EffectLength = 0;
	m_MercenaryData.m_Character.m_StateLength = 0;
	m_QuestEventData.m_bActive = false;
	m_QuestEventData.m_QuestEventLength = 0;
	m_QuestEventData.m_HuntMissionLength = 0;
	m_QuestEventData.m_TimeMissionLength = 0;
	m_QuestEventData.m_CompleteQuestLength = 0;
	m_Skill.m_List.clear();
	m_Skill.m_CoolTime.clear();
	m_ElementalData.Init();
	HomunDataStuff::CHomunData* const homunData = &m_HomunData;
	homunData->Init();
	m_ShortCutKeyData.m_bActive = false;
	m_WaprpInfoData.Init();
	m_SwapEquipItemData.m_List.clear();
	m_SwapEquipItemData.m_bActive = false;
}

// OFFSET: 0x006DE42D
// FUNCTION: fn_18470
void CSaveAllADBWork::CWarpInfoData::Init()
{
	m_WarpInfo.clear();
}

// OFFSET: 0x006DECE6
// FUNCTION: fn_18478
void CSaveAllADBWork::CWarpInfoData::SetWarpInfo(const std::deque<WARP_POSITION>& in_WarpInfo)
{
	m_WarpInfo.assign(in_WarpInfo.begin(), in_WarpInfo.end());
	int count = (int)m_WarpInfo.size();
	if (count < 3)
	{
		for (int i = count; i < 3; ++i)
		{
			static WARP_POSITION Zero_Info;
			m_WarpInfo.push_back(Zero_Info);
		}
	}
}

// OFFSET: 0x006DDEA2
// FUNCTION: fn_18467
bool CSaveAllADBWork::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	m_Result = RESULT_SUCCESS;

	if (m_CharacterData.m_bActive == true)
	{
		switch (this->SaveCharacterInfo(in_ODBCCtrl, m_GID, m_CharacterData.m_characterName, m_CharacterData.m_data))
		{
		case RETURN_SUCCESS:
			break;
		case RETURN_ERROR_ODBC:
			m_Result = RESULT_ERROR_CHARACTERINFO;
			return false;
		default:
			m_Result = RESULT_ERROR_CHARACTERINFO;
			return true;
		}

		switch (this->SaveCharacterInfoEx2(in_ODBCCtrl, m_GID, m_CharacterData.m_InfoEx2))
		{
		case RETURN_SUCCESS:
			break;
		case RETURN_ERROR_ODBC:
			m_Result = RESULT_ERROR_CHARACTERINFO;
			return false;
		default:
			m_Result = RESULT_ERROR_CHARACTERINFO;
			return true;
		}
	}

	if (m_BodyItemData.m_bActive == true)
	{
		switch (this->SaveBodyItem(in_ODBCCtrl, m_GID, m_BodyItemData.m_ItemDBFmtBuffer.GetDataPtr(),
			m_BodyItemData.m_ItemDBFmtBuffer.GetSize()))
		{
		case RETURN_SUCCESS:
			break;
		case RETURN_ERROR_ODBC:
			m_Result = RESULT_ERROR_BODYITEM;
			return false;
		default:
			m_Result = RESULT_ERROR_BODYITEM;
			return true;
		}
	}

	if (!m_Effect3rd.m_List.empty())
	{
		switch (this->SaveEffect3rd(in_ODBCCtrl, m_GID, m_Effect3rd.m_List))
		{
		case RETURN_SUCCESS:
			break;
		case RETURN_ERROR_ODBC:
			m_Result = RESULT_ERROR_EFFECT3RD;
			return false;
		default:
			m_Result = RESULT_ERROR_EFFECT3RD;
			return true;
		}
	}

	if (m_StateData.m_bActive == true)
	{
		switch (this->SaveStateData(in_ODBCCtrl))
		{
		case RETURN_SUCCESS:
			break;
		case RETURN_ERROR_ODBC:
			m_Result = RESULT_ERROR_STATE;
			return false;
		default:
			m_Result = RESULT_ERROR_STATE;
			return true;
		}
	}

	if (m_StoreItemData.m_bActive == true)
	{
		switch (this->SaveStoreItem(in_ODBCCtrl, m_AID, m_StoreItemData.m_ItemDBFmtBuffer.GetDataPtr(),
			m_StoreItemData.m_ItemDBFmtBuffer.GetSize(), m_StoreItemData.m_storeNumber))
		{
		case RETURN_SUCCESS:
			break;
		case RETURN_ERROR_ODBC:
			m_Result = RESULT_ERROR_STOREITEM;
			return false;
		default:
			m_Result = RESULT_ERROR_STOREITEM;
			return true;
		}
	}

	if (m_CartItemData.m_bActive == true)
	{
		switch (this->SaveCartItem(in_ODBCCtrl, m_GID, m_CartItemData.m_ItemDBFmtBuffer.GetDataPtr(),
			m_CartItemData.m_ItemDBFmtBuffer.GetSize()))
		{
		case RETURN_SUCCESS:
			break;
		case RETURN_ERROR_ODBC:
			m_Result = RESULT_ERROR_CARTITEM;
			return false;
		default:
			m_Result = RESULT_ERROR_CARTITEM;
			return true;
		}
	}

	if (m_MercenaryData.m_Owner.m_bActive == true)
	{
		switch (this->SaveMercenaryData_Owner(in_ODBCCtrl))
		{
		case RETURN_SUCCESS:
			break;
		case RETURN_ERROR_ODBC:
			m_Result = RESULT_ERROR_MERCENARY_OWNER;
			return false;
		default:
			m_Result = RESULT_ERROR_MERCENARY_OWNER;
			return true;
		}

		if (m_MercenaryData.m_Character.m_bActive == true)
		{
			switch (this->SaveMercenaryData_Info(in_ODBCCtrl))
			{
			case RETURN_SUCCESS:
				break;
			case RETURN_ERROR_ODBC:
				m_Result = RESULT_ERROR_MERCENARY_INFO;
				return false;
			default:
				m_Result = RESULT_ERROR_MERCENARY_INFO;
				return true;
			}

			switch (this->SaveMercenaryData_Effect(in_ODBCCtrl))
			{
			case RETURN_SUCCESS:
				break;
			case RETURN_ERROR_ODBC:
				m_Result = RESULT_ERROR_MERCENARY_EFFECT;
				return false;
			default:
				m_Result = RESULT_ERROR_MERCENARY_EFFECT;
				return true;
			}

			switch (this->SaveMercenaryData_State(in_ODBCCtrl))
			{
			case RETURN_SUCCESS:
				break;
			case RETURN_ERROR_ODBC:
				m_Result = RESULT_ERROR_MERCENARY_STATE;
				return false;
			default:
				m_Result = RESULT_ERROR_MERCENARY_STATE;
				return true;
			}
		}
	}

	if (m_QuestEventData.m_bActive == true)
	{
		switch (this->SaveQuestEvent(in_ODBCCtrl, m_GID, m_QuestEventData.m_QuestEvent,
			m_QuestEventData.m_QuestEventLength, m_QuestEventData.m_HuntMission, m_QuestEventData.m_HuntMissionLength,
			m_QuestEventData.m_TimeMission, m_QuestEventData.m_TimeMissionLength, m_QuestEventData.m_CompleteQuest,
			m_QuestEventData.m_CompleteQuestLength))
		{
		case RETURN_SUCCESS:
			m_Result = RESULT_SUCCESS;
			break;
		case RETURN_ERROR_ODBC:
			m_Result = RESULT_ERROR_QUESTEVENT;
			return false;
		case RETURN_ERROR:
			m_Result = RESULT_ERROR_QUESTEVENT;
			return true;
		default:
			m_Result = RESULT_ERROR_UNKNOWN;
			return false;
		}
	}

	if (!m_Skill.m_List.empty())
	{
		switch (this->SaveSkill(in_ODBCCtrl))
		{
		case RETURN_SUCCESS:
			m_Result = RESULT_SUCCESS;
			break;
		case RETURN_ERROR_ODBC:
			m_Result = RESULT_ERROR_SKILL;
			return false;
		default:
			m_Result = RESULT_ERROR_SKILL;
			return true;
		}
	}

	if (!m_Skill.m_CoolTime.empty())
	{
		switch (this->SaveSkillCoolTime(in_ODBCCtrl))
		{
		case RETURN_SUCCESS:
			m_Result = RESULT_SUCCESS;
			break;
		case RETURN_ERROR_ODBC:
			m_Result = RESULT_ERROR_SKILL;
			return false;
		default:
			m_Result = RESULT_ERROR_SKILL;
			return true;
		}
	}

	std::pair<bool, bool> elemental = ExecQuery_Elemental(in_ODBCCtrl, m_GID, m_ElementalData);
	if (!elemental.first)
	{
		m_Result = RESULT_ERROR_ELEMENTAL;
		return !elemental.second;
	}

	switch (this->SaveHomunData(in_ODBCCtrl, m_GID, m_HomunData))
	{
	case RETURN_ERROR_ODBC:
		m_Result = RESULT_ERROR_HOMUNDATA;
		return false;
	case RETURN_ERROR:
		m_Result = RESULT_ERROR_HOMUNDATA;
		return true;
	}

	if (m_ShortCutKeyData.m_bActive == true)
		SaveShortCutKey(in_ODBCCtrl, m_GID, m_ShortCutKeyData.m_Rotate, m_ShortCutKeyData.m_Data);  // a failure is only logged

	if (m_WaprpInfoData.m_WarpInfo.size() != 0)
	{
		switch (UpdateWarpInfoData(in_ODBCCtrl, m_GID, m_WaprpInfoData.m_WarpInfo))
		{
		case RETURN_SUCCESS:
			break;
		case RETURN_ERROR_ODBC:
			m_Result = RESULT_ERROR_WARPINFO;
			return false;
		default:
			m_Result = RESULT_ERROR_WARPINFO;
			return true;
		}
	}
	if (m_SwapEquipItemData.m_bActive)
	{
		switch (this->SaveSwapEquipItem(in_ODBCCtrl, m_GID, m_SwapEquipItemData.m_List))
		{
		case RETURN_ERROR_ODBC:
			m_Result = RESULT_ERROR_SWAPEQUIPITEM;
			return false;
		case RETURN_ERROR:
			m_Result = RESULT_ERROR_SWAPEQUIPITEM;
			return true;
		}
	}
	return true;
}

// OFFSET: 0x006DE976
// FUNCTION: fn_18475
NAsyncDBWork::enumRETURN CSaveAllADBWork::SaveSkill(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	CSkill3rdData::tagSkill Skill;
	int Attr = 0;

	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &Skill.ID, 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &Skill.Level, 0, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &Attr, 0, &cbInt);
	Handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &Skill.Data, 0, &cbInt);

	for (std::vector<CSkill3rdData::tagSkill>::iterator iter = m_Skill.m_List.begin(); iter != m_Skill.m_List.end();
		++iter)
	{
		Skill = *iter;
		Attr = Skill3rd::GetAttr(Skill.ID);
		SQLRETURN ret = Handler.ExecDirect("{call usp_Skill_Rebuild_update3(?, ?, ?, ?, ?)}");
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			Handler.OutputErrorString(SAVEALL_FILE, 0x3c1, NULL);
			return RETURN_ERROR_ODBC;
		}
	}
	return RETURN_SUCCESS;
}

// OFFSET: 0x006DEAC3
// FUNCTION: fn_18476
NAsyncDBWork::enumRETURN CSaveAllADBWork::SaveSkillCoolTime(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	int SKID = 0;
	SKILL_COOLTIME CoolTime;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &SKID, 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &CoolTime.RemainMS, 0, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &CoolTime.TotalMS, 0, &cbInt);
	for (std::map<int, SKILL_COOLTIME>::iterator iter = m_Skill.m_CoolTime.begin(); iter != m_Skill.m_CoolTime.end();
		++iter)
	{
		SKID = iter->first;
		CoolTime = iter->second;
		SQLRETURN ret = Handler.ExecDirect("{call usp_Skill_CoolTime_update(?, ?, ?, ?)}");
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			Handler.OutputErrorString(SAVEALL_FILE, 987, NULL);
			return RETURN_ERROR_ODBC;
		}
	}
	return RETURN_SUCCESS;
}

// OFFSET: 0x006DEBEF
// FUNCTION: fn_18477
NAsyncDBWork::enumRETURN CSaveAllADBWork::SaveStateData(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbState = m_StateData.m_Length;
	SQLRETURN ret;

	if (m_StateData.m_Length > 0)
	{
		Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_BINARY, SQL_VARBINARY, m_StateData.m_Length, 0,
			m_StateData.m_Data, 0, &cbState);
		Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 0, &cbInt);
		ret = Handler.ExecDirect("{call UpdateStateInfo(?, ?)}");
	}
	else
	{
		Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 0, &cbInt);
		ret = Handler.ExecDirect("{call UpdateStateInfo(NULL, ?)}");
	}

	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString(SAVEALL_FILE, 1079, NULL);
		return RETURN_ERROR_ODBC;
	}
	return RETURN_SUCCESS;
}

// OFFSET: 0x006DE753
// FUNCTION: fn_18473
NAsyncDBWork::enumRETURN CSaveAllADBWork::SaveMercenaryData_Owner(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	CPCBattleMercenary::tagDBData& data = m_MercenaryData.m_Owner.m_data;

	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 4, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &data.m_arch.tatal_call_number, 4,
		&cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &data.m_arch.faith, 4, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &data.m_spear.tatal_call_number, 4,
		&cbInt);
	Handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &data.m_spear.faith, 4, &cbInt);
	Handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &data.m_sword.tatal_call_number, 4,
		&cbInt);
	Handler.BindParameter(7, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &data.m_sword.faith, 4, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{call usp_mercenary_owner_saveV2(?,?,?,?,?,?,?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString(SAVEALL_FILE, 1117, NULL);
		return RETURN_ERROR_ODBC;
	}
	return RETURN_SUCCESS;
}

// OFFSET: 0x006DE569
// FUNCTION: fn_18472
NAsyncDBWork::enumRETURN CSaveAllADBWork::SaveMercenaryData_Info(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	CMercenaryDBV2::DBINFO& info = m_MercenaryData.m_Character.m_Info;

	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 4, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &info.RemainLifeSECOND, 4, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &info.BodyState, 4, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &info.HealthState, 4, &cbInt);
	Handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &info.EffectState, 4, &cbInt);
	Handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &info.Property, 4, &cbInt);
	Handler.BindParameter(7, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &info.approval_monster_kill_counter, 4,
		&cbInt);
	Handler.BindParameter(8, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &info.hp, 4, &cbInt);
	Handler.BindParameter(9, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &info.sp, 4, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{call usp_mercenary_info_saveV2(?, ?, ?, ?, ?, ?, ?, ?, ?)}");
	if (ret != SQL_SUCCESS && ret != SQL_SUCCESS_WITH_INFO)
	{
		Handler.OutputErrorString(SAVEALL_FILE, 1160, NULL);
		return RETURN_ERROR_ODBC;
	}

	int charID = 0;
	Handler.BindCol(1, SQL_C_SLONG, &charID, 4, &cbInt);
	switch (Handler.Fetch())
	{
	case SQL_SUCCESS:
	case SQL_SUCCESS_WITH_INFO:
		if (charID <= 0)
			SAVEALL_LOG(SAVEALL_FILE, 1170,
				"\277\353\272\264\301\244\272\270 \265\360\272\361 \300\372\300\345\277\241\267\257 charID=%d", m_GID);
		return RETURN_SUCCESS;
	default:
		return RETURN_ERROR;
	}
}

// OFFSET: 0x006DE8AA
// FUNCTION: fn_18474
NAsyncDBWork::enumRETURN CSaveAllADBWork::SaveMercenaryData_State(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbState = m_MercenaryData.m_Character.m_StateLength;
	if (cbState <= 0)
		cbState = SQL_NULL_DATA;

	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 4, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_BINARY, SQL_VARBINARY, cbState, 0,
		m_MercenaryData.m_Character.m_StateData, 0, &cbState);

	SQLRETURN ret = Handler.ExecDirect("{call usp_mercenary_state_save(?, ?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString(SAVEALL_FILE, 1200, NULL);
		return RETURN_ERROR_ODBC;
	}
	return RETURN_SUCCESS;
}

// OFFSET: 0x006DE433
// FUNCTION: fn_18471
NAsyncDBWork::enumRETURN CSaveAllADBWork::SaveMercenaryData_Effect(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbEffect = m_MercenaryData.m_Character.m_EffectLength;
	if (cbEffect <= 0)
		cbEffect = 1;

	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GID, 4, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0,
		&m_MercenaryData.m_Character.m_EffectLength, 4, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_BINARY, SQL_VARBINARY, cbEffect, 0,
		m_MercenaryData.m_Character.m_EffectData, 0, &cbEffect);

	SQLRETURN ret = Handler.ExecDirect("{call usp_mercenary_effect_saveV2(?, ?, ?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString(SAVEALL_FILE, 1231, NULL);
		return RETURN_ERROR_ODBC;
	}

	int charID = 0;
	Handler.BindCol(1, SQL_C_SLONG, &charID, 4, &cbInt);
	switch (Handler.Fetch())
	{
	case SQL_SUCCESS:
	case SQL_SUCCESS_WITH_INFO:
		if (charID <= 0)
			SAVEALL_LOG(SAVEALL_FILE, 1241,
				"\277\353\272\264\310\277\260\372\301\244\272\270 \265\360\272\361 \300\372\300\345\277\241\267\257 charID=%d",
				m_GID);
		return RETURN_SUCCESS;
	default:
		return RETURN_ERROR;
	}
}
