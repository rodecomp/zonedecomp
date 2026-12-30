// CNpc: a script NPC of the NPC server (base build: NpcObj.obj). The log names the file as Gravity's build saw it.
#include "stdafx.h"
#include <mmsystem.h>
#include "NpcObj.h"
#include "AegisChanges.h"
#include "GameNames.h"
#include "NpcSvr.h"
#include "NCriticalErrorLog.h"


// OFFSET: 0x00736783
// FUNCTION: fn_20729
CNpc::CNpc()
{
	Clear();
}

// OFFSET: 0x007367D7
// FUNCTION: fn_20730
CNpc::~CNpc()
{
}

// OFFSET: 0x00736833
// FUNCTION: fn_20731
void CNpc::Clear()
{
	m_type = 2;
	m_name = "";
	m_id = 0;
	m_actCount = 0;
	for (int i = 0; i < 50; ++i)
	{
		m_actionScriptAction[i] = 0;
		m_actionScriptPos[i] = 0;
		m_actionScriptOnTimerActIdx[i] = 0;
		m_actionScriptParam[i] = TokenData();  // 0x736877
	}
	for (int i = 0; i < 16; ++i)
	{
		m_param[i] = 0;
		memset(m_ParamName[i], 0, sizeof(m_ParamName[i]));
	}
	m_baseTime = 0;
	m_onTimerActNo = 0;
	m_timerEventNo = 0;
	m_onTimerActIdx = 0;
}

// OFFSET: 0x00736B20
// FUNCTION: fn_20739
void CNpc::SetInfo(int id, const NpcSvrNpcInfo* info)
{
	m_id = id;
	m_type = info->type;
	m_name = info->name;
	m_npcType = info->npcType;
	_snprintf_s(m_mapName, sizeof(m_mapName), _TRUNCATE, "%s", info->zone.c_str());
}

// takes over the template's names, parameters, script positions and timer; only the ID stays (CDynamicNpcMgr)
// OFFSET: 0x006FDC56
// FUNCTION: fn_19186
void CNpc::CopyScript(const CNpc& in_Source)
{
	m_type = in_Source.m_type;
	m_name = in_Source.m_name;
	m_npcType = in_Source.m_npcType;
	m_timerEventNo = in_Source.m_timerEventNo;
	m_baseTime = in_Source.m_baseTime;
	m_onTimerActIdx = in_Source.m_onTimerActIdx;
	m_onTimerActNo = in_Source.m_onTimerActNo;
	m_actCount = in_Source.m_actCount;
	m_OnInit = in_Source.m_OnInit;
	memcpy_s(m_mapName, sizeof(m_mapName), in_Source.m_mapName, sizeof(in_Source.m_mapName));
	memcpy_s(m_param, sizeof(m_param), in_Source.m_param, sizeof(in_Source.m_param));
	memcpy_s(m_ParamName, sizeof(m_ParamName), in_Source.m_ParamName, sizeof(in_Source.m_ParamName));
	memcpy_s(m_actionScriptPos, sizeof(m_actionScriptPos), in_Source.m_actionScriptPos, sizeof(in_Source.m_actionScriptPos));
	for (int i = 0; i < 50; ++i)
		m_actionScriptParam[i] = in_Source.m_actionScriptParam[i];
	memcpy_s(m_actionScriptAction, sizeof(m_actionScriptAction), in_Source.m_actionScriptAction, sizeof(in_Source.m_actionScriptAction));
	memcpy_s(m_actionScriptOnTimerActIdx, sizeof(m_actionScriptOnTimerActIdx), in_Source.m_actionScriptOnTimerActIdx,
		sizeof(in_Source.m_actionScriptOnTimerActIdx));
}

// OFFSET: 0x00736AA1
// FUNCTION: fn_20738
int CNpc::SetActionScript(int action, int pos, std::deque<TokenData>& param)
{
	if (m_actCount >= 50)
		return 0;
	if (action == ACTION_SPLASH)
	{
		m_actionScriptOnTimerActIdx[m_onTimerActNo] = m_actCount;
		++m_onTimerActNo;
	}
	m_actionScriptAction[m_actCount] = action;
	m_actionScriptPos[m_actCount] = pos;
	if (param.size() > 0)
		m_actionScriptParam[m_actCount] = param[0];
	++m_actCount;
	return 1;
}

// OFFSET: 0x0073698B
// FUNCTION: fn_20733
int CNpc::GetActionScriptPos(int pos)
{
	if (pos == 0)
		return 0;
	int idx = pos - 1;
	if (idx < m_actCount && idx >= 0)
		return m_actionScriptPos[idx];
	NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\npcserver\\npcobj.cpp", 124, "OUT OF RANGE: GetActionScriptPos(%d)", idx);
	return 0;
}

// OFFSET: 0x00736900
// FUNCTION: fn_20732
int CNpc::GetActionScriptIdx(int action, int num, char* str)
{
	for (int i = 0; i < m_actCount; ++i)
	{
		if (m_actionScriptAction[i] != action)
			continue;
		if (str == NULL && num == 0)
			return i + 1;
		if (str != NULL)
		{
			if (strcmp(m_actionScriptParam[i].GetStr(), str) == 0)
				return i + 1;
		}
		else if (m_actionScriptParam[i].GetNum() == num)
			return i + 1;
	}
	return 0;
}

// OFFSET: 0x007369CC
// FUNCTION: fn_20734
int CNpc::GetLocalVarIdx(char* name)
{
	for (int i = 0; i < 16; ++i)
	{
		if (strcmp(name, m_ParamName[i]) == 0)
			return i;
	}
	return -1;
}

// OFFSET: 0x00736B6E
// FUNCTION: fn_20740
bool CNpc::SetLocalVarName(int idx, const char* name)
{
	if (strlen(name) > 100)
		return false;
	if (idx < 0 || idx > 15)
		return false;
	strcpy(m_ParamName[idx], name);
	return true;
}

// OFFSET: 0x007369FB
// FUNCTION: fn_20735
void CNpc::InitTimer()
{
	PauseTimer();
	m_onTimerActIdx = 0;
	m_baseTime = timeGetTime();
	OnTimer();
}

// OFFSET: 0x00736A1E
// FUNCTION: fn_20736
void CNpc::OnTimer()
{
	if (m_onTimerActIdx < m_onTimerActNo)
	{
		int idx = m_actionScriptOnTimerActIdx[m_onTimerActIdx];
		int time = m_actionScriptParam[idx].GetNum() + m_baseTime;
		m_timerEventNo = g_npcSvr.RunEvent(0, GetID(), idx + 1, time, false);
		++m_onTimerActIdx;
	}
	else
		m_timerEventNo = 0;
}

// OFFSET: 0x00736A74
// FUNCTION: fn_20737
void CNpc::PauseTimer()
{
	if (m_timerEventNo != 0)
	{
		g_npcSvr.CancelEvent(m_timerEventNo);
		m_timerEventNo = 0;
	}
	m_onTimerActIdx = m_onTimerActNo;
}
