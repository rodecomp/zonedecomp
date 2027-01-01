// CPC (PC.cpp, base build PDB): a player character. Partial: the members the units with source read, at their
// offsets; the rest is opaque here.
#pragma once
#include <winsock2.h>  // before NODBCHandler.h's windows.h (SaveAllADBWork.h), as the units with source include it
#include "Actor.h"
#include "AegisBuilds.h"
#include "../../common/JobNames.h"
#include "ExpVar.h"
#include "PCStore.h"
#include "HostPathFinder.h"
#include "PCClientUpdater.h"
#include <memory>

#include "PCPacketHandler.h"
#include "PCItem.h"
#include "HuntingList.h"
#include "TimeList.h"
#include "CPubScheduler.h"
#include "PCItemInventoryMgr.h"
#include "PCBattleMercenary.h"
#include "PCBattleHomun.h"
#include "PCBattle.h"
#include "PCStuff.h"
#include "PCSkill.h"
#include "CHPAmount.h"
#include "CSPAmount.h"
#include "WARP_POSITION.h"
#include "HomunDataStuff.h"
#include "AsyncDBWork/Effect3rd.h"
#include "AsyncDBWork/SaveAllADBWork.h"
#include "InventoryType.h"
#include "VariableSKcastingTMvar.h"
#include "FixedSKcastingTMvar.h"
#include "CRACE_INFO.h"
#include "CPollTimer.h"
#include "BATTLEFIELDINFO.h"
#include "ATTACK_INFO.h"
#include "CCSAuth2.h"
#include "CollideInfo.h"
#include "OptionInfo.h"
#include "ENEMY_INFO.h"
#include "PKInfo.h"
#include "CharBuff.h"
#include "PCPasswordInfo.h"
#include "PCDisappearAmount.h"
#include "PCHireItemCtrl.h"
#include "PCMannerPoint.h"
#include "MobileEvent.h"
#include "EFFECTIVE_INFO.h"
#include "fatsovector.h"
#include "CAutoSpellVar.h"
#include "CRACE_INFO.h"
#include "AMOUNT_INFO.h"
#include "PropTM_Info.h"
#include "HEAL_REGULARLY_INFO.h"
#include "AUTO_ACT_ITEMINFO.h"
#include "CCollection.h"
#include "AUTO_ACT_ITEMSCRIPT.h"
#include "TARGET_ATTACKED_BUFF.h"
#include "SKILL_AUTOSPELL.h"
#include "_SKILL_ACTIVE_INFO.h"
#include "SKILL_HANDICAP.h"
#include "AUTOSPELL_MAGIC.h"
#include <list>
#include <map>
#include <set>
#include <string>
#include <map>
#include <deque>
#include <list>
#include <tuple>
#include <vector>
class CPC;
class CNpcElemental;
class CAsyncMonopolyProcess;
class CElementalCreateADBWork;
class CNpcMercenary;
class CNpcHomun;
class CNPC;
class IVItEquipItem;
class CItemDBFmtBuffer;
class CAsyncStream;
class CPCProperty;
class CNpcPet;
class CPacketHandler;
class CZGuildInfo;
#include "CASH_BUY_ITEM.h"
#include "CReassemblyPacketMgr.h"
struct CZ_SELL_ITEM;
struct ENEMY_INFO;
struct EQUIPSLOTINFO;
struct MAKABLEITEM_INFO;
struct PACKET_CZ_ACK_CASH_PASSWORD;
struct PACKET_CZ_ACK_STORE_PASSWORD;
#include "tagShortCutKey.h"
struct PosInfo;
struct SKILLATTACK_MSG;

// PalmStrikeInfo (base build PDB, 8 bytes): a palm strike waiting on its target (CPC's m_palmstrikeList, keyed by
// the time it hits; CPC::CheckPalmStrike reads the members).
#include "AmountValue.h"

struct PalmStrikeInfo
{
	unsigned long AID;  // the target
	int level;
};
struct MSG_TYPE4_FIVEDWORD;
struct MSG_TYPE5_SIXDWORD;
struct MSG_TYPE1_TWODWORD;
struct WARPPORTAL_INFO;
struct CHARINFO_TO_CHARACTERDB;
struct CHARINFO_EX2;
struct Request;
struct REPAIRITEM_INFO;  // pkt33
struct MSG_TYPE_SKILLDATA;
namespace CSaveAllADBWorkStuff
{
	class CElementalData;
}

namespace AsyncMonopolyProcess { enum enumType { TYPE_NONE = 0 }; }  // the other values come with its unit

namespace RODEX_SYSTEM { class NpcMailDetail; }

// CPC's parts (base build PDB), partial: their size and the members the units with source call
#include "PCElemental.h"  // CPCElemental


#include "CPCQuestEvent.h"
#include "MacroDetector/CPCMacroDetector.h"  // ASB7
#include "CDynamicNpcMgr.h"  // ASB7
#include "Achievement/CPCAchievementMgr.h"  // ASB7
#include "Achievement/CAchievementMgr.h"  // ASB7

// EXCHANGEITEM_INFO (base build PDB): who a player trades with
struct EXCHANGEITEM_INFO
{
	unsigned long AID;
	int isPermited;
	int isConcluded;
	bool isExchanging;  // name ours: from the other's yes (0x47f23f) to the end or the cancelling: no automatic feeding
};

// _LOTTO_NUMBERS (base build PDB): a player's lotto numbers. LottoDB.h defines the type for CLottoDB's signatures
// with other field names (Index, Number), so CPC's copy has its own name here; the layout is the same (28 bytes).
struct CPCLottoNumbers
{
	bool isLoadedFromDB;
	int numbers[6];
};

// CharacterInfo (base build PDB, 0x454 bytes)
struct CharacterInfo
{
	CharacterInfo();
	unsigned long roomID;
	int accountID;
	int characterID;
	int speed;
	int plusCartspeed;
	int AuthCode;
	int isSendable;
	int mapID;  // +0x1c
	int GuildID;
	int GroupID;
	int isGroupMaster;
	short NotifyPositionX;  // +0x2c
	short NotifyPositionY;
	unsigned long GroupExpOption;  // +0x30
	int PartyItemPickupRule;
	int PartyItemDivisionRule;
	CExpVar exp;  // ASB6 +0x3c, 8 bytes
	unsigned char Party;  // +0x40: tagParty
	bool bOpenEquipmentWin;
	short font;  // +0x42 (CFontShopMgr)
	int money;  // +0x44
	CJobExpVar jobexp;  // ASB6 +0x4c, 8 bytes
	int joblevel;  // +0x4c
	int isWhisperAcceptable;
	int virtue;
	int honor;
	int PKhonor;
	int plusMaxHP;  // +0x60
	int MHP_Percent;
	int plusMaxSP;
	int MSP_Percent;
	short jobpoint;  // +0x70
	short sxPos;  // +0x72
	short syPos;  // +0x74
	short targetxPos;
	short targetyPos;
	short StrAmount;  // +0x7a
	short AgiAmount;
	short VitAmount;
	short IntAmount;
	short DexAmount;
	short LukAmount;  // +0x84
	int ATKPercent;  // +0x88
	int DEFPercent;
	short ArcherDex;  // +0x90
	int plusAttRange;  // +0x94
	int recvBytes;
	int sendBytes;
	int IsLockOnMode;  // +0xa0
	unsigned long targetAID;
	short job;  // +0xa8
	short clevel;
	short sppoint;
	short head;
	short bodyStyle;  // CPC+0xafc, name ours: the body's clothes (parameter 209)
	PARAMVALUE weapon;  // CPC+0xb00: the weapon, and in the upper half the shield (+0xb04)
	short accessory;
	int shoes;  // +0xb8
	short headpalette;
	short bodypalette;
	short accessory2;  // +0xc0
	short accessory3;
	short cookMastery;
	short headDir;
	unsigned char sex;  // +0xc8
	char characterName[24];
	char accountName[24];
	char partyID[24];
	char mapName[16];  // +0x111
	char targetMapName[16];
	char restartMapName[16];  // +0x131
	unsigned char Str;  // up to 130, so read unsigned
	unsigned char Agi;
	unsigned char Vit;
	unsigned char Int;
	unsigned char Dex;
	unsigned char Luk;
	char StrP;  // +0x147
	char AgiP;
	char VitP;
	char IntP;
	char DexP;
	char LukP;
	char xSize;  // +0x14d
	char ySize;
	unsigned char haircolor;
	int extAttPower;  // +0x150
	int plusDEF;  // +0x154 (PDB: extItemDefPower)
	int extMagicAtkPercent;
	int extMagicDefPower;
	int extDodgePercent;  // +0x160
	int criPercent;
	int hitPercent;
	int extAttMPower;  // +0x170
	int isNeverBreakArmor;
	int isNeverBreakWeapon;
	int attackDamageWeapon[2];  // +0x17c
	int attackDamageArmor[2];
	int modifyDamge_BOW[2];  // ASB6, name ours: the same with a bow only (AddBowAttackDamage)
	int noDispel;
	int HPdrain[2];  // +0x238
	int SPdrain[2];
	int magicImmune;  // +0x248
	int noJamstone;
	int reflectPercent;
	int perfectDamage;
	int hasteAttack;  // +0x258
	int reinCarnation;
	int reduceSpellCastTime;
	int splashRange;
	int reducePostDelay;
	int classInfo[21];  // CPC+0xc1c: CLASS_INFO[7] (0x4ae2c3)
	int plusAttackSpeed;  // +0x2e8
	int investigateCount;
	int guidedAttackPercent;
	int changeMonPercent;
	float extDEFPercent;  // +0x2f8
	float extMDEFPercent;
	int DEFFluctuation;
	int MDEFFluctuation;
	int neverDie;  // +0x308
	int MATKPercent;
	int MDEFPercent;
	char LastOpenMailFromName[24];  // +0x318
	int HPDrain_100;  // +0x440
	short deadCount;
	short m_Body;
	short robe;  // +0x448
	int m_nChrSlotChangeCnt;  // +0x44c
	int m_nCharNameChangeCnt;
	// names ours
	int titleID;  // ASB7 CPC+0xcc8: the achievement title over the name (packet 0xa2e); saved as ExtendValue
	float tolerFactor;  // +0xccc: 1.2 for the Summoner jobs, else 1; the logon sets it, 0x48ae89 and 0x48ce4f read it
	bool bCallConfig;  // +0xcd0: may be called by a recall skill (packet 0x2d8, type 1)
	bool bPetAutoFeeding;  // +0xcd1 (type 2)
	bool bHomunAutoFeeding;  // +0xcd2 (type 3)

	void Init();  // PC.cpp

	int AddMoney(int in_Money);  // PC.cpp
};

// CharacterTimeInfo (base build PDB, 0x68 bytes)
struct CharacterTimeInfo
{
	unsigned long SpeedMount;
	unsigned long connectedTime;
	unsigned long clientLocalConnectTime;
	unsigned long TotalUsingTime;
	int HPAcceleration;  // +0x10
	int SPAcceleration;
	unsigned long lastPacketArrivedTime;
	unsigned long LastHPPlusTime;
	unsigned long LastSPPlusTime;  // +0x20
	unsigned long HPLastHealTime;
	unsigned long SPLastHealTime;
	unsigned long AttReqLastTime;
	unsigned long LastAttackedTime;  // +0x30
	unsigned long LastCharInfoSaveTime;
	unsigned long lastMannerTime;
	unsigned long lastPKMannerTime;
	unsigned long DamageNoMotionTime;  // +0x40
	unsigned long SightRange;
	unsigned long SightplusAttackPower;
	unsigned long PlusDefencePowerInAcolyte;
	unsigned long HPPartyNotifyTime;  // +0x50
	unsigned long LastNPCEventAnswerTime;
	unsigned long LastClientTime;
	int ChangeSpeed;
	int ChangeSpeedTime;  // +0x60
	unsigned long HSvrAliveTime;
};

// PLUSSTATUS_BYJOB (base build PDB, 0x18 bytes)
struct PLUSSTATUS_BYJOB
{
	int Str;
	int Int;
	int Dex;
	int Agi;
	int Luk;
	int Vit;
};

// PARTNER_INFO (base build PDB, 0x20 bytes)
struct PARTNER_INFO
{
	int bMarried;
	unsigned long partnerGID;
	char partnerName[24];
};

// FAMILY_INFO (base build PDB, 0x60 bytes)
struct FAMILY_INFO
{
	int familyIndex;
	int bMarried;
	short expOption;
	unsigned long father;  // +0xc
	char fatherName[24];
	unsigned long mother;  // +0x28
	char motherName[24];
	unsigned long baby;  // +0x44
	char babyName[24];
	SYSTEMTIME babyTime;  // ASB7 +0x60, name ours: when the baby came (script GetBabyDays)
};

// PVPINFO (base build PDB, 0xc bytes)
struct PVPINFO
{
	int WinPoint;
	int LosePoint;
	int Point;
};

class CPC : public CActor
{
	// --- pc62 additions ---
	// --- end pc62 additions ---
	// --- pcmsg58 additions ---
	// --- end pc56 additions ---
	// --- pc60 additions ---
public:
	// --- end splash52 additions ---
	// --- svc45 additions ---
	friend class CAmpLogonPermit;  // the log-on fills the character and calls its private loaders
	friend class CAmpOnActorInit;
	// --- end formula46 additions ---
	// --- formula48 additions ---
	friend class CNPCFormula_PhysicsSupport;  // calls CPC's private handlers and m_packetHandler (NPCFormula_PhysicsSupport.cpp)
	friend class CPCFormula_SkillAttackSupport;  // calls CPC's private GetAttackFinalDamage
	// --- end pkt36 additions ---
	// --- pkt33 additions ---
	friend class CPCPacketHandler;  // calls CPC's private handlers (MoveItem, PetAct, SetGameGuard...)
	friend class CPCItemInventoryMgr;
	friend class CPCFriendClass;  // the Kagerou/Oboro skill handlers read CPC's privates (PCUpperExtended_Kagerou_Oboro.cpp)
	friend class CPCBattle;  // calls CPC's private IsMovableAround (PCBattle.cpp)
	friend class CPCClientUpdater;  // calls CPC's private IsShareEnable, OnSgDevil, DisableAllCommand, OnIncCarry2, OnDead
	friend class CNPCUpdater;  // calls CPC's private GetMyPetObject
	friend class CPCFormula_PhysicsSupport;  // calls CPC's private IsAttackHit, OnDamagedWeapon (PCFormula_PhysicsSupport.cpp)
	friend class CPCFormula_CommonSupport;  // calls CPC's private OnUseSkill, OnDamagedWeapon (formula48)
	friend class CPCFormula_MagicSupport;  // calls CPC private GetRandomRefinePower (PCFormula_MagicSupport.cpp)
	// --- end pkt33 additions ---
	// --- pkt35 additions ---
	// --- end pkt35 additions ---
	// --- PC.cpp's functions (pc32: the base build's declarations, from its PDB names) ---
	// --- end PC.cpp's functions ---
	// in other units (no source; the base build's declarations, from its PDB names)
	enum enumDisconnectStep
	{
		DISCONNECTSTEP_NONE = 0,
		DISCONNECTSTEP_ARRANGE = 1,
		DISCONNECTSTEP_ASYNCDB_SAVE_REQUEST = 2,
		DISCONNECTSTEP_ASYNCDB_SAVE_WAIT = 3,
		DISCONNECTSTEP_ASYNCDB_SAVE_COMPLETE = 4,
		DISCONNECTSTEP_COMPLETE = 5,
		DISCONNECTSTEP_REMOVE = 6,
	};
	virtual int ModifyVariableSKcastingTM(int, int);
	virtual void VariableSKcastingTMPropertyAmountAdd(std::tr1::shared_ptr<SKcastingTMvarStuff::CItem>&);
	virtual void VariableSKcastingTMPropertyPermillAdd(std::tr1::shared_ptr<SKcastingTMvarStuff::CItem>&);
	virtual void VariableSKcastingTMPropertyAmountRemove(const SKcastingTMvarStuff::CIdentity&);
	virtual void VariableSKcastingTMPropertyPermillRemove(const SKcastingTMvarStuff::CIdentity&);
	virtual int ModifyFixedSKcastingTM(int, int);
	virtual void FixedSKcastingTMPropertyAmountAdd(std::tr1::shared_ptr<SKcastingTMvarStuff::CItem>&);
	virtual void FixedSKcastingTMPropertyPermillAdd(std::tr1::shared_ptr<SKcastingTMvarStuff::CItem>&);
	virtual void FixedSKcastingTMPropertyAmountRemove(const SKcastingTMvarStuff::CIdentity&);
	virtual void FixedSKcastingTMPropertyPermillRemove(const SKcastingTMvarStuff::CIdentity&);
	bool AsyncMonopolyProcess();
	AsyncMonopolyProcess::enumType GetAsyncMonopolyProcessType()const;
	bool SetAsyncMonopolyProcess(std::tr1::shared_ptr<CAsyncMonopolyProcess>);
	std::string GetStoreName();  // 0x43b5ca, name ours
	virtual const char* GetNamePtr() const;
	int GetMapID();
	void ForceMapMove_To_RestartMap();  // PC.obj, no source
	int GetDisconnectStep() const { return m_DisconnectStep; }  // name ours
	void AsyncSaveBodyItem();
	void AsyncSaveCart();
	void AsyncSaveCharacterInfo(int);
	void AsyncLoadStore(bool in_isSizeOnly, int in_StoreNumber, std::string in_StoreName);  // 0x48082b
	void AsyncLoadGuildStore();  // the guild storage's functions have no names in the PDB: ours
	void AsyncSaveGuildStore(bool in_bAfterCloseStore);
	void WriteGuildStoreLog(IVItItem* in_pItem, int in_Action);
	void WritePlayerLog(const char* in_Name, const char* in_Value);
	void ReqGuildStoreLog(int in_Param2);
	void CloseGuildStore(bool in_bTimeOver);
	void OnCM_NOTIFY_STOREDITEM();
	void AsyncSaveStore(bool);
	void AsyncLoadCart(bool in_bCartOn);
	void AsyncSaveALL_AFTER_ACTION_NONE();
	void AsyncSaveALL_AFTER_ACTION_ANYTIME();
	void AsyncSaveALL_AFTER_ACTION_XXX();
	void AsyncDBComplete_LoadCart(int, unsigned const char*, int);
	void GetStoreItemDBFormat(CItemDBFmtBuffer&);
	void GetDBInfo(int, CHARINFO_TO_CHARACTERDB&);
	IVItItem* SearchItemByUniqueIdentityNum(enumInventoryType, __int64);
	void TransferSKILLtoPARTYmember(CCharacter* const, int, int, int, int, int);
	virtual int GetAdditionalSkillSPCost(int);
	int GetCountOfMyNameItem(int);
	CPC();
	virtual ~CPC();
	void Init(CAsyncStream*, unsigned long);
	int OnProcess();
	virtual unsigned long GetAccountID();
	// inline setters for the values the character database delivers (names ours)
	void SetHP(int in_HP) { CHPAmount& amount = m_HPAmount; amount = in_HP < 0 ? 1 : in_HP; }
	void SetMoney(int in_Money) { m_characterInfo.money = in_Money < 0 ? 0 : in_Money; }
	char* GetAccountName();  // ASB6 0x43caf7; name ours
	void SetAttackSpeed(const int in_ASPD);  // ASB6 0x45b65b; name ours
	virtual int OnMsg(CCharacter* sender, CCharacter* receiver, unsigned long msgID, int par1, int par2, int par3,
		MSGpar::CVar par4);  // PCMsg.cpp
	virtual int GetParameterValue(unsigned short, int&);
	virtual PARAMVALUE GetParameterValue64(unsigned short id);  // 0x48a534
	virtual void UpdateParameterValue(unsigned short, PARAMVALUE);
	virtual int GetBodyItemCount(ITEMID, int&);
	virtual int UpdateBodyItemCount(ITEMID, int, bool);
	virtual IVItItem* UpdateBodyItemCountByNPC(ITEMID, int, bool);
	// CCharacter's and CActor's pure virtual functions (their bodies come with its unit)
	virtual void InsertCommand(COMMAND_QUEUE* command);
	virtual void DisableCommand(unsigned long);
	virtual void CheckCommandQueue();
	virtual COMMAND_QUEUE* SearchCommand(unsigned long);
	virtual int IsMyArea(CCharacter*, int);
	virtual int IsTarget(CCharacter*, unsigned long);
	virtual int GetScale();
	virtual void OnMsgFromItemServer(unsigned long par1, CITZMsg* msg);  // PCMsg.cpp
	__int64 GetLoginKey();  // 0x48b2e2, name ours
	void ClearLottoNumbers();  // 0x59aaa8, name ours
	void SetLoginKey(const __int64& key);  // 0x4a02c8, name ours
	int GetItemCount(ITEMID);  // 0x48874f
	int GetEquipItemCount(ITEMID, int&);
	int IsDisconnectable();
	void GetAttackLastTime(long&);
	void SetAttackLastTime(long);
	void GetLastAttackedTime(long&);
	void SetLastAttackedTime(long);
	int AddExWhisperList(const char*);
	int DeleteExWhisperList(const char*);
	void SettingWhisperState(int);
	void GetWhisperList(int&, char*, int);
	int SearchWhisperList(const char*);
	void MulticastDestroyRoom();
	void RoomNewEntry(unsigned long);
	void MulticastRoomNewEntry(unsigned long);
	int IsSendable();
	int IsLockOnMode();
	void SetLockOnMode(int);
	unsigned long GetTargetAID();
	void SetTargetAID(unsigned long);
	void CancelLockOnMode();
	CPacketHandler* GetPacketHandler();
	void Reset();
	virtual unsigned long GetState();
	void SetState(unsigned long);
	unsigned long GetRoomID();
	void SetRoomID(unsigned long);
	int isNotifyPosition(short, short);
	int isPartyMaster() const { return m_characterInfo.isGroupMaster; }
	void NotifyPositionToParty(short, short);
	void NotifyPositionToGuild(short, short);
	void NotifyHpToParty(unsigned long, int, int)const;
	void NotifyParameter(unsigned long in_VarID, __int64 in_Count);  // PC.cpp, no source
	unsigned long GetCharacterID();
	const char* GetCharacterName() const { return m_characterInfo.characterName; }
	virtual void SkillUseAck(unsigned short, unsigned short, bool, unsigned char);
	int GetJob() { return m_characterInfo.job; }
	int GetLevel() { return m_characterInfo.clevel; }  // inlined in the original, our name
	int GetCategoryFirstJob();
	static int GetCategorySecondJob(int);
	static int GetCategoryThirdJob(const int in_Job);  // 0x487cb8
	int GetCategoryThirdJob() { return GetCategoryThirdJob(m_characterInfo.job); }
	void ChangeJob(int);
	void ChangeJobAfter(int, int, int);
	int GetSP();
	void DrainDamage(int);
	int GetNormalAttackPower(CCharacter* in_cpTarget, const int in_CalculateType, int in_Kind, unsigned short in_SKID, short in_SKLevel,
		int in_Property, bool in_isRange);  // 0x57bfe7: every caller passes the 2 itself
	int GetNormalAttackPower(CCharacter* in_cpTarget, int in_Kind, unsigned short in_SKID, short in_SKLevel, int in_Property, int in_isRange)
	{
		return GetNormalAttackPower(in_cpTarget, 2, in_Kind, in_SKID, in_SKLevel, in_Property, in_isRange != 0);
	}
	short GetAttPowerOnClient();
	short GetAttackSuccessPercent(CCharacter*, const int, int);  // PCFormula_Physics.obj
	short GetRefiningAttPower(int);
	short GetRefiningAttPowerOnClient();
	int GetItemDef(int, int);
	int GetStatusDef();
	short GetAttSucPercentOnClient();
	int GetAvoidableSucPerOnClient();
	int GetPlusAvoidableSucPerOnClient();
	virtual int GetWeaponProperty(int, int);
	void ReqItemIdentify(short);
	void ReqItemCompositionList(short);
	void ReqItemComposition(short, short);
	void ReqItemRepair(const REPAIRITEM_INFO&);  // PCBattle.cpp or another unit, no source
	void ReqWeaponRefine(short);  // idem
	virtual int IsDamageMotionPossible();
	virtual int IsRightProperty(int);
	int IsMovable();
	virtual int IsAvoidable(int, int, int);
	bool IsAvoidableImpl(int, int, bool);
	short GetAttackCount(bool&);
	int IsAttackable(unsigned short);
	int IsPickable();
	int IsSkillUsable(unsigned short);
	int IsSkillEnable(int, int, CCharacter*);
	bool IsSkillEnable(int in_SKID, int in_Level , int in_xPos , int in_yPos);  // 0x44541a: for a skill on the ground
	int IsSitable();
	int IsCritical(CCharacter* target, int v);  // PCFormula_Physics.obj
	virtual int IsLucky();
	void AddTouchNPCList(unsigned long);
	// OFFSET: 0x00561EDF
	// FUNCTION: fn_07308
	int IsTouchableState(unsigned long in_NAID)  // 0x561edf
	{
		for (std::list<unsigned long>::iterator iter = m_touchNPCList.begin(); iter != m_touchNPCList.end(); ++iter)
		{
			if (*iter == in_NAID)
				return 0;
		}
		return 1;
	}
	short GetCriticalSuccessValue();
	int GetPlusAttRange();
	virtual void SetEffectStateTimeInfo(unsigned long, int);
	void SetBodyStateTimeInfo(unsigned long, unsigned long, int);
	void SetInvincibleTimeInfo(unsigned long, int);
	virtual bool GetInvincibleTimeInfo(int);
	int GetSpeed();
	int GetAttackHasteValue1();
	int GetAttackHasteValue2();
	int GetAttackSlowValue();
	int GetMoveHasteValue1();
	int GetMoveHasteValue2();
	int GetMoveSlowValue();
	int GetBodyMaxItemWeight();
	int GetBodyMaxItemSize() { return (short)(m_pcitemInventoryMgr.m_BodyItemExtendSize + 100); }
	int GetCartMaxItemWeight();
	int GetBodyItemWeight();
	int IsMyPartyMember(unsigned long);
	int IsPKModeON();
	int IsRightForm(int, int, int, int);
	void ChangePKMode(bool);
	void InformAttFailureForDistance(unsigned long, short, short);
	virtual void SetEffectState(int);
		void Act_EFST_KAAHI();  // PC.obj, no source
	int Act_EFST_DWARNING(CCharacter* attacker);  // PC2_2_1_.cpp
	int Act_EFST_DBLOCK(CCharacter* attacker, int isRangeAttack);  // PC.obj, no source
	int Act_EFST_KAUPE();  // PC.obj, no source
	virtual void ResetHealthState(short);
	void ReductionPredelay(int&);
	IVItEquipItem* GetEquipItem(unsigned long);
	int IsThirdJob() const  // inline in the original
	{
		const unsigned short job = m_characterInfo.job;
		return job >= JT_RUNE_KNIGHT && job <= JT_MADOGEAR_B;
	}
	__int64 GetHealAmount(CCharacter* in_cpTarget, short in_SKLevel, unsigned short in_SKID);  // 0x4e1e83 uses the 64 bits
	short ModifyDamage(CCharacter* attacker, int& damage, int isRangeAttack, int type, unsigned long& aid,
		unsigned short skill, short level);  // PC.obj, no source
private:
	void ModifyDamage_EFST_DEVOTION(CNpcMercenary* const merc, int& damage, unsigned long& aid, int a, int b,
		unsigned short skill);  // PC.obj, no source
public:
	int AttackByAutoSpell(unsigned long in_AID, char in_isRangeAttack);  // 0x4a5ff3
	bool AttackByTripleAttack(unsigned long in_AID);  // 0x57b9b3, name ours
	void CastFallingStar();  // 0x57bafb, name ours
	virtual void ModifyAttackPowerByEffective(CCharacter* target, int type, int& power);  // PC2_2(1).cpp, last vtable slot
	void SetSpellCasting(unsigned short, short);
	unsigned short GetSpellCasting() const { return m_pcSkill.m_spellCastingSKID; }
	int IsUsableCellforWaterSkill(int, int);
	void NotifyDevotionList();
	void NotifyRecoveryValue(int in_Type, int in_Amount, int in_Max);  // PC.cpp, no source
	void NotifyRecoveryValue2(int in_Type, int in_Amount, int in_Max);  // no source
	CNPC* SummonMobBySkill(int, int, int, int, int);
	void UpdateCreatedMobCount(int in_job, int in_count);  // PC.obj, no source
	void DelSpecialZoneList();  // PC2_2(1).cpp
	void NotifyUseSkill(unsigned short, unsigned long, unsigned long, AEGIS_USESKILL_LEVEL, bool);
	short GetDexValue();
	short GetStrValue();
	short GetIntValue();
	short GetLukValue();
	short GetAgiValue();
	short GetVitValue();
	short GetDefaultDexValue();
	short GetDefaultStrValue();
	short GetDefaultIntValue();
	short GetDefaultLukValue();
	short GetDefaultAgiValue();
	short GetDefaultVitValue();
	short GetDexPlusValue();
	short GetStrPlusValue();
	short GetIntPlusValue();
	short GetLukPlusValue();
	short GetAgiPlusValue();
	short GetVitPlusValue();
	int IsMCStoreOpen();
	int IsWarpPossible();
	int IsValid() { return m_isValid; }
	virtual int GetEffectState();
	int GetAvoidableSuccessPercent();
	int GetStatusAttPower();  // the callers don't widen it (0x57970d, 0x57e4d4)
	int GetItemAttPower(int a, int b, int c);  // PC.obj, no source
	short GetMagicAttMaxPowOnClient();
	short GetMagicAttMinPowOnClient();
	int GetItemMagicDef();
	int GetStatusMagicDef();
	int GetMagicAttackFinalDamage(CCharacter* in_cpTarget, int in_Percent, int in_HitPercent, unsigned short in_SKID,
		int in_Property);
	void HealStatus(int);
	void NotifyActionFailure(unsigned long);
	void NotifyArrowEquiped(unsigned short);
	CITP* GetITPEquipedWeapon();
	int ConsumeItem(ITEMID, int, IVItItem*, short);
	int ConsumeItemForSkill(ITEMID, int);
	int ConsumeJamstone(ITEMID, int, int);
	int ConsumeEquipedArrow(short);
	unsigned long GetGroupIDIFexpShare();
	int GetMaxHP();
	short GetMaxSP();
	int GetAttackMotionTime();  // idem
	int GetAttackedMotionTime();
	void PurchaseItemFromMCStore(unsigned long, int, char*, unsigned long);
	void SelectDealType(unsigned long, unsigned char);
	void PurchaseItem(int, char*);
	void SellItem(std::vector<CZ_SELL_ITEM, std::allocator<CZ_SELL_ITEM> > const&);
	void ReqExchangeItem(unsigned long);
	void AckReqExchangeItem(unsigned char);
	void AddExchangeItem(short, int);
	void ConcludeExchangeItem();
	void CancelExchangeItem();
	virtual void Send(int, const char*);
	bool Send2(const unsigned char*, const int);
	void ForceSend(int, char*);
	void OnDispatchClientRequest(Request*);
	void ParseDBFmtStoreItemData(int, unsigned const char*, int, const std::string);
	void ParseDBFmtGuildStoreItemData(int, const unsigned char*);
	void ReqMakingItem(MAKABLEITEM_INFO*);
	void AddMoney(int);
	void DeleteMoney(int);
	int GetMoney() { return m_characterInfo.money; }
	bool IsAddableMoney(__int64);
	void OnReqItemListFromMCStore(unsigned long);
	void NotifyMCStore(unsigned long);
	void CancelMCStore();
	double GetAttackDistance();
	void NotifyAttackRange();
	int ChkGndSkillDurability();
	void OnResetStat();
	// Status points (names ours). The worn items' effects end before a change and start again after it.
	std::pair<int, int> GetStatusLowerRefund(unsigned short in_StatusID, int in_Count) const;  // 0x48b564: points, new value
	void LowerStatus(unsigned short in_StatusID, int in_Count);  // 0x4a05f4, item server command 0x2ff
	void OnResetSkill3rd();
	void OnResetSkill3rdAfter();
	virtual void ResetEffectState(int);
	void InitEnemyInfo();
	void InsertEnemyInfo(ENEMY_INFO*);
	void UpdateEnemyInfo();
	ENEMY_INFO* SearchEnemyInfo(unsigned long);
	virtual int IsInitingState();
	bool IsInvincibleTime();
	unsigned long GetLastSendTime() { return m_lastSendTime; }
	void PingSend();
	// inline in the original (declared by its PDB, no function of their own in the exe)
	unsigned long GetDisconnectTime() const { return m_DisconnetTime; }
	CAsyncStream* GetStream() { return m_asyncStream; }
	CharacterInfo* GetCharacterInfo() { return &m_characterInfo; }  // inline in the original
	void UpdateBattleFieldRespawnPoint2(short in_xPos, short in_yPos)
	{
		m_battleFieldInfo.xPos2 = in_xPos;
		m_battleFieldInfo.yPos2 = in_yPos;
	}
	void UpdatePVPWinPoint(int);
	void SetPVPRanking(int);
	void MulticastEffect(int);
	CNPC* CallMonster(int, int, int, const char*, const char*, int, int, int);
	void CallPet(IVItEquipItem*);
	void RemovePet();
	int GetPetRelationship();
	int IsPetActive();
	void SetParameterValue(unsigned short, int);
	void OnEmotion(int);
	int IsGuildMaster(int);
	// The battlefield's entry queues, 0x45a06b to 0x45a9df (names ours): requests to the inter server, answers to the client
	bool IsOnNormalMap() const;
	void ReqEntryQueueApply(const std::string in_Queue, short in_Type);
	void NotifyEntryQueueApply(const std::string in_Queue, int in_Ranking);
	void AckEntryQueueApply(unsigned char in_Result, const std::string in_Queue);
	void ReqEntryQueueCancel(const std::string in_Queue);
	void AckEntryQueueCancel(unsigned char in_Result, const std::string in_Queue);
	void ReqEntryQueueRanking(const std::string in_Queue);
	void NotifyEntryQueueAdmission(const std::string in_Queue);
	void ReplyEntryQueueAdmission(unsigned char in_Reply, const std::string in_Queue);
	void AckEntryQueueAdmission(unsigned char in_Result, const std::string in_Queue);
	void NotifyLobbyAdmission(const std::string in_Queue, const std::string in_Lobby);
	void ReplyLobbyAdmission(unsigned char in_Reply, const std::string in_Queue, const std::string in_Lobby);
	void AckLobbyAdmission(unsigned char in_Result, const std::string in_Queue, const std::string in_Lobby);
	bool IsLowLevelSiegeJob();
	std::pair<bool, int> TK_JUMPKICK(int in_SKLevel, int in_HitCount, int percent, CCharacter* target, int xPos, int yPos);
	int GetGDID();
	int IsMyAgitCase();
	int ModifyMoney(int);
	int IsAlly(unsigned long);
	int IsMyGuildMember(CCharacter*, int);
	int GetDamagedItemNum();
	void RepairDamagedItem();
	int GetEventNo() const { return m_eventNo; }
	int IsBadGuy();
	void OnEnableItemMove(int);
	void OnDisableItemMove();
	void ChangeItemMoveCount(bool);
	void AddEquipmentEffect(int in_Key, unsigned short in_Effect);  // names ours: ASB6 0x45b4bd, 0x45b572, 0x43b66b
	void RemoveEquipmentEffect(int in_Key, unsigned short in_Effect);
	size_t GetEquipmentEffectCount() const { return m_equipmentEffects.GetCount(); }
	// OFFSET: 0x004EA89E
	// FUNCTION: fn_05367
	std::vector<unsigned short> GetEquipmentEffects() { return m_equipmentEffects.GetEffects(); }
	int IsItemMovable();
	void ServerMove();
	void TakeOffEquip(unsigned long in_Location) { m_pcitemInventoryMgr.TakeOffEquip(in_Location); }
	void CheckWeaponState();
	void OnMakeCouple(unsigned long);
	void SetCoupleInfo(unsigned long, unsigned long, const char*, const char*, const _SYSTEMTIME&, bool);
	void SetPartnerInfo(unsigned long, const char*);
	char* GetGuildName();
	int GetGuildSkillLevel(unsigned short);
	void SetEffectByGospel(CCharacter* target);  // PC2_2(1).cpp
	void GetBackwardPosition(int in_xPos, int in_yPos, int in_Dir, int in_Distance, PosInfo& out_Pos);  // ASB6 0x446c8d, name ours
	void ResetEffectByGospel(int val);  // PC2_2(1).cpp
	virtual void OnShowEffect(int);
	virtual void OnShowEffect3(int, __int64);
	virtual void OnShowScript(const char*);
	void SendServerWhisper(const char* in_Text , ...);
	void SendServerText(const char* in_Text);  // 0x49e920; this and the next two: GMCommandsAsb7.cpp, names ours
	void TestUnpackSummonItem(const int in_ITID, const int in_Count, const bool in_isToDB);  // 0x4990f6
	void TestUnpackPackage(const int in_ITID, const int in_Count, const bool in_isToDB);  // 0x4991dd
	bool IsMaxZeny(int);
	bool CheckZeny(int);
	int IsMaxCount(int, int);
	bool IsMaxWeight(int, int);
	bool GetMEventZenyName(int, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
	bool GetMEventItemName(int, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
	bool GetMEventItemID(int, int&);
	bool GetMEventZeny(int);
	bool GetMEventItem(int, int&, short&);
	bool ReqNpcCreateGuild(char*);
	bool Divorce();
	void NotifyDivorce(unsigned long, char*);
	void DeleteMarriagering();
	int IsInventoryRemainCount(int, int);
	void InitMobileEvent();
	void PCDataMoveToPVP();
	int IsBaby()const;
	void OnMakeFamily(unsigned long, unsigned long);
	void OnDeleteCoupleAfter();
	void OnMakeCoupleAfter(unsigned long, const _SYSTEMTIME&);
	void OnMakeFamilyAfter(int, unsigned long, unsigned long);
	void OnDeleteFamilyAfter();
	void SetFamilyInfo(int, unsigned long, unsigned long, unsigned long, const char*, const char*, const char* , SYSTEMTIME in_BabyTime);
	int MoveForward(unsigned long, int&, int&, int, int, int);  // PC2_2(1).cpp
	void SetReadyMotion(int);  // PC2_2(1).cpp (public in the base: ?SetReadyMotion@CPC@@QAEXH@Z)
	int IsCrazyKiller();
	int IsGiveExpToCrazyKiller();
	int IsPossibleToGetExp();
	void ProcessPKInfo();
	int SavePKInfo();
	int UpdatePKInfo(CPC*, CPC*);
	void SetPKInfo(int, int, char*, char*, int);
	void SetKillerSystem();
	void NotifyPKInfo();
	void GetPKInfo();
	void CheckPalmStrike();
	void NotifyAttackAction(CCharacter* attacker, CCharacter* sender, CCharacter* target, int damage,
		int insertCommand);  // PC.obj, no source
	void NotifySkillAction(CCharacter* attacker, CCharacter* sender, CCharacter* target, int damage, short count,
		short level, unsigned short skill, int in_unknown = 0);
	virtual void OnNotifySkillAction(CCharacter* attacker, CCharacter* sender, CCharacter* target, PARAMVALUE damage, short count,
		short level, unsigned short skill, int in_unknown)
	{
		NotifySkillAction(attacker, sender, target, (int)damage, count, level, skill, in_unknown);
	}
	virtual void OnProcessEffectATK(CCharacter* in_cpTarget, int in_damage, int in_isRangeAttack, int in_flag, int in_unknown);  // 0x49c73e
	virtual bool IsPushable(int in_Flag);  // 0x504dc3
	virtual void OnThirdJobSkillAttackToCharacter(unsigned short in_SKID, int in_TargetAID, MSG_TYPE_SKILLDATA* in_pMsg, MSGpar::CVar in_Var);
	virtual void OnThirdJobSkillOperateToCharacter(unsigned short in_SKID, int in_TargetAID, MSG_TYPE_SKILLDATA* in_pMsg, MSGpar::CVar in_Var);
	virtual void OnThirdJobSkillToGround(unsigned short in_SKID, MSG_TYPE_SKILLDATA* in_pMsg, MSGpar::CVar in_Var);  // 0x4a04b3
	char* GetRestartMapName();
	int IsSkillEnableMapProperty(int);
	void OnAckStorePassword(PACKET_CZ_ACK_STORE_PASSWORD&);
	void OnAckCashPassword(PACKET_CZ_ACK_CASH_PASSWORD&);
	bool GetLotto(int, int&);
	bool SetLotto(int, int, int, int, int, int);
	int PutInventoryBinaryItem(char*, int);
	void SetLastOpenMailName(char*);
	void ResetItemScriptEvent();
	bool IsStatusFixed() const;
	void OnMapMoved();
	// INLINED
	void CancelBuyingStore() { m_pcitemInventoryMgr.CancelBuyingStore(); }
	// INLINED
	void ResetGivenEfst() { m_givenEfst.Reset(); }
	virtual void ReduceSPByUseSkill(int);
	virtual bool IsExistItem(int, int, bool);
	virtual bool ConsumeItemByUseSkill(int, int, bool);
	virtual int GetAttackFinalDamage(ATTACK_INFO*);
private:
	int GetAttackFinalDamage(CCharacter* in_cpTarget, int in_Position, int in_SkillProperty, int in_PlusATTPowerPercent,  // (other unit: PCBattle.cpp?)
		int in_PlusATTSuccessPercent, int in_CalculateType, int in_IsRangeAttack, unsigned short in_SKID, short in_SKLevel);
public:
	virtual int GetModifiedTargetItemDEF(CCharacter*);
private:
	virtual int GetModifiedTargetItemMDEF2(CCharacter*);
public:
	virtual int GetModifiedTargetItemMDEF(CCharacter*);
	void ApplyExtraDEF(int&, CCharacter*);  // PCFormula_Physics.obj
	virtual void ApplyExtraMDEF(int& io_Value);
	virtual bool SetEffective(int index, int time, int val1, int val2, int val3, bool isSendClient , bool in_isEnter = false, int in_TotalMS = -1);  // PC2_2(1).cpp
	virtual void ResetEffective(int index, int defaultValue);  // PC2_2(1).cpp
	virtual bool IsGroundEffective(int, int&, bool&);
	virtual void ProcessGroundEffective(int, int, bool);
	virtual void SetOnShowEFST(int);
	virtual void SetOffShowEFST(int);
	virtual void OnChangeStatusAmount(int, unsigned short, unsigned long, int);
	virtual void NotifyStatusAmount(unsigned short, int);
	bool IsDeadState();
	void SendNPCCashPoint(unsigned long, int, int);
	void InsertCashPointItem(ITEMID in_ITID, short in_Count, const std::pair<int, int> in_Used, const std::pair<int, int> in_Cash,
		const std::pair<int, int> in_Point);  // 0x42d0ed, CPCTaiwan.cpp
	void SendPacketToPartyInMap(int, char*, bool);
	void SendPacketToPartyInMapOuterRange(int, char*);
	void NotifyEquipItemDamaged(unsigned short);
	int GetPlusPowerOfItem(unsigned long in_VarType) { return m_pcitemInventoryMgr.GetPlusPowerOfItem(in_VarType); }  // inlined everywhere
	short GetSkillLevel(unsigned short in_SKID, int in_bTotal) { return m_pcSkill.GetSkillLevel(in_SKID, in_bTotal); }
	virtual short GetHealthState();
	virtual short GetBodyState();
	virtual char GetCampID();
	virtual void SetCampID(char);
	void SetBattleFieldInfo(char, short, short, bool);
	void MoveToBattleFieldRespawnPoint(short, unsigned long);
	bool NotifyHPToBattleFieldCamp(unsigned long, int, int, const char*);
	void BroadcastHP();
	void BroadcastHP(unsigned long, int, int);
	void ClearDevotionList();
	void OnStopedProgress();
	int MyPartyJobCheck();
	void CheckBlockEquipItem();
	bool IsMapPropertyBlockEquipItem(int);
	void CheckBlockBuff();
	void SendQuestNotifyEffect(unsigned long, short, short, short, short);
	void CheckEquipItemUsableLevel();
	void NotifyInfoToSection();
private:
	void CheckMove();
	void CheckStateChange();
	void CheckSpecialState(unsigned long);
	void CheckMannerPoint();
	void CheckGuildPassiveSkill();
	void CheckTouchNPCList();
	int IsMovableAround(int);
	void OnCheckPoint(__int64);
	void DispatchCommand(__int64);
	void ResetCommandQueue();
	void DisableAllCommand();
	void OnExecExchangeItem(int in_AID, __int64 in_ExchangeID);  // 0x4944d2
	void ResetExchangeItemInfo();
	void CartOff();
	void MultiCastStateInfo();
	int GetPartyMemberCountInMyMap()const;
	void OnDeleteMemberFromGroup(int, int);
	void OnAckMakeGroup(int, int);
	void OnGroupList(int, int, int);
	void OnAckReqJoinGroup(int, int);
	void OnReqJoinGroup(int, int);
	void OnNotifyPositionParty(CCharacter*, int, int, int);
	void OnNotifyPositionGuild(CCharacter*, int, int, int);
	void OnGRIDUpdate(int, int);
	void OnChatParty(int, int, int);
	void OnAddExp(CCharacter*, __int64, int);
	void AddExp(CCharacter*, PARAMVALUE);
	PARAMVALUE ApplyExpFactor(PARAMVALUE in_Exp);
	void OnAddJobExp(CCharacter*, __int64, int, int);
	void AddJobExp(CCharacter*, PARAMVALUE);
	int IsShareEnable();
	void OnShareExp(CCharacter*, int);
	void OnShareJobExp(CCharacter*, int);
	void OnAddPartyExp(int, int, int);
	void OnAddPartyJOBExp(int, int, int);
	void OnAddVirtue(int);
	void OnDead(unsigned long, int&);
	void OnNotifyMakableWeaponItemList();
	void OnNotifyMakableMetalItemList();
	void OnMVPItem(__int64);
	void OnMVPExp(int);
	void OnAddSkill(int);
	void MultiCastMVP();
	void OnSkillLevelUp(int);
	void OnHPPlus(int, int, int);
	void OnSPPlus(int, int, int);
	int GetOldTrapCountFromSkillID(int in_SKID);
	void OnReqSeCashTabCode(int in_TabCode);
	void OnUseSkill(int, int, int, int , int);
	void OnUseGroundSkill(int in_SKID, int in_xPos, int in_yPos, int in_Level, int in_Par, int in_Dir);
	void ActSkillToChar_SpATK(int, int, int);
	void OPSkillToRangeGuild(int, int, int);
	void OPSkillToGuild(int, int, int);
	void OPSkillToGuild2(int, int, int, MSGpar::CVar);  // 0x49bdb4, name ours
	void OnUnknownMsg43(int, __int64);  // 0x410cf7: messages 43 and 47 do nothing; names ours
	void OnUnknownMsg47(int, int, int);
	void OnUnknownMsg95(int, int, int);  // 0x506415, CM_SPATTSKILL_TOCHAR22_1; name ours
	void OnProcessEffectAttack(CCharacter* in_pAttacker, int in_Damage, int in_isMelee, int in_isSkill);  // 0x5052b4, name ours
	void AttSkillToChar22_1(int, int, int);  // PC2_2(1).cpp
	void SPAttSkillToChar22_2(int, int, int);  // PC2_2_2_.cpp
	void OperSkillToChar22_1(int, int, int);  // PC2_2(1).cpp
	int OperSkillToChar22_1_SA_family(int SKID, int level, int spCost, int ITID, int value, int percent, CCharacter* const target);  // PC2_2(1).cpp
	void OperSkillToSelf22_1(int, int, int);  // PC2_2(1).cpp
	void OnGroundSkill22_1(int SKID, int targetAID, int par, int in_Dir);  // PC2_2(1).cpp
	void OnTouchedSkillObj22_1(CCharacter*, MSG_TYPE4_FIVEDWORD*, int);
	void OnTouchedSkillObj22_2(CCharacter*, MSG_TYPE4_FIVEDWORD*, int);
	int IsSkillEnable22_1(int, int, int&, CCharacter*);
	int IsSkillEnable22_2(int, int, int&, CCharacter*);
	int GetGrandCrossPos(int x, int y, int range, PosInfo* out);  // PC2_2(1).cpp
public:
	unsigned long GetMagicTargetAID() const { return m_magicTargetAID; }
private:
	void CancelCasting(int);
	void OnAutoSpellList(int    );  // PC2_2(1).cpp
	void ApplyPlusHpSp(int, int, int);
	void OnNotifyMakablePotionItemList();  // PC2_2_2_.cpp (private in the cut: AAE; OperSkillToSelf22_2 now calls it)
	void AM_ReqMakingItem(MAKABLEITEM_INFO*);  // idem
	void AM_ReqMakingHomun();  // idem
	void AttSkillToChar22_2(int, int, int);  // PC2_2_2_.cpp (private in the cut; moved from the pc56 block)
	void OperSkillToChar22_2(int, int, int, MSGpar::CVar);  // PC2_2_2_.cpp (private in the cut: AAE; moved from the pc56 block)
	void OperSkillToSelf22_2(int, int, int);  // PC2_2_2_.cpp (private in the cut: AAE)
	void OnGroundSkill22_2(int, int, int);  // PC2_2_2_.cpp (private in the original, mangles AAE)
	virtual int SkillAttack(SKILLATTACK_MSG* msg, int in_Percent, int in_Percent2, const bool in_bSilenceSkill);  // PCFormula.cpp
	void OnCM_WARP_BETWEENSERVER();
	void OnCM_MODIFY_SKILLCOUNT(CCharacter*, int, int, int);  // PCMsg.cpp (private in the cut: AAE)
	void OnCM_NOTIFY_HP_PARTY(CCharacter*, int, int, int);  // PCMsg.cpp
	void OnCM_ADD_MEMBER_TO_GROUP(int, int);
public:
	void NotifyLevelToParty();  // 0x490423, name ours: job and level to the members on this zone (0xabd)
private:
	void NotifyPositionPartyEachOther(CCharacter* in_cpMember, int in_xPos, int in_yPos);  // 0x49c8ba, name ours
public:
	virtual short SplashAttack(__int64, short, short, int, int, int, unsigned long, void*, __int64, int);  // PCSplashAttack.cpp
	void SplashImplicitAttack(int, short, short, int, unsigned long, bool);  // PCSplashAttack.cpp
private:
	virtual int SplashAttack2(int, PosInfo, int, int, int, MSG_TYPE1_TWODWORD*, int, int, PosInfo*);  // PCSplashAttack.cpp
	void SplashAttack3(int, const PosInfo, int, int , int, int, int);  // PCSplashAttack.cpp
	void CollideSplashAttack(int, CCharacter*, CCharacter*, int, int, unsigned short, int,
		std::map<CCharacter*, CollideInfo>&);  // PCSplashAttack.cpp
	int AddRandomAttackPower(int, int)const;
	void OnTouchedSkillObject(int, int, int);
	void OnHealHP(int);  // PCMsg.cpp (folded with CNpcMercenary::OnHEAL_HP)
	void OnGroundSkill(int, int, int);
	void OnTeleportCharacter(int, int, int);
	void OnWarpCharacter(int, int, int);
	void OnWarpPositionRemember(int, int, int);
	void OnStarPlaceRemember(int, int, int);
	void OnBlessingFromAcolyte(CCharacter*, int, int, int);
	void OnPlusAttRangeOnVulture(int, int, int);
	void OnIncCarry(int);
	void OnIncCarry2(int, int, int);
	void OnSgDevil(int, int, int);
	void OnSgFriend(int, int, int);
	void OnVending(int, int, int);
public:
	void OnBuyingStore(int, int, PARAMVALUE);  // PC0rd0.cpp
	void OnReqClickToBuyingStore(unsigned long in_AID);
	void OnNotifyItemInfoInBuyingStore(unsigned long in_AID);
	void OpenSearchStoreInfo(int in_OpenType, int in_LimitSearchCnt);
	void ClearSearchStoreInfo();
	void OnResurrection(int, int);
	void OnMoveStop(int, int, int, bool);
	void OnCM_KNOCKBACK(int, int, int, bool);
	void OnCZ_REQ_RANDOM_COMBINE_ITEM(int in_Length, const char* in_pPacket);
	void OnLapineUpgrade(int in_Length, const char* in_pPacket);
	void OnMoveFast(int in_xPos, int in_yPos, int in_Dir);
	void NotifyUpdateInfoToNeighbors();  // name ours
	int IsAttackableRange(CCharacter*);
	void OnGroupInfoChange(int);
	void ReqGroupInfoChangeV2(int, int);
	void OnDlgWrite(int);
	void OnHealByPercent(int, int);
	void OnCompass(int, int, int);
	void OnShowImage(int, int);
	void OnChangePalette(int, int);
private:
	void OnChangeAGI(int in_Value, int in_Time, int in_Type);  // the base build folds them with CNPC's (ICF)
	void OnChangeDEX(int in_Value, int in_Time, int in_Type);
public:
	void OnChangeINT(int, int, int);  // PCMsg.cpp, folded with CNPC's (ICF)
	void OnChangeLUK(int, int, int);
	void OnChangeSTR(int, int, int);
	void OnChangeVIT(int, int, int);
	void OnCureFromAcolyte();
	void OnNotifyItemInfoInMCStore(int);
	IVItItem* OnAddItem(int in_ITID, int in_Type, int in_Par, int in_HireDate = 0, bool in_bUID = false, int in_HireUnit = 2,
		std::string in_OptionGroup = "G0");  // 0x491430
	void OnAddReservedEmpeliumItem();
	void OnNotifyMannerPointGiven(CCharacter*, int, int);
	void OnItemIdentifySkill(int, int, int);
	void OnSuccessOfItemRef(int);
	void OnFailureOfItemRef(int);
	void OnStandardStatChange(unsigned long);
	void OnPVPPlusPoint(int);
	void OnNotifyRankingInfo(int, int);
	short GetCurrentState();
	void SetBodyState(short);
	virtual void SetHealthState(short);
	void SetCurrentState(short);
	void AddGroupMember(unsigned long);
	void DeleteGroupMember(unsigned long);
	void ResetGroupMember();
	virtual void DetectHidingCharacter(int, SKILLATTACK_MSG*, int, int, int);
	void KnuckBack(CCharacter*, short, int, short);
private:
	void NotifyGroundSkillUsing(unsigned short, short, short, short, unsigned long);
	int GetFireWallNeighborCells(short, short, int, int, int*);
	void GetIceWallNeighborCells(short, short, int, int, int, PosInfo*);
	void GetPushedPosition2(int, int, int, int, PosInfo&);  // PC.obj (the base folds it with CNPC's)
	void GetSplashCells2(PosInfo, PosInfo, int, PosInfo*);  // PC.obj (the base folds it with CNPC's)
	void NotifyItemThrowed(short, short);
	void NotifyDeleteItemFromBody(unsigned short, short, short);
	void InitTime();
public:
	int GetLockCounter() { return m_lockCounter; }  // these three: names from the 2010 debug data
	void ModifyLockCounter(const int in_Amount) { m_lockCounter += in_Amount; }  // inline in the original
private:
	void OnSummon(int);
	void OnDamagedWeapon();
	void OnDamagedArmor();
	void OnSendPlayBgm(const char*);
	void OnDamageEquipment(int);
	void UpdateAttackMotionTime();
	void UpdateAvoidableSucPerOnClient();
	void UpdateStatusAttPower();
	void UpdateAttSucPercentOnClient();
	void StartCapture(int);
	void TryCaptureMonster(unsigned long);
	int GetCollectionItemCount(const CCollection::Box* in_cpBox);
	void TryCollection(unsigned long in_AID);
	void SendShieldInfo();
	void SendTryCollection(bool in_Success);
public:
	bool StartCollection(ITEMID in_ITID);  // CollectionAsb6.inc
private:
	void CommandPet(char);
	void RenamePet(char*);
	void SelectPetEgg(int);
	void GetPetEggInfo(int);
	void SendMsgToPet(int, int);
	void OnFeedPet();
	void OnUseIncubator();
	int ConvertPetToPetEgg();
	CNpcPet* GetMyPetObject();
	int OnUsePetAcc(ITEMID);
	void PetAct(int);
	int IsPetWearable(ITEMID);
	int IsEnableCart();
	int IsSucessCooking(short, short);
	void OnCM_NOTIFY_CASHITEM();
	bool IsCaptureSuccess(CNPC*, int);
	bool IsCapturable(CNPC*);
	void OnCooking(short);
	void OnChangedHP();
	void OnChangedSP();
	void MoveItem(unsigned char, short, int);
	void LoadEffect3rd(std::vector<Effect3rd::tagEffect3rdDBFmt, std::allocator<Effect3rd::tagEffect3rdDBFmt> >&);
public:
	void GetEfstListDBFmt_And_UpdateResetFlag(std::vector<Effect3rd::tagEffect3rdDBFmt, std::allocator<Effect3rd::tagEffect3rdDBFmt> >&, bool);
	void ResetEffectiveOfMapType25();  // 0x49db0e (name ours)
private:
	void OnConSumeSpecialItem(int);
	void OnHuntingList(int);
	void LoadHuntingList();
	void LoadTimeList();
	void SaveHuntingList();
	void SaveTimeList();
	int GetPetEgg(int, int in_LogType = 1);  // 0x48a668
	void GetCashPoint(unsigned long);
	void PCBuyCashPointItem(ITEMID, short, int, int);  // ASB7: the third is the points to use, the fourth the shop
public:
	void SendZCMsg(unsigned short);
	void SendZCMsgToOtherZone(unsigned long in_AID, unsigned short in_MsgID);  // ASB6 0x4574d7
	struct CULTIVATION_RESULT  // name ours
	{
		bool isOK;
		int cause;  // +4
		CULTIVATION_RESULT(const bool in_isOK, const int in_cause) : isOK(in_isOK), cause(in_cause) {}
	};
	CULTIVATION_RESULT OnGroundCultivation(int in_skLevel, int in_useSP, int in_xPos, int in_yPos);  // ASB6 0x47415c
	bool CheckRestraintTrade(const char* in_File, int in_Line);
private:
	void OnAddParamTimeByFood(unsigned short, unsigned long, int, int);
	bool IsEnableSetEFSTFood(unsigned short efst, int value);  // PC2_2(1).cpp
	PARAMVALUE GetEfst_PlusExp(unsigned short, PARAMVALUE);
	void ModifyExpByDeathPenalty(PARAMVALUE&, PARAMVALUE&);
	void OnPartyCall();
	void OnStandingResurrection();
	void OnUseBossPerception(unsigned long);
	void OnNotifyBossInfo(char*);
	void OnOpenDialogWriteStr(unsigned long);
	void OnDlgWriteStr(unsigned long);
	void ApplyHealSkillPercent(__int64&);
	bool IsAttackHit(CCharacter* target, int a, int b, int pattern);  // PCFormula_Physics.obj (no source yet)
	int GetPlusPropertyDamageWithBlackSmithWeapon(CCharacter* target, int a, int b, int c, int d, unsigned short skill);  // PC.obj, no source
	bool AutoGoToTown();
	int GetRandomRefinePower(int in_Kind);  // PC.cpp, no source
public:
	int GetMagicAttackModifiedPower(CCharacter* in_cpTarget, int in_Percent, int in_HitPercent, unsigned short in_SKID,
		int in_BaseATK);
	void ChangePropertyTolerance(int in_Property, int in_Amount, int in_Flag);  // PCMsg.cpp
	void ChangeRaceTolerance(int, int);  // PCMsg.cpp
	void OnQuestHuntingList(int);
	virtual void SetSkillSinglePostDelay(unsigned short, unsigned long);
	void UpdateRaceInfo(int, int, int, int);  // PCMsg.cpp
	void OnNotifyMakableRuneItemList(int);  // PCMsg.cpp
	void RK_ReqMakingItem(MAKABLEITEM_INFO*);  // PCMsg.cpp
	int IsSuccessRuneUse(int);  // PCMsg.cpp
	void OnNotifyMakableNewPoisonList();  // PCMsg.cpp
	void GC_ReqMakingItem(const MAKABLEITEM_INFO&);  // PCMsg.cpp
	void NC_MAGICDECOY_operate(int);  // PC3rd1_Mechanic.cpp
	int GetEnableMaxNumSpirits(int);
	bool DetectAndReleaseHidingState(CCharacter*);
	int GetPlusRefinerySuccessPercent();  // PC.cpp
	int DownGradeOfItemRef(int, int);
	int SuccessRandomRefItem(int, int);
	void OnSECashShopOpen();
	void OnSEGetCashShopList(short);
	void OnSEPcBuyCashItemList(int, std::vector<CASH_BUY_ITEM, std::allocator<CASH_BUY_ITEM> > const&, int);
	void OnSendScheduleCashItemList();  // ASB6 0x459c73
	void ProcessActionAttack(struct PACKET_ZC_NOTIFY_ACT3*, int);  // PCBattle.cpp or another unit, no source
	int GetPhysicsFinalDamage(CCharacter* target, int a, int b, int c, int d, int e, int f, unsigned short skill, short level);  // PCFormula_Physics.obj (d hit percent, e calculate type, f range attack)
	int GetPhysicsBaseATKPower(CCharacter* target, int a, int b, unsigned short skill, short level, int c, bool in_isRange);  // 0x57bff0
	int GetPhysicsTargetSKValue(CCharacter* attacker, unsigned short skill, int value, int a);  // PCFormula_Physics.obj
	int GetMagicFinalDamage(CCharacter* in_cpTarget, int in_Percent, int in_HitPercent, unsigned short in_SKID,
		int in_Property);
	int GetMagicBaseATKPower(CCharacter* in_cpTarget);
	int GetMagicFinalATKPower(CCharacter* in_cpTarget, int in_Percent, int in_HitPercent, unsigned short in_SKID,
		int in_BaseATK, int in_Property);  // 0x57b3c0
	int GetMagicTargetSKValue(CCharacter* attacker, int value, unsigned short skill);  // PCFormula_Magic.cpp
	int GetTargetSTDValue(CCharacter* attacker, int value, unsigned short skill, int a, bool b, bool in_isRange = false);  // 0x57920d
	void ModifyDamage_ATKED(CCharacter* in_cpAtkChar, int& io_damage, int in_isRangeAttack, int in_type, int in_property,
		int in_SKID, int in_par);  // PC.obj, no source
	int SkillAttack_Manual(SKILLATTACK_MSG* in_msg, int in_Percent, int in_Percent2);  // no source
	// SkillAttack_Manual's parts, names ours
	std::tuple<bool, int, int, bool, CSkillTypeInfo*> GetSkillAttackInfo(CCharacter* in_cpTarget, SKILLATTACK_MSG* in_msg);  // 0x458192
	int GetSkillAttackDamage(int& in_Property, int in_Pattern, int in_isRangeAttack, CCharacter* in_cpTarget,
		SKILLATTACK_MSG* in_msg, int in_Percent, int in_Percent2);  // 0x457d54
	int ApplySkillAttack(int in_OriginalSKID, int in_Property, int in_Pattern, int in_isRangeAttack, CCharacter* in_cpTarget,
		CSkillTypeInfo* in_pInfo, int in_Damage, SKILLATTACK_MSG* in_msg);  // 0x457d80
private:
	void MO_TRIPLEATTACK(int in_TargetAID, SKILLATTACK_MSG& in_msg, struct MSG_TYPE4_FIVEDWORD* in_data);  // PC2rd2_Monk.cpp
	void MO_BODYRELOCATION(int in_SPCost, int in_xPos, int in_yPos, int in_Dir);  // PC2rd2_Monk.cpp
	int MO_EXTREMITYFIST(CCharacter* in_cpTarget, int in_SKLevel, int in_HitCount, int in_Bonus);  // PC2rd2_Monk.cpp
	void BA_DISSONANCE(struct MSG_TYPE4_FIVEDWORD* in_Data, int in_Unused);  // PC2rd2_Bard.cpp
	void BA_APPLEIDUN_OnTouched(CCharacter* in_cpTouched, int in_a, int in_b, int in_c);
	int AM_CALLHOMUN(int in_SPCost, const __int64 in_Level);  // PC2rd2_Alchemist.cpp
	int CR_ACIDDEMONSTRATION(CCharacter* in_cpTarget, int in_SKLevel, int in_HitCount, int in_Chance);  // PC2rd2_Creator.cpp
	int LK_SPIRALPIERCE(SKILLATTACK_MSG& msg, CCharacter* target);  // PC2_2(1).cpp
	bool GD_EMERGENCYCALL(CZGuildInfo*);
	bool IsCancelCasting();
	// PCThirdJob.cpp: the dispatchers (the SO_ bodies they call: the sorc55 block below)
	void OnThirdJobSkillAttackToCharacter(unsigned short in_SKID, int in_TargetAID, MSG_TYPE_SKILLDATA* in_pMsg, int in_Var);
	void OnThirdJobSkillOperateToCharacter(unsigned short in_SKID, int in_TargetAID, MSG_TYPE_SKILLDATA* in_pMsg, int in_Var);
	void OnThirdJobSkillToGround(unsigned short in_SKID, MSG_TYPE_SKILLDATA* in_pMsg, int in_Dir);
	bool IsEnableThirdJobSkillAttack(unsigned short, CCharacter*);
	bool IsEnableThirdJobSkillOperate(int, CCharacter*, CSkillTypeInfo*);  // the cut labels it CNpcElemental (no use of this)
	void SA_LANDPROTECTOR(int in_SKLevel, int in_SPCost, int in_xPos, int in_yPos, int in_Duration);  // PC2rd2_Sage.cpp
	void SA_ABRACADABRA(const int in_SKID, const int& in_SP, const int& in_Level);  // 0x4af70c
	SKILL_RETURN MC_LOUD(const MSG_TYPE_SKILLDATA& in_Data);  // 0x4a449b
	// PC3rd1_sun.cpp (the PCThirdJob.obj dispatchers call them)
	SKILL_RETURN RK_ENCHANTBLADE(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);  // PC3rd1_RuneKnight.cpp
	SKILL_RETURN RK_HUNDREDSPEAR(CCharacter* in_cpTarget, MSG_TYPE_SKILLDATA* in_pData, SKILLATTACK_MSG* in_pMsg);
	SKILL_RETURN RK_MILLENNIUMSHIELD(int in_Time);  // 0x4bf6de
	SKILL_RETURN GM_ITEM_ATKMAX(const MSG_TYPE_SKILLDATA& in_Data);  // 0x463171
	SKILL_RETURN GM_ITEM_ATKMIN(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN GM_ITEM_MATKMAX(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN GM_ITEM_MATKMIN(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN ALL_RAY_OF_PROTECTION(const MSG_TYPE_SKILLDATA& in_Data);  // PC0rd0.cpp
	SKILL_RETURN RK_CRUSHSTRIKE(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN RK_REFRESH(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN RK_STONEHARDSKIN(MSG_TYPE_SKILLDATA* in_pData);
	SKILL_RETURN RK_VITALITYACTIVATION(MSG_TYPE_SKILLDATA* in_pData);
	SKILL_RETURN RK_STORMBLAST(MSG_TYPE_SKILLDATA* in_pData);
	SKILL_RETURN RK_FIGHTINGSPIRIT(MSG_TYPE_SKILLDATA* in_pData);
	SKILL_RETURN RK_ABUNDANCE(MSG_TYPE_SKILLDATA* in_pData);
	SKILL_RETURN RK_DRAGONBREATH(MSG_TYPE_SKILLDATA* in_pData);
	SKILL_RETURN RK_PHANTOMTHRUST(CCharacter* in_cpTarget, MSG_TYPE_SKILLDATA* in_pData);
	SKILL_RETURN GC_VENOMIMPRESS(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN GC_CROSSIMPACT(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg);
	SKILL_RETURN GC_DARKILLUSION(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg);
	SKILL_RETURN GC_ANTIDOTE(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN GC_WEAPONBLOCKING(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN GC_COUNTERSLASH(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN GC_WEAPONCRUSH(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN GC_VENOMPRESSURE(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg);
	SKILL_RETURN GC_POISONSMOKE(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN GC_ROLLINGCUTTER(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN GC_POISONINGWEAPON(const MSG_TYPE_SKILLDATA& in_Data);
	void GC_POISONINGWEAPONoperation(int);
	SKILL_RETURN GC_CREATENEWPOISON(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN GC_CROSSRIPPERSLASHER(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg);
	SKILL_RETURN RA_COBALTTRAP(const MSG_TYPE_SKILLDATA&);
	void RA_COBALTTRAP_OnTouched(CCharacter*, unsigned long, int, int, short);  // PC3rd1_Ranger.cpp
	SKILL_RETURN RA_MAGENTATRAP(const MSG_TYPE_SKILLDATA&);
	void RA_MAGENTATRAP_OnTouched(CCharacter*, unsigned long, int, int, short);  // PC3rd1_Ranger.cpp
	SKILL_RETURN RA_MAIZETRAP(const MSG_TYPE_SKILLDATA&);
	void RA_MAIZETRAP_OnTouched(CCharacter*, unsigned long, int, int, short);  // PC3rd1_Ranger.cpp
	SKILL_RETURN RA_VERDURETRAP(const MSG_TYPE_SKILLDATA&);
	void RA_VERDURETRAP_OnTouched(CCharacter*, unsigned long, int, int, short);  // PC3rd1_Ranger.cpp
	SKILL_RETURN RA_ARROWSTORM(CCharacter* in_cpTarget, MSG_TYPE_SKILLDATA* in_pData);
	SKILL_RETURN RA_FEARBREEZE(const MSG_TYPE_SKILLDATA& in_Data);
	int RA_FEARBREEZE_AttackCount(int in_ArrowCount = 0);  // ASB6 0x47a6c8; the default is for GetAttackCount, which ASB6 has no more
	SKILL_RETURN RA_AIMEDBOLT(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg);
	SKILL_RETURN RA_WUGSTRIKE(CCharacter*, const MSG_TYPE_SKILLDATA&, SKILLATTACK_MSG&);
	SKILL_RETURN RA_DETONATOR(MSG_TYPE_SKILLDATA*);
	SKILL_RETURN RA_ELECTRICSHOCKER(const MSG_TYPE_SKILLDATA&);
	void RA_ELECTRICSHOCKER_OnTouched(CCharacter*, unsigned long, int, int, short);  // PC3rd1_Ranger.cpp
	SKILL_RETURN RA_CLUSTERBOMB(const MSG_TYPE_SKILLDATA&);
	void RA_CLUSTERBOMB_OnTouched(CCharacter*, unsigned long, int, int, short);  // PC3rd1_Ranger.cpp
	SKILL_RETURN RA_WUGRIDER(MSG_TYPE_SKILLDATA* in_pData);
	SKILL_RETURN RA_WUGDASH(MSG_TYPE_SKILLDATA* in_pData);
	void RA_WUGDASH_EFFECT();
	SKILL_RETURN RA_WUGBITE(CCharacter* in_cpTarget, MSG_TYPE_SKILLDATA* in_pData, SKILLATTACK_MSG* in_pMsg);
	SKILL_RETURN RA_SENSITIVEKEEN(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN RA_FIRINGTRAP(const MSG_TYPE_SKILLDATA&);
	void RA_FIRINGTRAP_OnTouched(CCharacter*, unsigned long, int, int, short);  // PC3rd1_Ranger.cpp
	SKILL_RETURN RA_ICEBOUNDTRAP(const MSG_TYPE_SKILLDATA&);
	void RA_ICEBOUNDTRAP_OnTouched(CCharacter*, unsigned long, int, int, short);  // PC3rd1_Ranger.cpp
	SKILL_RETURN RA_CAMOUFLAGE(MSG_TYPE_SKILLDATA*);
	SKILL_RETURN RA_WUGMASTERY(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN NC_BOOSTKNUCKLE(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg);
	SKILL_RETURN NC_PILEBUNKER(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg);
	SKILL_RETURN NC_VULCANARM(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg);
	SKILL_RETURN NC_FLAMELAUNCHER(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg);
	SKILL_RETURN NC_COLDSLOWER(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN NC_ARMSCANNON(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN NC_ACCELERATION(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN NC_HOVERING(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN NC_F_SIDESLIDE(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN NC_B_SIDESLIDE(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN NC_SELFDESTRUCTION(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN NC_SHAPESHIFT(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN NC_EMERGENCYCOOL(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN NC_INFRAREDSCAN(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN NC_ANALYZE(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN NC_MAGNETICFIELD(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN NC_NEUTRALBARRIER(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN NC_STEALTHFIELD(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN NC_REPAIR(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN NC_POWERSWING(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg);
	SKILL_RETURN NC_AXETORNADO(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN NC_AXEBOOMERANG(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg);
	SKILL_RETURN NC_SILVERSNIPER(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN NC_MAGICDECOY(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN NC_DISJOINT(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	// PC3rd2_RoyalGuard.cpp
	SKILL_RETURN LG_CANNONSPEAR(CCharacter* in_cpTarget, MSG_TYPE_SKILLDATA* in_pData, SKILLATTACK_MSG* in_pMsg);
	SKILL_RETURN LG_BANISHINGPOINT(CCharacter* in_cpTarget, MSG_TYPE_SKILLDATA* in_pData, SKILLATTACK_MSG* in_pMsg);
	SKILL_RETURN LG_SHIELDPRESS(CCharacter* in_cpTarget, MSG_TYPE_SKILLDATA* in_pData, SKILLATTACK_MSG* in_pMsg);
	SKILL_RETURN LG_REFLECTDAMAGE(MSG_TYPE_SKILLDATA* in_pData);
	SKILL_RETURN LG_PINPOINTATTACK(CCharacter* in_cpTarget, MSG_TYPE_SKILLDATA* in_pData, SKILLATTACK_MSG* in_pMsg);
	SKILL_RETURN LG_TRAMPLE(MSG_TYPE_SKILLDATA* in_pData);
	SKILL_RETURN LG_FORCEOFVANGUARD(MSG_TYPE_SKILLDATA* in_pData);
	SKILL_RETURN LG_RAGEBURST(CCharacter* in_cpTarget, MSG_TYPE_SKILLDATA* in_pData, SKILLATTACK_MSG* in_pMsg);
	SKILL_RETURN LG_SHIELDSPELL(MSG_TYPE_SKILLDATA* in_pData);
	SKILL_RETURN LG_EXEEDBREAK(MSG_TYPE_SKILLDATA* in_pData);
	SKILL_RETURN LG_OVERBRAND(MSG_TYPE_SKILLDATA* in_pData);
	SKILL_RETURN LG_OVERBRAND_BRANDISH(MSG_TYPE_SKILLDATA* in_pData);
	SKILL_RETURN LG_OVERBRAND_PLUSATK(CCharacter* in_cpTarget, MSG_TYPE_SKILLDATA* in_pData, SKILLATTACK_MSG* in_pMsg);
	SKILL_RETURN LG_PRESTIGE(MSG_TYPE_SKILLDATA* in_pData);
	SKILL_RETURN LG_BANDING(MSG_TYPE_SKILLDATA* in_pData);
	void LG_BANDING_OnTouched(CCharacter*, short);
	SKILL_RETURN LG_MOONSLASHER(MSG_TYPE_SKILLDATA* in_pData);
	SKILL_RETURN LG_RAYOFGENESIS(MSG_TYPE_SKILLDATA* in_pData);
	SKILL_RETURN LG_PIETY(CCharacter* in_cpTarget, MSG_TYPE_SKILLDATA* in_pData);
	SKILL_RETURN LG_EARTHDRIVE(MSG_TYPE_SKILLDATA* in_pData);
	SKILL_RETURN LG_HESPERUSLIT(CCharacter* in_cpTarget, MSG_TYPE_SKILLDATA* in_pData, SKILLATTACK_MSG* in_pMsg);
	SKILL_RETURN LG_INSPIRATION(MSG_TYPE_SKILLDATA* in_pData);
	SKILL_RETURN SR_DRAGONCOMBO(CCharacter*, MSG_TYPE_SKILLDATA*, SKILLATTACK_MSG*, bool);
	SKILL_RETURN SR_SKYNETBLOW(MSG_TYPE_SKILLDATA*);
	SKILL_RETURN SR_EARTHSHAKER(MSG_TYPE_SKILLDATA*);
	SKILL_RETURN SR_RAMPAGEBLASTER(MSG_TYPE_SKILLDATA*);
	SKILL_RETURN SR_KNUCKLEARROW(CCharacter*, MSG_TYPE_SKILLDATA*, SKILLATTACK_MSG*);
	SKILL_RETURN SR_FALLENEMPIRE(CCharacter*, MSG_TYPE_SKILLDATA*, SKILLATTACK_MSG*, bool);
	SKILL_RETURN SR_TIGERCANNON(CCharacter*, MSG_TYPE_SKILLDATA*, SKILLATTACK_MSG*, bool);
	SKILL_RETURN SR_GATEOFHELL(CCharacter*, MSG_TYPE_SKILLDATA*, SKILLATTACK_MSG*);
	SKILL_RETURN SR_CRESCENTELBOW(MSG_TYPE_SKILLDATA*);
	SKILL_RETURN SR_CRESCENTELBOW_AUTOSPELL(CCharacter*, MSG_TYPE_SKILLDATA*, int);
	SKILL_RETURN SR_WINDMILL(MSG_TYPE_SKILLDATA*);
	SKILL_RETURN SR_RAISINGDRAGON(MSG_TYPE_SKILLDATA*);
	SKILL_RETURN SR_GENTLETOUCH_QUIET(CCharacter*, MSG_TYPE_SKILLDATA*, SKILLATTACK_MSG*);
	SKILL_RETURN SR_GENTLETOUCH_CURE(CCharacter*, const MSG_TYPE_SKILLDATA&);
	SKILL_RETURN SR_GENTLETOUCH_ENERGYGAIN(MSG_TYPE_SKILLDATA*);
	SKILL_RETURN SR_GENTLETOUCH_CHANGE(CCharacter*, MSG_TYPE_SKILLDATA*);
	SKILL_RETURN SR_GENTLETOUCH_REVITALIZE(CCharacter*, MSG_TYPE_SKILLDATA*);
	SKILL_RETURN SR_ASSIMILATEPOWER(MSG_TYPE_SKILLDATA*);
	SKILL_RETURN SR_POWERVELOCITY(CCharacter*, MSG_TYPE_SKILLDATA*);
	SKILL_RETURN SR_CURSEDCIRCLE(MSG_TYPE_SKILLDATA*);
	SKILL_RETURN SR_LIGHTNINGWALK(MSG_TYPE_SKILLDATA*);
	void SetComboAttackPostDelay(int in_Reg, bool in_Flag, int in_Add, int in_Target);
	int GetComboDelay(int in_Delay);  // 0x4d3ad3, name ours
	SKILL_RETURN SR_HOWLINGOFLION(const MSG_TYPE_SKILLDATA&);
	SKILL_RETURN SR_RIDEINLIGHTNING(const MSG_TYPE_SKILLDATA&);
	SKILL_RETURN SO_PROPERTYWALK(const MSG_TYPE_SKILLDATA& in_Data, int in_Par);  // PC3rd2_Sorcerer.cpp
	void SO_PROPERTYWALK_InstallActor(int, int);  // PC3rd2_Sorcerer.cpp
	void SO_PROPERTYWALK_OnTouched(CCharacter*, unsigned long, short, int, int, unsigned long);  // PC3rd2_Sorcerer.cpp
	SKILL_RETURN SO_SPELLFIST(const MSG_TYPE_SKILLDATA& in_Data);  // PC3rd2_Sorcerer.cpp
	SKILL_RETURN SO_PSYCHIC_WAVE(const MSG_TYPE_SKILLDATA& in_Data);  // PC3rd2_Sorcerer.cpp
	void SO_PSYCHIC_WAVE_OnTouched(CCharacter*, SKILLATTACK_MSG&);  // PC3rd2_Sorcerer.cpp
	SKILL_RETURN SO_CLOUD_KILL(const MSG_TYPE_SKILLDATA& in_Data);  // PC3rd2_Sorcerer.cpp
	void SO_CLOUD_KILL_OnTouched(CCharacter*, int, unsigned long);  // PC3rd2_Sorcerer.cpp
	SKILL_RETURN SO_POISON_BUSTER(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg);  // PC3rd2_Sorcerer.cpp
	SKILL_RETURN SO_STRIKING(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);  // PC3rd2_Sorcerer.cpp
	SKILL_RETURN SO_EARTHGRAVE(const MSG_TYPE_SKILLDATA& in_Data);  // PC3rd2_Sorcerer.cpp
	SKILL_RETURN SO_DIAMONDDUST(const MSG_TYPE_SKILLDATA& in_Data);  // PC3rd2_Sorcerer.cpp
	SKILL_RETURN SO_WARMER(const MSG_TYPE_SKILLDATA& in_Data);  // PC3rd2_Sorcerer.cpp
	void SO_WARMER_OnTouched(CCharacter*, int);  // PC3rd2_Sorcerer.cpp
	SKILL_RETURN SO_VACUUM_EXTREME(const MSG_TYPE_SKILLDATA& in_Data);  // PC3rd2_Sorcerer.cpp
	void SO_VACUUM_EXTREME_OnTouched(CCharacter*, int, unsigned long);  // PC3rd2_Sorcerer.cpp
	SKILL_RETURN SO_VARETYR_SPEAR(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg);  // PC3rd2_Sorcerer.cpp
	SKILL_RETURN SO_ARRULLO(const MSG_TYPE_SKILLDATA& in_Data);  // PC3rd2_Sorcerer.cpp
	SKILL_RETURN SO_EL_CONTROL(const MSG_TYPE_SKILLDATA& in_Data);  // PC3rd2_Sorcerer.cpp
	SKILL_RETURN SO_SUMMON_AGNI(const MSG_TYPE_SKILLDATA& in_Data);  // PC3rd2_Sorcerer.cpp
	SKILL_RETURN SO_SUMMON_AQUA(const MSG_TYPE_SKILLDATA& in_Data);  // PC3rd2_Sorcerer.cpp
	SKILL_RETURN SO_SUMMON_VENTUS(const MSG_TYPE_SKILLDATA& in_Data);  // PC3rd2_Sorcerer.cpp
	SKILL_RETURN SO_SUMMON_TERA(const MSG_TYPE_SKILLDATA& in_Data);  // PC3rd2_Sorcerer.cpp
	SKILL_RETURN SO_EL_ACTION(CCharacter* target, const MSG_TYPE_SKILLDATA& in_Data);  // PC3rd2_Sorcerer.cpp
	SKILL_RETURN SO_EL_ANALYSIS(const MSG_TYPE_SKILLDATA& in_Data);  // PC3rd2_Sorcerer.cpp
	void SO_EL_ANALYSIS_DISASSEMBLY(bool, const std::vector<std::pair<int, int> >&);
	void SO_EL_ANALYSIS_COMBINATION(bool, const std::vector<std::pair<int, int> >&);
	SKILL_RETURN SO_EL_CURE(const MSG_TYPE_SKILLDATA& in_Data);  // PC3rd2_Sorcerer.cpp
	SKILL_RETURN SO_FIRE_INSIGNIA(const MSG_TYPE_SKILLDATA& in_Data);  // PC3rd2_Sorcerer.cpp
	void SO_FIRE_INSIGNIA_OnTouched(CCharacter*, int);  // PC3rd2_Sorcerer.cpp
	// PC3rd2_Sura.cpp
	SKILL_RETURN SO_WATER_INSIGNIA(const MSG_TYPE_SKILLDATA& in_Data);  // PC3rd2_Sorcerer.cpp
	void SO_WATER_INSIGNIA_OnTouched(CCharacter*, int);  // PC3rd2_Sorcerer.cpp
	SKILL_RETURN SO_WIND_INSIGNIA(const MSG_TYPE_SKILLDATA& in_Data);  // PC3rd2_Sorcerer.cpp
	void SO_WIND_INSIGNIA_OnTouched(CCharacter*, int);  // PC3rd2_Sorcerer.cpp
	SKILL_RETURN SO_EARTH_INSIGNIA(const MSG_TYPE_SKILLDATA& in_Data);  // PC3rd2_Sorcerer.cpp
	void SO_EARTH_INSIGNIA_OnTouched(CCharacter*, int);  // PC3rd2_Sorcerer.cpp
public:
	void ClearElemental();
	CNpcElemental* GetNpcElemental() const;  // PC.cpp, no source
	SKILL_RETURN GN_CART_TORNADO(const MSG_TYPE_SKILLDATA& in_Data);  // PC3rd2_Genetic.cpp
	SKILL_RETURN GN_CARTCANNON(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg);  // PC3rd2_Genetic.cpp
	SKILL_RETURN GN_CARTBOOST(const MSG_TYPE_SKILLDATA& in_Data);  // PC3rd2_Genetic.cpp
	SKILL_RETURN GN_THORNS_TRAP(const MSG_TYPE_SKILLDATA& in_Data);  // PC3rd2_Genetic.cpp
	void GN_THORNS_TRAP_OnTouched(CCharacter*, int, int);  // PC3rd2_Genetic.cpp
	SKILL_RETURN GN_BLOOD_SUCKER(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg);  // PC3rd2_Genetic.cpp
	SKILL_RETURN GN_SPORE_EXPLOSION(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg);  // PC3rd2_Genetic.cpp
	SKILL_RETURN GN_WALLOFTHORN(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);  // PC3rd2_Genetic.cpp
	void GN_WALLOFTHORN_OnTouched(CCharacter*, int, unsigned long);  // PC3rd2_Genetic.cpp
	SKILL_RETURN GN_CRAZYWEED(const MSG_TYPE_SKILLDATA& in_Data);  // PC3rd2_Genetic.cpp
	SKILL_RETURN GN_CRAZYWEED_ATK(const MSG_TYPE_SKILLDATA& in_Data);  // PC3rd2_Genetic.cpp
	SKILL_RETURN GN_DEMONIC_FIRE(const MSG_TYPE_SKILLDATA& in_Data);  // PC3rd2_Genetic.cpp
	void GN_DEMONIC_FIRE_OnTouched(CCharacter*, int, int);  // PC3rd2_Genetic.cpp
	SKILL_RETURN GN_FIRE_EXPANSION(const MSG_TYPE_SKILLDATA& in_Data);  // PC3rd2_Genetic.cpp
	void GN_FIRE_EXPANSION_SMOKE_POWDER_OnTouched(CCharacter*, int);  // PC3rd2_Genetic.cpp
	void GN_FIRE_EXPANSION_TEAR_GAS_OnTouched(CCharacter*, int);  // PC3rd2_Genetic.cpp
	SKILL_RETURN GN_FIRE_EXPANSION_ACID(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg);  // PC3rd2_Genetic.cpp
	SKILL_RETURN GN_HELLS_PLANT(const MSG_TYPE_SKILLDATA& in_Data);  // PC3rd2_Genetic.cpp
	void GN_HELLS_PLANT_OnTouched(CCharacter*, int, int);  // PC3rd2_Genetic.cpp
	SKILL_RETURN GN_MANDRAGORA(const MSG_TYPE_SKILLDATA& in_Data);  // PC3rd2_Genetic.cpp
	SKILL_RETURN GN_CHANGEMATERIAL(const MSG_TYPE_SKILLDATA& in_Data);  // PC3rd2_Genetic.cpp
	void GN_CHANGEMATERIAL_operation(bool, const std::vector<std::pair<int, int> >&);
	SKILL_RETURN GN_MIX_COOKING(const MSG_TYPE_SKILLDATA& in_Data);  // PC3rd2_Genetic.cpp
	void GN_MIX_COOKING_operation(int);
	SKILL_RETURN GN_MAKEBOMB(const MSG_TYPE_SKILLDATA& in_Data);  // PC3rd2_Genetic.cpp
	void GN_MAKEBOMB_operation(int);
	SKILL_RETURN GN_S_PHARMACY(const MSG_TYPE_SKILLDATA& in_Data);  // PC3rd2_Genetic.cpp
	void GN_S_PHARMACY_operation(int);
	SKILL_RETURN GN_SLINGITEM(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);  // PC3rd2_Genetic.cpp
	SKILL_RETURN GN_SLINGITEM_RANGEMELEEATK(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg, int in_Percent);  // PC3rd2_Genetic.cpp
	SKILL_RETURN AB_JUDEX(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, const SKILLATTACK_MSG& in_Msg);
	SKILL_RETURN AB_ANCILLA(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN AB_CLEMENTIA(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN AB_CANTO(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN AB_CHEAL(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN AB_ADORAMUS(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg);
	// PC3rd1_blreo.cpp (OnThirdJobSkillOperateToCharacter, PCThirdJob.obj, calls them)
	SKILL_RETURN AB_EPICLESIS(const MSG_TYPE_SKILLDATA& in_Data);
	void AB_EPICLESIS_OnTouched(CCharacter*, int);
	SKILL_RETURN WL_WHITEIMPRISON(CCharacter*, const MSG_TYPE_SKILLDATA&);
	SKILL_RETURN WL_FROSTMISTY(CCharacter*, const MSG_TYPE_SKILLDATA&);
	SKILL_RETURN WL_COMET(const MSG_TYPE_SKILLDATA&);
	SKILL_RETURN WL_EARTHSTRAIN(const MSG_TYPE_SKILLDATA&);
	void WL_EARTHSTRAIN_OnTouched(CCharacter*, int, unsigned long);  // PC3rd1_Warlock.cpp
	SKILL_RETURN WL_HELLINFERNO(CCharacter*, const MSG_TYPE_SKILLDATA&, const SKILLATTACK_MSG&);
	SKILL_RETURN WL_MARSHOFABYSS(CCharacter*, const MSG_TYPE_SKILLDATA&, const SKILLATTACK_MSG&);
	SKILL_RETURN AB_PRAEFATIO(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN AB_ORATIO(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN AB_LAUDAAGNUS(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN AB_LAUDARAMUS(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN AB_RENOVATIO(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN AB_SECRAMENT(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN AB_CLEARANCE(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN AB_EXPIATIO(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN AB_DUPLELIGHT(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN AB_DUPLELIGHT_MELEE(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg);
	SKILL_RETURN AB_DUPLELIGHT_MAGIC(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg);
	SKILL_RETURN AB_SILENTIUM(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN WL_SOULEXPANSION(CCharacter*, const MSG_TYPE_SKILLDATA&, SKILLATTACK_MSG&);
	SKILL_RETURN WL_JACKFROST(CCharacter*, const MSG_TYPE_SKILLDATA&);
	SKILL_RETURN WL_RECOGNIZEDSPELL(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN WL_SIENNAEXECRATE(CCharacter*, const MSG_TYPE_SKILLDATA&, SKILLATTACK_MSG&);
	SKILL_RETURN WL_STASIS(CCharacter*, const MSG_TYPE_SKILLDATA&);
	SKILL_RETURN WL_DRAINLIFE(CCharacter*, const MSG_TYPE_SKILLDATA&, SKILLATTACK_MSG&);
	SKILL_RETURN WL_CRIMSONROCK(CCharacter*, const MSG_TYPE_SKILLDATA&, SKILLATTACK_MSG&);
	SKILL_RETURN WL_CHAINLIGHTNING(CCharacter*, const MSG_TYPE_SKILLDATA&, SKILLATTACK_MSG&);
	SKILL_RETURN WL_CHAINLIGHTNING_ATK(CCharacter*, const MSG_TYPE_SKILLDATA&, SKILLATTACK_MSG&, MSGpar::CVar);
	SKILL_RETURN WL_TETRAVORTEX(CCharacter*, const MSG_TYPE_SKILLDATA&, SKILLATTACK_MSG&, MSGpar::CVar);
	SKILL_RETURN WL_SUMMONFB(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN WL_SUMMON_ATK_FIRE(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg);
	SKILL_RETURN WL_SUMMONBL(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN WL_SUMMON_ATK_WIND(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg);
	SKILL_RETURN WL_SUMMONWB(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN WL_SUMMON_ATK_WATER(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg);
	SKILL_RETURN WL_SUMMONSTONE(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN WL_SUMMON_ATK_GROUND(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg);
	// PC3rd1_Warlock.cpp
	SKILL_RETURN WL_RELEASE(CCharacter*, const MSG_TYPE_SKILLDATA&, SKILLATTACK_MSG&);
	SKILL_RETURN WL_READING_SB(CCharacter*, const MSG_TYPE_SKILLDATA&);
	void WL_READING_SBoperation(int);
	SKILL_RETURN SC_FATALMENACE(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_msg);
	SKILL_RETURN SC_REPRODUCE(const MSG_TYPE_SKILLDATA& in_Data);
	// PC3rd2_blreo.cpp
	SKILL_RETURN SC_AUTOSHADOWSPELL(const MSG_TYPE_SKILLDATA& in_Data);
	// PC3rd2_ShadowChaser.cpp
	SKILL_RETURN SC_SHADOWFORM(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN SC_TRIANGLESHOT(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_msg);
	SKILL_RETURN SC_BODYPAINT(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN SC_INVISIBILITY(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN SC_DEADLYINFECT(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN SC_ENERVATION(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN SC_GROOMY(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN SC_IGNORANCE(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN SC_LAZINESS(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN SC_UNLUCKY(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN SC_WEAKNESS(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN SC_STRIPACCESSARY(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN SC_MANHOLE(const MSG_TYPE_SKILLDATA& in_Data);
	void SC_MANHOLE_OnTouched(CCharacter* in_cpOther, int in_Level, unsigned long in_AID, int in_P1, int in_P2);
	SKILL_RETURN SC_DIMENSIONDOOR(const MSG_TYPE_SKILLDATA& in_Data);
	void SC_DIMENSIONDOOR_OnTouched(CCharacter* in_cpOther);
	SKILL_RETURN SC_CHAOSPANIC(const MSG_TYPE_SKILLDATA& in_Data);
	void SC_CHAOSPANIC_OnTouched(CCharacter* in_cpTarget, int in_SKLevel);  // ASB6 0x4855cc
	SKILL_RETURN SC_MAELSTROM(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN SC_BLOODYLUST(const MSG_TYPE_SKILLDATA& in_Data);
	void SC_BLOODYLUST_OnTouched(CCharacter* in_cpOther, int in_Level);
	SKILL_RETURN SC_FEINTBOMB(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN WA_SWING_DANCE(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN WA_SYMPHONY_OF_LOVER(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN WA_MOONLIT_SERENADE(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN MI_RUSH_WINDMILL(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN MI_ECHOSONG(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN MI_HARMONIZE(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN WM_METALICSOUND(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg);
	SKILL_RETURN WM_REVERBERATION(const MSG_TYPE_SKILLDATA& in_Data);
	void WM_REVERBERATION_OnTouched(CCharacter*, int, int);  // PC3rd2_WandererMinstrel.cpp
	SKILL_RETURN WM_REVERBERATION_MELEE(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg, int in_Percent);
	SKILL_RETURN WM_REVERBERATION_MAGIC(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg, int in_Percent);
	SKILL_RETURN WM_SEVERE_RAINSTORM_MELEE(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg, int in_Percent);
	SKILL_RETURN WM_DOMINION_IMPULSE(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN WM_SEVERE_RAINSTORM(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN WM_POEMOFNETHERWORLD(const MSG_TYPE_SKILLDATA& in_Data);
	void WM_POEMOFNETHERWORLD_OnTouched(CCharacter*, int, int);  // PC3rd2_WandererMinstrel.cpp
	SKILL_RETURN WM_VOICEOFSIREN(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN WM_DEADHILLHERE(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN WM_LULLABY_DEEPSLEEP(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN WM_SIRCLEOFNATURE(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN WM_RANDOMIZESPELL(const MSG_TYPE_SKILLDATA& in_Data, CCharacter* in_cpTarget);  // 0x4d7be7; the target isn't used
	SKILL_RETURN WM_GLOOMYDAY(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN WM_GREAT_ECHO(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN WM_SONG_OF_MANA(const MSG_TYPE_SKILLDATA& in_Data);
	// PC3rd2_WandererMinstrel.cpp
	SKILL_RETURN WM_DANCE_WITH_WUG(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN WM_SOUND_OF_DESTRUCTION(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN WM_SATURDAY_NIGHT_FEVER(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN WM_LERADS_DEW(const MSG_TYPE_SKILLDATA& in_Data);
private:
	friend struct AegisPcjob44Calls;  // the stand-in caller
	friend struct Small31Callers;  // the stand-in caller
	friend struct Units28Skills;  // the stand-in caller
	friend struct Skills19Sage;  // the stand-in caller
	friend struct AegisPc35Calls;  // the stand-in caller
	friend struct AegisPc36Calls;  // the stand-in caller
	friend struct AegisPc37Calls;  // the stand-in caller
	friend struct AegisPc39Calls;  // the stand-in caller
	friend struct AegisPcjob45Calls;  // the stand-in caller
	friend struct AegisPcjob47Calls;  // the stand-in caller
	friend struct AegisPcjob49Calls;  // the stand-in caller
	friend class CCharacterMgr;
public:

	// OFFSET: 0x006BAE27
	// FUNCTION: fn_17410
	void SetStoreName(const std::string in_Name) { m_pcitemInventoryMgr.SetStoreName(in_Name); }  // ASB6 0x6307d1
	struct EQUIPMENT_EFFECT  // names ours
	{
		EQUIPMENT_EFFECT(const unsigned short in_Effect) : effect(in_Effect), count(1) {}
		unsigned short effect;
		unsigned char count;
	};
	class CEquipmentEffects  // name ours: ASB6 0x45b406, 0x45b46c, 0x43b66b, 0x4a1c15, 0x43b69f
	{
	private:
		std::map<int, EQUIPMENT_EFFECT> m_map;  // ASB7: a 4-byte key (0x47f694)

	public:
		~CEquipmentEffects() { m_map.clear(); }
		bool Add(int in_Key, unsigned short in_Effect);  // true when nobody else gives the effect yet
		bool Remove(int in_Key, unsigned short in_Effect);  // true when it was the last one
		void Clear() { m_map.clear(); }
		size_t GetCount() const { return m_map.size(); }
		bool IsExist(unsigned short in_Effect);
		// OFFSET: 0x004EA859
		// FUNCTION: fn_05366
		std::vector<unsigned short> GetEffects()  // 0x4a1c15 calls the push_back of vector<unsigned short>
		{
			std::vector<unsigned short> effects;
			std::for_each(m_map.begin(), m_map.end(), [&effects](const std::pair<const int, EQUIPMENT_EFFECT>& in_item)
			{
				effects.push_back(in_item.second.effect);
			});
			return effects;
		}
	};
	SKILL_RETURN WM_MELODYOFSINK(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN WM_BEYOND_OF_WARCRY(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN WM_UNLIMITED_HUMMING_VOICE(const MSG_TYPE_SKILLDATA& in_Data);
private:
	SKILL_RETURN MC_CARTDECORATE(const MSG_TYPE_SKILLDATA& in_Data);  // PC1st_Merchant.cpp
public:
	virtual bool IsRightWeaponItemClass(short, short, short);  // PCThirdJob.cpp
	CCharacter* GetCharacterInPos(int, int);  // PC3rd1_sun.cpp
	bool IsCurrentEquipItemID(int in_Loc, int in_ITID);  // PCThirdJob.cpp
	bool IsCurrentEquipOrHaveItemID(int in_Loc, int in_ITID);  // PCThirdJob.cpp
  // PC.cpp, no source
	void ReleaseCursedCircleTarget();  // PC.cpp, no source
	int IsStoreOpen() { return m_pcitemInventoryMgr.IsStoreOpen(); }  // as in 2005; inline: 0x51fa19, 0x4ebd5b
	// the race fields are factor variables of the character; option: 0 or 1 of FIELD_SPAMOUNT_ATTACK
	void SetRaceInfo(const int in_Race, const CRACE_INFO::FIELD_TYPE in_Field, const int in_Value, const int in_Option);  // 0x4a0154
	int GetRaceInfo(CCharacter* const in_cpTarget, const CRACE_INFO::FIELD_TYPE in_Field, const int in_Option);  // 0x48b035
	int GetRaceInfo(const int in_Race, const CRACE_INFO::FIELD_TYPE in_Field, const int in_Option);  // 0x48b0b1
private:
	void SetRaceInfo_Operator(const int in_Race, const CRACE_INFO::FIELD_TYPE in_Field, const int in_Value, const int in_Option);  // 0x4a019c
public:
	int IsFirstJobORLowLevel();
	void SetMapLoadingFlag(int);
	int GetMapLoadingFlag() const;
	int isAuctionOpen() { return m_isAuctionOpen; }
	void AuctionOpen();
	void MailOpen();
	void OnShortcutKey_Change(int, tagShortCutKey);
	void SetShortCutKey(const unsigned char* in_Data);  // names ours
	void GetShortCutKey(unsigned char* out_Data);
	void SendShortCutKeyInfo();
	void SaveShortCut();
	void ScriptTimeClear();
	void SetScriptTime(int);
	int GetScriptTime(int);
	int HPAmountGet() { return m_HPAmount; }
	enum  // names ours: bits of m_openWindows
	{
		OPENWINDOW_VENDING = 0x10,
		OPENWINDOW_GUILDSTORE = 0x20,
		OPENWINDOW_EXCHANGE = 0x40,
		OPENWINDOW_MAIL = 0x80,
		OPENWINDOW_MCSTORE = 0x200,
		OPENWINDOW_BUYINGSTORE = 0x400,
		OPENWINDOW_CASHSHOP = 0x800,
		OPENWINDOW_STYLINGSHOP = 0x1000,
		OPENWINDOW_TRADER = 0x2000,
		OPENWINDOW_LAPINEBOX = 0x4000,
		OPENWINDOW_MAIL2 = 0x8000,  // the same state as 0x80
		OPENWINDOW_REFINING = 0x10000,
		OPENWINDOW_NPCEVENT = 0x20000,
		OPENWINDOW_40000 = 0x40000,  // who sets it is not found yet
		OPENWINDOW_LOCK = 0x100000,  // an item list skill waits for its answer
		OPENWINDOW_EXTEND_BODYITEM = 0x800000,
		OPENWINDOW_ROOM = 0x10000000,
	};
	bool IsNpcShown(CCharacter* in_npc);  // ASB7 0x48da42, name ours
	// OFFSET: 0x004A02E3
	// FUNCTION: fn_04343
	void ShowNpc(unsigned long in_AID) { m_shownNpcs[in_AID] = true; }  // ASB7 0x4a02e3, name ours
	// OFFSET: 0x0049FA17
	// FUNCTION: fn_04324
	void HideNpc(unsigned long in_AID) { m_shownNpcs[in_AID] = false; }  // ASB7 0x49fa17, name ours
	void InsertCommandNow(unsigned long in_CommandID, unsigned long in_Par1);  // 0x56db2c
	void UseMagnifier(const short in_index);
	// the password windows: the player can't move while one is open, and an answer counts only then. Names ours; written out in the target
	enum { MOVEBLOCK_CASHSHOP_PASSWORD = 0x32c8, MOVEBLOCK_STORE_PASSWORD = 0x32c9 };
	enum { INSTANTVAR_CASHSHOP_PASSWORD = 0x7b, INSTANTVAR_STORE_PASSWORD = 0x7c };
	__forceinline void OpenPasswordWindow(const bool in_isCashShop)
	{
		const CInstantVar::enumVAR var = (CInstantVar::enumVAR)(in_isCashShop ? INSTANTVAR_CASHSHOP_PASSWORD : INSTANTVAR_STORE_PASSWORD);
		m_fvarb_MoveBlock.Set(in_isCashShop ? MOVEBLOCK_CASHSHOP_PASSWORD : MOVEBLOCK_STORE_PASSWORD);
		SetInstantVar(var, GetInstantVar(var) + 1);
	}
	__forceinline void ClosePasswordWindow(const bool in_isCashShop)
	{
		const CInstantVar::enumVAR var = (CInstantVar::enumVAR)(in_isCashShop ? INSTANTVAR_CASHSHOP_PASSWORD : INSTANTVAR_STORE_PASSWORD);
		m_fvarb_MoveBlock.Reset(in_isCashShop ? MOVEBLOCK_CASHSHOP_PASSWORD : MOVEBLOCK_STORE_PASSWORD);
		SetInstantVar(var, GetInstantVar(var) - 1);
	}
	void ResetShownNpcs();  // 0x4848cd, name ours
	// 0x48ff2c, name ours: tells the group's other members that this player died or stands again
	void NotifyDeadToGroup(unsigned long in_AID, bool in_isDead);
	enum { MAILWRITE_NONE = 0, MAILWRITE_OPEN = 1, MAILWRITE_RECEIVER_OK = 2, MAILWRITE_SENDING = 3 };
	void ClearMail();  // 0x4812c1, name ours: the player stops writing a mail
	void SetMailWriteState(const int in_State);  // 0x4a0405, name ours
	void OnMailSent();  // 0x484a11, name ours
	const char* GetMapName() const;  // 0x488bd3, name ours
	bool EndAsyncMonopolyProcess(int in_Type);  // 0x49ca1c, name ours: false if none of this type runs
	bool IsMailWriting() const;  // 0x48d48e, name ours
	bool IsMailReceiverOK() const;  // 0x48f344, name ours
	bool IsSwapEquipRunning();  // 0x48d479, name ours
	int GetOpenWindows(unsigned long in_Mask);  // 0x4a220f, name ours: which of these windows are open
	int GetOtherOpenWindows(unsigned long in_Except);  // 0x4a23e8, name ours: which windows are open, but not these
	void GetShortCutKey(int& out_Rotate, unsigned char* out_Keys) const;  // 0x4a0446, name ours: 0x10a bytes
	void SetShortCutKey(int in_Rotate, const unsigned char* in_Keys);  // 0x4a0471, name ours: from the logon, so not changed
	void GetExtendInfo(CHARINFO_EX2& out_Info) const;  // 0x4880ec, name ours: what a save adds to GetDBInfo
	void SaveExtendInfo();  // 0x480c25, name ours
	void WearEquip(unsigned short in_index, unsigned long in_location);  // 0x49c461, name ours: packet 0x998, the equipment swap
	void ChangeBabyToAdult(bool in_isGift);  // 0x480ef0, name ours: a baby that has no family any more
	void AutoFeedPet();  // 0x49c6bd, name ours
	void AutoFeedHomun();  // 0x48ba11, name ours
	void ReqBabyIndependence(const bool in_isGift);  // 0x494124, name ours: script BabyIndependence, ends the family
	void OnBabyIndependence(const bool in_isGift);  // 0x4941b8, name ours: the database has done it
	void OnBabyIndependence(const int in_FamilyIndex);  // 0x4966cb, name ours: another member was the one, on another zone
	void LeaveFamily(const bool in_isBaby, const bool in_isGift);  // 0x484f74, name ours
	void SetPetAutoFeeding(bool in_isOn);  // 0x482360, name ours
	void SetHomunAutoFeeding(bool in_isOn);  // 0x4814d8, name ours
	void UpdateDeadAchievement(unsigned long in_KillerAID, int in_SKID, int in_HP, int in_Damage);  // name ours

	// CPC's members in the target's order; the offsets are the target's. Names that aren't in the older builds are ours.
	bool m_isEntering;  // +0x81c: from OnEnter to the end of the first actor init
	bool m_unknown81d;  // +0x81d: 0x513cb4 (a packet) sets it, nobody reads it
	// the client's hotkeys with the bar that is on top
	struct  // a structure of its own: the two bytes before it end at +0x81d, this starts at the next multiple of four
	{
		bool m_isChangeShortCutKey;  // +0x820
		int m_ShortCutKeyRotate;  // +0x824 (packet 0xa01)
		unsigned char m_ShortCutKey[0x10a];  // +0x828: tagShortCutKey[38]
	};
	CVariableSKcastingTMvar m_VariableSKcasingTMvar;  // +0x934
	CFixedSKcastingTMvar m_FixedSKcasingTMvar;  // +0x958
	CPacketHeaderKey m_packetHeaderKey;  // +0x97c
	CReassemblyPacketAuth m_ReassemblyPacketAuth;  // +0x988
	std::tr1::shared_ptr<CAsyncMonopolyProcess> m_AsyncMonopolyProcessPtr;  // +0x998
	int m_StoreMaxItemSize;  // +0x9a0
	CPCStore m_store;  // +0x9a4
	unsigned long m_mapEnterTime;  // +0x9ac: when it entered a map whose play time is logged, else 0
	unsigned long GetMapEnterTime() const { return m_mapEnterTime; }
	void SetMapEnterTime(unsigned long in_Time) { m_mapEnterTime = in_Time; }
	enumDisconnectStep m_DisconnectStep;  // +0x9b0
	bool m_isGuildStoreUsable;  // +0x9b4: the player may move items in the guild storage
	bool m_isGuildStoreOpen;  // +0x9b5
	bool IsGuildStoreOpen() const { return m_isGuildStoreOpen; }
	CPCHireItemCtrl m_HireItemCtrl;  // +0x9b8
	CPCElemental m_Elemental;  // +0x9c8
	bool m_bWorldEntrance;  // +0x9d0
	bool IsWorldEntrance() const { return m_bWorldEntrance; }
	std::list<ITEMID> m_collectionItemList;  // +0x9d4: the collection box in use (CCollection.h)
	std::string m_entryQueueName;  // +0x9dc: the battlefield queue and lobby that invited the player
	std::string m_lobbyName;  // +0x9f4
	unsigned char m_MaxItemCnt_BuyingStore;  // +0xa0c
	int m_SSI_LimitSearchCnt;  // +0xa10: the store searches left
	int m_SSI_OpenType;  // +0xa14
	std::map<unsigned short, fatsovector<unsigned long> > m_PropertyWalkList;  // +0xa18
	std::list<int> m_captureItemList;  // +0xa20
	int m_useIncubator;  // +0xa28
	bool m_isPetOwner;  // +0xa2c
	CharacterInfo m_characterInfo;  // +0xa30
	CharacterTimeInfo m_characterTimeInfo;  // +0xcd8
	PLUSSTATUS_BYJOB m_plusStatusByJob;  // +0xd40
	CPollTimer m_emoticonTM;  // +0xd58
	int m_isMapLoading;  // +0xd60
	unsigned long m_MapLoadingTick;  // +0xd64
	int m_invalidPacket;  // +0xd68
	int m_isValid;  // +0xd6c
	PERSONAL_INFO::CPersonalInfo m_PersonalInfo;  // +0xd70
	int m_isPKModeON;  // +0xdc4
	unsigned long m_ip;  // +0xdc8
	unsigned long m_lastNPCAID;  // +0xdcc
	short m_npcTouchCount;  // +0xdd0
	short m_lastCardIndex;
	int m_isItemMovable;  // +0xdd4
	int m_isAuctionOpen;  // +0xdd8
	int m_isMailOpen;  // +0xddc
	int m_mailWriteState;  // +0xde0: MAILWRITE_*, how far the mail the player writes is
	int m_isTraderOpen;  // +0xde4
	std::list<unsigned long> m_groupMember;  // +0xde8
	std::map<std::string, unsigned long> m_whisperExRegister;  // +0xdf0
	CHostPathInfo m_pathInfo;  // +0xdf8
	CPCClientUpdater m_pcClientUpdater;  // +0xe2c
	CPCItem m_pcItem;  // +0xe3c
	CPCItemInventoryMgr m_pcitemInventoryMgr;  // +0xe54
	CPCSkill m_pcSkill;  // +0x1120
	CPCPacketHandler m_packetHandler;  // +0x12ec
	CPCBattle m_pcBattle;  // +0x1314
	EXCHANGEITEM_INFO m_exchangeItemInfo;  // +0x1ae0
	MannerPointInfo m_mannerPoint;  // +0x1af0
	std::list<unsigned long> m_touchNPCList;  // +0x1b00
	std::vector<ENEMY_INFO> m_enemyInfo;  // +0x1b08
	CPCQuestEvent m_questEvent;  // +0x1b14
	CPCDynamicNpc m_dynamicNpc;  // +0x1b60: the NPCs this player called
	CPCAchievementMgr m_achievementMgr;  // +0x1b6c
	std::multiset<DisappearAmount, DisappearAmountPrority> m_disappearHP_ItemList;  // +0x1b98
	std::multiset<DisappearAmount, DisappearAmountPrority> m_disappearSP_ItemList;  // +0x1ba0
	int m_skillUseRefCounter;  // +0x1ba8
	int m_lockCounter;
	unsigned long m_lastSendTime;  // +0x1bb0
	unsigned long m_loadingCompleteTime;
	unsigned long m_DisconnetTime;
	int m_pvpWinPoint;  // +0x1bbc
	int GetPVPWinPoint() const { return m_pvpWinPoint; }  // name ours
	int m_pvpRanking;
	unsigned long m_pvpFGStratTime;
	int m_pvpTotal;
	int m_myPetID;  // +0x1bcc
	bool m_isProgress;
	unsigned long m_gageRefreshTime;  // +0x1bd4
	int m_eventNo;
	int m_makingItemFlag;  // +0x1bdc
	std::list<unsigned long> m_devotionList;  // +0x1be0
	unsigned long m_magicTargetAID;  // +0x1be8
	PARTNER_INFO m_marriageInfo;  // +0x1bec
	int m_specialSP;  // +0x1c0c
	int m_specialDeath;
	std::map<unsigned long, unsigned long> m_invincibleInfo;  // +0x1c14
	unsigned long m_lastTargetAID;  // +0x1c1c
	std::map<unsigned long, PalmStrikeInfo> m_palmstrikeList;  // +0x1c20
	CMobileEvent m_mobileEvent;  // +0x1c28
	FAMILY_INFO m_familyInfo;  // +0x1c5c
	int m_noPointEvent;  // +0x1ccc
	PVPINFO m_pvp;  // +0x1cd0
	std::map<int, int> m_makerRankPoint;  // +0x1cdc: the points of every ranking
	int m_makerAMPoint;  // +0x1ce4
	int m_isLessEffect;
	PKInfo m_PKInfo;  // +0x1cec
	_STORE_PASSWORD_INFO m_storePasswordInfo;  // +0x1d40
	_CASHSHOP_PASSWORD_INFO m_CashPasswordInfo;  // +0x1d4c
	CPCLottoNumbers m_lottoNumbers;  // +0x1d5c
	short m_cookSucc_Tool;  // +0x1d78
	CHuntingList m_huntingList;  // +0x1d7c
	CTimeList m_timeList;  // +0x1d88
	CPCProperty* m_pcproperty;  // +0x1d94
	BATTLEFIELDINFO m_battleFieldInfo;  // +0x1d98
	long m_clientVersion;  // +0x1da4
	CPCMacroDetector m_macroDetector;  // +0x1da8
	int isInitSendGameGuard;  // +0x1dbc: only Init touches it, the rest of GameGuard is gone
	int m_CashPoint;  // +0x1dc0
	int m_itemScriptEventNo;  // +0x1dc4
	bool m_isSetEffectiveBySpecialItem;  // +0x1dc8
	unsigned long m_scrollItemIndex;  // +0x1dcc
	bool m_open_simpleCashShop;  // +0x1dd0
	CPubScheduler m_PubScheduler;  // +0x1dd4
	__int64 m_loginKey;  // +0x1de0: another number for each Init (0x48bb4d); CCharacterMgr's list of players is sorted by it (0x598a5e)
	std::map<int, unsigned long> m_scriptTimeMap;  // +0x1de8
	int m_seCashPoint;  // +0x1df0
	int m_sePoint;  // +0x1df4: the points beside the cash
	bool m_Open_SeSimpleCashShop;  // +0x1df8
	CHPAmount m_HPAmount;  // +0x1dfc
	CSPAmount m_SPAmount;  // +0x1e08
	bool m_isOpenBargainSaleTool;  // +0x1e14: packets 0x9b4 and 0x9bc
	bool m_unknown1e15;  // +0x1e15: Init zeroes it with the one before, nobody reads it
	std::map<unsigned long, bool> m_shownNpcs;  // +0x1e18: cinematic NPCs this player sees or not
	// what an NPC will send. The target sets it in SetRoDex only: AddItemInRoDex and SendRoDex without that read whatever
	// was there
	RODEX_SYSTEM::NpcMailDetail* m_npcMail;  // +0x1e20
	bool m_isStylingShopOpen;  // +0x1e24 (script OpenUI 1)
	CEquipmentEffects m_equipmentEffects;  // +0x1e28: the item script's EQUIPMENT_EFFECT, by its first argument
	int m_itemMoveCount;  // +0x1e30: the NPC scripts' item move switch, 0 or 1
	class CRootTwistTargets  // whom SU_SV_ROOTTWIST binds, oldest first; names ours
	{
		std::set<__int64> m_targets;  // timeGetTime() << 32 | AID
		void Remove(const unsigned long in_AID, const int in_MaxCount);  // 0x458b34
	public:
		CRootTwistTargets();
		~CRootTwistTargets();
		void Add(const unsigned long in_AID, const int in_MaxCount);  // 0x458786
		void Clear() { m_targets.clear(); }
	};
	CRootTwistTargets m_rootTwistTargets;  // +0x1e34
	unsigned long m_openWindows;  // +0x1e3c
	void ResetToldPlayers();  // 0x49df0f, name ours
	bool IsToldPlayer(unsigned long in_AID) const;  // 0x48ca4c, name ours
	void AddToldPlayer(unsigned long in_AID);  // 0x48c2b3, name ours
	void RemoveToldPlayer(unsigned long in_AID);  // 0x49ca54, name ours
	std::set<unsigned long> m_toldPlayers;  // +0x1e40: who already got NotifyOptionalInfo's packets
	// the states this player put on others that end when the player goes away or to another map (Crimson Marker, Howling
	// Mine): messages CM_ADD_GIVEN_EFST and CM_REMOVE_GIVEN_EFST
	class CGivenEfstList : public std::vector<std::pair<int, CCharacter*> >  // name ours
	{
	public:
		void Add(int in_EfstID, CCharacter* in_pTarget);  // 0x47f65d
		void Remove(int in_EfstID, CCharacter* in_pTarget);  // 0x49c9e5
		void Reset();  // 0x4a2dd8
	};
	CGivenEfstList m_givenEfst;  // +0x1e48
	bool m_isLapineBoxOpen;  // +0x1e54 (script UI_Open_LapineDdukddakBox)
	bool m_isLapineUpgradeOpen;  // +0x1e55 (script UI_Open_LapineUpgradeBox)
	int m_attendanceCount;  // +0x1e58: days checked in (CCheckAttendanceMgr)
	int m_attendanceDate;  // +0x1e5c: the last one, year * 10000 + month * 100 + day
	bool m_isRestartWished;  // +0x1e60: OnDead's restart, which waits until the mercenary is deleted

// --- sorc55 additions ---
private:
	// --- end sorc55 additions ---
	friend class CNpcEvent;  // Funcdropequipitem calls the private NotifyDeleteItemFromBody
	// --- pcfx72 additions ---
public:
	int SPAmountGet() { return m_SPAmount; }
	virtual int GetSPcostForSkill(const int, const int, const int, CSkillTypeInfo*);  // PC2_2_2_.cpp
	// --- end pcfx72 additions ---
};

#include "GVar.h"
#include "NCriticalErrorLog.h"
#include <mmsystem.h>
// True when the trades are switched off (RO.inf, "Restraint Trade"); the attempt is logged and counted. The name is ours:
// ASB6 has it in line in each caller, with the caller's file and line in the log and this function's in the error count.
bool IsTradeAllowed(const char* in_File, int in_Line, CPC* in_cpPC);  // 0x49e377, name ours: a function here
__forceinline bool CPC::CheckRestraintTrade(const char* in_File, int in_Line)
{
	return !IsTradeAllowed(in_File, in_Line, this);
}


// ASB6 0x43caf7: some callers read the account's name through the getter

bool IsMapPropertyIneffectiveEquipItem(CPC* in_cpPC, ITEMID in_ITID);  // 0x47b9f0; name ours
#include "PCProperty.h"
inline short CPC::GetAttPowerOnClient() { return GetStatusAttPower(); }
inline short CPC::GetRefiningAttPowerOnClient() { return (short)m_pcproperty->m_propertys.notifyItemPower; }
inline short CPC::GetMagicAttMaxPowOnClient() { return (short)m_pcproperty->m_propertys.notifyItemMPower; }
inline short CPC::GetMagicAttMinPowOnClient() { return (short)m_pcproperty->m_propertys.statusMagicPower; }
