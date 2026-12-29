// CPCMacroDetector (ASB7): a player's part of the macro detector: the picture it has to answer, the tries and the time
// it has left. The class name is Gravity's (RTTI), member names are ours. The player holds it at +0x1da8.
#pragma once
#include "../AegisBuilds.h"

class CPCMacroDetector  // 0x14 bytes
{
public:
	enum { ANSWER_TIME = 15000, TRY_COUNT = 3 };  // names ours

	CPCMacroDetector();  // 0x6fd6bd
	virtual ~CPCMacroDetector();

	void Init();  // 0x6fd6fd
	void ExtendTime();  // 0x6fd70c
	void Start();  // 0x6fd71f
	void DecreaseTry();  // 0x47b290
	int GetImageID() const { return m_ImageID; }

	int m_ImageID;  // +0x4
	int m_TryCount;  // +0x8: tries left
	unsigned long m_LimitTime;  // +0xc
	bool m_isWaiting;  // +0x10: the picture is shown, an answer is due
};
