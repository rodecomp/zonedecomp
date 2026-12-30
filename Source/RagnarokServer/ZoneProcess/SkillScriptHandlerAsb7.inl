// The skill script's data functions in ASB7 (0x71a4f0-0x71b34c): the tables are objects (SkillTableAsb7.h), a second one of a
// type is an error with a line in the log. The numbers in those lines are the exe's. Included by SkillScriptHandler.cpp.

// OFFSET: 0x0071B2FE
// FUNCTION: fn_19961
STRUCT_SK_EVENT* CSkillScriptHandler::GetEventCase()
{
	if (m_eventCase == 0)
	{
		EventLog("SkillName[%s], OnUse / OnSuccess", m_skillTypeInfo->GetName());
		return NULL;
	}
	STRUCT_SK* const info = m_skillTypeInfo->FindInfo(m_eventCase);
	if (info == NULL || info->m_kind != STRUCT_SK::KIND_EVENT)
	{
		EventLog("SkillName[%s], SetHandicap, Need Event", m_skillTypeInfo->GetName());
		return NULL;
	}
	return static_cast<STRUCT_SK_EVENT*>(info);
}

// OFFSET: 0x0071A4F0
// FUNCTION: fn_19950
bool CSkillScriptHandler::FuncOnEvent(int eventCase)
{
	STRUCT_SK_EVENT* const info = new(std::nothrow) STRUCT_SK_EVENT(m_skillTypeInfo->GetSkillName());
	if (info == NULL)
	{
		NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skill\\skillscripthandler.cpp", 0xe9, "[SkillScriptHandler]  %s", m_skillTypeInfo->GetSkillName().c_str());
		EventLog("SkillName[%s], Check OnUse, OnSuccess", m_skillTypeInfo->GetName());
		return false;
	}
	if (!m_skillTypeInfo->AddInfo(eventCase, info))
	{
		NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skill\\skillscripthandler.cpp", 0xf2, "[SkillScriptHandler]  %s", m_skillTypeInfo->GetSkillName().c_str());
		EventLog("SkillName[%s], Check OnUse, OnSuccess", m_skillTypeInfo->GetName());
		delete info;
		return false;
	}
	m_eventCase = eventCase;
	return true;
}

// OFFSET: 0x0071B062
// FUNCTION: fn_19959
bool CSkillScriptHandler::FuncSkillSplash(ParmQ& parm)
{
	STRUCT_SK_SPLASH* const info = new(std::nothrow) STRUCT_SK_SPLASH(m_skillTypeInfo->GetSkillName());
	if (info == NULL)
	{
		NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skill\\skillscripthandler.cpp", 0x10b, "[SkillScriptHandler]  %s", m_skillTypeInfo->GetSkillName().c_str());
		EventLog("SkillName[%s], fail new", m_skillTypeInfo->GetName());
		return false;
	}
	info->shape = (unsigned char)parm[0].GetNum();
	for (int i = 1; i < parm.size(); ++i)
	{
		if (i > 20)
			break;
		info->range.SetValue(i - 1, parm[i].GetNum());
	}
	if (!m_skillTypeInfo->AddInfo(0x2716, info))
	{
		NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skill\\skillscripthandler.cpp", 0x119, "[SkillScriptHandler]  %s", m_skillTypeInfo->GetSkillName().c_str());
		EventLog("SkillName[%s], fail Add", m_skillTypeInfo->GetName());
		delete info;
		return false;
	}
	return true;
}

// OFFSET: 0x0071A66E
// FUNCTION: fn_19952
bool CSkillScriptHandler::FuncSkillCommonIntValue(int func, ParmQ& parm)
{
	STRUCT_SK_INTVALUE* const info = new(std::nothrow) STRUCT_SK_INTVALUE(m_skillTypeInfo->GetName());
	if (info == NULL)
	{
		NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skill\\skillscripthandler.cpp", 0x12f, "[SkillScriptHandler]  %s", m_skillTypeInfo->GetSkillName().c_str());
		EventLog("SkillName[%s], fail new", m_skillTypeInfo->GetName());
		return false;
	}
	for (int i = 0; i < parm.size(); ++i)
	{
		if (i >= 10)
			break;
		info->value.SetValue(i, parm[i].GetNum());
	}
	if (!m_skillTypeInfo->AddInfo(func, info))
	{
		NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skill\\skillscripthandler.cpp", 0x13c, "[SkillScriptHandler]  %s", m_skillTypeInfo->GetSkillName().c_str());
		EventLog("SkillName[%s], fail Add", m_skillTypeInfo->GetName());
		delete info;
		return false;
	}
	return true;
}

// OFFSET: 0x0071A8F6
// FUNCTION: fn_19954
bool CSkillScriptHandler::FuncSkillHandicap(ParmQ& parm)
{
	STRUCT_SK_EVENT* const event = GetEventCase();
	if (event == NULL)
	{
		NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skill\\skillscripthandler.cpp", 0x14c, "[SkillScriptHandler]  %s", m_skillTypeInfo->GetSkillName().c_str());
		EventLog("SkillName[%s], fail get event", m_skillTypeInfo->GetName());
		return false;
	}
	STRUCT_SK_HANDICAP* const info = new(std::nothrow) STRUCT_SK_HANDICAP(m_skillTypeInfo->GetName());
	if (info == NULL)
	{
		NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skill\\skillscripthandler.cpp", 0x159, "[SkillScriptHandler]  %s", m_skillTypeInfo->GetSkillName().c_str());
		EventLog("SkillName[%s], fail new", m_skillTypeInfo->GetName());
		return false;
	}
	info->handicapType = (unsigned char)parm[0].GetNum();
	for (int i = 1; i < parm.size(); ++i)
	{
		if (i > m_skillTypeInfo->GetMaxLevel())
			break;
		info->percent.SetValue(i - 1, parm[i].GetNum());
	}
	int i = m_skillTypeInfo->GetMaxLevel() + 1;
	if (i < parm.size())
	{
		int j = 0;
		do
		{
			info->time.SetValue(j, parm[i].GetNum());
			++i;
			++j;
		} while (i < parm.size());
	}
	if (!event->AddInfo(0x271e, info))
	{
		NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skill\\skillscripthandler.cpp", 0x16c, "[SkillScriptHandler]  %s", m_skillTypeInfo->GetSkillName().c_str());
		EventLog("SkillName[%s], fail add", m_skillTypeInfo->GetName());
		delete info;
		return false;
	}
	return true;
}

// OFFSET: 0x0071AB4B
// FUNCTION: fn_19955
bool CSkillScriptHandler::FuncSkillKnockBack(ParmQ& parm)
{
	STRUCT_SK_EVENT* const event = GetEventCase();
	if (event == NULL)
	{
		NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skill\\skillscripthandler.cpp", 0x17b, "[SkillScriptHandler]  %s", m_skillTypeInfo->GetSkillName().c_str());
		EventLog("SkillName[%s], fail get event", m_skillTypeInfo->GetName());
		return false;
	}
	STRUCT_SK_INTVALUE* const info = new(std::nothrow) STRUCT_SK_INTVALUE(m_skillTypeInfo->GetSkillName());
	if (info == NULL)
	{
		NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skill\\skillscripthandler.cpp", 0x184, "[SkillScriptHandler]  %s", m_skillTypeInfo->GetSkillName().c_str());
		EventLog("SkillName[%s], fail new", m_skillTypeInfo->GetName());
		return false;
	}
	for (int i = 0; i < parm.size(); ++i)
	{
		if (i >= 10)
			break;
		info->value.SetValue(i, parm[i].GetNum());
	}
	if (!event->AddInfo(0x271f, info))
	{
		NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skill\\skillscripthandler.cpp", 0x190, "[SkillScriptHandler]  %s", m_skillTypeInfo->GetSkillName().c_str());
		EventLog("SkillName[%s], fail add", m_skillTypeInfo->GetName());
		delete info;
		return false;
	}
	return true;
}

// OFFSET: 0x0071AD2C
// FUNCTION: fn_19956
bool CSkillScriptHandler::FuncSkillNoDamage()
{
	if (m_eventCase != 0x2711)
	{
		NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skill\\skillscripthandler.cpp", 0x19e, "[SkillScriptHandler]  %s", m_skillTypeInfo->GetSkillName().c_str());
		EventLog("SkillNoDamage, Need OnUse:");
		return false;
	}
	STRUCT_SK_EVENT* const event = GetEventCase();
	if (event == NULL)
	{
		NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skill\\skillscripthandler.cpp", 0x1a8, "[SkillScriptHandler]  %s", m_skillTypeInfo->GetSkillName().c_str());
		EventLog("SkillName[%s], fail get event", m_skillTypeInfo->GetName());
		return false;
	}
	STRUCT_SK_NODAMAGE* const info = new(std::nothrow) STRUCT_SK_NODAMAGE(m_skillTypeInfo->GetSkillName());
	if (info == NULL)
	{
		NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skill\\skillscripthandler.cpp", 0x1b1, "[SkillScriptHandler]  %s", m_skillTypeInfo->GetSkillName().c_str());
		EventLog("SkillName[%s], fail new", m_skillTypeInfo->GetName());
		return false;
	}
	// a second one is no error here, unlike the others (0x71af1c)
	if (!event->AddInfo(0x2720, info))
	{
		NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skill\\skillscripthandler.cpp", 0x1b9, "[SkillScriptHandler]  %s", m_skillTypeInfo->GetSkillName().c_str());
		EventLog("SkillName[%s], fail add", m_skillTypeInfo->GetName());
		delete info;
		return true;
	}
	return true;
}

// OFFSET: 0x0071AF24
// FUNCTION: fn_19957
bool CSkillScriptHandler::FuncSkillResetHandicap(ParmQ& parm)
{
	STRUCT_SK_EVENT* const event = GetEventCase();
	if (event == NULL)
		return false;
	if (event->infoMap.find(0x2724) != event->infoMap.end())
	{
		EventLog("SkillName[%s], Duplicate SkillResetHandicap", m_skillTypeInfo->GetName());
		return false;
	}
	STRUCT_SK_INTVALUE* const info = new(std::nothrow) STRUCT_SK_INTVALUE("unknown");
	event->infoMap[0x2724] = info;
	for (int i = 0; i < parm.size(); ++i)
	{
		if (i >= 10)
			break;
		info->value.SetValue(i, parm[i].GetNum());
	}
	return true;
}

// OFFSET: 0x0071A7EC
// FUNCTION: fn_19953
bool CSkillScriptHandler::FuncSkillEventIntValue(int key, ParmQ& parm, const char* name)
{
	STRUCT_SK_EVENT* const event = GetEventCase();
	if (event == NULL)
		return false;
	if (event->infoMap.find(key) != event->infoMap.end())
	{
		if (name != NULL)
			EventLog("SkillName[%s], Duplicate %s", m_skillTypeInfo->GetName(), name);
		else
			EventLog("SkillName[%s], Duplicate Error", m_skillTypeInfo->GetName());
		return false;
	}
	STRUCT_SK_INTVALUE* const info = new(std::nothrow) STRUCT_SK_INTVALUE("unknown");
	event->infoMap[key] = info;
	for (int i = 0; i < parm.size(); ++i)
	{
		if (i >= 10)
			break;
		info->value.SetValue(i, parm[i].GetNum());
	}
	return true;
}

// OFFSET: 0x0071B1F8
// FUNCTION: fn_19960
bool CSkillScriptHandler::FuncSkillStringValue(ParmQ& parm)
{
	if (IsDuplicate(0x2730) == true)
	{
		EventLog("SkillName[%s], SkillDataString\n", m_skillTypeInfo->GetName());
		return true;  // logged but not an error, as in the base
	}
	STRUCT_SK_STRINGVALUE* const info = new(std::nothrow) STRUCT_SK_STRINGVALUE("unknown");
	for (int i = 0; i < parm.size(); ++i)
	{
		if (i >= 10)
			break;
		info->value.SetValue(i, parm[i].GetStr());
	}
	m_skillTypeInfo->m_infoMap[0x2730] = info;
	return true;
}
