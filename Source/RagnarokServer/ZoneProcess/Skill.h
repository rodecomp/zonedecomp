// CSkill (Skill.cpp, base build PDB; no source): a skill placed on a map's cells (a ground skill), a CCharacter
// (0x478 bytes). Partial: the functions and members CCharacterMgr uses, at their PDB offsets.
#pragma once
#include "AegisBuilds.h"
#include "Character.h"
#include "MyRect.h"
#include <map>
#include <set>

class CMapRes;
class CPC;

#include <string>
extern const char* g_SkillObjectName;  // 0x94e6bc, name ours: "SkillObject Default", what every call here gives; nothing reads it
class CSkill : public CCharacter
{
public:
	virtual const char* GetNamePtr() const;
	void ModifyDamage_ATKED(CCharacter* attacker, int& damage, int isRangeAttack, int type, int property,
		int skill);
	void ModifyDamage(int&, int, int, CCharacter*, unsigned short);  // 0x41120d: does nothing
	CSkill(const std::string in_Name = g_SkillObjectName);  // 0x715065
	virtual ~CSkill();
	void Init2(const unsigned int in_SKGroupUniqueID, const short in_xPos, const short in_yPos, CMapRes* in_cpMapRes,
		const int in_Job, const unsigned long in_CreatorAID, const unsigned long in_ExpiredTime,
		const short in_Level, const unsigned short in_SKID, const int in_par1, const int in_par2,
		const char in_RadiusRange, const unsigned long in_GroupOwnerAID, const int in_GroupFlag);
	virtual int IsTarget(CCharacter* ch, unsigned long flag);
	virtual unsigned long GetState();
	virtual int OnProcess();  // slot 0xb8, CSkill's only new one
	void CheckStateChange();
	// CCharacter's virtual functions
	virtual unsigned long GetAccountID();
	void SetAccountID(unsigned long AID);
	virtual int OnMsg(CCharacter* sender, CCharacter* receiver, unsigned long msgID, int par1, int par2, int par3,
		MSGpar::CVar par4);
	virtual void InsertCommand(COMMAND_QUEUE* command);
	virtual void CheckCommandQueue();
	virtual void DisableCommand(unsigned long commandID);
	bool IsMyArea(int xPos, int yPos);
	virtual int IsMyArea(CCharacter* ch, int range);
	unsigned long GetCreatorAID() const;  // Skill.cpp, no source
	void UpdateSkill(std::vector<CCharacter*>* section);
	void NotifyUpdateInfo(CPC* pc);
	void NotifyUpdateSkillInfo();
	void OnDisappear();
	void SetWarpMapName(char* in_MapName);  // Skill.cpp, no source
	short GetxPos();
	short GetyPos();
	virtual int GetParameterValue(unsigned short id, int& value);
	virtual PARAMVALUE GetParameterValue64(unsigned short id);  // 0x715f4e
	virtual void UpdateParameterValue(unsigned short id, PARAMVALUE value);
	unsigned short GetSKID();
	void SetSKID(unsigned short in_SKID);
	void SetWarpXPos(short in_xPos);  // idem
	void SetWarpYPos(short in_yPos);  // idem
	void SetExpireTime(unsigned short in_Time);  // Skill.cpp, no source
	void SetTalkBoxcontents(char*);
	char* GetTalkBoxcontents();  // idem
	CCharacter* GetMasterCharacter();
	static bool IsIgnoreLANDPROTECTOR(const unsigned short in_SKID);
	void ProcessTrapTouched(int a, int b);
	static bool IsAvailableReflectDamage(unsigned short skill);
private:
	void OnExpired();  // private in the base build's mangled name (AAE)
	void OnProcess_RL_FIRE_RAIN();
	void InitThePCCacheInfo(int id);
	void DispatchCommand(int in_Command);  // private in the base build's mangled name
	void UpdateNeighborhood();  // private in the base build's mangled name
	void ProcessNeighborhood();  // private (AAE)
	void ProcessCollision();  // private (AAE)
	void ProcessWarpPortal();  // private (AAE)
	void OnProcess_AB_EPICLESIS();
	void OnProcess_WL_EARTHSTRAIN();  // private (AAE)
public:
	CMyRect GetArea() const;
	unsigned long GetExpireTime() const { return m_expireTime; }  // always inline in the original: name ours
	int GetLevel() const { return m_level; }  // the same
	bool IsIntersection(const CMyRect& in_Rect) const;  // 0x71703d, name ours
	void GN_WALLOFTHORN_fire();  // Skill.cpp
private:
	void OnProcess_SC_FEINTBOMB();
	void OnProcess_WM_SEVERE_RAINSTORM();
public:

	// Members at the base build's offsets (Skill.obj's code; the names are guesses where the PDB has none)
	char m_Name[0x18];  // +0x378 ("UNKNOWN")
	unsigned long m_AID;  // +0x390
	unsigned long m_mapProp;  // +0x394 (CMapRes +0x40)
	unsigned short m_SKID;  // +0x398
	short m_unk39a;  // +0x39a
	short m_xPos;  // +0x39c
	short m_yPos;  // +0x39e
	unsigned long m_unk3a0;  // +0x3a0
	unsigned long m_expireTime;  // +0x3a4
	unsigned long m_unk3a8;  // +0x3a8
	unsigned long m_creatorAID;  // +0x3ac
	unsigned long m_state;  // +0x3b0
	unsigned long m_unk3b4;  // +0x3b4
	int m_unk3b8;  // +0x3b8
	int m_jobByte;  // ASB6: a whole int
	unsigned long m_job;  // +0x3c0
	short m_level;  // +0x3c4
	int m_unk3c8;  // +0x3c8
	int m_unk3cc;  // +0x3cc
	int m_unk3d0;  // +0x3d0
	int m_unk3d4;  // +0x3d4
	int m_unk3d8;  // +0x3d8
	int m_unk3dc;  // +0x3dc
	short m_warpXPos;  // +0x3e0
	short m_warpYPos;  // +0x3e2
	char m_warpMapName[0x10];  // +0x3e4
	int m_property;  // +0x3f4 (battle40: PDB)
	int m_trapState;  // +0x3f8
	CCharacter* m_master;  // +0x3fc
	unsigned long m_targetAID;  // +0x400
	char m_talkBoxContents[0x50];  // +0x404
	int m_unk454;  // +0x454
	int m_unk458;  // +0x458
	unsigned int m_GroupUniqueID;  // +0x45c
	int m_RadiusRange;  // +0x460
	int m_unk464;  // +0x464
	int m_unk468;  // +0x468
	int m_unk46c;  // +0x46c
	int m_unk470;  // +0x470
	int m_unk474;  // +0x474
	enum GROUP_FLAG
	{
		GROUP_OWNER = 1,
		GROUP_NO_TOUCH = 4,  // doesn't touch anybody by itself: a cell
		GROUP_UNSEEN = 8,  // never shown to the clients
};
	int m_groupFlag;  // +0x828: 9 for the owner, 6 for a cell (nothing reads 2)
	unsigned long m_groupOwnerAID;  // +0x82c: a cell's owner
	void SetGroupCells(std::set<unsigned long> in_Cells);  // 0x71970d, name ours
	void RemoveGroupCell(const unsigned long in_AID);  // 0x715c54, name ours
	void SetInvincibleTime(const int in_Time, const int in_SKID);  // 0x719740, name ours
	std::set<unsigned long> m_groupCells;  // +0x830: the owner's cells
	// +0x838: until when each skill can't touch this one again (CM_SETINVINCIBLE), by SKID; name ours.
	std::map<unsigned long, unsigned long> m_invincibleTime;
	virtual bool GetInvincibleTimeInfo(int in_SKID);  // 0x715e63
};

// SK_SC_MAELSTROM (SkillTypeInfo3rd2_ShadowChaser.cpp): Maelstrom's pull of the skills cast inside it (Suction)
#include "Skills/SK_SC_MAELSTROM.h"
