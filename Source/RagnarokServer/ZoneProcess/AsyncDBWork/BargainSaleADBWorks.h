// The bargain sale's DB works (ASB6 only). Class names from ASB6's RTTI; the names of the members are ours. The bodies are
// in BargainSaleADBWorks.inc, which NAsyncDBMgr.cpp includes.
#pragma once
#include "../AegisBuilds.h"
#include "NAsyncDBWork.h"
#include "../CCashBargainSaleMgr.h"
#include <vector>

template <class T> class CObjectRecycleMgr;

#define BARGAINSALE_C_ITID SQL_C_SLONG  // item numbers have 4 bytes

struct BARGAIN_SALE_DBITEM
{
	ITEMID ITID;
	int price;
	int count;
	int startTime;
	int endTime;
	int state;
	BARGAIN_SALE_DBITEM(const ITEMID in_ITID, const int in_Price, const int in_Count, const int in_StartTime,
		const int in_EndTime, const int in_State)
		: ITID(in_ITID), price(in_Price), count(in_Count), startTime(in_StartTime), endTime(in_EndTime), state(in_State)
	{
	}
	~BARGAIN_SALE_DBITEM() {}
};

enum enumBargainSaleADBResult
{
	BARGAINSALE_ADB_SUCCESS = 0,
	BARGAINSALE_ADB_ERROR = 2,
};

// ASB7 gives Init the state (0x6c5297), its one caller 0 (0x514f2c).
// ASB6 0x63fcdd
class CBargainSaleItemInsertADBWork : public NAsyncDBWork
{
public:
	unsigned long m_AID;  // +0x14, the GM
	ITEMID m_ITID;  // +0x18
	int m_Price;  // +0x1c
	int m_Count;
	int m_StartTime;
	int m_EndTime;
	int m_State;  // +0x2c, 0
	enumBargainSaleADBResult m_Result;  // +0x30

private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);

public:
	void Init(const unsigned long in_AID, const ITEMID in_ITID, const int in_Price, const int in_Count,
		const int in_StartTime, const int in_EndTime , const int in_State);

private:
	CBargainSaleItemInsertADBWork();
	virtual ~CBargainSaleItemInsertADBWork();
	friend class CObjectRecycleMgr<CBargainSaleItemInsertADBWork>;
};

// ASB6 0x640138
class CBargainSaleItemUpdateADBWork : public NAsyncDBWork
{
public:
	ITEMID m_ITID;  // +0x14
	int m_Price;  // +0x18
	int m_Count;
	int m_StartTime;
	int m_EndTime;
	int m_State;  // +0x28
	enumBargainSaleADBResult m_Result;  // +0x2c

private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);

public:
	void Init(const ITEMID in_ITID, const int in_Price, const int in_Count, const int in_StartTime,
		const int in_EndTime, const int in_State);

private:
	CBargainSaleItemUpdateADBWork();
	virtual ~CBargainSaleItemUpdateADBWork();
	friend class CObjectRecycleMgr<CBargainSaleItemUpdateADBWork>;
};

// ASB6 0x63f798
class CBargainSaleItemDeleteADBWork : public NAsyncDBWork
{
public:
	ITEMID m_ITID;  // +0x14
	enumBargainSaleADBResult m_Result;  // +0x18

private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);

public:
	void Init(const ITEMID in_ITID);

private:
	CBargainSaleItemDeleteADBWork();
	virtual ~CBargainSaleItemDeleteADBWork();
	friend class CObjectRecycleMgr<CBargainSaleItemDeleteADBWork>;
};

// ASB6 0x63f8ea: every item
class CBargainSaleItemInitADBWork : public NAsyncDBWork
{
public:
	std::vector<BARGAIN_SALE_DBITEM> m_List;  // +0x14
	enumBargainSaleADBResult m_Result;  // +0x24

private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);

public:
	void Init();
	const std::vector<BARGAIN_SALE_DBITEM> GetItemList() const;  // 0x6413d3

private:
	CBargainSaleItemInitADBWork();
	virtual ~CBargainSaleItemInitADBWork();
	friend class CObjectRecycleMgr<CBargainSaleItemInitADBWork>;
};

// ASB6 0x63ff08: one item
class CBargainSaleItemSelectADBWork : public NAsyncDBWork
{
public:
	ITEMID m_ITID;  // +0x14
	int m_Price;  // +0x18
	int m_Count;
	int m_StartTime;
	int m_EndTime;
	int m_State;  // +0x28
	enumBargainSaleADBResult m_Result;  // +0x2c

private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);

public:
	void Init(const ITEMID in_ITID);
	const ITEMID GetITID() const { return m_ITID; }
	const int GetPrice() const { return m_Price; }
	const int GetCount() const { return m_Count; }
	const int GetStartTime() const { return m_StartTime; }
	const int GetEndTime() const { return m_EndTime; }

private:
	CBargainSaleItemSelectADBWork();
	virtual ~CBargainSaleItemSelectADBWork();
	friend class CObjectRecycleMgr<CBargainSaleItemSelectADBWork>;
};
