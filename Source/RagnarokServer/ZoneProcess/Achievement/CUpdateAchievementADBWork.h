// CUpdateAchievementADBWork: saves one achievement of a player (ASB7, AsyncDBWork\CUpdateAchievementADBWork.cpp). The
// class name is Gravity's (RTTI), the members' are ours. ASB7 only.
#pragma once
#include "../AsyncDBWork/NAsyncWork.h"
#include "CPCAchievementMgr.h"

class CUpdateAchievementADBWork : public NAsyncWork  // 0x70 bytes
{
public:
	CUpdateAchievementADBWork();
	virtual void Reset();
	virtual bool Operate();  // 0x6cdacf
	virtual void Answer();  // 0x6cda97
	virtual ~CUpdateAchievementADBWork();

	void Init(const unsigned long in_AID, const unsigned long in_GID, const ACHIEVEMENT_DATA& in_Data);  // 0x6cda30

private:
	int m_Result;  // +0x28: 0 done
	unsigned long m_AID;  // +0x2c
	unsigned long m_GID;  // +0x30
	ACHIEVEMENT_DATA m_Data;  // +0x34
};
