// SK_WL_EARTHSTRAIN: a Warlock skill's type information (base build PDB; SkillTypeInfo3rd1_Warlock.obj makes the functions declared
// here, the rest of the class comes with its other units).
#pragma once

#include "SkillTypeInfo2.h"
#include "CMyPoint.h"

class SK_WL_EARTHSTRAIN : public CSkillTypeInfo2
{
public:
	virtual void Init();
	int GetMaxMoveCellCnt(int in_SKLevel) const;
	int GetContinueAtkCnt(int in_SKLevel) const;
	virtual int OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int spCost, int postionData, MSGpar::CVar par4);
	int GetDirection(const CMyPoint& in_Pos, const CMyPoint& in_Target) const;
};
