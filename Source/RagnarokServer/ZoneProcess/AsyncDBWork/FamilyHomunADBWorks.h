// The homunculus row and the end of a family through the async queue (ASB7, cinserthomunadbwork.cpp,
// cupdatehomunadbwork.cpp, cdeletehomunadbwork.cpp, cnewdeletefamilyadbwork.cpp; 0x6c8b75-0x6c8d10, 0x6cc9bf-0x6cd104,
// 0x6cd789-0x6cd976, 0x6ce26c-0x6ce747). Class names from RTTI, members ours, offsets ASB7's. ASB6 has CMerceDB's
// functions and CDeleteFamilyADBWork instead. ASB7 only.
#pragma once
#include "../AegisBuilds.h"

#include "../HOMUN_DBINFO.h"
#include "NAsyncWork.h"

class CInsertHomunADBWork : public NAsyncWork
{
public:
	CInsertHomunADBWork();
	virtual void Reset();  // 0x6ccb6c
	virtual bool Operate();  // 0x6ccd4c, usp_homun_insert_info_2
	virtual void Answer();  // 0x6ccc1d: the player gets the record
	virtual ~CInsertHomunADBWork();

	void Init(const unsigned long in_AID, const unsigned long in_GID, const HOMUN_DBINFO* in_pInfo);  // 0x6ccb16

private:
	int m_Result;  // +0x28, 0: written
	HOMUN_DBINFO m_Info;  // +0x2c
	unsigned long m_GID;  // +0x80
	unsigned long m_AID;
};

class CUpdateHomunADBWork : public NAsyncWork
{
public:
	CUpdateHomunADBWork();
	virtual void Reset();  // 0x6ce39f
	virtual bool Operate();  // 0x6ce3bd, usp_homun_update_info_2
	// FOLDED: fn_00591
	virtual void Answer() {}
	virtual ~CUpdateHomunADBWork();

	void Init(const unsigned long in_AID, const unsigned long in_GID, const HOMUN_DBINFO in_Info);  // 0x6ce337

private:
	int m_Result;  // +0x28
	HOMUN_DBINFO m_Info;  // +0x2c
	unsigned long m_GID;  // +0x80
};

class CDeleteHomunADBWork : public NAsyncWork
{
public:
	CDeleteHomunADBWork();
	virtual void Reset();  // 0x6c8c49
	virtual bool Operate();  // 0x6c8c55, usp_homun_delete_info
	// FOLDED: fn_00591
	virtual void Answer() {}
	virtual ~CDeleteHomunADBWork();

	void Init(const unsigned long in_AID, const unsigned long in_GID);  // 0x6c8c2b

private:
	int m_Result;  // +0x28
	unsigned long m_GID;
};

class CNewDeleteFamilyADBWork : public NAsyncWork
{
public:
	CNewDeleteFamilyADBWork();
	virtual void Reset();  // 0x6cd875
	virtual bool Operate();  // 0x6cd8c6, usp_delete_family2
	virtual void Answer();  // 0x6cd88b: CPC::OnBabyIndependence
	virtual ~CNewDeleteFamilyADBWork();

	void Init(const unsigned long in_AID, const unsigned long in_GID, const int in_FamilyIndex, const bool in_isGift);  // 0x6cd848

private:
	int m_Result;  // +0x28
	unsigned long m_AID;
	unsigned long m_GID;
	int m_FamilyIndex;
	bool m_isGift;  // +0x38
};
