// CAsyncWorkCheckAttendanceUpdate (ASB7, CheckAttendance\CAsyncWorkCheckAttendanceUpdate.cpp): writes an account's
// attendance (usp_check_attendance_update), then mails the day's reward. While it runs the player holds the wait effect
// 0x120 with the work's wait ID. The class name is Gravity's (RTTI), member names are ours. ASB7 only.
#pragma once
#include "../AsyncDBWork/NAsyncWork.h"

class CAsyncWorkCheckAttendanceUpdate : public NAsyncWork  // 0x40 bytes
{
public:
	CAsyncWorkCheckAttendanceUpdate();  // 0x6e5c8a
	virtual void Reset();  // 0x6e5d8b
	virtual bool Operate();  // 0x6e5f2d
	virtual void Answer();  // 0x6e5da4
	virtual ~CAsyncWorkCheckAttendanceUpdate();

	void Init(int in_AID, int in_Date, int in_Count, bool in_isReward);  // 0x6e5d4c

	unsigned int GetWaitID() const { return m_WaitID; }  // name ours

private:
	int m_AID;  // +0x28
	int m_Date;  // +0x2c: year * 10000 + month * 100 + day
	int m_Count;  // +0x30: days checked in
	unsigned int m_WaitID;  // +0x34
	bool m_isReward;  // +0x38: false only clears the count
	int m_Result;  // +0x3c: 0 done
};
