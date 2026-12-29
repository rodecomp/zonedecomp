// LTCG folds g_petDefaultValue, the one object (ZoneProcess2nd.cpp's in the base build), in for `this`, and passes
// CHECK_MINMAX's variable in eax and its limits in edx and esi, GetDefaultValue's kind in esi, IsPetEgg's item in eax.
#include <windows.h>
#include <stdio.h>
#include "PetDefaultValue.h"
#include "AegisChanges.h"


// OFFSET: 0x005667D7
// FUNCTION: fn_07398
void CHECK_MINMAX(int& value, int min, int max)
{
	if (value < min)
		value = min;
	else if (value > max)
		value = max;
}

// OFFSET: 0x00566691
// FUNCTION: fn_07394
CPetDefaultValue::CPetDefaultValue()
{
	m_array = new PET_INFO[MAX_PET_INFO];
}

// OFFSET: 0x005666E6
// FUNCTION: fn_07395
CPetDefaultValue::~CPetDefaultValue()
{
	if (m_array != NULL)
		delete[] m_array;
}

// OFFSET: 0x005668B3
// FUNCTION: fn_07403
bool CPetDefaultValue::Load(const char* const fileName)
{
	FILE* fp = fopen(fileName, "rt");
	if (fp == NULL)
		return false;

	int count = 0;
	char buf[256];
	while (fgets(buf, sizeof(buf), fp) != NULL)
	{
		if (lstrlenA(buf) < 3)
			continue;
		if (buf[0] == '/' && buf[1] == '/')
			continue;

		PET_INFO* info = &m_array[count];
		if (++count >= MAX_PET_INFO)
			return false;

		int special;
		if (sscanf(buf, "%d, %d,  %d, %d, %d, %d,  %d, %d,  %d, %d, %d, %d, %d", &info->iKind,
			&info->iCapturePercent, &info->iRIWF, &info->iRDWF, &info->iRD, &info->iRDWD, &info->iSIWF, &info->iSD,
			&special, &info->nAccID, &info->nFoodID, &info->nTrap, &info->nPetEgg) != 13)
		{
			--count;
			continue;
		}

		CHECK_MINMAX(info->iCapturePercent, 0, 100);
		CHECK_MINMAX(info->iRIWF, 1, 1000);
		CHECK_MINMAX(info->iRDWF, 1, 1000);
		CHECK_MINMAX(info->iRD, 1, 1000);
		CHECK_MINMAX(info->iRDWD, 1, 1000);
		CHECK_MINMAX(info->iSIWF, 1, 100);
		CHECK_MINMAX(info->iSD, 1, 100);
		info->iRDWF = -info->iRDWF;
		info->iRD = -info->iRD;
		info->iRDWD = -info->iRDWD;
		info->iSD = -info->iSD;
		info->bSpecialON = (special == 1);

		if (!m_table.insert(std::map<int, PET_INFO*>::value_type(info->iKind, info)).second)
			return false;
	}

	this->BuildSet();
	fclose(fp);
	return true;
}

// FOLDED: fn_00742
PET_INFO* CPetDefaultValue::GetDefaultValue(int kind)
{
	std::map<int, PET_INFO*>::iterator iter = m_table.find(kind);
	if (iter != m_table.end())
		return iter->second;
	return NULL;
}

// OFFSET: 0x00566891
// FUNCTION: fn_07402
int CPetDefaultValue::IsWearableItem(ITEMID accID, int kind)
{
	PET_INFO* info = this->GetDefaultValue(kind);
	if (info == NULL)
		return 0;
	if (accID != info->nAccID)
		return 0;
	return 1;
}

// OFFSET: 0x00566795
// FUNCTION: fn_07397
void CPetDefaultValue::BuildSet()
{
	for (std::map<int, PET_INFO*>::iterator iter = m_table.begin(); iter != m_table.end(); ++iter)
		m_petEggSet.insert(iter->second->nPetEgg);
}

// OFFSET: 0x00566863
// FUNCTION: fn_07401
int CPetDefaultValue::IsPetEgg(ITEMID ITID)
{
	std::set<int>::iterator iter = m_petEggSet.find(ITID);
	return iter != m_petEggSet.end();
}

// OFFSET: 0x005667EF
// FUNCTION: fn_07399
int CPetDefaultValue::GetPetEgg(const int in_Kind) const
{
	const std::map<int, PET_INFO*>::const_iterator iter = m_table.find(in_Kind);
	if (iter != m_table.end())
		return iter->second->nPetEgg;
	return 0;
}

// OFFSET: 0x00566822
// FUNCTION: fn_07400
int CPetDefaultValue::GetKindOfPetEgg(ITEMID in_ITID) const
{
	std::map<int, PET_INFO*>::const_iterator iter = m_table.begin();
	for (; iter != m_table.end(); ++iter)
		if (iter->second->nPetEgg == in_ITID)
			break;
	return iter != m_table.end() ? iter->second->iKind : 0;
}
