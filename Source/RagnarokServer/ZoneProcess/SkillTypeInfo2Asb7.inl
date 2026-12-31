// CSkillTypeInfo2's data and the tables of the skill script in ASB7 (0x71b34d-0x71c821, 0x71e70c-0x71e974). The numbers in
// the log's lines are the exe's. Included by SkillTypeInfo2.cpp.

// OFFSET: 0x0071C3DE
// FUNCTION: fn_19987
bool IsValidLevel(int level)
{
	if (level >= 1 && level <= 10)
		return true;
	NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skill\\skilltypeinfo2.cpp", 0x2b, "[SkillTypeInfo] level %d", level);
	return false;
}

// OFFSET: 0x0071B7BD
// FUNCTION: fn_19967
CSkillTypeInfo2::~CSkillTypeInfo2()
{
	for (std::map<unsigned long, STRUCT_SK*>::iterator iter = m_infoMap.begin(); iter != m_infoMap.end(); ++iter)
		delete iter->second;
}

// OFFSET: 0x0071B34D
// FUNCTION: fn_19962
std::string CSkillTypeInfo2::GetSkillName() const
{
	return m_skillName;
}

// OFFSET: 0x0071B9F4
// FUNCTION: fn_19972
bool CSkillTypeInfo2::AddInfo(const int in_Type, STRUCT_SK* const in_pInfo)
{
	if (m_infoMap.find(in_Type) != m_infoMap.end())
	{
		NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skill\\skilltypeinfo2.cpp", 0x5e, "[SkillTypeInfo]  %s func(%d)", GetSkillName().c_str(), in_Type);
		return false;
	}
	m_infoMap[in_Type] = in_pInfo;
	return true;
}

// OFFSET: 0x0071C537
// FUNCTION: fn_19990
bool CSkillTypeInfo2::SetInfo(const int in_Type, const STRUCT_SK_INTVALUE& in_Info)
{
	const std::map<unsigned long, STRUCT_SK*>::iterator iter = m_infoMap.find(in_Type);
	if (iter != m_infoMap.end())
	{
		static_cast<STRUCT_SK_INTVALUE*>(iter->second)->value.SetValues(in_Info.value);
		return true;
	}
	STRUCT_SK_INTVALUE* const info = new(std::nothrow) STRUCT_SK_INTVALUE("unknown");
	if (info == NULL)
		return false;
	info->value.SetValues(in_Info.value);
	m_infoMap[in_Type] = info;
	return true;
}

// OFFSET: 0x0071C5FE
// FUNCTION: fn_19991
bool CSkillTypeInfo2::SetInfo(const int in_Type, const STRUCT_SK_STRINGVALUE& in_Info)
{
	const std::map<unsigned long, STRUCT_SK*>::iterator iter = m_infoMap.find(in_Type);
	if (iter != m_infoMap.end())
	{
		static_cast<STRUCT_SK_STRINGVALUE*>(iter->second)->value.SetValues(in_Info.value);
		return true;
	}
	STRUCT_SK_STRINGVALUE* const info = new(std::nothrow) STRUCT_SK_STRINGVALUE("unknown");
	if (info == NULL)
		return false;
	info->value.SetValues(in_Info.value);
	m_infoMap[in_Type] = info;
	return true;
}

// OFFSET: 0x0071C40F
// FUNCTION: fn_19988
STRUCT_SK* CSkillTypeInfo2::FindInfo(const unsigned long in_Type) const
{
	const std::map<unsigned long, STRUCT_SK*>::const_iterator iter = m_infoMap.find(in_Type);
	return iter != m_infoMap.end() ? iter->second : NULL;
}

// OFFSET: 0x0071BD42
// FUNCTION: fn_19980
STRUCT_SK* CSkillTypeInfo2::GetInfo(unsigned long tokenType) const
{
	const std::map<unsigned long, STRUCT_SK*>::const_iterator iter = m_infoMap.find(tokenType);
	if (iter != m_infoMap.end())
		return iter->second;
	if (0x2711 == tokenType || 0x2712 == tokenType || 0x2716 == tokenType)
		return NULL;
	if (0x2718 < tokenType && (tokenType <= 0x271a || (0x272c <= tokenType && tokenType <= 0x272f)))
	{
		static STRUCT_SK_INTVALUE defaultINTVALUE("unknown");
		NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skill\\skilltypeinfo2.cpp", 0xbb, "[SkillTypeInfo]  %s", GetSkillName().c_str());
		return &defaultINTVALUE;
	}
	NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skill\\skilltypeinfo2.cpp", 0xd0, "[SkillTypeInfo]  %s", GetSkillName().c_str());
	return NULL;
}

// OFFSET: 0x0071BC93
// FUNCTION: fn_19979
int CSkillTypeInfo2::GetHitPercent(int level)
{
	if (!IsValidLevel(level))
	{
		NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skill\\skilltypeinfo2.cpp", 0xd9, "[SkillTypeInfo]  %s", GetSkillName().c_str());
		return 100;
	}
	const std::map<unsigned long, STRUCT_SK*>::const_iterator iter = m_infoMap.find(0x2717);
	if (iter == m_infoMap.end())
		return 100;
	const STRUCT_SK_INTVALUE* const info = (STRUCT_SK_INTVALUE*)iter->second;
	if (info == NULL)
		return 100;
	return info->value.GetValue(level - 1);
}

// OFFSET: 0x0071BB77
// FUNCTION: fn_19976
int CSkillTypeInfo2::GetATKPercent(int level) const
{
	if (!IsValidLevel(level))
	{
		NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skill\\skilltypeinfo2.cpp", 0xeb, "[SkillTypeInfo]  %s", GetSkillName().c_str());
		return 100;
	}
	const std::map<unsigned long, STRUCT_SK*>::const_iterator iter = m_infoMap.find(0x2718);
	if (iter == m_infoMap.end())
		return 100;
	const STRUCT_SK_INTVALUE* const info = (STRUCT_SK_INTVALUE*)iter->second;
	if (info == NULL)
		return 100;
	return info->value.GetValue(level - 1);
}

// OFFSET: 0x0071BEC8
// FUNCTION: fn_19981
int CSkillTypeInfo2::GetIntValue(int type, int level) const
{
	if (!IsValidLevel(level))
	{
		NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skill\\skilltypeinfo2.cpp", 0xfd, "[SkillTypeInfo]  %s", GetSkillName().c_str());
		return 0;
	}
	const STRUCT_SK* const info = GetInfo(type);
	if (info == NULL || info->m_kind != STRUCT_SK::KIND_INTVALUE)
	{
		NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skill\\skilltypeinfo2.cpp", 0x105, "[SkillTypeInfo]  %s func:%d", GetSkillName().c_str(), type);
		return 0;
	}
	return static_cast<const STRUCT_SK_INTVALUE*>(info)->value.GetValue(level - 1);
}

// OFFSET: 0x0071BC8A
// FUNCTION: fn_19978
int CSkillTypeInfo2::GetData(int type, int level) const
{
	return GetIntValue(type, level);
}

// OFFSET: 0x0071C1BB
// FUNCTION: fn_19985
int CSkillTypeInfo2::GetSplashRange(int level)
{
	if (!IsValidLevel(level))
	{
		NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skill\\skilltypeinfo2.cpp", 0x115, "[SkillTypeInfo]  %s", GetSkillName().c_str());
		return 0;
	}
	const std::map<unsigned long, STRUCT_SK*>::iterator iter = m_infoMap.find(0x2716);
	if (iter == m_infoMap.end())
	{
		NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skill\\skilltypeinfo2.cpp", 0x11e, "[SkillTypeInfo]  %s", GetSkillName().c_str());
		return 0;
	}
	const STRUCT_SK_SPLASH* const info = (STRUCT_SK_SPLASH*)iter->second;
	if (info == NULL)
	{
		NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skill\\skilltypeinfo2.cpp", 0x126, "[SkillTypeInfo]  %s", GetSkillName().c_str());
		return 0;
	}
	return info->range.GetValue(level - 1);
}

// OFFSET: 0x0071C2B6
// FUNCTION: fn_19986
void CSkillTypeInfo2::GetSplashRange(int level, int& x, int& y)
{
	x = 0;
	y = 0;
	if (!IsValidLevel(level))
	{
		NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skill\\skilltypeinfo2.cpp", 0x135, "[SkillTypeInfo]  %s", GetSkillName().c_str());
		return;
	}
	const std::map<unsigned long, STRUCT_SK*>::iterator iter = m_infoMap.find(0x2716);
	if (iter == m_infoMap.end())
	{
		NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skill\\skilltypeinfo2.cpp", 0x13d, "[SkillTypeInfo]  %s", GetSkillName().c_str());
		return;
	}
	const STRUCT_SK_SPLASH* const info = (STRUCT_SK_SPLASH*)iter->second;
	if (info == NULL)
	{
		NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skill\\skilltypeinfo2.cpp", 0x145, "[SkillTypeInfo]  %s", GetSkillName().c_str());
		return;
	}
	x = info->range.GetValue(level * 2 - 2);
	y = info->range.GetValue(level * 2 - 1);
}

// OFFSET: 0x0071BC26
// FUNCTION: fn_19977
short CSkillTypeInfo2::GetAttackRange(int level)
{
	if (level <= 0 || !IsValidLevel(level))
		return m_attackRange;
	const std::map<unsigned long, STRUCT_SK*>::iterator iter = m_infoMap.find(0x271c);
	if (iter == m_infoMap.end())
		return m_attackRange;
	STRUCT_SK_INTVALUE* const info = static_cast<STRUCT_SK_INTVALUE*>(iter->second);
	return info->value.GetValue(level - 1);
}

// OFFSET: 0x0071C0F5
// FUNCTION: fn_19984
short CSkillTypeInfo2::GetSPCost(short level)
{
	if (0 == level)
		return 0;
	if (!IsValidLevel(level))
	{
		NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skill\\skilltypeinfo2.cpp", 0x155, "[SkillTypeInfo]  %s", GetSkillName().c_str());
		return 0;
	}
	const std::map<unsigned long, STRUCT_SK*>::const_iterator iter = m_infoMap.find(0x2721);
	if (iter == m_infoMap.end())
		return 0;
	const STRUCT_SK_INTVALUE* const info = (STRUCT_SK_INTVALUE*)iter->second;
	if (info == NULL)
		return 0;
	return info->value.GetValue(level - 1);
}

// OFFSET: 0x0071C040
// FUNCTION: fn_19983
short CSkillTypeInfo2::GetPreDelayTime(short level)
{
	if (!IsValidLevel(level))
	{
		NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skill\\skilltypeinfo2.cpp", 0x167, "[SkillTypeInfo]  %s", GetSkillName().c_str());
		return 0;
	}
	const std::map<unsigned long, STRUCT_SK*>::const_iterator iter = m_infoMap.find(0x2722);
	if (iter == m_infoMap.end())
		return 0;
	const STRUCT_SK_INTVALUE* const info = (STRUCT_SK_INTVALUE*)iter->second;
	if (info == NULL)
		return 0;
	return info->value.GetValue(level - 1) * 1000;
}

// OFFSET: 0x0071BF8B
// FUNCTION: fn_19982
short CSkillTypeInfo2::GetPostDelayTM(short level)
{
	if (!IsValidLevel(level))
	{
		NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skill\\skilltypeinfo2.cpp", 0x178, "[SkillTypeInfo]  %s", GetSkillName().c_str());
		return 0;
	}
	const std::map<unsigned long, STRUCT_SK*>::const_iterator iter = m_infoMap.find(0x2723);
	if (iter == m_infoMap.end())
		return 0;
	const STRUCT_SK_INTVALUE* const info = (STRUCT_SK_INTVALUE*)iter->second;
	if (info == NULL)
		return 0;
	return info->value.GetValue(level - 1) * 1000;
}

// OFFSET: 0x00402F43
// FUNCTION: fn_00152
std::string SkillTypeInfo::CIntArray::GetName() const
{
	return m_name;
}

// OFFSET: 0x0071B85D
// FUNCTION: fn_19968
int SkillTypeInfo::CIntArray::GetValue(const int in_Index) const
{
	if (in_Index >= 0 && in_Index < sizeof(m_value) / sizeof(m_value[0]))
		return m_value[in_Index];
	NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skill\\skilltypeinfo2.cpp", 0x1f4, "[SkillTypeInfo]  %s %d", GetName().c_str(), in_Index);
	return 0;
}

// OFFSET: 0x0071C6C8
// FUNCTION: fn_19992
void SkillTypeInfo::CIntArray::SetValue(const int in_Index, const int in_Value)
{
	if (in_Index >= 0 && in_Index < sizeof(m_value) / sizeof(m_value[0]))
	{
		m_value[in_Index] = in_Value;
		return;
	}
	NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skill\\skilltypeinfo2.cpp", 0x202, "[SkillTypeInfo]  %s", GetName().c_str());
}

// OFFSET: 0x0071BB2B
// FUNCTION: fn_19974
void SkillTypeInfo::CIntArray::SetValues(const CIntArray& in_Other)
{
	for (int i = 0; i < 10; ++i)
		m_value[i] = in_Other.m_value[i];
}

// FOLDED: fn_00152
std::string SkillTypeInfo::CIntArrayDouble::GetName() const
{
	return m_name;
}

// OFFSET: 0x0071B8C5
// FUNCTION: fn_19969
int SkillTypeInfo::CIntArrayDouble::GetValue(const int in_Index) const
{
	if (in_Index >= 0 && in_Index < sizeof(m_value) / sizeof(m_value[0]))
		return m_value[in_Index];
	NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skill\\skilltypeinfo2.cpp", 0x20d, "[SkillTypeInfo]  %s", GetName().c_str());
	return 0;
}

// OFFSET: 0x0071C734
// FUNCTION: fn_19993
void SkillTypeInfo::CIntArrayDouble::SetValue(const int in_Index, const int in_Value)
{
	if (in_Index >= 0 && in_Index < sizeof(m_value) / sizeof(m_value[0]))
	{
		m_value[in_Index] = in_Value;
		return;
	}
	NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skill\\skilltypeinfo2.cpp", 0x218, "[SkillTypeInfo]  %s", GetName().c_str());
}

// FOLDED: fn_00152
std::string SkillTypeInfo::CStringArray::GetName() const
{
	return m_name;
}

// OFFSET: 0x0071B92C
// FUNCTION: fn_19970
std::string SkillTypeInfo::CStringArray::GetValue(const int in_Index) const
{
	if (in_Index < 0 || in_Index >= sizeof(m_value) / sizeof(m_value[0]))
	{
		NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skill\\skilltypeinfo2.cpp", 0x223, "[SkillTypeInfo]  %s", GetName().c_str());
		return "";
	}
	return m_value[in_Index];
}

// OFFSET: 0x0071C7A0
// FUNCTION: fn_19994
void SkillTypeInfo::CStringArray::SetValue(const int in_Index, std::string in_Value)
{
	if (in_Index >= 0 && in_Index < sizeof(m_value) / sizeof(m_value[0]))
	{
		m_value[in_Index] = in_Value;
		return;
	}
	NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skill\\skilltypeinfo2.cpp", 0x22e, "[SkillTypeInfo]  %s", GetName().c_str());
}

// OFFSET: 0x0071BB4C
// FUNCTION: fn_19975
void SkillTypeInfo::CStringArray::SetValues(const CStringArray& in_Other)
{
	for (int i = 0; i < 10; ++i)
		m_value[i] = in_Other.m_value[i];
}

// FOLDED: fn_12164
std::string STRUCT_SK::GetName() const
{
	return m_name;
}

// OFFSET: 0x0071BA90
// FUNCTION: fn_19973
bool STRUCT_SK_EVENT::AddInfo(const int in_Type, STRUCT_SK* const in_pInfo)
{
	if (infoMap.find(in_Type) != infoMap.end())
	{
		NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skill\\skilltypeinfo2.cpp", 0x23b, "[SkillTypeInfo]  %s func(%d)", GetName().c_str(), in_Type);
		return false;
	}
	infoMap[in_Type] = in_pInfo;
	return true;
}

// 0x71e770: the map of the skill's level; an empty text and a line in the log without one
// OFFSET: 0x0071E770
// FUNCTION: fn_20019
std::string SK_ALL_MAPMOVE::GetMapName(const int in_Level)
{
	if (GetMaxLevel() < in_Level || in_Level <= 0)
	{
		NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skill\\skilltypeinfo_all.cpp", 0x65, "[SkillTypeInfo]  %s", GetSkillName().c_str());
		return "";
	}
	const STRUCT_SK_STRINGVALUE* const info = (STRUCT_SK_STRINGVALUE*)GetInfo(0x2730);
	if (info == NULL)
	{
		NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skill\\skilltypeinfo_all.cpp", 0x6d, "[SkillTypeInfo]  %s", GetSkillName().c_str());
		return "";
	}
	return info->value.GetValue(in_Level - 1);
}

// 0x71e871: each level has its own table for the position
// OFFSET: 0x0071E871
// FUNCTION: fn_20020
void SK_ALL_MAPMOVE::GetPos(short& x, short& y, const int in_Level)
{
	x = 0;
	y = 0;
	if (GetMaxLevel() < in_Level || in_Level <= 0)
	{
		NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skill\\skilltypeinfo_all.cpp", 0x7e, "[SkillTypeInfo]  %s", GetSkillName().c_str());
		return;
	}
	const STRUCT_SK_INTVALUE* pos = NULL;
	switch (in_Level)
	{
	case 1:
		pos = (STRUCT_SK_INTVALUE*)GetInfo(0x2719);
		break;
	case 2:
		pos = (STRUCT_SK_INTVALUE*)GetInfo(0x271a);
		break;
	case 3:
		pos = (STRUCT_SK_INTVALUE*)GetInfo(0x272c);
		break;
	case 4:
		pos = (STRUCT_SK_INTVALUE*)GetInfo(0x272d);
		break;
	case 5:
		pos = (STRUCT_SK_INTVALUE*)GetInfo(0x272e);
		break;
	}
	if (pos == NULL)
	{
		NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\skill\\skilltypeinfo_all.cpp", 0x8f, "[SkillTypeInfo]  %s", GetSkillName().c_str());
		return;
	}
	x = pos->value.GetValue(0);
	y = pos->value.GetValue(1);
}

// OFFSET: 0x0071E70C
// FUNCTION: fn_20014
const int SK_ALL_ODINS_POWER::GetATKValue(const int in_SKLevel)
{
	return GetIntValue(0x2719, in_SKLevel);
}

// OFFSET: 0x0071E748
// FUNCTION: fn_20017
const int SK_ALL_ODINS_POWER::GetMATKValue(const int in_SKLevel)
{
	return GetIntValue(0x271a, in_SKLevel);
}

// OFFSET: 0x0071E720
// FUNCTION: fn_20015
const int SK_ALL_ODINS_POWER::GetDEFValue(const int in_SKLevel)
{
	return GetIntValue(0x272c, in_SKLevel);
}

// OFFSET: 0x0071E75C
// FUNCTION: fn_20018
const int SK_ALL_ODINS_POWER::GetMDEFValue(const int in_SKLevel)
{
	return GetIntValue(0x272d, in_SKLevel);
}

// OFFSET: 0x0071E734
// FUNCTION: fn_20016
const int SK_ALL_ODINS_POWER::GetDelayTime(const int in_SKLevel)
{
	return GetIntValue(0x272e, in_SKLevel);
}
