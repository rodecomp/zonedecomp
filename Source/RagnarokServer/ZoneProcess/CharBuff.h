// CCharBuff: a character's buff totals per parameter (CharBuff.cpp, base build PDB). The destructor is inline: the
// base build has it in a unit that destroys one. The constructor isn't known yet. Parameter names are ours.
#pragma once
#include "AegisBuilds.h"

class CCharacter;

class CCharBuff
{
public:
	struct CHAR_BUFF_STATUS
	{
		int flee;
		int atk;
		int mhpPercent;
		int mspPercent;
		int hit;
	};

	struct CHAR_BUFF_DAMAGED
	{
		int directSubPercent;
		int magicSubPercent;
	};

	struct CHAR_BUFF_HEAL
	{
		int hp_modifyPercent;
		int sp_modifyPercent;
	};

	struct CHAR_BUFF_ASPD
	{
		int plusAttackSpeedPercent;
	};

	struct CHAR_BUFF_IMMUNEMAGIC
	{
		int percent;
	};
	void Init(CCharacter* in_owner) { Reset(); m_owner = in_owner; }  // inlined in CPC::Init: the Reset stays virtual
	CCharBuff() { Reset(); }  // the base CActor constructor clears it
	~CCharBuff() { Reset(); }
	void UpdateParameterValue(unsigned short in_varID, __int64 in_value);
	int GetParameterValue(unsigned short in_varID);
	virtual void Reset();
private:
	friend class ESTATE_HALLUCINATIONWALK;  // EStateTypeInfo3rd1.cpp: m_immuneMagic
	friend class ESTATE_NPC_HALLUCINATIONWALK;
	friend class CActor;  // Actor.cpp: GetModifiedHealAmount and GetModifiedSPHealAmount read m_heal
	friend class CPC;  // PCMsg.cpp: OnMsgFromItemServer adds to m_heal.hp_modifyPercent
	friend class CNPC;  // NPC.cpp: GetParameterValue rolls m_immuneMagic.percent
	CCharacter* m_owner;
	CHAR_BUFF_STATUS m_status;
public:  // ours: the damage formulas read it
public:  // ours: the states change it
	CHAR_BUFF_HEAL m_heal;
private:
	CHAR_BUFF_ASPD m_aspd;
	CHAR_BUFF_IMMUNEMAGIC m_immuneMagic;
};
