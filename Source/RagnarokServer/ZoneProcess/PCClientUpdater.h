// CPCClientUpdater (PCClientUpdater.cpp, base build PDB): what a player's client is told. Partial: the members and
// functions the units with source use.
#pragma once
#include <vector>
#include "AegisBuilds.h"

class CPC;
class CCharacter;

class CPCClientUpdater
{
public:
	// --- svc44 additions ---
	friend class CAmpOnActorInit;
	CPCClientUpdater();
	virtual ~CPCClientUpdater();
	// --- end pc36 additions ---
	// --- pc33 additions ---
	friend class CPC;
	void SetMyOwner(CPC*);
	void Init();
	void SetAccountID(int);
	void SetCharacterID(int);
	void SetAccountName(const char*);
	void SetCharacterName(const char*);
	void SetAuthCode(int);
	void SetSendable(int sendable);
	void InitPosition(int, int, unsigned char);
	int IsMyArea(CCharacter*, int);
	int IsMyArea(CCharacter*, int, int);
	int AddSectionMgr();
	void RemoveSectionMgr();
	int IsNeighborhood(int, int, int, int, int*, int*);
	int MapMove(const char* mapName, short xPos, short yPos, unsigned long NID, int type);
	friend class CPCPacketHandler;
private:
	int MapMove_SameServer(const char*, short, short);
	int MapMove_OtherServer(int, const char*, short, short, unsigned long);
	bool MapMove_OtherServer_Part1(unsigned long, int);
public:
	void MapMove_OtherServer_Part2(unsigned long in_NID, int in_TargetSvrID);
	void RestartAfterDeath();  // 0x4ee8b1, name ours
	void OnDead(unsigned long in_KillerAID);  // PCClientUpdater.cpp, no source  // PCClientUpdater.cpp, no source
	void PCDataMoveToPVP();
	unsigned long GetAccountID();
	int GetAuthCode();
	unsigned long GetCharacterID();
	void SetParameterPointValue();
	void NotifyParameter(unsigned short in_VarID, __int64 in_Count);
	int GetParPointValue(char);
	void ReStart(unsigned long type);
	int IsSendable();
	void NotifyDisconnect();
	int GetSPHealVelocity();
	int GetHPHealVelocity();
	std::pair<int, int> GetStatusRaiseCost(int in_StatusID, int in_Count) const;  // 0x4eab30, name ours: points, new value
	int GetStatusUpgradeCost(int)const;
	void StopMove();
	void NotifyStopMove(bool);
	void NotifyStatuePlusInfo();
	void ReleaseEffectState();
	void RestartAtCampBase(unsigned long);
private:
	void UpdateCharacter(std::vector<CCharacter*>*);
	void OnClearDialog(int);
	void OnDialog(int, int, __int64);
	void OnDialog2(unsigned long, __int64, int, int);
	void OnWaitDialog(int);
	void OnWaitDialog2(int, int);
	void OnCloseDialog(int);
	void OnNavigationActive(__int64, int, int);
	void OnProgress(unsigned long, unsigned long);
	void OnPorgressCancel();
	void OnMenuList(int, int, __int64);
	void NotifyLongParameter(unsigned short, PARAMVALUE);
	void NotifyBan(unsigned long, int);
	void IncreaseJobPoint(short);
	void IncreaseSkillPoint(short);
	void ReqStatus();
	void NotifyUpdateInfo(CPC*);
	void NotifyMoveToNeighborCharacter();
	void OnWhisper(int, short, char*);
	void OnWhisper_2(int, short, char*);
	void OnWhisperAck(unsigned char);
	void OnUserCount(int);
	void OnChat(CCharacter*, int, char*);
	void NotifyStatusParameter(unsigned long, int, int);
	void NotifyRankingInfo(CPC*);
	void NotifySpiritsInfo(CPC*);
	void NotifySpriteChange(CPC*, int, PARAMVALUE);
	void AckStatusToGM(CPC*);
	void NotifyBattleFieldCampInfo(CPC*);
	void NotifyMillenniumShieldInfo(CPC*, short);
	void NotifyForceOfVanguardInfo(CPC*, short);
	void NotifyShieldInfo(CPC* other);
	void NotifyOptionalInfo(CPC*, int);
public:

	// the whole object, 0xc bytes (vptr, then these two): CPC's m_pcClientUpdater at +0xd80, m_pcItem at +0xd8c
	unsigned char m_disconnectType;  // +0x4: 0 player, 1 and 2 leaving the map or the server (MapMove_OtherServer_Part2 sets 1); Init clears it
	CPC* m_pc;  // +0x8: the owner; Init clears its error count
	void NotifyHPBar();  // 0x4ec1f8, name ours

	char m_HPBar;  // ASB7 +0xc, name ours: the HP in 1/20 the others were told last. Only the constructor sets it back, so
	               // the next player of a pooled CPC starts with the last one's, as in the target.
};
