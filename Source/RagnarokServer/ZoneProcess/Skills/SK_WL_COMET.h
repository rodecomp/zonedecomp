// SK_WL_COMET: a Warlock skill's type information (base build PDB; SkillTypeInfo3rd1_Warlock.obj makes the functions declared
// here, the rest of the class comes with its other units).
#pragma once

#include "SkillTypeInfo2.h"

class CPC;

class SK_WL_COMET;
int Match22Comet(SK_WL_COMET* comet, int level);

class SK_WL_COMET : public CSkillTypeInfo2
{
	int GetMATKPercentArea1(int in_SKLevel) const;
	int GetMATKPercentArea2(int in_SKLevel) const;
	int GetMATKPercentArea3(int in_SKLevel) const;
	friend int Match22Comet(SK_WL_COMET* comet, int level);  // the match22 stand-in
	int GetMATKPercentArea4(int in_SKLevel) const;
public:
	int GetMATKPercent(int in_SKLevel, int in_Area) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	CPC* GetHelper(CPC* in_cpCaster, int in_SPCost) const;
private:
	virtual int OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int spCost, int postionData, MSGpar::CVar par4);
};
