// ASB6 only (AEGIS_ASB6): the ADL's log records, one class for each stored procedure, ASB6 has no
// CItemLog, CMakingLog, ... : the callers get the record from the manager, fill it in and post it. The offsets are ASB6's.
#pragma once
#include "AdvancedDBLog/AdvancedDBLogMgr.h"
#include "ChangeMaterialLog.h"
#include "CompositionLog.h"
#include "HomunLog.h"
#include "ItemLog.h"
#include "MakingLog.h"
#include "MercenaryLog.h"
#include "PetDB.h"
#include "PetLog.h"
#include "PresentLog.h"
#include "RefiningLog.h"
#include "SkillLog.h"
#include "StatusLog.h"
#include "../shared/NIPAddr.h"
#include <vector>

class CPC;
class CCharacter;
class CNpcHomun;
class CNpcMercenary;
class IVItItem;
class CITP;
struct HOMUN_DBINFO;

class CItemLogDB : public CLogDBWork
{
private:
	SITEMLOG m_Log;  // +0x28
	public:
		std::string m_Data1;  // +0x168: a text for some types, otherwise empty
		__int64 m_Data2;  // +0x180

public:
	// OFFSET: 0x0040A90E
	// FUNCTION: fn_00459
	CItemLogDB()
	{
		this->SetName("CItemLogDB");
		this->Init();
	}
	~CItemLogDB();
	virtual void Init();
	virtual int Operate(N3ODBCCtrl& in_ODBCCtrl);

	// false: nothing to log
	bool SetItemLog(int in_Type, CPC* in_src, CCharacter* in_des, IVItItem* in_item, int in_par1, int in_par2,
		const char* in_SenderName, const __int64 in_Identity, std::string in_Data1, __int64 in_Data2);
	void SetMoneyLog(int in_Type, CPC* in_src, CCharacter* in_des, int in_par1, int in_par2, unsigned long in_AuctionID,
		const __int64 in_Identity);
	void SetMailAuctionLog(unsigned long in_AuctionID, int in_Type, unsigned long in_srcAID, unsigned long in_srcGID,
		const char* in_srcCharName, unsigned long in_desAID, unsigned long in_desGID, const char* in_desCharName,
		CommonItemInfo* in_item, int in_Money);
	bool SetMailSendLog(unsigned long in_MailID, int in_Type, CPC* in_src, unsigned long in_desAID, unsigned long in_desGID,
		const char* in_desCharName, CommonItemInfo* in_item, int in_Money);
	void SetMailReceiveLog(CPC* in_des, unsigned long in_srcAID, unsigned long in_srcGID, const char* in_srcCharName,
		CommonItemInfo* in_item, int in_Money);
	bool SetCITPLog(int in_Type, CPC* in_src, CPC* in_des, CITP* in_pITP, int in_par1, int in_par2);  // 0x40aabb, name ours
	// 0x40ae26: a trade with a store assistant; in_pItem NULL: the money. false: nothing to log
	bool SetStoreAssistantLog(int in_Type, CPC* in_pPC, unsigned long in_EmployerAID, unsigned long in_EmployerGID,
		const char* in_EmployerName, IVItItem* in_pItem, int in_Count, int in_Zeny);

private:
	bool SetItem(int in_Type, CPC* in_src, CCharacter* in_des, IVItItem* in_item, int in_par1, int in_par2,
		const char* in_SenderName, const __int64 in_Identity);
};

// the last arguments of CItemLogDB::SetItemLog for a record with nothing but an identity
// a record of an item or zeny in place, as the target has it everywhere; text and data2: the columns data1 and data2
#define AEGIS_ADDITEMLOG(type, src, des, item, par1, par2, identity, text, data2) \
	do \
	{ \
		CLogDBWorkPtr itemLogWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB")); \
		CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(itemLogWork.get()); \
		if (itemLogDB != NULL && itemLogDB->SetItemLog(type, src, des, item, par1, par2, 0, identity, text, data2)) \
			CAdvancedDBLogMgr::GetObj()->Request(itemLogWork); \
	} \
	while (0)

class CMakingLogDB : public CLogDBWork
{
private:
	struct RECORD  // name ours
	{
		unsigned long m_AID;
		char m_AccountName[0x1a];
		unsigned long m_GID;
		char m_CharacterName[0x1a];
		char m_MapName[0x19];
		int m_X;
		int m_Y;
		unsigned char m_Success;  // bound as an int
		unsigned long m_ItemID;
		unsigned long m_Material1;
		unsigned long m_Material2;
		unsigned long m_Material3;
	};
	RECORD m_Record;  // +0x24

public:
	// OFFSET: 0x0040C143
	// FUNCTION: fn_00485
	CMakingLogDB()
	{
		this->SetName("CMakingLogDB");
		SecureZeroMemory(&m_Record, sizeof(m_Record));
	}
	// INLINED
	virtual ~CMakingLogDB() {}
	// OFFSET: 0x0040C2BC
	// FUNCTION: fn_00488
	virtual void Init() { SecureZeroMemory(&m_Record, sizeof(m_Record)); }
	virtual int Operate(N3ODBCCtrl& in_ODBCCtrl);

	void SetMakingLog(CPC* in_pc, unsigned char in_Success, unsigned long in_ItemID, unsigned long in_Material1,
		unsigned long in_Material2, unsigned long in_Material3);
};

class CRefiningLogDB : public CLogDBWork
{
private:
	struct RECORD  // name ours
	{
		unsigned long m_AID;
		char m_AccountName[0x1a];
		unsigned long m_GID;
		char m_CharacterName[0x1a];
		char m_MapName[0x19];
		int m_X;
		int m_Y;
		unsigned char m_Success;  // bound as an int
		unsigned long m_ItemID;
		unsigned long m_ItemLevel;
		__int64 m_SerialNum;
		int m_unknown98;  // the works' +0x98 (0x40e6fc): kept, never written to the DB; every caller gives 0
	};
	RECORD m_Record;  // +0x28

public:
	// OFFSET: 0x0040E595
	// FUNCTION: fn_00556
	CRefiningLogDB()
	{
		this->SetName("CRefiningLogDB");
		SecureZeroMemory(&m_Record, sizeof(m_Record));
	}
	// INLINED
	virtual ~CRefiningLogDB() {}
	// FOLDED: fn_00451
	virtual void Init() { SecureZeroMemory(&m_Record, sizeof(m_Record)); }
	virtual int Operate(N3ODBCCtrl& in_ODBCCtrl);

	void SetRefiningLog(CPC* in_pc, unsigned char in_Success, unsigned long in_ItemID, unsigned long in_ItemLevel,
		__int64 in_SerialNum, int in_unknown98);
};

class CSkillLogDB : public CLogDBWork
{
private:
	struct RECORD  // name ours
	{
		unsigned long m_AID;
		char m_AccountName[0x1a];
		unsigned long m_GID;
		char m_CharacterName[0x1a];
		char m_MapName[0x19];
		int m_X;
		int m_Y;
		unsigned long m_SkillID;
		unsigned long m_SkillLevel;
		unsigned long m_ExtraSkillPoint;
	};
	RECORD m_Record;  // +0x24

public:
	// OFFSET: 0x0040E925
	// FUNCTION: fn_00560
	CSkillLogDB()
	{
		this->SetName("CSkillLogDB");
		SecureZeroMemory(&m_Record, sizeof(m_Record));
	}
	~CSkillLogDB() {}
	// OFFSET: 0x0040EA7B
	// FUNCTION: fn_00563
	virtual void Init() { SecureZeroMemory(&m_Record, sizeof(m_Record)); }
	virtual int Operate(N3ODBCCtrl& in_ODBCCtrl);

	void SetSkillLog(CPC* in_pc, unsigned long in_SkillID, unsigned long in_SkillLevel, unsigned long in_ExtraSkillPoint);
};

class CStatusLogDB : public CLogDBWork
{
private:
	struct RECORD  // name ours
	{
		unsigned long m_AID;
		char m_AccountName[0x1a];
		unsigned long m_GID;
		char m_CharacterName[0x1a];
		char m_MapName[0x19];
		int m_X;
		int m_Y;
		unsigned long m_Str;
		unsigned long m_Agi;
		unsigned long m_Vit;
		unsigned long m_Int;
		unsigned long m_Dex;
		unsigned long m_Luk;
		unsigned long m_JobPoint;
	};
	RECORD m_Record;  // +0x24

public:
	// OFFSET: 0x0040EC8B
	// FUNCTION: fn_00565
	CStatusLogDB()
	{
		this->SetName("CStatusLogDB");
		SecureZeroMemory(&m_Record, sizeof(m_Record));
	}
	~CStatusLogDB() {}
	// OFFSET: 0x0040EE85
	// FUNCTION: fn_00568
	virtual void Init() { SecureZeroMemory(&m_Record, sizeof(m_Record)); }
	virtual int Operate(N3ODBCCtrl& in_ODBCCtrl);

	void SetStatusLog(CCharacter* in_character, unsigned long in_Str, unsigned long in_Agi, unsigned long in_Vit,
		unsigned long in_Int, unsigned long in_Dex, unsigned long in_Luk, unsigned long in_JobPoint);
};

class CCompositionLogDB : public CLogDBWork
{
private:
	struct RECORD  // name ours
	{
		unsigned long m_AID;
		char m_AccountName[0x1a];
		unsigned long m_GID;
		char m_CharacterName[0x1a];
		char m_MapName[0x19];
		int m_X;
		int m_Y;
		unsigned long m_CardID;
		unsigned long m_Slot1;
		unsigned long m_Slot2;
		unsigned long m_Slot3;
		unsigned long m_Slot4;
		unsigned long m_EquipItem;
		__int64 m_SerialNum;
	};
	RECORD m_Record;  // +0x28

public:
	// OFFSET: 0x00409DE7
	// FUNCTION: fn_00448
	CCompositionLogDB()
	{
		this->SetName("CCompositionLogDB");
		SecureZeroMemory(&m_Record, sizeof(m_Record));
	}
	~CCompositionLogDB() {}
	// OFFSET: 0x00409F86
	// FUNCTION: fn_00451
	virtual void Init() { SecureZeroMemory(&m_Record, sizeof(m_Record)); }
	virtual int Operate(N3ODBCCtrl& in_ODBCCtrl);

	void SetCompositionLog(CPC* in_pc, unsigned long in_CardID, unsigned long in_Slot1, unsigned long in_Slot2,
		unsigned long in_Slot3, unsigned long in_Slot4, unsigned long in_EquipItem, __int64 in_SerialNum);
};

class CPresentLogDB : public CLogDBWork
{
private:
	struct RECORD  // name ours
	{
		unsigned long m_AID;
		char m_AccountName[0x1a];
		unsigned long m_GID;
		char m_CharacterName[0x1a];
		char m_MapName[0x19];
		int m_X;
		int m_Y;
		unsigned long m_ItemID;
	};
	RECORD m_Record;  // +0x24

public:
	// OFFSET: 0x0040E25F
	// FUNCTION: fn_00551
	CPresentLogDB()
	{
		this->SetName("CPresentLogDB");
		SecureZeroMemory(&m_Record, sizeof(m_Record));
	}
	~CPresentLogDB() {}
	// OFFSET: 0x0040E3B9
	// FUNCTION: fn_00554
	virtual void Init() { SecureZeroMemory(&m_Record, sizeof(m_Record)); }
	virtual int Operate(N3ODBCCtrl& in_ODBCCtrl);

	void SetPresentLog(CPC* in_pc, unsigned long in_ItemID);
};

class CHomunLogDB : public CLogDBWork
{
private:
	struct RECORD  // name ours
	{
		unsigned long m_AID;  // the IDs stay 0, and the account name is not written
		char m_AccountName[0x1a];
		unsigned long m_GID;
		char m_CharacterName[0x1a];
		char m_MapName[0x19];
		int m_X;
		int m_Y;
		char m_Describe[0x10];
		int m_Fullness;
		int m_Relation;
		int m_Job;
		int m_Level;
		int m_HP;
		int m_MaxHP;
		int m_SP;
		int m_MaxSP;
		int m_Str;
		int m_Agi;
		int m_Vit;
		int m_Int;
		int m_Dex;
		int m_Luk;
		int m_SKPoint;
	};
	RECORD m_Record;  // +0x24

public:
	// OFFSET: 0x0040A203
	// FUNCTION: fn_00453
	CHomunLogDB()
	{
		this->SetName("CHomunLogDB");
		SecureZeroMemory(&m_Record, sizeof(m_Record));
	}
	~CHomunLogDB() {}
	// OFFSET: 0x0040A5BB
	// FUNCTION: fn_00457
	virtual void Init() { SecureZeroMemory(&m_Record, sizeof(m_Record)); }
	virtual int Operate(N3ODBCCtrl& in_ODBCCtrl);

	void SetHomunLog(CNpcHomun* in_homun, HOMUN_DBINFO* in_info, short in_Type);
	void SetHomunLog(CPC* in_owner, HOMUN_DBINFO in_info, short in_Type);  // 0x40a43d
};

class CLevelUPJobChangeLogDB : public CLogDBWork
{
public:
	enum { TYPE_LEVELUP = 0, TYPE_JOBCHANGE = 1, TYPE_JOBLEVELUP = 2 };  // names ours

private:
	struct RECORD  // name ours
	{
		int m_AID;
		int m_GID;
		int m_Type;
		int m_Level;
		int m_JobLevel;
		int m_Job;
		__int64 m_Exp;
		char m_MapName[0x10];
		int m_X;
		int m_Y;
	};
	RECORD m_Record;  // +0x24

public:
	// OFFSET: 0x0040BA5E
	// FUNCTION: fn_00472
	CLevelUPJobChangeLogDB()
	{
		this->SetName("CLevelUPJobChangeLogDB");
		memset(&m_Record, 0, sizeof(m_Record));
	}
	~CLevelUPJobChangeLogDB();
	// OFFSET: 0x0040BB9E
	// FUNCTION: fn_00476
	virtual void Init() { memset(&m_Record, 0, sizeof(m_Record)); }
	virtual int Operate(N3ODBCCtrl& in_ODBCCtrl);

	void SetLevelUPJobChangeLog(const int& in_AID, const int& in_GID, const int& in_Type, const int& in_Level,
		const int& in_JobLevel, const int& in_Job, const __int64 in_Exp, const char* in_pMapName, const int& in_X,
		const int& in_Y);
};

class CMercenaryLogDB : public CLogDBWork
{
private:
	int m_Type;  // +0x24
	unsigned long m_AID;
	char m_AccountName[0x19];
	unsigned long m_GID;  // +0x48
	char m_CharacterName[0x19];
	int m_Job;  // +0x68
	int m_RemainLife;
	int m_KillCount;

public:
	// OFFSET: 0x0040C4FE
	// FUNCTION: fn_00490
	CMercenaryLogDB()
	{
		this->SetName("CMercenaryLogDB");
		this->Init();
	}
	~CMercenaryLogDB() {}
	virtual void Init();
	virtual int Operate(N3ODBCCtrl& in_ODBCCtrl);

	void SetMercenaryLog(int in_Type, CNpcMercenary* in_mercenary, CPC* in_pc);
};

class CBOSSMOBhuntingLogDB : public CLogDBWork
{
public:
	struct ATTACKER  // name ours
	{
		int type;  // CActor::GetType()
		int AID;
		int GID;
		int damage;
		int isKiller;

		ATTACKER(int in_Type, int in_AID, int in_GID, int in_Damage, int in_isKiller)
			: type(in_Type), AID(in_AID), GID(in_GID), damage(in_Damage), isKiller(in_isKiller)
		{
		}
	};

private:
	int m_MobJob;  // +0x24
	char m_MobName[0x18];
	char m_MapName[0x10];  // +0x40
	int m_X;
	int m_Y;
	std::vector<ATTACKER> m_Attackers;  // +0x58

public:
	// OFFSET: 0x004095BA
	// FUNCTION: fn_00432
	CBOSSMOBhuntingLogDB()
	{
		this->SetName("CBOSSMOBhuntingLogDB");
		this->Init();
	}
	// OFFSET: 0x0040965B
	// FUNCTION: fn_00434
	~CBOSSMOBhuntingLogDB() {}
	virtual void Init();  // m_MobJob keeps its value
	virtual int Operate(N3ODBCCtrl& in_ODBCCtrl);

	void SetBossHuntingLog(int in_MobJob, const char* in_pMobName, const char* in_pMapName, int in_X, int in_Y,
		const std::vector<ATTACKER>& in_Attackers);
};

class CPetLogDB : public CLogDBWork
{
private:
	unsigned long m_GID;  // +0x24
	PET_PROPERTY m_Property;  // +0x28
	char m_MapName[0x10];  // +0x5c
	int m_LogType;  // +0x6c

public:
	// OFFSET: 0x0040CD88
	// FUNCTION: fn_00501
	CPetLogDB()
	{
		this->SetName("CPetLogDB");
		this->Init();
	}
	~CPetLogDB() {}
	virtual void Init();
	virtual int Operate(N3ODBCCtrl& in_ODBCCtrl);

	void SetPetLog(const unsigned long in_GID, const PET_PROPERTY in_Property, const char* in_pMapName, const int in_LogType);
};

class CChangeMaterialLogDB : public CLogDBWork
{
private:
	struct RECORD  // name ours
	{
		int m_Action;
		int m_ZSID;
		int m_GID;
		char m_MapName[0x11];
		int m_X;
		int m_Y;
		int m_ITID;
		int m_Count;
		int m_Slot1;
		int m_Slot2;
		int m_Slot3;
		int m_Slot4;
		int m_RefiningLevel;
		__int64 m_SerialNum;
	};
	RECORD m_Record;  // +0x28

public:
	// OFFSET: 0x00409A35
	// FUNCTION: fn_00443
	CChangeMaterialLogDB()
	{
		this->SetName("CChangeMaterialLogDB");
		this->Init();
	}
	~CChangeMaterialLogDB() {}
	virtual void Init();
	virtual int Operate(N3ODBCCtrl& in_ODBCCtrl);

	bool SetChangeMaterialLog(int in_Action, CPC* in_pc, IVItItem* in_item, int in_Count);
};

class CPlayTimeLogDB : public CLogDBWork
{
private:
	struct RECORD  // name ours
	{
		char m_MapName[0x10];
		int m_MapID;
		int m_GID;
		int m_Job;
		int m_PlaySeconds;
	};
	RECORD m_Record;  // +0x24

public:
	// OFFSET: 0x0040D100
	// FUNCTION: fn_00506
	CPlayTimeLogDB()
	{
		this->SetName("CPlayTimeLogDB");
		this->Init();
	}
	virtual ~CPlayTimeLogDB();
	virtual void Init();
	virtual int Operate(N3ODBCCtrl& in_ODBCCtrl);

	void SetPlayTimeLog(const std::string in_MapName, int in_MapID, int in_GID, int in_Job, int in_PlaySeconds);
};

class CZenyCheckSumDBLog : public CLogDBWork
{
private:
	int m_Time;  // +0x24: the key again; nothing reads it
	std::string m_ServerName;  // +0x28
	int m_ZSID;  // +0x44
	int m_AID;
	int m_GID;
	std::string m_CharacterName;  // +0x50
	int m_Zeny;  // +0x6c: in the database
	int m_CheckSumZeny;  // +0x70: what the check sum gives

public:
	// OFFSET: 0x0040FB23
	// FUNCTION: fn_00587
	CZenyCheckSumDBLog() { this->SetName("CZenyCheckSumDBLog"); }
	// OFFSET: 0x0040FB99
	// FUNCTION: fn_00588
	virtual ~CZenyCheckSumDBLog() { Sleep(0); }
	// FOLDED: fn_00591
	virtual void Init() {}
	virtual int Operate(N3ODBCCtrl& in_ODBCCtrl);

	void SetZenyCheckSumLog(const std::string in_ServerName, int in_ZSID, int in_AID, int in_GID,
		const std::string in_CharacterName, int in_Zeny, int in_CheckSumZeny);
};

// what happened to a mail (RODEX): offsets are ASB7's. Member names ours.
class CRoDexLogDB : public CLogDBWork
{
public:
	struct ITEM  // 0x10 bytes; name ours
	{
		ITEMID ITID;
		short Count;
		__int64 UniqueID;
	};

	ITEM m_Item;  // +0x20
	__int64 m_MailID;  // +0x30
	int m_unknown38;  // +0x38: nothing writes it (0x40ffac)
	int m_SenderAID;  // +0x3c
	int m_SenderGID;
	int m_ReceiverAID;  // +0x44
	int m_ReceiverGID;
	char m_SenderName[0x18];  // +0x4c
	char m_ReceiverName[0x18];  // +0x64
	int m_MapID;  // +0x7c
	__int64 m_Zeny;  // +0x80
	unsigned char m_Type;  // +0x88: 1 mail written, 0 not (0x6c7b24)
	TIMESTAMP_STRUCT m_SendTime;  // +0x8c
	TIMESTAMP_STRUCT m_ExpireTime;  // +0x9c

	// OFFSET: 0x0040FE7E
	// FUNCTION: fn_00593
	CRoDexLogDB()
	{
		this->SetName("CRoDexLogDB");
		this->Init();
	}
	virtual void Init();
	virtual int Operate(N3ODBCCtrl& in_ODBCCtrl);
	virtual ~CRoDexLogDB();

	// a mail alone (0x40ffac), one of its items (0x41004d), its zeny (0x4100b7)
	void Set(const __int64 in_MailID, const int in_SenderAID, const int in_SenderGID, const int in_ReceiverAID,
		const int in_ReceiverGID, const char* in_SenderName, const char* in_ReceiverName, const int in_MapID,
		const unsigned char in_Type, const TIMESTAMP_STRUCT& in_SendTime, const TIMESTAMP_STRUCT& in_ExpireTime);
	void Set(const __int64 in_MailID, const int in_SenderAID, const int in_SenderGID, const int in_ReceiverAID,
		const int in_ReceiverGID, const char* in_SenderName, const char* in_ReceiverName, const int in_MapID,
		const unsigned char in_Type, const TIMESTAMP_STRUCT& in_SendTime, const TIMESTAMP_STRUCT& in_ExpireTime,
		const ITEM& in_Item);
	void Set(const __int64 in_MailID, const int in_SenderAID, const int in_SenderGID, const int in_ReceiverAID,
		const int in_ReceiverGID, const char* in_SenderName, const char* in_ReceiverName, const int in_MapID,
		const unsigned char in_Type, const TIMESTAMP_STRUCT& in_SendTime, const TIMESTAMP_STRUCT& in_ExpireTime,
		const __int64 in_Zeny);
};

// a report or an answer of the macro detector; member names ours. The target takes the map's name and the place too and
// drops them.
class CPackageItemTestLogDB : public CLogDBWork  // the GM command packageitemtest: how often an item came out
{
public:
	std::string m_MapName;  // +0x20
	int m_CharacterID;  // +0x38
	short m_xPos;  // +0x3c
	short m_yPos;
	std::string m_AccountName;  // +0x40
	std::string m_CharacterName;  // +0x58
	unsigned long m_IP;  // +0x70
	int m_PackageITID;  // +0x74
	int m_ITID;  // +0x78
	int m_Times;  // +0x7c

	// OFFSET: 0x0040C88B
	// FUNCTION: fn_00495
	CPackageItemTestLogDB()
	{
		this->SetName("CPackageItemTestLogDB");
		this->Init();
	}
	virtual void Init();  // 0x40c984
	virtual int Operate(N3ODBCCtrl& in_ODBCCtrl);  // 0x40ca83
	virtual ~CPackageItemTestLogDB();
	void SetLog(const char* in_MapName, const int in_CharacterID, const unsigned short in_xPos, const unsigned short in_yPos, const char* in_AccountName,
		const char* in_CharacterName, const unsigned long in_IP, const int in_PackageITID, const int in_ITID, const int in_Times);  // 0x40c9a9
};

class CMacroDetectorLogDB : public CLogDBWork
{
public:
	unsigned char m_Type;  // CMacroDetectorMgr::LOG_*
	int m_ReporterGID;
	int m_AID;
	int m_GID;
	int m_ImageID;
	char m_ReporterName[25];
	char m_Name[25];
	char m_Answer[17];

	// OFFSET: 0x0040BDB2
	// FUNCTION: fn_00478
	CMacroDetectorLogDB()
	{
		this->SetName("CMacroDetectorLogDB");
		this->Init();
	}
	virtual void Init();  // 0x40bf61
	virtual int Operate(N3ODBCCtrl& in_ODBCCtrl);
	virtual ~CMacroDetectorLogDB();
	void SetLog(int in_Type, int in_AID, int in_GID, const char* in_Name, int in_ImageID, const char* in_Answer,
		std::string in_MapName, int in_X, int in_Y);  // 0x40be75: the place is not kept
	void SetReportLog(int in_ReporterGID, const char* in_ReporterName, int in_AID, int in_GID, const char* in_Name,
		int in_ImageID, std::string in_MapName, int in_X, int in_Y);  // 0x40bee9: neither here
};

// a purchase with cash or points; member names ours
class CTWSSCashDBLog : public CLogDBWork
{
public:
	__int64 m_ID;  // +0x20: the purchase, also in its CTWSSCashShopDBLog records
	int m_ZSID;
	char m_MapName[16];  // +0x2c
	int m_AID;
	char m_AccountName[24];  // +0x40
	int m_GID;
	char m_CharacterName[24];  // +0x5c
	char m_IP[20];  // +0x74
	int m_X;
	int m_Y;
	char m_ShopName[51];  // +0x90: the NPC's name or "simple cash shop"
	int m_UsedCash;  // +0xc4
	int m_UsedPoint;
	int m_BeforeCash;
	int m_AfterCash;
	int m_BeforePoint;
	int m_AfterPoint;

	// OFFSET: 0x0040F100
	// FUNCTION: fn_00570
	CTWSSCashDBLog()
	{
		this->SetName("CTWSSCashDBLog");
		this->Init();
	}
	virtual void Init();  // 0x40f215
	virtual int Operate(N3ODBCCtrl& in_ODBCCtrl);
	virtual ~CTWSSCashDBLog();
	void Set(__int64 in_ID, CPC* in_pPC, CCharacter* in_pShopNPC, int in_ITID, int in_Count, int in_UsedCash, int in_UsedPoint,
		int in_BeforeCash, int in_AfterCash, int in_BeforePoint, int in_AfterPoint);  // 0x40f1c6
	void SetShop(CCharacter* in_pShopNPC);  // 0x40f675, with the next two; names ours
	void SetPC(CPC* in_pPC);  // 0x40f5b0
	void SetCash(int in_UsedCash, int in_UsedPoint, int in_BeforeCash, int in_AfterCash, int in_BeforePoint, int in_AfterPoint);  // 0x40f573
};

// one item of a purchase
class CTWSSCashShopDBLog : public CLogDBWork
{
public:
	enum enumType
	{
		TYPE_GIVEN = 1,
		TYPE_FAIL = 2  // no item came out
	};
	__int64 m_PurchaseID;  // +0x20
	int m_Type;
	int m_AID;
	int m_GID;
	int m_Price;
	int m_ITID;  // +0x38
	char m_ItemName[24];
	int m_Count;  // +0x54
	__int64 m_ItemUniqueID;
	int m_Slot[4];  // +0x60
	int m_RefiningLevel;

	// OFFSET: 0x0040F6A8
	// FUNCTION: fn_00579
	CTWSSCashShopDBLog()
	{
		this->SetName("CTWSSCashShopDBLog");
		this->Init();
	}
	virtual void Init();  // 0x40f7ad
	virtual int Operate(N3ODBCCtrl& in_ODBCCtrl);
	virtual ~CTWSSCashShopDBLog();
	void Set(int in_Type, __int64 in_PurchaseID, CPC* in_pPC, int in_Price, IVItItem* in_pItem);  // 0x40f76b
	void SetPC(CPC* in_pPC);  // 0x40fafb, names ours
	void SetItem(IVItItem* in_pItem);  // 0x40fa76
};

// what nProtect GameGuard's check gave; nothing makes one. Member names ours.
class CNprotectGameguardCSAuthDBLog : public CLogDBWork
{
public:
	std::string m_AccountName;  // +0x20
	int m_AID;  // +0x38
	std::string m_CharacterName;  // +0x3c
	int m_GID;  // +0x54
	NIPAddr m_IP;  // +0x58

	// OFFSET: 0x00714BCD
	// FUNCTION: fn_19844
	CNprotectGameguardCSAuthDBLog()  // 0x714bcd
	{
		this->SetName("CNprotectGameguardCSAuthDBLog");
	}
	// FOLDED: fn_00591
	virtual void Init() {}
	// OFFSET: 0x00714C4F
	// FUNCTION: fn_19845
	virtual ~CNprotectGameguardCSAuthDBLog() {}
	virtual int Operate(N3ODBCCtrl& in_ODBCCtrl);  // 0x714ce0
};

// the bank (0x40927e, 0x409343); member names ours
class CBankingLogDB : public CLogDBWork
{
public:
	enum enumType  // what the zone did when it wrote the record
	{
		TYPE_DEPOSIT = 0,  // asked the database for it
		TYPE_DEPOSIT_DONE = 1,
		TYPE_DEPOSIT_FAIL = 2,
		TYPE_WITHDRAW = 3,
		TYPE_WITHDRAW_DONE = 4,
		TYPE_WITHDRAW_FAIL = 5,
	};

	int m_AID;  // +0x20
	int m_GID;
	char m_MapName[16];  // +0x28
	int m_Money;  // +0x38: the character's
	int m_Amount;
	__int64 m_Balance;  // +0x40: 0 but for the two _DONE
	short m_Type;  // +0x48

	// OFFSET: 0x00409022
	// FUNCTION: fn_00417
	CBankingLogDB()
	{
		this->SetName("CBankingLogDB");
		this->Init();
	}
	virtual void Init();
	void SetBankingLog(int in_AID, int in_GID, std::string in_MapName, int in_Money, int in_Amount, __int64 in_Balance,
		short in_Type, __int64 in_unused);  // 0x40927e, name ours; the last one is always 0 and not looked at
	virtual int Operate(N3ODBCCtrl& in_ODBCCtrl);
	virtual ~CBankingLogDB();
};

// a record of the bank in place, as the target has it
#define AEGIS_ADDBANKINGLOG(pc, amount, balance, type) \
	CLogDBWorkPtr bankingLogWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CBankingLogDB")); \
	CBankingLogDB* bankingLogDB = static_cast<CBankingLogDB*>(bankingLogWork.get()); \
	if (bankingLogDB != NULL) \
	{ \
		std::pair<bool, CMapInfo> mapInfo = CMapInfoMgr::GetObj()->GetMapInfo(pc->GetMapID()); \
		if (mapInfo.first == true) \
		{ \
			bankingLogDB->SetBankingLog(pc->GetAccountID(), pc->GetCharacterID(), mapInfo.second.Name, \
				pc->m_characterInfo.money, amount, balance, type, 0); \
			CAdvancedDBLogMgr::GetObj()->Request(bankingLogWork); \
		} \
	}
