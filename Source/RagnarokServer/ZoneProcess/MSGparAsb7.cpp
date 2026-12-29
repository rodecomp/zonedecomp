// The messages' extra parameter in ASB7 (0x4241f0-0x424434): the number of data kept by NDataTransferMgr. Function and
// struct names ours. A Get takes the data out; data of another size gives 0.
#include "stdafx.h"
#include "MSGpar.h"
#include "NDataTransferMgrAsb7.h"

#include "TestTrace.h"

// FOLDED: fn_00591
void TestTrace(CCharacter*, const char*, ...)
{
}

namespace MSGpar
{
// OFFSET: 0x004241F0
// FUNCTION: fn_01102
std::string GetStr(const CVar in_Var)
{
	const std::vector<unsigned char> data = NDataTransferMgr::GetObj()->Get(in_Var);
	return std::string(data.begin(), data.end());
}

// OFFSET: 0x00424242
// FUNCTION: fn_01103
INTS GetInts(const CVar in_Var)
{
	const std::vector<unsigned char> data = NDataTransferMgr::GetObj()->Get(in_Var);
	tagINTS value;
	if (data.size() == sizeof(value))
		memcpy(&value, &data[0], sizeof(value));
	else
	{
		value.first = 0;
		value.second = 0;
	}
	return value;
}

// OFFSET: 0x004242A9
// FUNCTION: fn_01104
int GetInt(const CVar in_Var)
{
	const std::vector<unsigned char> data = NDataTransferMgr::GetObj()->Get(in_Var);
	int value = 0;
	if (data.size() == sizeof(value))
		value = *(const int*)&data[0];
	return value;
}

bool GetBool(const CVar in_Var)
{
	const std::vector<unsigned char> data = NDataTransferMgr::GetObj()->Get(in_Var);
	bool value = false;
	if (data.size() == sizeof(value))
		value = *(const bool*)&data[0];
	return value;
}

// FOLDED: fn_01105
bool IsRG_STRIPWEAPON_BlockClientNotify(const CVar in_Var)
{
	const std::vector<unsigned char> data = NDataTransferMgr::GetObj()->Get(in_Var);
	bool value = false;
	if (data.size() == sizeof(value))
		value = *(const bool*)&data[0];
	return value;
}

// FOLDED: fn_01105
bool IsRG_STRIPSHIELD_BlockClientNotify(const CVar in_Var)
{
	const std::vector<unsigned char> data = NDataTransferMgr::GetObj()->Get(in_Var);
	bool value = false;
	if (data.size() == sizeof(value))
		value = *(const bool*)&data[0];
	return value;
}

// OFFSET: 0x004242EF
// FUNCTION: fn_01105
bool IsRG_STRIPARMOR_BlockClientNotify(const CVar in_Var)
{
	const std::vector<unsigned char> data = NDataTransferMgr::GetObj()->Get(in_Var);
	bool value = false;
	if (data.size() == sizeof(value))
		value = *(const bool*)&data[0];
	return value;
}

// FOLDED: fn_01105
bool IsRG_STRIPHELM_BlockClientNotify(const CVar in_Var)
{
	const std::vector<unsigned char> data = NDataTransferMgr::GetObj()->Get(in_Var);
	bool value = false;
	if (data.size() == sizeof(value))
		value = *(const bool*)&data[0];
	return value;
}

// FOLDED: fn_01105
bool IsSC_STRIPACCESSARY_BlockClientNotify(const CVar in_Var)
{
	const std::vector<unsigned char> data = NDataTransferMgr::GetObj()->Get(in_Var);
	bool value = false;
	if (data.size() == sizeof(value))
		value = *(const bool*)&data[0];
	return value;
}

// OFFSET: 0x00424335
// FUNCTION: fn_01106
CHARS GetChars(const CVar in_Var)
{
	const std::vector<unsigned char> data = NDataTransferMgr::GetObj()->Get(in_Var);
	tagCHARS value;
	if (data.size() == sizeof(value))
		value = *(const tagCHARS*)&data[0];
	else
	{
		value.first = 0;
		value.second = 0;
	}
	return value;
}

// OFFSET: 0x0042438B
// FUNCTION: fn_01107
CVar PutStr(const char* const in_cpStr)
{
	return NDataTransferMgr::GetObj()->Put((const unsigned char*)in_cpStr, (const unsigned char*)in_cpStr + strlen(in_cpStr));
}

// OFFSET: 0x004243AF
// FUNCTION: fn_01108
CVar PutInts(const int in_First, const int in_Second)
{
	tagINTS value;
	value.first = in_First;
	value.second = in_Second;
	return NDataTransferMgr::GetObj()->Put((const unsigned char*)&value, (const unsigned char*)(&value + 1));
}

// OFFSET: 0x004243D5
// FUNCTION: fn_01109
CVar PutInt(const int in_Value)
{
	int value = in_Value;
	return NDataTransferMgr::GetObj()->Put((const unsigned char*)&value, (const unsigned char*)(&value + 1));
}

// OFFSET: 0x004243F3
// FUNCTION: fn_01110
CVar PutBool(const bool in_Value)
{
	bool value = in_Value;
	return NDataTransferMgr::GetObj()->Put((const unsigned char*)&value, (const unsigned char*)(&value + 1));
}

// OFFSET: 0x00424411
// FUNCTION: fn_01111
CVar PutChars(const char in_First, const char in_Second)
{
	tagCHARS value;
	value.first = in_First;
	value.second = in_Second;
	return NDataTransferMgr::GetObj()->Put((const unsigned char*)&value, (const unsigned char*)(&value + 1));
}
}
