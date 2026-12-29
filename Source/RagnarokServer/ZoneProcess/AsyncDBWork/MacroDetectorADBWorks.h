// The database works of the macro detector (ASB7; AsyncDBWork\CInsertMacroDetectorADBWork.cpp and two more). The class
// names are Gravity's (RTTI), member names are ours. ASB7 only.
#pragma once
#include "NAsyncWork.h"

#include "../MacroDetector/CMacroDetectorMgr.h"

// usp_insert_macrodetector: an uploaded picture; the inter server then tells all zones its number
class CInsertMacroDetectorADBWork : public NAsyncWork  // 0x60 bytes
{
public:
	CInsertMacroDetectorADBWork();
	virtual void Reset();  // 0x6cd255
	virtual bool Operate();  // 0x6cd2ac
	virtual void Answer();  // 0x6cd27f
	virtual ~CInsertMacroDetectorADBWork();

	void Init(int in_AID, int in_GID, const char* in_Answer, const CCaptcha& in_Captcha);  // 0x6cd1f4

private:
	int m_Result;  // +0x28: 0 done
	int m_GID;  // +0x2c
	CCaptcha m_Captcha;  // +0x30
	int m_ImageID;  // +0x40: the procedure's answer
	char m_Answer[17];  // +0x44
	int m_Time;  // +0x58
};

// usp_get_macrodetector: a picture by its number
class CGetMacroDetectorADBWork : public NAsyncWork  // 0x48 bytes
{
public:
	enum enumType { TYPE_USE = 0, TYPE_PREVIEW = 1 };  // names ours

	CGetMacroDetectorADBWork();
	virtual void Reset();  // 0x6c8e2f
	virtual bool Operate();  // 0x6c8e81
	virtual void Answer();  // 0x6c8e49
	virtual ~CGetMacroDetectorADBWork();

	void Init(int in_Type, int in_ImageID, int in_AID);  // 0x6c8de9

private:
	int m_Result;  // +0x28: 0 done
	CCaptcha m_Captcha;  // +0x2c
	int m_ImageID;  // +0x3c
	int m_AID;  // +0x40: who sees the preview
	int m_Type;  // +0x44
};

// usp_check_macrodetector_answer: is it the picture's answer?
class CCheckMacroDetectorAnswerADBWork : public NAsyncWork  // 0x48 bytes
{
public:
	CCheckMacroDetectorAnswerADBWork();
	virtual void Reset();  // 0x6c8a1b
	virtual bool Operate();  // 0x6c8a5c
	virtual void Answer();  // 0x6c8a3e
	virtual ~CCheckMacroDetectorAnswerADBWork();

	void Init(int in_AID, int in_ImageID, const char* in_Answer);  // 0x6c89da

private:
	int m_Result;  // +0x28: 0 done
	int m_AID;  // +0x2c
	int m_ImageID;  // +0x30
	char m_Answer[17];  // +0x34
	bool m_isCorrect;  // +0x45
};
