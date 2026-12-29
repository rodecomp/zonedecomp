// CEfstScriptEventHandler (base build: CEfstScriptEventHandler.obj)
#include "EfstScriptEventHandler.h"
#include "ScriptFunc.h"
// OFFSET: 0x007243B2
// FUNCTION: fn_20273
CEfstScriptEventHandler::CEfstScriptEventHandler()
{
	m_Identity = 0;
}

// OFFSET: 0x007243E2
// FUNCTION: fn_20274
CEfstScriptEventHandler::~CEfstScriptEventHandler()
{
}

// OFFSET: 0x007244AD
// FUNCTION: fn_20277
void CEfstScriptEventHandler::Set(int ownerID, unsigned int identity)
{
	m_Identity = identity;
	Init(ownerID);
}

// OFFSET: 0x00724446
// FUNCTION: fn_20276
bool CEfstScriptEventHandler::OnFunc(int func, ParmQ& parm, TokenData& ret)
{
	switch (func)  // the functions with the state as their last parameter
	{
	case SF_SetAutoSpell2: case SF_SetAutoSpell2_MLEATKED: case SF_SetAutoSpell2_MLEATKED_Short: case SF_SetAutoSpell2_MLEATKED_Long: case SF_SetAutoSpell2_MAGATKED: case SF_SetAutoSpell2_MLEATK: case SF_SetAutoSpell2_RANGEATK: case SF_ResetAutoSpell2:
	case SF_ResetAutoSpell2_MLEATKED: case SF_ResetAutoSpell2_MLEATKED_Short: case SF_ResetAutoSpell2_MLEATKED_Long: case SF_ResetAutoSpell2_MAGATKED: case SF_ResetAutoSpell2_MLEATK: case SF_ResetAutoSpell2_RANGEATK: case SF_PauseAutoSpell2: case SF_PauseAutoSpell2_MLEATKED:
	case SF_PauseAutoSpell2_MLEATKED_Short: case SF_PauseAutoSpell2_MLEATKED_Long: case SF_PauseAutoSpell2_MAGATKED: case SF_PauseAutoSpell2_MLEATK: case SF_PauseAutoSpell2_RANGEATK: case SF_ResumeAutoSpell2: case SF_ResumeAutoSpell2_MLEATKED: case SF_ResumeAutoSpell2_MLEATKED_Short:
	case SF_ResumeAutoSpell2_MLEATKED_Long: case SF_ResumeAutoSpell2_MAGATKED: case SF_ResumeAutoSpell2_MLEATK: case SF_ResumeAutoSpell2_RANGEATK:
		{
			TokenData data;
			data = (int)m_Identity;
			parm.push_back(data);
		}
		break;
	}
	return CScriptEventHandler::OnFunc(func, parm, ret);
}
