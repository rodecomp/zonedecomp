#include "PC.h"
#include "PCBattleHomun.h"
#include "NpcHomun.h"

// OFFSET: 0x00592F13
// FUNCTION: fn_08543
CPCBattleHomun::CPCBattleHomun()
{
	this->Reset();
}

// OFFSET: 0x00592F50
// FUNCTION: fn_08544
CPCBattleHomun::~CPCBattleHomun()
{
}

// OFFSET: 0x00593048
// FUNCTION: fn_08546
void CPCBattleHomun::Reset()
{
	m_EfstList.clear();
	m_Skill.clear();
}

// OFFSET: 0x00593055
// FUNCTION: fn_08547
void CPCBattleHomun::SetHomunData(CNpcHomun* in_cpHomun)  // 0x593055
{
	if (in_cpHomun != NULL)
	{
		in_cpHomun->GetEffectData(m_EfstList);
		in_cpHomun->GetSkillData(m_Skill);
	}
}

// OFFSET: 0x00592FA6
// FUNCTION: fn_08545
void CPCBattleHomun::GetHomunDBFmt(CNpcHomun* in_cpHomun, HomunDataStuff::CHomunData& out_Data)
{
	if (in_cpHomun == NULL)
	{
		return;
	}
	out_Data.m_bExist = true;
	SetHomunData(in_cpHomun);
	out_Data.m_EfstList = m_EfstList;
	unsigned long now = timeGetTime();
	for (std::map<unsigned short, HO_SKINFO>::const_iterator iter = m_Skill.begin(); iter != m_Skill.end(); ++iter)
	{
		const int SKID = iter->first;
		HO_SKINFO info = iter->second;
		if (info.bDBupdateWhenLogout || info.BlockUseTM != 0)
		{
			out_Data.m_Skill[(const unsigned short)SKID] = info;
		}
	}
}
