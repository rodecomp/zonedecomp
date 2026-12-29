// CGVar: the zone's settings read at startup (RO.inf), a singleton (GVar.h, base build PDB).
#pragma once
#include "AegisBuilds.h"
#include "PCStuff.h"
#include <map>

class CGVar
{
	// the vftable is at +0
	int m_DBColumnSizeBodyItem;
	int m_DBColumnSizeCartItem;
	unsigned int m_valid_client_file_length;
	int m_character_data_save_interval_minute;
	bool m_bIsMaskPlayerNameBSI;
	bool m_bPartySharedBonus;  // +0x15: [SETTING] "party shared bonus", name ours
	std::map<unsigned short, short> m_unknown18;  // +0x18: made at 0x68d434; nothing that reads it is found, so the types are not known
	bool m_bFreeServer_Always_PK_in_Agit_Map;
	bool m_bAgainstServerSiegeWarfare;
	struct
	{
		int when_reassembly_time_out;
		int when_reassembly_invalid;
		int when_reassembly_modifyIMT_winsock;
		int when_reassembly_modifyIMT_gdi32;
		int when_reassembly_hackshield;
		int when_found_unknown_packet;
	} m_UserBlock;
	PERSONAL_INFO::CPersonalFactor m_WorldFactor;  // +0x34
	int m_AsyncDBThreadNum;  // +0x40
	bool m_bOK;
	int m_HSID;
	int m_IrMailExpireDay;
	int m_MIN_ZENY_ITEMLOG_EXECEXCHANGEITEM;  // +0x50
	float m_DenominatorData;
	bool m_bRestraintTrade;  // ASB6 +0x54: RO.inf [VERSION] "Restraint Trade" is 1 (name ours)
	int m_OptionRestrictions;  // +0x64: [ITEM] "Option Restrictions"
	int m_RecoverPenaltyOverweight;  // +0x68: [SETTING] "recover penalty overweight", percent, 70 at most
	int m_BeforeSiegeBlockMoveTime;  // +0x6c: [ETC] "BEFORE_SIEGE_BLOCKMOVE_TIME"
	static CGVar* m_cpSelf;
	bool Create();
	const bool isOK() const;
public:
	int GetDBColumnSizeBodyItem() const { return m_DBColumnSizeBodyItem; }
	int GetDBColumnSizeCartItem() const { return m_DBColumnSizeCartItem; }
	void SetWorldFactor(int exp, int death, int drop);
	int GetWorldExp() { return m_WorldFactor.m_nExp; }
	int GetWorldDeath() { return m_WorldFactor.m_nDeath; }
	int GetWorldDrop() { return m_WorldFactor.m_nDrop; }
	PERSONAL_INFO::CPersonalFactor& GetWorldFactor() { return m_WorldFactor; }  // not in the PDB: PCStuff reads it
	int GetAsyncDBThreadNum() const { return m_AsyncDBThreadNum; }
	unsigned int GetUsedMemoryBytes();
	bool IsAgainstServerSiegeWarfare() const { return m_bAgainstServerSiegeWarfare; }  // not in the PDB: CPCPacketHandler reads it
	int GetUserBlockUnknownPacket() const { return m_UserBlock.when_found_unknown_packet; }  // not in the PDB: CPCPacketHandler::DispatchPacket reads it
	bool IsFreeServerAlwaysPKInAgitMap() const { return m_bFreeServer_Always_PK_in_Agit_Map; }  // not in the PDB: CPC::IsTarget reads it
	friend class CPC;  // ours: CheckStateChange reads m_character_data_save_interval_minute
	friend class CNpcEvt;  // ours, and the next: the item broadcasts read m_bIsMaskPlayerNameBSI
	friend class CPCItemInventoryMgr;
	int GetHSID() { return m_HSID; }  // name ours
	int GetMIN_ZENY_ITEMLOG_EXECEXCHANGEITEM() { return m_MIN_ZENY_ITEMLOG_EXECEXCHANGEITEM; }
	static CGVar* GetObj() { return m_cpSelf; }
	static bool CreateInstance();
	static void DestoryInstance();
private:
	friend class C2ClientMgr;  // sets m_HSID when it creates the connection to the character server
	CGVar();
	virtual ~CGVar();
public:
	float GetDenominatorData() const { return m_DenominatorData; }  // not in the PDB: CPC::OnDead reads it
	bool IsRestraintTrade() const { return m_bRestraintTrade; }
	bool IsPartySharedBonus() const { return m_bPartySharedBonus; }
	int GetOptionRestrictions() const { return m_OptionRestrictions; }
	int GetRecoverPenaltyOverweight() const { return m_RecoverPenaltyOverweight; }
	int GetBeforeSiegeBlockMoveTime() const { return m_BeforeSiegeBlockMoveTime; }
};
