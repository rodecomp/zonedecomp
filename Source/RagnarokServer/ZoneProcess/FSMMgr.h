// CFSMMgr: the NPC types' state machines (FSMMgr.cpp, base build PDB): the script keywords by name, and an FSM per
// NPC type built from the state definitions in Load_FSM_NpcScript. Parameter names are ours.
#pragma once
#include "AegisChanges.h"
#include <map>
#include <string>
#include "FSM.h"

struct SCRIPT_INPUT
{
	unsigned long npcTypeID;
	unsigned long fsmStateID;
	unsigned long inputType;
	unsigned long outputType;
	unsigned long outputState;
};

class CFSMMgr
{
public:
	CFSMMgr();
	virtual ~CFSMMgr();

	void Init();
	CFSM* GetFSM(unsigned long npcType);
	unsigned long GetKeyWord(const char* keyword);
	int Load_FSM_NpcScript();
	bool SetDefined(const char* npcType, const char* state, const char* input, const char* output,
		const char* nextState);

private:
	void AddFSM(SCRIPT_INPUT* scriptInput);

	std::map<std::string, unsigned long> m_scriptKeyword;
	std::map<unsigned long, CFSM*> m_fsm;
};

extern CFSMMgr g_fsmMgr;
