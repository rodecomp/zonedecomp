// CMacroDetectorMgr: the macro detector (ASB7, MacroDetector\CMacroDetectorMgr.cpp). A GM uploads a picture with its
// answer; every zone keeps the newest one. A GM reports a player, who gets the picture and has three tries of 15
// seconds each to type the answer; without it the player is disconnected. ASB7 only. The names of the classes are Gravity's (RTTI), the
// others are ours; the packets' names too.
#pragma once
#include "../AegisBuilds.h"

#include <vector>

class CPC;

// a picture's bytes
class CCaptcha  // 0x10 bytes
{
public:
	CCaptcha();  // 0x6fc054
	virtual ~CCaptcha();  // 0x6fc080

	const char* GetData() const;  // 0x6fc0e7
	const char* GetData(int in_Offset) const;  // 0x6fc0f5
	int GetSize() const { return (int)m_Data.size(); }
	void Clear();  // 0x6fc112
	void Append(const char* in_pData, int in_Size);  // 0x6fc119
	void Set(const char* in_pData, int in_Size);  // 0x6fc138

private:
	std::vector<char> m_Data;  // +0x4
};

void DebugMessage(CPC* in_pPC, const char* in_pMessage);  // empty in the target; name ours

class CMacroDetectorMgr  // 0x44 bytes
{
public:
	enum { MAX_IMAGE_SIZE = 0x5000 };
	enum { LOG_REPORT = 1, LOG_SUCCESS = 2, LOG_WRONG = 3, LOG_TIMEOUT = 4, LOG_NOT_WAITING = 5 };

	static bool CreateInstance();  // 0x6fca78
	static void DestroyInstance();  // 0x6fcae0
	static CMacroDetectorMgr* GetObj() { return m_cpSelf; }

	// the player's side
	void Report(CPC* in_pReporter, int in_AID);  // 0x6fd035
	void OnImageReceived(CPC* in_pPC);  // 0x6fcf8f: the client has the whole picture
	void OnAnswer(CPC* in_pPC, const char* in_Answer);  // 0x6fce26
	void OnAnswerChecked(int in_AID, bool in_isCorrect, const char* in_Answer);  // 0x6fc75f
	void OnTimeout(CPC* in_pPC);  // 0x6fc5c3

	// the GM's side
	void StartUpload(CPC* in_pPC, const char* in_Answer, short in_ImageSize);  // 0x6fd376
	void Upload(CPC* in_pPC, const char* in_Key, const char* in_pData, int in_Size);  // 0x6fd43a
	void ReqPreview(CPC* in_pPC, int in_ImageID);  // 0x6fd299
	void SendPreview(int in_AID, const CCaptcha& in_Captcha);  // 0x6fd5ba

	// the picture in use
	void OnNewImage(int in_ImageID);  // 0x6fd53f: another zone has inserted one
	void SetImage(int in_ImageID, const CCaptcha& in_Captcha);  // 0x6fcaf8

private:
	CMacroDetectorMgr();  // 0x6fc20c
	// OFFSET: 0x006FC2EA
	// FUNCTION: fn_19143
	virtual ~CMacroDetectorMgr() {}
	bool Init();  // 0x6fcb26
	bool LoadTopImage();  // 0x6fcb65

private:
	static CMacroDetectorMgr* m_cpSelf;  // 0x97efc4

	bool m_bOK;  // +0x4
	int m_ImageID;  // +0x8: 0 none
	CCaptcha m_Captcha;  // +0xc
	CCaptcha m_Upload;  // +0x1c: the picture being uploaded
	char m_UploadAnswer[17];  // +0x2c
	short m_UploadRemain;  // +0x3e
	char m_UploadKey[4];  // +0x40
};
