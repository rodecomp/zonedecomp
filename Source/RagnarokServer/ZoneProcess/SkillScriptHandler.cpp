// CSkillScriptHandler (base build: SkillScriptHandler.obj): the skill script's handler. Every function stores what the
// script gave in the skill's m_infoMap, keyed by token type; a second one of the same type is an error.
#include <winsock2.h>
#include <windows.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <new>
#include <map>
#include "SkillScriptHandler.h"
#include "STRUCT_SK_INTVALUE.h"
#include "SkillTypeInfoMgr.h"
#include "SkillTypeInfo.h"
#include "SkillTypeInfo2.h"
#include "NCriticalErrorLog.h"

#include "SkillSpecialLuaAsb7.inl"

// OFFSET: 0x00719EDB
// FUNCTION: fn_19929
CSkillScriptHandler::~CSkillScriptHandler() {}  // 0x719edb

// OFFSET: 0x00719A52
// FUNCTION: fn_19918
CSkillScriptHandler::CSkillScriptHandler()
	: m_skillTypeInfo(NULL), m_isError(false), m_eventCase(0)
{
	m_interpreter.RegisterHandler(this);
}

// OFFSET: 0x0071B728
// FUNCTION: fn_19965
bool CSkillScriptHandler::Run(CBinBuf* binBuf)
{
	m_interpreter.Scan(binBuf, 0);
	while (m_interpreter.Proc())
		;
	if (m_isError == true)
		return false;
	return true;
}

// OFFSET: 0x0071A4A1
// FUNCTION: fn_19949
void CSkillScriptHandler::EventLog(char* format, ...)
{
	char buf[1024];
	va_list args;
	va_start(args, format);
	vsprintf(buf, format, args);
	va_end(args);
	MessageBoxA(NULL, buf, "SkillSpecial.sc ERROR", MB_OK);
}

// OFFSET: 0x0071B389
// FUNCTION: fn_19963
bool CSkillScriptHandler::IsDuplicate(int key)
{
	std::map<unsigned long, STRUCT_SK*>::iterator it = m_skillTypeInfo->m_infoMap.find(key);
	if (it == m_skillTypeInfo->m_infoMap.end())
		return false;
	return true;
}

// OFFSET: 0x0071B3C8
// FUNCTION: fn_19964
bool CSkillScriptHandler::OnFunc(int func, ParmQ& parm, TokenData& ret)
{
	if (func == 0x2710)
	{
		// base: an invalid skill sets the error flag, as every other failure here
		if (FuncSetSkill(parm[0].GetNum()))
			return true;
		m_isError = true;
		return false;
	}
	if (m_skillTypeInfo == NULL)
	{
		EventLog("No Skill");
		m_isError = true;
		return false;
	}

	switch (func)
	{
	case 0xa5:
		return true;
	case 0x2711:
	case 0x2712:
		if (FuncOnEvent(func))
			return true;
		break;
	case 0:
		m_eventCase = 0;
		return true;
	case 0x2713:
		m_skillTypeInfo->SetType(parm[0].GetNum());
		return true;
	case 0x2714:
	{
		const int level = parm[0].GetNum();
		m_skillTypeInfo->SetMaxLevel(level > 10 ? 10 : level);
		return true;
	}
	case 0x2715:
		m_skillTypeInfo->SetPattern(parm[0].GetNum());
		return true;
	case 0x2716:
		if (FuncSkillSplash(parm))
			return true;
		break;
	case 0x2722:
		if (2 == m_skillTypeInfo->GetVersion())
		{
			for (int i = 1; i <= 10; i++)
			{
				if (i <= parm.size())
					parm[i - 1].num *= 1000;
			}
			if (FuncSkillSetInfo(parm, &CSkillTypeInfo::SetCastFixedDelay))
				return true;
			break;
		}
		// the base build falls through
	case 0x2723:
		if (m_skillTypeInfo != NULL && 2 == m_skillTypeInfo->GetVersion())
		{
			for (int i = 1; i <= 10; i++)
			{
				if (i <= parm.size())
					parm[i - 1].num *= 1000;
			}
			if (FuncSkillSetInfo(parm, &CSkillTypeInfo::SetGlobalPostDelay))
				return true;
			break;
		}
		// falls through here too
	case 0x2717:
	case 0x2718:
	case 0x2719:
	case 0x271a:
	case 0x271c:
	case 0x2721:
	case 0x272c:
	case 0x272d:
	case 0x272e:
	case 0x272f:
	case 0x2731:  // the AP a skill takes: 0x71b5ba's table
		if (FuncSkillCommonIntValue(func, parm))
			return true;
		break;
	case 0x2730:
		if (FuncSkillStringValue(parm))
			return true;
		break;
	case 0x271b:
		for (int i = 0; i < parm.size(); i++)
		{
			int num = parm[i].GetNum();
			m_skillTypeInfo->AddFlag(num);
		}
		return true;
	case 0x271d:
		m_skillTypeInfo->SetProperty(parm[0].GetNum());
		return true;
	case 0x2727:
		m_skillTypeInfo->SetEventSkill(1);
		return true;
	case 0x2728:
		if (FuncSkillSetInfo(parm, &CSkillTypeInfo::SetCastFixedDelay))
			return true;
		break;  // 0x71b60b
	case 0x2729:
		if (FuncSkillSetInfo(parm, &CSkillTypeInfo::SetCastStatDelay))
			return true;
		break;  // 0x71b60b
	case 0x272a:
		if (FuncSkillSetInfo(parm, &CSkillTypeInfo::SetGlobalPostDelay))
			return true;
		break;  // 0x71b60b
	case 0x272b:
		if (FuncSkillSetInfo(parm, &CSkillTypeInfo::SetSinglePostDelay))
			return true;
		break;  // 0x71b60b
	case 0x271e:
		if (FuncSkillHandicap(parm))
			return true;
		break;
	case 0x271f:
		if (FuncSkillKnockBack(parm))
			return true;
		break;
	case 0x2720:
		if (FuncSkillNoDamage())
			return true;
		break;
	case 0x2724:
		if (FuncSkillResetHandicap(parm))
			return true;
		break;
	case 0x2725:
		if (FuncSkillEventIntValue(func, parm, "SkillDrainHP"))
			return true;
		break;
	case 0x2726:
		if (FuncSkillEventIntValue(func, parm, "SkillDrainSP"))
			return true;
		break;
	}
	m_isError = true;
	return false;
}

// OFFSET: 0x0071A625
// FUNCTION: fn_19951
bool CSkillScriptHandler::FuncSetSkill(int skillID)
{
	m_skillTypeInfo = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo((unsigned short)skillID);
	if (m_skillTypeInfo != NULL && 2 == m_skillTypeInfo->GetVersion())
		return true;
	m_skillTypeInfo = NULL;
	EventLog("FUNC_SETSKILL, Invalid Skill ID [%d]", skillID);
	return false;
}

// OFFSET: 0x0071B018
// FUNCTION: fn_19958
bool CSkillScriptHandler::FuncSkillSetInfo(ParmQ& parm, SetDelayFunc setter)
{
	int value = 0;
	for (int level = 1; level <= 10; level++)
	{
		if ((unsigned int)level <= parm.size())
			value = parm[level - 1].GetNum();
		(m_skillTypeInfo->*setter)(level, value);
	}
	return true;
}

#include "SkillScriptHandlerAsb7.inl"
