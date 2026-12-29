// CSkillScriptHandler (SkillScriptHandler.obj; layout from the base build's PDB): runs the skill script (BIN_SKILL)
// that CSkillTypeInfoMgr::InitSkillScript loads. Each skill's data goes into the CSkillTypeInfo2's m_infoMap by token
// type (0x2716 splash, 0x2717.. common int values, 0x271e handicap, ...). Its destructor is the implicit one (kept in
// SkillTypeInfoMgr.obj).
#pragma once

#include "ScriptEventHandler.h"

class CSkillTypeInfo;
class CSkillTypeInfo2;
class CBinBuf;
struct lua_State;

class CSkillScriptHandler : public CScriptEventHandler
{
	typedef void (CSkillTypeInfo::*SetDelayFunc)(short level, int delay);
public:
	CSkillScriptHandler();
	bool Run(CBinBuf* binBuf);
	virtual bool OnFunc(int func, ParmQ& parm, TokenData& ret);
	virtual void EventLog(char* format, ...);
	virtual ~CSkillScriptHandler();  // 0x719edb, called at 0x67a3a3's end: not inline
	static bool RunLua();  // SkillSpecialLuaAsb7.inc, names ours
private:
	static bool WriteLuaDefinition();
	static int LuaGlueFunc_SetSkillFuncIntData(lua_State* L);
	static int LuaGlueFunc_SetSkillFuncStringData(lua_State* L);
	bool IsDuplicate(int key);
	struct STRUCT_SK_EVENT* GetEventCase();
	bool FuncSetSkill(int skillID);
	bool FuncOnEvent(int eventCase);
	bool FuncSkillSplash(ParmQ& parm);
	bool FuncSkillCommonIntValue(int func, ParmQ& parm);
	bool FuncSkillHandicap(ParmQ& parm);
	bool FuncSkillKnockBack(ParmQ& parm);
	bool FuncSkillNoDamage();
	bool FuncSkillResetHandicap(ParmQ& parm);
	bool FuncSkillEventIntValue(int key, ParmQ& parm, const char* name);
	bool FuncSkillSetInfo(ParmQ& parm, SetDelayFunc setter);
	bool FuncSkillStringValue(ParmQ& parm);

	CSkillTypeInfo2* m_skillTypeInfo;  // +0x78
	bool m_isError;  // +0x7c
	int m_eventCase;  // +0x80
};
