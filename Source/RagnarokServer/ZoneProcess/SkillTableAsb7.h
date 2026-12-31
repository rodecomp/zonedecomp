// What the skill script leaves in a CSkillTypeInfo2, by token type (ASB7; the classes' names and bases are the exe's RTTI,
// the members' and functions' names ours unless ASB6 has them). ASB6 keeps plain structs; ASB7's know their kind and the
// name of their skill, and a level outside a table gives 0 and a line in the log instead of what lies behind it.
#pragma once

#include <map>
#include <string>
#include "StlWipe.h"

namespace SkillTypeInfo
{
class CIntArray  // 0x44
{
public:
	// OFFSET: 0x007199A8
	// FUNCTION: fn_19916
	explicit CIntArray(std::string in_Name) : m_name(in_Name) { for (int i = 0; i < 10; ++i) m_value[i] = 0; }
	// OFFSET: 0x00719E51
	// FUNCTION: fn_19927
	virtual ~CIntArray() {}
	std::string GetName() const;
	int GetValue(const int in_Index) const;  // 0x71b85d
	void SetValue(const int in_Index, const int in_Value);  // 0x71c6c8
	void SetValues(const CIntArray& in_Other);  // 0x71bb2b: not the name

private:
	std::string m_name;  // +0x4
	int m_value[10];  // +0x1c
};

class CIntArrayDouble  // 0x6c
{
public:
	// OFFSET: 0x007199FD
	// FUNCTION: fn_19917
	explicit CIntArrayDouble(std::string in_Name) : m_name(in_Name) { for (int i = 0; i < 20; ++i) m_value[i] = 0; }
	// OFFSET: 0x00719E96
	// FUNCTION: fn_19928
	virtual ~CIntArrayDouble() {}
	std::string GetName() const;
	int GetValue(const int in_Index) const;  // 0x71b8c5
	void SetValue(const int in_Index, const int in_Value);  // 0x71c734

private:
	std::string m_name;  // +0x4
	int m_value[20];  // +0x1c
};

class CStringArray  // 0x10c
{
public:
	// OFFSET: 0x00719A91
	// FUNCTION: fn_19919
	explicit CStringArray(std::string in_Name) : m_name(in_Name) {}  // 0x719a91
	// OFFSET: 0x00719F1D
	// FUNCTION: fn_19930
	virtual ~CStringArray() {}
	std::string GetName() const;
	std::string GetValue(const int in_Index) const;  // 0x71b92c
	void SetValue(const int in_Index, std::string in_Value);  // 0x71c7a0
	void SetValues(const CStringArray& in_Other);  // 0x71bb4c

private:
	std::string m_name;  // +0x4
	std::string m_value[10];  // +0x1c
};
}

struct STRUCT_SK  // 0x20
{
	enum enumKind { KIND_INTVALUE = 0, KIND_STRINGVALUE = 1, KIND_SPLASH = 2, KIND_HANDICAP = 3, KIND_EVENT = 4, KIND_NODAMAGE = 5 };

	// OFFSET: 0x00719AF3
	// FUNCTION: fn_19920
	STRUCT_SK(const int in_Kind, std::string in_Name) : m_kind(in_Kind), m_name(in_Name) {}  // 0x719af3
	virtual std::string GetName() const;  // 0x5fcd9e
	// OFFSET: 0x00719F7C
	// FUNCTION: fn_19931
	virtual ~STRUCT_SK() {}

	int m_kind;  // +0x4
	std::string m_name;  // +0x8: its skill's
};

struct STRUCT_SK_INTVALUE : public STRUCT_SK  // 0x64
{
	// OFFSET: 0x00719C5A
	// FUNCTION: fn_19923
	explicit STRUCT_SK_INTVALUE(std::string in_Name) : STRUCT_SK(KIND_INTVALUE, in_Name), value(in_Name) {}  // 0x719c5a
	// OFFSET: 0x0071A0E9
	// FUNCTION: fn_19934
	virtual ~STRUCT_SK_INTVALUE() {}
	SkillTypeInfo::CIntArray value;  // +0x20: by level
};

struct STRUCT_SK_STRINGVALUE : public STRUCT_SK  // 0x12c
{
	// OFFSET: 0x00719DCA
	// FUNCTION: fn_19926
	explicit STRUCT_SK_STRINGVALUE(std::string in_Name) : STRUCT_SK(KIND_STRINGVALUE, in_Name), value(in_Name) {}  // 0x719dca
	// OFFSET: 0x0071A218
	// FUNCTION: fn_19937
	virtual ~STRUCT_SK_STRINGVALUE() {}
	SkillTypeInfo::CStringArray value;  // +0x20
};

struct STRUCT_SK_SPLASH : public STRUCT_SK  // 0x90
{
	// OFFSET: 0x00719D40
	// FUNCTION: fn_19925
	explicit STRUCT_SK_SPLASH(std::string in_Name) : STRUCT_SK(KIND_SPLASH, in_Name), shape(0), range(in_Name) {}  // 0x719d40
	// OFFSET: 0x0071A1A8
	// FUNCTION: fn_19936
	virtual ~STRUCT_SK_SPLASH() {}
	unsigned char shape;  // +0x20: 1 a square, 2 x by y
	SkillTypeInfo::CIntArrayDouble range;  // +0x24
};

struct STRUCT_SK_HANDICAP : public STRUCT_SK  // 0xac
{
	// OFFSET: 0x00719BA8
	// FUNCTION: fn_19922
	explicit STRUCT_SK_HANDICAP(std::string in_Name) : STRUCT_SK(KIND_HANDICAP, in_Name), percent(in_Name), time(in_Name) {}  // 0x719ba8
	// OFFSET: 0x0071A05B
	// FUNCTION: fn_19933
	virtual ~STRUCT_SK_HANDICAP() {}
	unsigned char handicapType;  // +0x20
	SkillTypeInfo::CIntArray percent;  // +0x24
	SkillTypeInfo::CIntArray time;  // +0x68
};

struct STRUCT_SK_NODAMAGE : public STRUCT_SK  // 0x20
{
	// OFFSET: 0x00719CE0
	// FUNCTION: fn_19924
	explicit STRUCT_SK_NODAMAGE(std::string in_Name) : STRUCT_SK(KIND_NODAMAGE, in_Name) {}  // 0x719ce0
	// OFFSET: 0x0071A159
	// FUNCTION: fn_19935
	virtual ~STRUCT_SK_NODAMAGE() {}
};

// a skill event's data (OnUse, OnSuccess) by token type, itself kept in m_infoMap
struct STRUCT_SK_EVENT : public STRUCT_SK  // 0x28
{
	// OFFSET: 0x00719B40
	// FUNCTION: fn_19921
	explicit STRUCT_SK_EVENT(std::string in_Name) : STRUCT_SK(KIND_EVENT, in_Name) {}  // 0x719b40
	// OFFSET: 0x00719FC1
	// FUNCTION: fn_19932
	virtual ~STRUCT_SK_EVENT()
	{
		for (std::map<unsigned long, STRUCT_SK*>::iterator iter = infoMap.begin(); iter != infoMap.end(); ++iter)
			delete iter->second;
	}
	bool AddInfo(const int in_Type, STRUCT_SK* const in_pInfo);  // 0x71ba90: not when it has the type
	std::map<unsigned long, STRUCT_SK*> infoMap;  // +0x20
};
