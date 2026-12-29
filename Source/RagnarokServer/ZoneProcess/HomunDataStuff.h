// HomunDataStuff: a homunculus' data the zone saves (HomunDataStuff.h, base build PDB): its effect states and skills.
// Only what the rebuilt units use; its constructor, destructor and Init are in HomunDataSaveADBWork.cpp, as the base
// build has them.
#pragma once
#include <vector>
#include <map>
#include "AsyncDBWork/Effect3rd.h"

struct HO_SKINFO
{
	int level;
	int type;
	int count;
	unsigned long BlockUseTM;
	bool bDBupdateWhenLogout;

	// the base build's (inlined everywhere): `type` is left as it was
	HO_SKINFO() : level(0), count(0), BlockUseTM(0), bDBupdateWhenLogout(false) {}
};

namespace HomunDataStuff
{
	class CHomunData
	{
	public:
		bool m_bExist;
		std::vector<Effect3rd::tagEffect3rdDBFmt> m_EfstList;
		std::map<unsigned short, HO_SKINFO> m_Skill;

	public:
		// OFFSET: 0x006D6F58
		// FUNCTION: fn_18310
		virtual void Init()
		{
			m_bExist = false;
			m_EfstList.clear();
			m_Skill.clear();
		}
		bool isExist() const { return m_bExist; }

	public:
		CHomunData();
		virtual ~CHomunData();
	};
}
