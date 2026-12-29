// ESTATE: one effect state's behaviour. Virtual functions and members from the base build's PDB. SetCheckup,
// ResetCheckup and IsResetPretendDead are EStateTypeInfoMgr.cpp's first functions; the constructor and the other tiny
// virtuals are inline (the base build keeps them ICF-folded with look-alikes: CMapRes::IsAgit, N2IDAllocator::Create...).
// ESTATE_SCRIPT, ESTATE_GC_POISON and ESTATE_ITEMSKILL_POSTDELAY: the parents with constructor arguments, made only by
// their children (EStateTypeInfoMgr.obj keeps their constructors).
#pragma once

#include <map>
#include <string>
#include "ZoneEnums.h"

class CActor;
struct EFFECTIVE_INFO;
enum RESET_EFST_TYPE;

class ESTATE
{
public:
	// FOLDED: fn_01344
	virtual bool IsExistScript() { return false; }
	// OFFSET: 0x00429E85
	// FUNCTION: fn_01344
	virtual bool IsGC_POISON() const { return false; }
	// OFFSET: 0x005FCF9C
	// FUNCTION: fn_12171
	virtual RESET_EFST_TYPE IsWANDERERandMINSTRELoverlapDeny() const { return (RESET_EFST_TYPE)10; }
	// OFFSET: 0x0041120D
	// FUNCTION: fn_00643
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3) {}
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual bool ResetCheckup(CActor* in_cpActor, int in_Val, EFFECTIVE_INFO* in_pInfo);
	// OFFSET: 0x0041120A
	// FUNCTION: fn_00642
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3) {}
	// OFFSET: 0x00429E9A
	// FUNCTION: fn_01349
	virtual void Process(CActor* in_cpActor, EFFECTIVE_INFO* const in_pInfo) {}
	std::string GetName() const { return m_name; }
	int GetID() const { return m_EfstID; }
	bool IsSave() const { return m_isSave; }
	virtual bool IsResetPretendDead() const;
	// OFFSET: 0x005B5022
	// FUNCTION: fn_09758
	ESTATE(int in_EfstID, std::string in_Name)
		: m_EfstID(in_EfstID), m_name(in_Name), m_isResetDead(false), m_isResetDispel(false), m_isSave(false),
		  m_isSend(false), m_isSendMultiCast(false), m_isIgnorePretendDead(false), m_isDeBuff(false),
		  m_isResetCLEARANCE(false), m_isActorAppearance(false), m_isBackwardCompatibilitySend(false),
		  m_isResetMADOGEAR(false)
		  , m_isEfstForAID(false), m_isResetMapMove(false)
	{
	}
	// OFFSET: 0x005C5EB7
	// FUNCTION: fn_10625
	virtual ~ESTATE() {}  // inline: every child has a destructor of its own that its deleting destructor calls (0x5ccbed)
protected:
	int m_EfstID;
	std::string m_name;
public:
	// set from EFSTconfig.lua (EStateTypeInfoMgr::LoadConfigFile)
	bool m_isResetDead;
	bool m_isResetDispel;
	bool m_isSave;
	bool m_isSend;
	bool m_isSendMultiCast;
	bool m_isIgnorePretendDead;
	bool m_isDeBuff;
	bool m_isResetCLEARANCE;
	bool m_isActorAppearance;
	bool m_isBackwardCompatibilitySend;
	bool m_isResetMADOGEAR;
	bool m_isEfstForAID;  // +0x2b: "EfstForAID" in the loader's table; the loader reads it and keeps nothing (0x5fcfa8)
	bool m_isResetMapMove;  // +0x2c: ends when the player goes to another map, unless it is saved too
};

// a state with a Buffspecial.sc script: event number -> script position (EStateTypeInfoMgr::InitScript)
class ESTATE_SCRIPT : public ESTATE
{
public:
	// OFFSET: 0x00410561
	// FUNCTION: fn_00608
	virtual bool IsExistScript() { return true; }
	// OFFSET: 0x005C2296
	// FUNCTION: fn_10433
	ESTATE_SCRIPT(int in_EfstID, std::string in_Name) : ESTATE(in_EfstID, in_Name) {}
	// OFFSET: 0x005CFB24
	// FUNCTION: fn_11132
	virtual ~ESTATE_SCRIPT() {}

	std::map<unsigned long, unsigned long> m_eventMap;  // (an unsigned key: the base's find/operator[] are ICF copies of map<unsigned long, ptr>'s)
	// OFFSET: 0x005DC86C
	// FUNCTION: fn_12148
	void AddEvent(const int in_Event, const unsigned long in_Pos) { m_eventMap[in_Event] = in_Pos; }
	unsigned long GetEventPos(const int in_Event) const;  // 0x5fce28, name ours
};

// the Guillotine Cross's poisons: each names the weapon message that applies it
class ESTATE_GC_POISON : public ESTATE
{
public:
	// FOLDED: fn_00608
	virtual bool IsGC_POISON() const { return true; }
	virtual int GetApplyWeaponMSGID() const = 0;
	// OFFSET: 0x005BA714
	// FUNCTION: fn_10037
	ESTATE_GC_POISON(int in_EfstID, std::string in_Name) : ESTATE(in_EfstID, in_Name) {}
	virtual ~ESTATE_GC_POISON() {}
};

// the recall items' post delay (the skill is the third constructor argument)
class ESTATE_ITEMSKILL_POSTDELAY : public ESTATE
{
public:
	// OFFSET: 0x005BCAB2
	// FUNCTION: fn_10151
	ESTATE_ITEMSKILL_POSTDELAY(int in_EfstID, std::string in_Name, int in_SKID) : ESTATE(in_EfstID, in_Name), m_SKID(in_SKID) {}
	virtual ~ESTATE_ITEMSKILL_POSTDELAY() {}
	// FOLDED: fn_01346
	virtual int GetSKID() const { return 0; }
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
protected:
	int m_SKID;
};

#pragma pack(push, 1)
struct ZC_OVERHEAT_POINT  // the Mado's heat to its player (packet 0x983), name ours
{
	short PacketType;
	short index;
	unsigned long AID;
	bool state;
	int TotalMS;
	int RemainMS;
	int val[3];
};
#pragma pack(pop)
