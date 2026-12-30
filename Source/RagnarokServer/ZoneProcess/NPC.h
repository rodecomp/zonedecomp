// CNPC (NPC.cpp, base build PDB; no source), partial: the members the rebuilt units read, at the base build's PDB
// offsets (CNPC is 0x810 bytes), and its virtual functions (the base build's vftable, slots 0-130); the other member
#pragma once

#include "AegisBuilds.h"
#include "Actor.h"
#include "CollideInfo.h"
#include "AMOUNT_INFO.h"
#include "NPCUpdater.h"
#include "NPCSkill.h"
#include "ItemRandomOption/ItemRandomOption.h"
#include "NPCStateUpdater.h"
#include "HostPathFinder.h"
#include "../NetLib/MemoryMgr.h"
#include <tuple>

// NpcInfo (base build PDB, 0x138 bytes)
struct NpcInfo
{
	int accountID;
	short job;  // +0x4
	short clevel;
	short head;
	short weapon;
	int accessory;  // ASB7 +0xc: 32 bits, so the members after it move by 4
	short headerDir;
	int speed;  // +0x10
	int isValid;
	int mapID;
	unsigned long reChargeTime;
	int exp;  // +0x20
	int jexp;
	short inc;
	int hp;  // +0x2c
	int maxhp;
	int sp;
	int maxsp;
	int jobpoint;
	char accountName[24];  // +0x40: the NPC's name
	char mapName[16];  // +0x58
	unsigned char sex;  // +0x68
	int Str;  // +0x6c
	int Agi;
	int Vit;
	int Int;  // +0x78
	int Dex;
	int Luk;
	int xSize;  // +0x84
	int ySize;
	int virtue;
	short attackRange;  // +0x90
	short srcAttackSight;
	short attackSight;
	short srcExpelSight;
	short expelSight;
	int atk1;  // ASB7 +0xa0
	int atk2;  // ASB7 +0xa4
	short def;  // +0x9e
	short attackedMT;
	short attackMT;
	short StrAmount;
	short AgiAmount;
	short VitAmount;
	short IntAmount;
	short DexAmount;
	short LukAmount;
	int ATKPercent;  // +0xb0
	int DEFPercent;
	int property;
	int scale;
	int _class;
	int race;
	int mdef;  // +0xc8
	int roomID;
	int IsRegen;
	int revivalXPos;
	int revivalYPos;
	int revivalXRange;
	int revivalYRange;
	int RegenMinTime;
	int RegenMaxTime;
	int RegenType;
	int GuildID;  // +0xf0
	short originalJob;  // +0xf4
	int MATKPercent;  // +0xf8
	int MDEFPercent;  // +0xfc
	char cashShopName[51];  // +0x100
	char campID;  // +0x133
	unsigned int attr;  // +0x134: monster attributes (NPC_ATTR_MVP...)
	char secondName[24];  // +0x144, name ours (script NpcSecondName)
	int overBMP;  // +0x15c, name ours (script NpcOverBMP)
};

enum
{
	NPC_ATTR_MVP = 0x8,  // guess at the name: Gravity's MonParameter calls it __MONPARAMETER_ATTR_MVP
};


// NpcTimeInfo (base build PDB, 0x3c bytes): when an NPC's stat changes end
struct NpcTimeInfo
{
	unsigned long StrEffectiveTime;
	unsigned long AgiEffectiveTime;
	unsigned long VitEffectiveTime;
	unsigned long IntEffectiveTime;
	unsigned long DexEffectiveTime;
	unsigned long LukEffectiveTime;
	unsigned long HPHealVelocity;
	unsigned long HPLastHealTime;
	unsigned long SPLastHealTime;
	unsigned long DamageNoMotionTime;
	unsigned long SightRange;
	unsigned long SightplusAttackPower;
	unsigned long SpeedMount;
	int ChangeSpeed;
	int ChangeSpeedTime;
};

#include "CPollTimer.h"

// stTombInfo (CNPC::stTombInfo in the base build PDB, 16 bytes)
struct stTombInfo
{
	bool bUse;
	short hour;
	short min;
	unsigned long MPV_GID;
	unsigned long MOB_AID;

	stTombInfo()
	{
		Reset();
	}
	void Reset()
	{
		bUse = false;
		hour = 0;
		min = 0;
		MPV_GID = 0;
		MOB_AID = 0;
	}
};

struct ATTACK_INFO;
struct SKILLATTACK_MSG;
struct MSG_TYPE4_FIVEDWORD;
struct MSG_TYPE1_TWODWORD;
struct SummonMobList;
struct PACKET_CZ_REQUEST_MOVE;

// an item an NPC picked up (0x36 bytes; copied from the item's parameters, NPCStateUpdater.cpp)
#pragma pack(push, 2)  // the card slots stand at +0x16 there, the monster's name at +0x26 (0x562a90)
struct EATING_ITEM_INVENTORY
{
	ITEMID item;  // +0
	unsigned short count;  // +2
	unsigned char isStack;  // +4
	int serial;  // +8
	int m_unknownc;
	int m_unknown10;
	unsigned char m_c;  // +0x14
	unsigned char m_d;  // +0x15
	ITEMID slot[4];  // +0x16
	char dropMonsterName[0x18];  // +0x1e: the item's ITEM_INFO::DropMonsterName
	bool hasOption;  // +0x3e
	ITEM_RANDOM_OPTION option[MAX_ITEM_RANDOM_OPTION];  // +0x3f
	int dropMonsterJob;  // +0x58
	int m_unknown5c;  // +0x5c: name ours; no reader seen, one takes 0x60 bytes (0x540b4c)
};
#pragma pack(pop)

struct MYMOBDATA { unsigned long AID; };

class CNPC : public CActor
{
public:
	virtual const char* GetNamePtr() const;
	CNPC();
	virtual ~CNPC();
	// the overrides of CCharacter's and CActor's virtual functions, in the base build's slot order
	virtual void Init();
	void InitTimeInfo();
	// the virtual functions CNPC adds (slots 94..130)
	// FOLDED: fn_01346
	virtual unsigned long GetMyCreatorPCAID() { return 0; }  // ASB7 slots 0x1a0 and 0x1a4: CNPCSkill's in the older builds
	// FOLDED: fn_01349
	virtual void SetMyCreatorPCAID(unsigned long in_AID, unsigned long in_LifeTime) {}
	virtual void Reset();  // vt+0x178
	virtual void OnDead(unsigned long killer , int in_unknown1 = 0, int in_unknown2 = 0);
	virtual void Send(const int len, char* buf);
	void NotifySkillAction(CCharacter*, CCharacter*, CCharacter*, int, short, short, unsigned short, int in_unknown = 0);
	// OFFSET: 0x004A7D84
	// FUNCTION: fn_04499
	virtual void OnNotifySkillAction(CCharacter* attacker, CCharacter* sender, CCharacter* target, PARAMVALUE damage, short count,
		short level, unsigned short skill, int in_unknown)
	{
		NotifySkillAction(attacker, sender, target, (int)damage, count, level, skill, in_unknown);
	}
	virtual bool IsPushable(int in_Flag);  // 0x541461
	virtual void SkillUseAck(unsigned short a, unsigned short b, bool c, unsigned char d);
	virtual void OnProcess();  // vt+0x184
	virtual int OnMsg(CCharacter* sender, CCharacter* receiver, unsigned long msgID, int par1, int par2, int par3,
		MSGpar::CVar par4);
	virtual int GetParameterValue(unsigned short id, int& value);
	virtual PARAMVALUE GetParameterValue64(unsigned short id);  // 0x54089d
	// --- end npc65 additions ---
	// --- formula48 additions ---
	friend class CNPCFormula_SkillAttackSupport;  // calls the protected GetMagicAttackFinalDamage and GetAttackFinalDamage
	friend struct Asb7NpcSkills;  // NPCSkillAttackAsb7.inc
	void PropertyWalkCell(int in_xPos, int in_yPos);  // NPCSkillAttackAsb7.inc, 0x55642e (name ours)
	friend class CNPCFormula_PhysicsSupport;  // calls the protected GetMagicAttackFinalDamage and GetAttackFinalDamage
	virtual void UpdateParameterValue(unsigned short id, PARAMVALUE value);
	virtual void CheckCommandQueue();
	virtual void DisableCommand(unsigned long commandID);
	virtual void InsertCommand(COMMAND_QUEUE* command);
	virtual int IsMyArea(CCharacter* ch, int range);
	// OFFSET: 0x00541687
	// FUNCTION: fn_06787
	virtual int IsMyArea(CCharacter* ch, int x, int y) { return m_npcUpdater.IsMyArea(ch, x, y); }  // slot 0x1b8
	bool IsHPBarShown(CPC* pc);  // 0x5416e7, name ours: does this player see the HP of the NPC
	// --- end formula46 additions ---
	// --- npc42 additions ---
	virtual int IsTarget(CCharacter* ch, unsigned long flag);
	virtual void OnMsgFromItemServer(unsigned long par1, CITZMsg* msg);
	// --- end npc42 additions ---
	// --- npc41 additions ---
	friend class CNPCUpdater;  // calls the protected OnMove, StartPath, NotifyInfoToSection and GetRoomID
	friend class CNPCStateUpdater;  // calls the protected OnMove (NPCStateUpdater.cpp)
	// --- svc46 additions ---
	friend struct AegisSvc46Glue;  // NLuaMonsterAIGlueFunc.cpp calls the protected OnMove
	virtual CCharacter* GetMyOwner();
	virtual unsigned long GetAccountID();
	virtual int GetAttackPoint(CCharacter* target, unsigned short skill, int a, bool in_isRange = false);
	virtual int IsDamageMotionPossible();
	virtual int IsRightProperty(int property);
	virtual unsigned long GetState();
	int IsMovable();
	int IsAttackable();
	virtual int IsAvoidable(int race, int _class, int level);
	ITEMID GetLostItem(int in_Percent, CCharacter* const in_cpTaker);  // NPC.cpp, no source
	virtual int GetSpeed();
	int GetATKHasteVal1();
	int GetATKHasteVal2();
	int GetAttackSlowValue();
	int GetMoveHasteValue();
	int GetMoveSlowValue();  // (other unit)
	virtual int GetScale();
	virtual int GetAvoidableSuccessPercent();
	virtual int GetStatusDef();
	virtual int GetDefencePoint();
	virtual int GetModifiedValueByEnemySize(int value);
	virtual int GetItemMagicDef();  // NPCFormula_Magic.cpp
	virtual int GetStatusMagicDef();  // NPCFormula_Magic.cpp
	// --- end pkt36 additions ---
	// --- pkt35 additions ---
	friend class CPCPacketHandler;
	virtual int GetBaseFlee();
	// --- end pkt35 additions ---
	friend struct Small31Callers;  // the stand-in caller
	friend class CNPCSkill;
	virtual int GetBaseHit();
	virtual int GetItemAttPower();
	virtual int GetStatusAttPower();
	int GetDeadTime() const { return m_npcStateUpdater.m_npcStateInfo.deadTime; }
	void SetParentAID(unsigned long in_AID) { m_myParentAID = in_AID; }
	unsigned long GetParentAID() const { return m_myParentAID; }
	int IsRegen() const { return m_characterInfo.IsRegen; }
	virtual int GetMaxHP();
	virtual int GetMaxSP();
	virtual short GetDexValue();
	virtual short GetIntValue();
	short GetAttackRange() const { return m_characterInfo.attackRange; }
	virtual int GetRevivalTerm();
	int GetAttackMotionTime();
	int GetAttackedMotionTime();  // NPC.cpp
	virtual void SetEffectStateTimeInfo(unsigned long time, int state);
	NpcInfo* GetCharacterInfo() { return &m_characterInfo; }
	unsigned long GetCurrentFSMState() const { return m_currentState; }
	void SetCurrentFSMState(unsigned long state);
	void OnUseSkill(unsigned short skill, int a, int b, int c, int d);
	CCharacter* GetTarget();
	int IsMovableAround(int in_Range);  // NPC.cpp, no source
	unsigned long GetEnemyAID() const { return m_npcStateUpdater.m_npcStateInfo.enemyAID; }
	// a monster never hunts itself
	void SetEnemyAID(unsigned long in_AID);  // NPC.cpp
	virtual void ResetHealthState(short state);
	void SetBodyState(short state);  // NPC.cpp, no source
	virtual void SetHealthState(short state);
	void SetCurrentState(short state);  // NPC.cpp (QAEXF)
	virtual void SetEffectState(int state);
	void SetSpeed(int speed);  // NPC.cpp
	int InitByPacket(void* p);
	bool RegistBattleFiledNpc(const char* mapName);
	int GetBattleFieldAliveMemberCount(char campID);
	void KVM_StartAliveCheck();
	void KVM_Npc_Noti(const char* in_str);
	void InitSkill();  // NPC.cpp (NPCStateUpdater part 1)
	void Dump(int closeType, int killer);  // NPC.cpp: the base build takes this in esi, the killer on the stack
	void OnEmotion(int in_Type);  // NPC.cpp, no source
	void ChangeSprite(unsigned long);
	int IsSameGuild(int guildID);
	void Revival();  // NPC.cpp
	virtual COMMAND_QUEUE* SearchCommand(unsigned long commandID);
	virtual int IsRechargeTime();
	void CancelNPCSkill();
	void SetRangedAttacked(bool attacked, unsigned long time);
	void SetRudeAttacked(bool attacked, unsigned long time);
	void SetAttackedSkillID(unsigned long in_SKID) { m_attackedSkillID = m_attackedSkillID != 0 ? m_attackedSkillID : in_SKID; }
	virtual void ResetEffectState(int state);
	void OnTeleportCharacter(__int64 info, int useInfo, int c);
	void OnGroundSkill(int skill, int targetAID, int c);
	void MG_FIREWALL(const int in_SKLevel, const int in_xPos, const int in_yPos, const int in_duration);  // 0x550684
	void OnTouchedSkillObject(int targetAID, int objPtr, int c);
	void OperationSkillToCharacter(int skill, int targetAID, int c);
	void SPAttackSkillToCharacter(int skill, int targetAID, int c);
	void OperationSkillToSelf(int skill, int b, int c);
	virtual short SplashAttack(__int64 a, short b, short c, int d, int e, int f, unsigned long g, void* h, __int64 i, int j);
	virtual int SplashAttack2(int a, PosInfo b, int c, int d, int e, MSG_TYPE1_TWODWORD* f, int g, int h, PosInfo* i);
	void SplashAttack3(int in_Damage, const PosInfo in_Dest, int in_IsPush, int in_SKID, int in_SKLevel, int in_Range, int in_HitCount);  // 0x55ce53
	void SplashNapalmBeat(SKILLATTACK_MSG* msg, short x, short y, int range, unsigned long exceptAID);
	void GetPushedPosition2(int in_xPos, int in_yPos, int in_Dir, int in_Distance, PosInfo& out_Pos);  // PC.cpp (ICF twin of CPC's)
	void GetSplashCells2(PosInfo in_Src, PosInfo in_Dest, int in_Count, PosInfo* out_Cells);  // PC.cpp (ICF twin of CPC's)
	int GetFireWallNeighborCells(short x, short y, int toX, int toY, int* out);
	void NotifyUseSkill(unsigned short skill, unsigned long src, unsigned long dst, AEGIS_USESKILL_LEVEL level, bool success);
	void NotifyGroundSkillUsing(unsigned short skill, short level, short x, short y, unsigned long time);
	virtual void DetectHidingCharacter(int a, SKILLATTACK_MSG* b, int c, int d, int e);
	void SummonMonster(SummonMobList* list, unsigned short skill, int a, int b);
	void Metamorphosis(SummonMobList* list);
	CCharacter* AddMonster(unsigned long job, int asSlave, int randomPos);
	void ModifyDamage(int& damage, int isRangeAttack, int type, CCharacter* attacker, unsigned short skill);  // NPC.obj, no source
	void ModifyDamage_ATKED(CCharacter* attacker, int& damage, int isRangeAttack, int type, int property,
		int skill);  // NPC.obj, no source
	bool IsMustDamageOne(int in_isRangeAttack, int in_Type) const;  // NPCSkillAttack.cpp
	void NotifyMissSkill(unsigned short skill, unsigned long src, unsigned long dst, int damage);
	int GetMagicAttackModifiedPower(CCharacter* target, int percent, int hitPercent, unsigned short skill, int baseATK);
	void Enable();  // NPC.cpp
	void Disable();
	int IsEnable();
	void OnChangeDefense(int in_defense, int in_flag);
	int SetParameter();
	void OnChangeGuildID();
	void SetATKPercentInfo(int in_ID, unsigned long in_Time, int in_Percent);
	void SetDEFPercentInfo(int in_ID, unsigned long in_Time, int in_Percent);  // NPC.cpp, no source
	void ResetATKPercentInfo(int in_ID);
	void ResetDEFPercentInfo(int in_ID);
	void SetMATKPercentInfo(int in_ID, unsigned long in_Time, int in_Percent);  // NPC.cpp, no source
	void SetMDEFPercentInfo(int in_ID, unsigned long in_Time, int in_Percent);  // NPC.cpp, no source
	void ResetMDEFPercentInfo(int in_ID);
	// the accessors the 2010 debug data names
	unsigned short GetSpellCasting() const { return m_npcSkill.m_spellCastingSKID; }
	virtual void ModifyAttackPowerByEffective(CCharacter* target, int a, int& b);
	virtual int IsSiegeMode();
	int OnWhereMyMob_XPos(const char* in_mobName);
	int OnWhereMyMob_YPos(const char* in_mobName);
	unsigned long FindMyMobAID(const char* name);
	int GetMyMobHP(std::string name);  // ASB6 0x4f4f48, name ours
	CNPC* FindMyMob(std::string name);  // ASB6 0x4f4fd9, name ours
	void NotifyProgress(int color, int time);  // ASB6 0x4efaae, name ours
	void SetSecondName(const char* in_name);  // ASB7 0x544d7b, name ours
	void SetOverBMP(const char* in_number);  // ASB7 0x543bc7, name ours: the digits of the text
	void Reappear();  // ASB7 0x541117, name ours: the players around see the NPC enter again
	void SetSpellCasting(unsigned short);  // NPC.cpp
	virtual int GetSKLevel(int skill) const;
	virtual bool OpSKToChar_SKID_ML_DEVOTION(CCharacter* target, MSG_TYPE4_FIVEDWORD* data);
	virtual void OpSKToSelf_SKID_ML_DEFENDER(int level);
	virtual void OpSKToSelf_SKID_MER_MAGNIFICAT(int a, int b, int c, int d);
	virtual void OpSKToSelf_SKID_MER_AUTOBERSERK();
	virtual void NotifyParameter(unsigned short in_VarID, PARAMVALUE in_Count);
	virtual void ResetEffective_after_EFST_DEFENDER();
protected:
	void CollideSplashAttack(int, CCharacter* const, CCharacter* const, int, unsigned short, int, std::map<CCharacter*, CollideInfo>&);  // NPCSkillAttack.cpp
private:
	void OnUseGroundSkill(int skill, int in_xPos, int in_yPos, int a, int b);  // the Ground skill of DispatchInput
	void NPC_WIDEHEALTHFEAR(int);
	void NPC_WIDEBODYBURNNING(int);
	void NPC_WIDEFROSTMISTY(int);
	void NPC_WIDE_COLD(int);
	void NPC_WIDE_DEEP_SLEEP(int);
	void NPC_WIDESIREN(int);
public:
	virtual int GetEmblemVersion();
	unsigned long GetNeighborPcNumber(int range);
	void CheckSpecialState(unsigned long time);  // NPC.cpp, no source
	void CheckCondition(unsigned long time);
	CItem* CreateItemOnMap(ITEMID item, int count, int x, int y);
	virtual short GetAttackSuccessPercent(CCharacter* target, int a, int b, int c);
protected:
	int GetAttackFinalDamage(CCharacter* target, int percent, int baseATK, unsigned short skill, int property,
		int isRangeAttack);  // NPCFormula_Physics.obj, no source
public:
	virtual int GetAttackFinalDamage(ATTACK_INFO* info);
	void DelSpecialZoneList();  // public in the cut (QAE)
	virtual bool SetEffective(int index, int time, int val1, int val2, int val3, bool isSendClient , bool in_isEnter = false, int in_TotalMS = -1);
	virtual void ResetEffective(int index, int defaultValue);
	virtual bool IsGroundEffective(int a, int& b, bool& c);
	virtual void ProcessGroundEffective(int a, int b, bool c);
	virtual void SetOnShowEFST(int efst);
	virtual void SetOffShowEFST(int efst);
	virtual void OnChangeStatusAmount(int a, unsigned short b, unsigned long c, int d);
	virtual void NotifyStatusAmount(unsigned short id, int amount);
	virtual bool ApplyStatusAmount(unsigned short id, int& value);
	virtual short GetBodyState();
	virtual short GetHealthState();
	void Chat(const char* text, unsigned long flag);
	virtual char GetCampID();
	virtual void SetCampID(char campID);
	short GetAttSucPercent();
	virtual int GetModifiedTargetStatusDEF(CCharacter* target);
private:
	virtual int GetModifiedTargetStatusDEF2(CCharacter* target);
	virtual int GetModifiedTargetItemMDEF2(CCharacter* target);
public:
	virtual void ApplyExtraDEF(int& value, CCharacter* target);
	virtual void ApplyExtraMDEF(int& value);  // NPCFormula_Magic.cpp

	// the members, at the base build's PDB offsets (CActor's up to +0x4d4 are in Actor.h)
	NpcTimeInfo m_characterTimeInfo;  // +0x4d4
	CNPCSkill m_npcSkill;  // +0x510
	std::list<EATING_ITEM_INVENTORY*> m_eatingItem;  // +0x588
	CMemoryMgr<EATING_ITEM_INVENTORY> m_eatingItemMPool;  // +0x594
	CHostPathInfo m_pathInfo;  // +0x5b8
	CNPCUpdater m_npcUpdater;  // +0x5f0
	unsigned long m_currentState;  // +0x604
	unsigned long m_myParentAID;  // +0x608
	unsigned long m_myParentGID;  // +0x60c
	int m_isSkilledFromCrucis;  // +0x610
	int m_isFSMDependent;
	int m_asDelta;
	std::list<MYMOBDATA> m_myMobList;  // +0x61c
	std::map<int, AMOUNT_INFO> m_ATKPercentList;  // +0x628 (totals in m_characterInfo.ATKPercent...)
	std::map<int, AMOUNT_INFO> m_DEFPercentList;  // +0x638
	std::map<int, AMOUNT_INFO> m_MATKPercentList;  // +0x648
	std::map<int, AMOUNT_INFO> m_MDEFPercentList;  // +0x658
	int m_isMagicLocked;  // +0x668
	int m_isRangeAttacked;
	int m_isRudeAttacked;
	unsigned long m_attackedSkillID;
	std::map<unsigned long, unsigned long> m_invincibleInfo;  // +0x678
	NpcInfo m_characterInfo;  // +0x688
	CNPCStateUpdater m_npcStateUpdater;  // +0x7c0
	unsigned char m_npcType;  // +0x7e8
	CPollTimer m_emoticonTM;  // +0x7ec
	std::list<unsigned long> m_specialZoneList;  // +0x7f4
	stTombInfo m_TombInfo;  // +0x800
	bool m_isDynamic;  // ASB7 +0xb50, name ours: made for one player (CDynamicNpcMgr)
	bool m_isDynamicInUse;  // ASB7 +0xb51, name ours: its player talks to it
	std::vector<unsigned long> m_electricWalkCells;  // +0xb54: the ids of the walks' cells (0x55642e), which nothing reads;
	std::vector<unsigned long> m_fireWalkCells;  // +0xb60; names ours
	// --- NPCSkillAttack.cpp: access as the PDB's names ---
	int GetRoomSize();
	int GetPhysicsFinalDamage(CCharacter* target, int a, int percent, unsigned short skill, int b, int c);  // idem
	int GetPhysicsBaseATKPower(CCharacter* target, unsigned short skill, int a, bool in_isRange);  // 0x577ffa
	int GetMagicFinalDamage(CCharacter* target, int percent, int hitPercent, unsigned short skill, int property);  // 0x577854
	int GetMagicFinalATKPower(CCharacter* target, int percent, int hitPercent, unsigned short skill, int baseATK, int property);  // 0x5777ce
	int GetTargetSTDValue(CCharacter* target, int a, unsigned short skill, int b);  // NPCFormula.cpp
	int GetMagicTargetSKValue(CCharacter* attacker, int value, unsigned short skill);  // called at 0x577949, name CPC's
	int GetPhysicsTargetSKValue(CCharacter* attacker, unsigned short skill, int value, int a);  // called at 0x57e56b, name CPC's
	int ProcessRevengeEnemy(CCharacter* ch);
protected:
	virtual void InitCore();
	void AddMYMob(unsigned long);
	void OnMyMonsterDead(unsigned long, unsigned long);
	int StartPath(PACKET_CZ_REQUEST_MOVE* packet, unsigned long time);
	int OnMove(PACKET_CZ_REQUEST_MOVE* packet);
	void MultiCastStateInfo();  // IAEXXZ in the PDB; npc64
	void NotifyInfoToSection();
	short GetCurrentState();
	virtual int GetEffectState();
	int SpawnMyMob(unsigned long job);  // NPC.cpp, no source
	void OnResetMyMob();
	void UseSkillToCharacter(int skill, int targetAID, int c);
	int GetMagicAttackFinalDamage(CCharacter* target, int percent, int hitPercent, unsigned short skill, int property);
	// SkillAttack's parts, names ours
	std::tuple<bool, int, int, bool, CSkillTypeInfo*> GetSkillAttackInfo(CCharacter* in_cpTarget, SKILLATTACK_MSG* in_msg);  // 0x4516b8
	int GetSkillAttackDamage(int& in_Property, int in_Pattern, int in_isRangeAttack, CCharacter* in_cpTarget,
		SKILLATTACK_MSG* in_msg, int in_Percent, int in_Percent2);  // 0x451282
	int ApplySkillAttack(CSkillTypeInfo* in_pInfo, int in_OriginalSKID, unsigned long in_SrcAID, int in_Damage, int in_Property,
		int in_Pattern, bool in_isRangeAttack, CCharacter* in_cpTarget, SKILLATTACK_MSG* in_msg);  // 0x4512ae
	virtual int GetMagicAttPower();  // NPCFormula_Magic.cpp
	virtual int SkillAttack(SKILLATTACK_MSG* msg, int a, int b, const bool c);  // protected (M) in the PDB: callers outside reach it through CActor
	void OnMoveStop(int, int, int, bool);
	void MoveStop(int in_xPos, int in_yPos, int in_dir, bool in_bNotify);  // 0x541a8b, name ours: OnMoveStop without the test for the type
	void OnCM_KNOCKBACK(int, int, bool, bool);
	void OnChangeAGI(int value, int time, int type);  // NPC.cpp, no source
	void OnChangeDEX(int value, int time, int type);
	void OnChangeINT(int value, int time, int type);
	void OnChangeLUK(int value, int time, int type);
	void OnChangeSTR(int value, int time, int type);
	void OnChangeVIT(int value, int time, int type);
	void InitThePCCacheInfo(int);
	virtual void OnShowEffect(int effect);
	virtual void OnShowEffect3(int effect, __int64 numdata);
	virtual void OnShowScript(const char* script);
	virtual short GetAvoidPercent_Client();
public:
	// FOLDED: fn_01344
	virtual bool IsCinematic() { return false; }  // ASB7 slot 0x240, name ours
	void DisappearBossTomb();
protected:
	unsigned long GetRoomID();
	void SetRoomID(unsigned long roomID);
private:
	void PA_PRESSURE(CCharacter*, MSG_TYPE4_FIVEDWORD*);
	void CR_ACIDDEMONSTRATION(CCharacter*, const MSG_TYPE4_FIVEDWORD* const, SKILLATTACK_MSG&);
	void SA_LANDPROTECTOR(int, int, int, int);
	void ST_FULLSTRIP(CCharacter*, MSG_TYPE4_FIVEDWORD*);
	void MO_BALKYOUNG(CCharacter*, int, SKILLATTACK_MSG*);
	void NPC_ASSASSINCROSS(int, int);
	void NPC_DISSONANCE(int);
	void NPC_UGLYDANCE(int);
	void MO_EXTREMITYFIST(CCharacter*, SKILLATTACK_MSG*);
	bool RG_STRIPWEAPON(CCharacter*, MSG_TYPE4_FIVEDWORD*, bool);
	bool RG_STRIPSHIELD(CCharacter*, MSG_TYPE4_FIVEDWORD*, bool);
	bool RG_STRIPARMOR(CCharacter*, MSG_TYPE4_FIVEDWORD*, bool);
	bool RG_STRIPHELM(CCharacter*, MSG_TYPE4_FIVEDWORD*, bool);
	void OnCM_MODIFY_SKILLCOUNT(CCharacter*);  // private in the cut (AAE)
public:  // the monster skills of NPCSkillAttackAsb6.inc (0x5513c1-0x55f0bd); the names are ours
	void EARTHSTRAIN(int in_SKLevel);
	void EARTHSTRAIN_Touch(CCharacter* target, int in_SKLevel, unsigned long in_SkillAID);
	void TETRAVORTEX(int in_SKLevel, CCharacter* target);
	void VENOMFOG(int in_SKLevel);
	void VENOMFOG_Touch(CCharacter* target, int in_SKLevel, unsigned long in_SkillAID);
	void COMET(int in_SKLevel);
	void ICEMINE(int in_SKLevel);
	void ICEMINE_Touch(CCharacter* target, int in_SKLevel, unsigned long in_SkillAID);
	void FLAMECROSS(int in_SKLevel);
	void FLAMECROSS_Touch(CCharacter* target, int in_SKLevel, unsigned long in_SkillAID);
	void PULSESTRIKE2();
	void DANCINGBLADE(unsigned long in_TargetAID, int in_SKLevel);
	static std::pair<bool, unsigned long> NextBladeTarget(CNPC* npc, CCharacter* in_cpTarget);  // 0x55c787
	void DANCINGBLADE_ATK(CCharacter* target, const SKILLATTACK_MSG& in_Msg, const int* in_pCount);
	void DARKPIERCING(CCharacter* target, const SKILLATTACK_MSG& in_Msg);
	void MAXPAIN(int in_SKLevel);
	void MAXPAIN_ATK(int in_Damage);
	void HELLBURNING(int in_LifeTM);
	void HELLBURNING_Touch(CCharacter* target);
	void JACKFROST(int in_SKLevel);
	void WIDEWEB(int in_SKLevel);
	void WIDESUCK(int in_SKLevel);
	void LEASH(int in_Level, CCharacter* target);  // 0x553527
	void MOVE_COORDINATE(int in_Level, CCharacter* target);  // 0x553e05
	void STORMGUST2(int in_SKLevel, unsigned long in_Expire);
	void STORMGUST2_Touch(CCharacter* target, int in_SKLevel, unsigned long in_SkillAID);
	void FIRESTORM(int in_SKLevel);
	void REVERBERATION(int in_SKLevel);
	void LEX_AETERNA(int in_SKLevel);
	void ARROWSTORM(int in_SKLevel, CCharacter* target);
	void CHEAL(int in_SKLevel);
	void ReleaseCursedCircle();
	void SR_CURSEDCIRCLE(int in_SKLevel);
	void DRAGONBREATH(int in_SKLevel, int in_xPos, int in_yPos);
	void FATALMENACE(int in_SKLevel);
	void MAGMA_ERUPTION(int in_SKLevel, int in_xPos, int in_yPos);
	void MAGMA_ERUPTION_Touch(CCharacter* in_cpTarget, int in_SKLevel, unsigned long in_SkillAID, int in_xPos, int in_yPos);
	void MANDRAGORA(int in_SKLevel);
	void PSYCHIC_WAVE(int in_SKLevel, int in_xPos, int in_yPos);
	void PSYCHIC_WAVE_Touch(CCharacter* target, SKILLATTACK_MSG& in_Msg);
	void RAYOFGENESIS(int in_SKLevel, int in_xPos, int in_yPos);
	void VENOMIMPRESS(int in_SKLevel);
	void REVERBERATION_Explode(int in_SKLevel, unsigned long in_SkillAID);
	void MILLENNIUMSHIELD();
	void AddCursedCircleTarget(unsigned long in_AID);
	// NPCSkillAttackAsb7.inc
	void ACIDBREATH2(int in_SKLevel, CCharacter* in_cpTarget, SKILLATTACK_MSG* in_cpMsg);
	void ALL_STAT_DOWN(int in_SKLevel, CCharacter* in_cpTarget);
	void BLEEDING2(int in_SKLevel, CCharacter* in_cpTarget, SKILLATTACK_MSG* in_cpMsg);
	void CLOUD_KILL(int in_SKLevel, short in_xPos, short in_yPos);
	void CLOUD_KILL_Touch(CCharacter* in_cpTarget, int in_SKLevel, unsigned long in_SkillAID);
	void DAMAGE_HEAL(int in_SKLevel);
	void EVILLAND2(int in_SKLevel, int in_xPos, int in_yPos);
	void EVILLAND2_Touch(CCharacter* in_cpTarget, SKILLATTACK_MSG* in_cpMsg);
	void GRADUAL_GRAVITY(int in_SKLevel, CCharacter* in_cpTarget);
	void HALLUCINATIONWALK(int in_SKLevel);
	void HELLJUDGEMENT2(int in_SKLevel);
	void ICEBREATH2(int in_SKLevel, CCharacter* in_cpTarget, SKILLATTACK_MSG* in_cpMsg);
	void IGNITIONBREAK(int in_SKLevel);
	void IMMUNE_PROPERTY(int in_SKLevel);
	void PHANTOMTHRUST(int in_SKLevel, CCharacter* in_cpTarget);
	void POISON_BUSTER(int in_SKLevel, CCharacter* in_cpTarget);
	void PropertyWalk(int in_SKID, int in_SKLevel);  // name ours
	void PropertyWalk_Touch(CCharacter* in_cpTarget, int in_SKID, short in_SKLevel, int in_xPos, int in_yPos, unsigned long in_SkillAID);  // name ours
	void WIDEBLEEDING2(int in_SKLevel);
	void WIDECONFUSE2(int in_SKLevel);
	void WIDECURSE2(int in_SKLevel);
	void WIDEFREEZE2(int in_SKLevel);
	void WIDESILENCE2(int in_SKLevel);
	void WIDESLEEP2(int in_SKLevel);
	void WIDESTONE2(int in_SKLevel);
	void WIDESTUN2(int in_SKLevel);
	void WIDEDISPEL(int in_SKLevel, CCharacter* in_cpTarget);
	void WIDELEASH(int in_SKLevel, CCharacter* in_cpTarget);
};

int IsEventNpc(unsigned char type);  // NPC.cpp
