// CPCProperty: a player's status and item powers, defences, flee, hit and
// attack motion time (CPC keeps a pointer to it at +0x2170).
#pragma once
class CPC;

class CPCProperty
{
public:
	// the members (base build PDB, 0x54 bytes)
	struct PCPROPERTY
	{
		int statusAttPower;
		int rhandPowerMin;
		int rhandPowerMax;
		int lhandPowerMin;
		int lhandPowerMax;
		int itemMPowerMin;
		int itemMPowerMax;
		int statusDef;
		int statusMagicPower;
		int statusMDef;
		int statusMPowerReduce;
		int criticalSuccess;
		int criticalDef;
		int basicAvoidance;
		int basicHit;
		int attackMotionTime;
		int notifyItemPower;
		int notifyItemMPower;
		int notifyItemDef;
		int notifyItemMDef;
	};
	CPC* m_pc;  // +0x0
	PCPROPERTY m_propertys;  // +0x4
	CPCProperty(CPC* in_cpOwner);
	void Reset();
	void UpdateStatusAttPower();
	void UpdateStatusDef();
	void UpdateStatusMagicPower();
	void UpdateStatusMagicDef();
	void UpdateStatusMagicPowerReduce();
	void UpdateCriticalSuccessValue();
	void UpdateCriticalDef();
	void UpdateAvoidableSucPerOnClient();
	void UpdateAttSucPercentOnClient();
	void UpdateAttackMotionTime();
	void UpdateItemAttPower();
	void UpdateItemMagicPower();
	void UpdateNotifyItemPower();
	void UpdateNotifyItemMPower();
	void UpdateNotifyItemDef();
	void UpdateNotifyItemMDef();
private:
	int GetAttackMotionTime_STD();
	int GetAvoidDecPercent();
	int GetBasicHitDecPercent();
};
