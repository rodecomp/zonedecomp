// CITP: an item's type information (the item's base class; base build PDB). Partial: the virtual functions up to GetClass
// (vt+0x3c), the ones the units in source call; the signatures of the others are not known yet.
#pragma once

class CITP
{
public:
	virtual void Init();
	virtual int GetType();
	virtual int GetAttackValue();
	virtual int GetDefence();
	virtual int GetLocation();
	virtual int IsApparel();
	virtual int PlusDexValue();
	virtual int PlusStrValue();
	virtual int PlusIntValue();
	virtual int PlusLukValue();
	virtual int PlusAgiValue();
	virtual int PlusVitValue();
	virtual int GetMagicDefence();
	virtual int GetStatus();
	virtual int GetAttRange();
	virtual short GetClass();
};
