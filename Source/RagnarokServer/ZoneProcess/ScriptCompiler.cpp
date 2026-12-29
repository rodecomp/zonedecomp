// CScriptCompiler (base build: ScriptCompiler.obj): the zone's script compiler at startup, with GetScriptFileName and
// CompileError. Init makes the CCompiler and runs the steps in order; each step names its files by GetScriptFileName and
// reports a failure through Error (a message box). LTCG passes `this` in eax to the steps.
#include <direct.h>
#include <new>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <deque>
#include <list>
#include <string>
#include <windows.h>
#include "ScriptCompiler.h"
#include "ScriptFileName.h"
#include "LoadDGScriptList.h"
#include "DGNpcMgr.h"
#include "Path.h"
#include "NCriticalErrorLog.h"
#include "CScriptEnumMgr.h"
#include "../ScriptLib/Compiler.h"
#include "AegisChanges.h"

extern CPathData g_pathData;
extern CPathData g_pathDataNpc;

void CompileError(const char* message)
{
	MessageBoxA(NULL, message, "SCRIPT COMPILER ERROR", MB_OK);
}

// OFFSET: 0x006A91EB
// FUNCTION: fn_17206
char* GetScriptFileName(SCRIPT_FILE_TYPE type)
{
	char* name = NULL;
	switch (type)
	{
	case SCRIPT_FILE_ITP_DEF:
		name = ".\\scriptdata\\itp.def";
		break;
	case SCRIPT_FILE_MOBNAME_DEF:
		name = ".\\scriptdata\\mobname.def";
		break;
	case SCRIPT_FILE_NPCSPR_DEF:
		name = ".\\scriptdata\\npcspr.def";
		break;
	case SCRIPT_FILE_SKILL_DEF:
		name = ".\\scriptdata\\skill.def";
		break;
	case SCRIPT_FILE_COMMON_BIN:
		name = ".\\scriptbin\\common.bin";
		break;
	case SCRIPT_FILE_ITEM_BIN:
		name = ".\\scriptbin\\item.bin";
		break;
	case SCRIPT_FILE_NPC_BIN:
		name = ".\\scriptbin\\npc.bin";
		break;
	case SCRIPT_FILE_SKILL_BIN:
		name = ".\\scriptbin\\skill.bin";
		break;
	case SCRIPT_FILE_BUFF_BIN:
		name = ".\\scriptbin\\buff.bin";
		break;
	case SCRIPT_FILE_COMMON_ASM:
		name = ".\\scriptbin\\common.asm";
		break;
	case SCRIPT_FILE_ITEM_ASM:
		name = ".\\scriptbin\\item.asm";
		break;
	case SCRIPT_FILE_NPC_ASM:
		name = ".\\scriptbin\\npc.asm";
		break;
	case SCRIPT_FILE_SKILL_ASM:
		name = ".\\scriptbin\\skill.asm";
		break;
	case SCRIPT_FILE_BUFF_ASM:
		name = ".\\scriptbin\\buff.asm";
		break;
	case SCRIPT_FILE_ENUM_SC:
		name = (char*)(const char*)g_pathData.SetFileName(".\\scriptdata\\enum.sc");
		break;
	case SCRIPT_FILE_STD_V2_SC:
		name = (char*)(const char*)g_pathData.SetFileName(".\\scriptdata\\std_v2.sc");
		break;
	case SCRIPT_FILE_ITEM_SPECIAL_SC:
		name = (char*)(const char*)g_pathData.SetFileName(".\\itemdata\\special.sc");
		break;
	case SCRIPT_FILE_SKILL_SPECIAL_SC:
		name = (char*)(const char*)g_pathData.SetFileName("SkillSpecial.sc");
		break;
	case SCRIPT_FILE_BUFF_SPECIAL_SC:
		name = (char*)(const char*)g_pathData.SetFileName("BuffSpecial.sc");
		break;
	case SCRIPT_FILE_MOBDEF_SC:
		name = (char*)(const char*)g_pathData.SetFileName(".\\scriptdata\\mobdef.sc");
		break;
	case SCRIPT_FILE_NPC_LIST_TXT:
		name = (char*)(const char*)g_pathDataNpc.SetFileName(".\\npcdata\\list.txt");
		break;
	case SCRIPT_FILE_DUNGEON_LIST_TXT:
		name = (char*)(const char*)g_pathDataNpc.SetFileName(".\\npcdata\\dungeonList.txt");
		break;
	case SCRIPT_FILE_NPC_SCRIPT_HISTORY_TXT:
		name = ".\\npcScript_history.txt";
		break;
	default:
		break;
	}
	if (NULL == name)
		return "";
	return name;
}

// FOLDED: fn_08345
CScriptCompiler::CScriptCompiler() : m_compiler(NULL)
{
}

// OFFSET: 0x006A90FD
// FUNCTION: fn_17200
CScriptCompiler::~CScriptCompiler()
{
	this->Reset();
}

// OFFSET: 0x006A9333
// FUNCTION: fn_17207
bool CScriptCompiler::Init()
{
	m_compiler = new(std::nothrow) CCompiler();
	if (m_compiler == NULL)
	{
		MessageBoxA(NULL, "CCompiler Alloc Fail", "Script Compiler Error", MB_OK);
		return false;
	}
	m_compiler->SetGlobalErrorFunc(CompileError);
	_mkdir(".\\scriptbin");
	_mkdir(".\\scriptdata");
	std::pair<bool, std::string> ret = this->InitEnum(GetScriptFileName(SCRIPT_FILE_ENUM_SC));
	if (!ret.first)
	{
		return false;
	}
	if (!this->InitTokenMap())
	{
		return false;
	}
	if (!this->InitItemScript())
	{
		return false;
	}
	if (!this->InitNpcScript())
	{
		return false;
	}
	if (!this->InitSkillScript())
	{
		return false;
	}
	if (!this->InitBuffScript())
	{
		return false;
	}
	if (!this->InitDungenNpcScript())
	{
		return false;
	}
	std::map<std::string, int> enumMap;
	enumMap.clear();
	this->GetEnumMap(enumMap);
	CScriptEnumMgr::GetObj()->Set(enumMap);
	this->Reset();
	return true;
}

// OFFSET: 0x006A9B21
// FUNCTION: fn_17216
void CScriptCompiler::Reset()
{
	if (m_compiler != NULL)
	{
		m_compiler->Release();
		delete m_compiler;
		m_compiler = NULL;
	}
}

// OFFSET: 0x006A9A0F
// FUNCTION: fn_17213
bool CScriptCompiler::InitTokenMap()
{
	if (!this->SetAsm(GetScriptFileName(SCRIPT_FILE_COMMON_ASM)))
	{
		return false;
	}
	if (!this->SetBin(GetScriptFileName(SCRIPT_FILE_COMMON_BIN)))
	{
		return false;
	}
	if (!this->LoadEnum(GetScriptFileName(SCRIPT_FILE_ENUM_SC), 0))
	{
		return false;
	}
	if (!this->LoadDef(GetScriptFileName(SCRIPT_FILE_ITP_DEF)))
	{
		return false;
	}
	if (!this->LoadDef(GetScriptFileName(SCRIPT_FILE_MOBNAME_DEF)))
	{
		return false;
	}
	if (!this->LoadDef(GetScriptFileName(SCRIPT_FILE_NPCSPR_DEF)))
	{
		return false;
	}
	if (!this->LoadDef(GetScriptFileName(SCRIPT_FILE_SKILL_DEF)))
	{
		return false;
	}
	if (!this->LoadV2())
	{
		return false;
	}
	this->Compelete();
	return true;
}

// OFFSET: 0x006A968C
// FUNCTION: fn_17210
bool CScriptCompiler::InitItemScript()
{
	if (!this->SetAsm(GetScriptFileName(SCRIPT_FILE_ITEM_ASM)))
	{
		return false;
	}
	if (!this->SetBin(GetScriptFileName(SCRIPT_FILE_ITEM_BIN)))
	{
		return false;
	}
	if (!this->Run(GetScriptFileName(SCRIPT_FILE_ITEM_SPECIAL_SC), 0))
	{
		return false;
	}
	this->Compelete();
	return true;
}

// OFFSET: 0x006A96DC
// FUNCTION: fn_17211
bool CScriptCompiler::InitNpcScript()
{
	if (!this->SetAsm(GetScriptFileName(SCRIPT_FILE_NPC_ASM)))
	{
		return false;
	}
	if (!this->SetBin(GetScriptFileName(SCRIPT_FILE_NPC_BIN)))
	{
		return false;
	}
	if (!this->Run(GetScriptFileName(SCRIPT_FILE_MOBDEF_SC), 0x1317f11))
	{
		return false;
	}
	std::deque<std::string> list;
	FILE* fp = fopen(GetScriptFileName(SCRIPT_FILE_NPC_LIST_TXT), "r");
	if (fp == NULL)
	{
		this->Error("Can't Open %s", GetScriptFileName(SCRIPT_FILE_NPC_LIST_TXT));
		return false;
	}
	NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\scriptcompiler.cpp", 227,
		"=========== Init NPC Script Start ===========");
	char line[256];
	while (true)
	{
		line[0] = 0;
		if (fgets(line, 256, fp) == NULL)
			break;
		char name[256] = { 0 };
		sscanf(line, "%s", name);
		if (name[0] != 0 && strncmp(name, "//", 2) != 0 && strncmp(name, "; ", 1) != 0)
		{
			list.push_back(g_pathDataNpc.SetFileName(name));
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\scriptcompiler.cpp", 254,
				(const char*)g_pathDataNpc.SetFileName(name));
		}
	}
	fclose(fp);
	NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\scriptcompiler.cpp", 257,
		"=========== Init NPC Script End ===========");
	for (std::deque<std::string>::iterator iter = list.begin(); iter != list.end(); iter++)
	{
		if (!this->Run((*iter).c_str(), 0))
		{
			return false;
		}
	}
	this->Compelete();
	return true;
}

// OFFSET: 0x006A999D
// FUNCTION: fn_17212
bool CScriptCompiler::InitSkillScript()
{
	if (!this->SetAsm(GetScriptFileName(SCRIPT_FILE_SKILL_ASM)))
	{
		return false;
	}
	if (!this->SetBin(GetScriptFileName(SCRIPT_FILE_SKILL_BIN)))
	{
		return false;
	}
	FILE* fp = fopen(GetScriptFileName(SCRIPT_FILE_SKILL_SPECIAL_SC), "r");
	if (fp == NULL)
		return true;
	fclose(fp);
	if (!this->Run(GetScriptFileName(SCRIPT_FILE_SKILL_SPECIAL_SC), 0))
	{
		return false;
	}
	this->Compelete();
	return true;
}

// OFFSET: 0x006A947E
// FUNCTION: fn_17208
bool CScriptCompiler::InitBuffScript()
{
	if (!this->SetAsm(GetScriptFileName(SCRIPT_FILE_BUFF_ASM)))
	{
		return false;
	}
	if (!this->SetBin(GetScriptFileName(SCRIPT_FILE_BUFF_BIN)))
	{
		return false;
	}
	FILE* fp = fopen(GetScriptFileName(SCRIPT_FILE_BUFF_SPECIAL_SC), "r");
	if (fp == NULL)
		return true;
	fclose(fp);
	if (!this->Run(GetScriptFileName(SCRIPT_FILE_BUFF_SPECIAL_SC), 0))
	{
		return false;
	}
	this->Compelete();
	return true;
}

// OFFSET: 0x006A94F0
// FUNCTION: fn_17209
bool CScriptCompiler::InitDungenNpcScript()
{
	CLoadDGScriptList dungeons;
	if (!dungeons.Load(".\\npcdata\\DungeonList.txt"))
	{
		return false;
	}
	// The count is tested before the first dungeon (base 0x6023ef): an empty DungeonList.txt compiles nothing.
	while (dungeons.GetCount() > 0)
	{
		std::list<std::string> scripts;
		const char* name = dungeons.GetList(scripts);
		char asmFile[128] = { 0 };
		char binFile[128] = { 0 };
		wsprintfA(asmFile, ".\\scriptbin\\%s.asm", name);
		wsprintfA(binFile, ".\\scriptbin\\%s.bin", name);
		this->SetAsm(asmFile);
		this->SetBin(binFile);
		while (scripts.size() != 0)
		{
			std::string script = scripts.front();
			scripts.erase(scripts.begin());
			this->Run(script.c_str(), 0);
		}
		this->Compelete();
		CDGNpcMgr::GetObj()->AddInstantMap(name);
		dungeons.GetNext();
	}
	return true;
}

// OFFSET: 0x006A9B83
// FUNCTION: fn_17218
bool CScriptCompiler::SetAsm(char* fileName)
{
	if (!m_compiler->SetAsm(fileName))
	{
		this->Error("Can't Set ASM, %s", fileName);
		return false;
	}
	return true;
}

// OFFSET: 0x006A9BB3
// FUNCTION: fn_17219
bool CScriptCompiler::SetBin(char* fileName)
{
	if (!m_compiler->SetBin(fileName))
	{
		this->Error("Can't Set BIN, %s", fileName);
		return false;
	}
	return true;
}

// OFFSET: 0x006A9AEE
// FUNCTION: fn_17215
bool CScriptCompiler::LoadEnum(const char* fileName, int verDate)
{
	if (!m_compiler->LoadEnum(fileName, verDate))
	{
		this->Error("Can't Load Enum or Old Version, %s", fileName);
		return false;
	}
	return true;
}

// OFFSET: 0x006A9ABE
// FUNCTION: fn_17214
bool CScriptCompiler::LoadDef(char* fileName)
{
	if (!m_compiler->LoadDef(fileName))
	{
		this->Error("Can't Load Def, %s", fileName);
		return false;
	}
	return true;
}

// OFFSET: 0x006A9B50
// FUNCTION: fn_17217
bool CScriptCompiler::Run(const char* fileName, int verDate)
{
	if (!m_compiler->Run(fileName, verDate))
	{
		this->Error("Can't Run or Old Version, %s", fileName);
		return false;
	}
	return true;
}

// OFFSET: 0x006A917E
// FUNCTION: fn_17204
void CScriptCompiler::Error(const char* str, ...)
{
	char buf[1024] = { 0 };
	va_list args;
	va_start(args, str);
	vsprintf(buf, str, args);
	va_end(args);
	MessageBoxA(NULL, buf, "SCRIPT COMPILER ERROR", MB_OK);
}

// OFFSET: 0x006A91E0
// FUNCTION: fn_17205
void CScriptCompiler::GetEnumMap(std::map<std::string, int>& enumMap) const
{
	m_compiler->GetEnumMap(enumMap);
}

// OFFSET: 0x006A9155
// FUNCTION: fn_17202
void CScriptCompiler::Compelete()
{
	m_compiler->Optimize();
	m_compiler->Release();
}
