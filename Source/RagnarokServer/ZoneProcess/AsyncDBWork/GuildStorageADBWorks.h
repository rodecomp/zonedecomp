// The guild storage's DB works (ASB6 only: the base build has no guild storage). Class names from ASB6's RTTI; members,
// methods and record types are ours, their order and types read from ASB6's code. The bodies are in
// GuildStorageADBWorks.inc, which NAsyncDBMgr.cpp includes.
#pragma once
#include "../AegisBuilds.h"
#include "NAsyncDBWork.h"
#include "../Player/Inventory/CItemDBFmtBuffer.h"
#include <string>
#include <vector>

template <class T> class CObjectRecycleMgr;

enum enumGuildStorageADBResult
{
	GUILDSTORAGE_ADB_SUCCESS = 0,
	GUILDSTORAGE_ADB_ERROR_DATA = 1,  // the row's blob is too short or doesn't uncompress
	GUILDSTORAGE_ADB_ERROR = 3,
};

// ASB6 0x640b04: reads a guild's storage items
class CLoadGuildStoreADBWork : public NAsyncDBWork
{
public:
	enumGuildStorageADBResult m_Result;  // +0x14
	unsigned long m_AID;
	int m_GDID;
	unsigned char m_Data[ITEM_DB_BUFFER_SIZE];  // +0x20
	int m_Length;  // +0x447c

private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);

public:
	void Init(const unsigned long in_AID, const int in_GDID);

private:
	CLoadGuildStoreADBWork();
	virtual ~CLoadGuildStoreADBWork();
	friend class CObjectRecycleMgr<CLoadGuildStoreADBWork>;
};

// ASB6 0x640814: saves a guild's storage items
class CGuildStoreUpdateItemADBWork : public NAsyncDBWork
{
public:
	enumGuildStorageADBResult m_Result;  // +0x14
	unsigned long m_AID;
	int m_GDID;
	unsigned long m_GID;  // +0x20
	bool m_bTimeOver;  // +0x24, name ours
	bool m_bAfterCloseStore;  // +0x20
	CItemDBFmtBuffer m_ItemDBFmtBuffer;  // +0x24

private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);

public:
	void Init(const unsigned long in_AID, const int in_GDID, const unsigned long in_GID, const bool in_bAfterCloseStore,
		const bool in_bTimeOver);  // 0x6cc988

private:
	CGuildStoreUpdateItemADBWork();
	virtual ~CGuildStoreUpdateItemADBWork();
	friend class CObjectRecycleMgr<CGuildStoreUpdateItemADBWork>;
};

// ASB6 0x64041c: logs an item put into or taken out of the guild's storage
class CInsertGuildStorageLogADBWork : public NAsyncDBWork
{
public:
	enumGuildStorageADBResult m_Result;  // +0x14
	unsigned long m_AID;

private:
	unsigned long m_GID;  // +0x1c: the query doesn't use it
	char m_CharName[24];  // +0x20
	int m_GDID;  // +0x38
	ITEMID m_ITID;
	int m_Count;  // +0x40
	short m_Action;  // +0x44: 1 put in, 0 taken out
	int m_RefiningLevel;
	__int64 m_UniqueID;  // +0x50
	short m_isIdentified;  // +0x58
	short m_ItemType;
	ITEMID m_Slot1;  // +0x5c
	ITEMID m_Slot2;
	ITEMID m_Slot3;
	ITEMID m_Slot4;
	int m_Time;  // +0x64

	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);

public:
	void Init(const unsigned long in_AID, const unsigned long in_GID, const std::string in_CharName, const int in_GDID,
		const ITEMID in_ITID, const int in_Count, const int in_Action, const int in_RefiningLevel,
		const __int64 in_UniqueID, const int in_isIdentified, const int in_ItemType, const ITEMID in_Slot1,
		const ITEMID in_Slot2, const ITEMID in_Slot3, const ITEMID in_Slot4, const __int64 in_Unused);  // always 0

private:
	CInsertGuildStorageLogADBWork();
	virtual ~CInsertGuildStorageLogADBWork();
	friend class CObjectRecycleMgr<CInsertGuildStorageLogADBWork>;
};

// a line of the guild storage's log, as the client gets it in ZC 0x9da
#pragma pack(push, 1)
struct GUILDSTORAGE_LOG_INFO
{
	int ID;
	ITEMID ITID;
	int Count;  // +0x6
	bool Action;  // +0xa
	int RefiningLevel;
	__int64 UniqueID;  // +0xf: ASB6 doesn't bind it: always 0
	bool isIdentified;  // +0x17
	short ItemType;
	ITEMID Slot[4];  // +0x1a
	char CharName[24];  // +0x22
	char Time[24];  // +0x3a
	bool isLastColumnZero;  // +0x52: column 14 is 0 (its meaning isn't known)
};
#pragma pack(pop)

// ASB6 0x640e68: reads a guild's storage log
class CSelectGuildStorageLogADBWork : public NAsyncDBWork
{
public:
	enumGuildStorageADBResult m_Result;  // +0x14
	unsigned long m_AID;

private:
	int m_GDID;
	int m_Param2;  // +0x20: the query's second parameter, always 0

public:
	std::vector<GUILDSTORAGE_LOG_INFO> m_List;  // +0x24

private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);

public:
	void Init(const unsigned long in_AID, const int in_GDID, const int in_Param2);

private:
	CSelectGuildStorageLogADBWork();
	virtual ~CSelectGuildStorageLogADBWork();
	friend class CObjectRecycleMgr<CSelectGuildStorageLogADBWork>;
};
