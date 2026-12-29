// CScriptCompiler: the zone's script compiler at startup (ScriptCompiler.cpp, ScriptCompiler_LoadV2.cpp,
// ScriptCompilerEnum.cpp; base build PDB). It drives Gravity's ScriptLib CCompiler: the enum file, the token map
// (definitions, and LoadV2's built-in declarations), then the item, NPC, skill, buff and dungeon NPC scripts.
// Parameter names are ours.
#pragma once
#include <map>
#include <string>
#include <utility>
#include "ScriptFileName.h"

class CCompiler;

class CScriptCompiler
{
public:
	CScriptCompiler();
	~CScriptCompiler();
	bool Init();
private:
	void Reset();
	bool InitTokenMap();
	bool InitItemScript();
	bool InitNpcScript();
	bool InitSkillScript();
	bool InitBuffScript();
	bool InitDungenNpcScript();
	bool SetAsm(char* fileName);
	bool SetBin(char* fileName);
	bool LoadEnum(const char* fileName, int verDate);
	bool LoadDef(char* fileName);
	bool Run(const char* fileName, int verDate);
	bool LoadV2();
	bool StdDefine(char* name, int value);
	bool StdDeclare(char* name, char* args, int id, bool blockCheck);
	void Error(const char* str, ...);
	void Compelete();
	void GetEnumMap(std::map<std::string, int>& enumMap) const;
	std::pair<bool, std::string> InitEnum(const char* fileName);

	CCompiler* m_compiler;
};
