// CNpcPet: a pet, a CNPC (0x844 bytes) that follows its owner, gets hungry and grows
// fond of the owner. Members and access as the base build's PDB declares them; the field names follow the 2005 draft
// (m_dbkey and m_ownerAID are its m_x438 and m_x43c).
#pragma once
#include "AegisBuilds.h"
#include "NPC.h"
#include "CPollTimer.h"

class CPC;
struct PET_INFO;
struct PET_PROPERTY;

class CNpcPet : public CNPC
{
	friend CCharacter* OwnerOfAsb7(CCharacter* in_cpCharacter);  // PC3rd1_Warlock.cpp
public:
	CNpcPet();
	virtual ~CNpcPet();
	virtual void OnProcess();
	virtual int GetSpeed();
	void ModifyFullness(int in_Fullness);
	void ModifyRelationship(int in_Relationship);
	void SendPetState(char in_Type, int in_Value);
	void MultiCastPetState(char in_Type, int in_Value);
	void ModifyAccessary(int in_ITID);
	int GetPetRG(int in_Relationship);
	int GetPetFG(int in_Fullness);
	int GetPerformanceNo(int in_Relationship);
	void OnTimerPet();
	void InitPetTimer(unsigned long in_Time);
	void SendPetProperty();
	void UpdateDB();
	void InitPetProperty(const PET_PROPERTY& in_Property);
	ITEMID GetPetFoodKind();
	void ModifyLocation(int in_xPos, int in_yPos);
	void OnRenamePet(char* in_Name);
	void OnPetMsg(CPC* in_cpOwner, int in_Msg, int in_Par);
	int IsWearable(ITEMID in_ITID);
	void ConvertInto_PET_PROPERTY(PET_PROPERTY& out_Property);
	bool UpdateDB_WithGID();
	void AddLog(int in_Type);
private:
	virtual void InitCore();
	CPC* GetOwner();
public:
	unsigned long GetOwnerAID() const { return m_ownerAID; }
	int m_renamed;  // +0x810
	int m_fullness;  // +0x814
	int m_relationship;  // +0x818
	PET_INFO* m_petInfo;  // +0x81c
	int m_dbkey;  // +0x820
	unsigned long m_ownerAID;  // +0x824
	int m_fullnessGrade;  // +0x828
	CPollTimer m_timerFullness;  // +0x82c
	CPollTimer m_timerHunger;  // +0x834
	CPollTimer m_timerDB;  // +0x83c
	CPollTimer m_timerState;  // ASB7 +0xba0, name ours: the pet's own states, every 350 ms
};

