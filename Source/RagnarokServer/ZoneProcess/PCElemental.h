// CPCElemental (PCElemental.cpp, base build PDB, 8 bytes): the player's elemental (Sorcerer's summon). CPC keeps one
// at +0x554 (m_Elemental). Create_Before asks the DB to create it, Create_After calls the NPC when the DB answers,
// Load calls it again at log-on, Delete and Release dismiss it. elem51.
#pragma once
#include "AsyncDBWork/ElementalStuff.h"

class CPC;
class CElementalCreateADBWork;
namespace CSaveAllADBWorkStuff
{
	class CElementalData;
}
namespace CLogonPermitADBWorkStuff
{
	class CElementalData;
}

class CPCElemental
{
public:
	enum enumState
	{
		STATE_NONEXISTENT = 0,
		STATE_CREATE = 1,
		STATE_ACTIVE = 2,
	};
private:
	enumState m_State;  // +0x0
	unsigned long m_AID;  // +0x4: the elemental NPC's AID
public:
	void Init();
	enumState GetState() const { return m_State; }
	void SetState(const enumState in_State) { m_State = in_State; }
	bool Create_Before(CPC* in_cpPlayer, const ElementalStuff::enumKind in_Kind, const ElementalStuff::enumScale in_Scale,
		const int in_LifeTM, const int in_ReduceSPAmount);
	void Create_After(CPC* in_cpPlayer, const CElementalCreateADBWork* in_cpWork);
	void Delete(CPC* in_cpPlayer);
	void Load(CPC* in_cpPlayer, const CLogonPermitADBWorkStuff::CElementalData& in_Data);
	void GetSaveData(CPC* in_cpPlayer, CSaveAllADBWorkStuff::CElementalData& out_Data);
	void Release();
	unsigned long GetAID() const;
	// 0x52eb5c, called from CPC's constructor; m_AID stays unset until Init, as in the original
	CPCElemental();
	// the PDB's destructor is left implicit
};
