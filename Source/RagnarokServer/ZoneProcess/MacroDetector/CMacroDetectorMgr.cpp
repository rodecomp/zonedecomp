// CMacroDetectorMgr (ASB7, see the header).
#include "PC.h"
#include "CMacroDetectorMgr.h"

#include "MacroDetectorPackets.h"
#include "ActorScheduler.h"
#include "CharacterMgr.h"
#include "TimeEventNotify.h"
#include "ZoneEnums.h"
#include "ZoneProcessStuff.h"
#include "AdvancedDBLog/LogDBWorks.h"
#include "AsyncDBWork/MacroDetectorADBWorks.h"
#include "ODBCV2Handler.h"
#include "CVarLenPacketPtr.h"
#include "NODBCSession.h"
#include <algorithm>
#include <new>
#include <string>

// STRING: st_00001
static const char g_File[] = "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\macrodetector\\cmacrodetectormgr.cpp";

CMacroDetectorMgr* CMacroDetectorMgr::m_cpSelf = NULL;

// names ours; function objects: the second one's is a global one (0x97efc8)
class CSendReportResult
{
public:
	// OFFSET: 0x006FC3A8
	// FUNCTION: fn_19146
	void operator()(CPC* in_pPC, int in_Result) const  // 0x6fc3a8
	{
		if (in_pPC == NULL)
			return;
		PACKET_ZC_MACRO_REPORTER_RESULT packet;
		packet.PacketType = 0xa57;
		packet.result = in_Result;
		in_pPC->Send(sizeof(packet), (const char*)&packet);
	}
};

class CSendStatus
{
public:
	// OFFSET: 0x006FC3D2
	// FUNCTION: fn_19147
	void operator()(CPC* in_pPC, int in_Status) const  // 0x6fc3d2
	{
		if (in_pPC == NULL)
			return;
		PACKET_ZC_MACRO_DETECTOR_STATUS packet;
		packet.PacketType = 0xa5d;
		packet.status = in_Status;
		in_pPC->Send(sizeof(packet), (const char*)&packet);
	}
} g_SendStatus;

namespace
{
class CRandomPred
{
public:
	// OFFSET: 0x006FC33F
	// FUNCTION: fn_19144
	virtual ~CRandomPred() {}
	int operator()(int in_Max) const
	{
		const unsigned int random = GetServerRandom(0, 20000);
		if (random == 0)
			return 0;
		return random % in_Max;
	}
};

// OFFSET: 0x006FCD53
// FUNCTION: fn_19159
std::string MakeKey()
{
	std::string key("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789");
	{
		CRandomPred pred;
		std::random_shuffle(key.begin(), key.end(), pred);
	}
	key.resize(4);
	return key;
}

// sends a picture, up to 1024 bytes every 100 ms; 0x6fc255, 0x6fc3fc
class CTask_Send_MACRO_DETECTOR_CAPTCHA : public ActorScheduler::CTask  // 0x3c bytes
{
public:
	enum { TYPE_ANSWER = 1, TYPE_PREVIEW = 2 };
	enum { IDENTITY = 0x81, PIECE_SIZE = 1024 };

	// OFFSET: 0x006FC255
	// FUNCTION: fn_19142
	CTask_Send_MACRO_DETECTOR_CAPTCHA(const CCaptcha& in_Captcha, const std::string in_Key, const char in_Type)
		: ActorScheduler::CTask(IDENTITY, timeGetTime()), m_Sent(0), m_Key(in_Key), m_Type(in_Type)
	{
		m_Captcha.Set(in_Captcha.GetData(), in_Captcha.GetSize());
	}
	virtual bool operator()(CActor* in_cpActor);
	virtual ~CTask_Send_MACRO_DETECTOR_CAPTCHA();

private:
	CCaptcha m_Captcha;  // +0xc
	int m_Sent;  // +0x1c
	const std::string m_Key;  // +0x20
	const char m_Type;  // +0x38
};

// OFFSET: 0x006FC346
// FUNCTION: fn_19145
CTask_Send_MACRO_DETECTOR_CAPTCHA::~CTask_Send_MACRO_DETECTOR_CAPTCHA()
{
}

// OFFSET: 0x006FC3FC
// FUNCTION: fn_19148
bool CTask_Send_MACRO_DETECTOR_CAPTCHA::operator()(CActor* in_cpActor)
{
	CPC* const pc = (CPC*)in_cpActor;
	if (!pc->m_isValid)
		return false;
	if (m_Sent >= m_Captcha.GetSize())
		return true;
	const int size = (std::min)(m_Captcha.GetSize() - m_Sent, (int)PIECE_SIZE);
	if (m_Type == TYPE_ANSWER)
	{
		CVarLenPacketPtr<PACKET_ZC_CAPTCHA_DATA, sizeof(PACKET_ZC_CAPTCHA_DATA)> packet;
		packet->PacketType = 0xa59;
		memcpy_s(packet->key, sizeof(packet->key), m_Key.c_str(), sizeof(packet->key));
		packet.add((unsigned char*)m_Captcha.GetData(m_Sent), size);
		packet->PacketLength = packet.size();
		pc->ForceSend(packet->PacketLength, packet);
	}
	else if (m_Type == TYPE_PREVIEW)
	{
		CVarLenPacketPtr<PACKET_ZC_CAPTCHA_DATA, sizeof(PACKET_ZC_CAPTCHA_DATA)> packet;
		packet->PacketType = 0xa6b;
		memcpy_s(packet->key, sizeof(packet->key), m_Key.c_str(), sizeof(packet->key));
		packet.add((unsigned char*)m_Captcha.GetData(m_Sent), size);
		packet->PacketLength = packet.size();
		pc->Send(packet->PacketLength, (const char*)packet);
	}
	else
		return true;
	m_Sent += size;
	m_Time = timeGetTime() + 100;
	return false;
}

// ours, the target has it written out: the event at the end of the time and the picture's window
__forceinline void ShowAnswerWindow(CPC* in_pPC)
{
	TIME_EVENT_NOTIFY::CTimeEventNotifyMgr::GetObj()->AddEvent(CPCMacroDetector::ANSWER_TIME,
		TIME_EVENT_NOTIFY::EVENT_MACRO_DETECTOR, in_pPC->GetAccountID(), in_pPC->m_macroDetector.m_LimitTime);
	const int limitTime = in_pPC->m_macroDetector.m_LimitTime;
	PACKET_ZC_MACRO_DETECTOR_SHOW packet = {};
	packet.PacketType = 0xa5b;
	const int tryCount = in_pPC->m_macroDetector.m_TryCount;
	packet.tryCount = (char)tryCount;
	packet.time = limitTime - timeGetTime();
	in_pPC->ForceSend(sizeof(packet), (char*)&packet);
}
}

// OFFSET: 0x006FC20C
// FUNCTION: fn_19141
CMacroDetectorMgr::CMacroDetectorMgr()
	: m_ImageID(0)
{
	m_UploadRemain = 0;
	m_bOK = true;
}

// A false leaves the object: the start of the zone ends with it.
// OFFSET: 0x006FCA78
// FUNCTION: fn_19154
bool CMacroDetectorMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CMacroDetectorMgr;
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->Init())
		return false;
	if (!m_cpSelf->LoadTopImage())
		return false;
	return true;
}

// OFFSET: 0x006FCAE0
// FUNCTION: fn_19155
void CMacroDetectorMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x006FCB26
// FUNCTION: fn_19157
bool CMacroDetectorMgr::Init()
{
	m_ImageID = 0;
	m_Captcha.Clear();
	SecureZeroMemory(m_UploadAnswer, sizeof(m_UploadAnswer));
	m_Upload.Clear();
	SecureZeroMemory(m_UploadKey, sizeof(m_UploadKey));
	m_UploadRemain = 0;
	return true;
}

// The newest picture. None at all is fine; a row without a number or a picture is not.
// OFFSET: 0x006FCB65
// FUNCTION: fn_19158
bool CMacroDetectorMgr::LoadTopImage()
{
	NODBCSessionHandler handler(DBNAME::character);
	const std::string query("{ call usp_get_top_macrodetector }");
	SQLRETURN ret = handler.ExecDirect(query);
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			handler.OutputErrorString(g_File, 0x3d, NULL);
			handler.Disconnect();
		}
		return false;
	}

	SQLINTEGER cbInt = 0;
	SQLINTEGER cbBuffer = SQL_NTS;
	char buffer[MAX_IMAGE_SIZE] = { 0 };
	int imageID = 0;
	handler.BindCol(1, SQL_C_SLONG, &imageID, 0, &cbInt);
	handler.BindCol(2, SQL_C_BINARY, buffer, sizeof(buffer), &cbBuffer);
	ret = handler.Fetch();
	if (SQL_NO_DATA == ret)
		return true;
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		handler.OutputErrorString(g_File, 0x4d, NULL);
		handler.Disconnect();
		return false;
	}
	if (imageID == 0)
		return false;
	if (cbBuffer == SQL_NULL_DATA)
		return false;
	m_ImageID = imageID;
	m_Captcha.Set(buffer, cbBuffer);
	return true;
}

// OFFSET: 0x006FD035
// FUNCTION: fn_19162
void CMacroDetectorMgr::Report(CPC* in_pReporter, int in_AID)
{
	CPC* const pc = (CPC*)InstanceCCharacterMgr()->FindCharacter(in_AID, PC_TYPE);
	if (pc == NULL)
		return;
	CSendReportResult SendReportResult;
	if (m_ImageID == 0 || m_Captcha.GetData() == NULL)
	{
		SendReportResult(in_pReporter, 1);
		return;
	}
	if (pc->m_macroDetector.m_isWaiting == true)
	{
		SendReportResult(in_pReporter, 2);
		return;
	}
	pc->SetEffective(EFST_MACRO_DETECTOR_ANSWER_WAITING, 3000, pc->GetAccountID(), timeGetTime(), 0, 0);
	pc->m_macroDetector.m_ImageID = m_ImageID;

	PACKET_ZC_MACRO_DETECTOR_IMAGE packet = {};
	packet.PacketType = 0xa58;
	packet.imageSize = (short)m_Captcha.GetSize();
	const std::string key = MakeKey();
	memcpy_s(packet.key, sizeof(packet.key), key.c_str(), sizeof(packet.key));
	pc->ForceSend(sizeof(packet), (char*)&packet);
	pc->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(
		new (std::nothrow) CTask_Send_MACRO_DETECTOR_CAPTCHA(m_Captcha, key, CTask_Send_MACRO_DETECTOR_CAPTCHA::TYPE_ANSWER)));
	SendReportResult(in_pReporter, 0);

	CLogDBWorkPtr workPtr = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CMacroDetectorLogDB"));
	CMacroDetectorLogDB* const work = static_cast<CMacroDetectorLogDB*>(workPtr.get());
	if (work != NULL)
	{
		work->SetReportLog(in_pReporter->GetCharacterID(), in_pReporter->m_characterInfo.characterName, pc->GetAccountID(),
			pc->GetCharacterID(), pc->m_characterInfo.characterName, m_ImageID,
			pc->GetMapName(), static_cast<int>(pc->GetParameterValue64(VAR_CURXPOS)),
			static_cast<int>(pc->GetParameterValue64(VAR_CURYPOS)));
		CAdvancedDBLogMgr::GetObj()->Request(workPtr);
	}
}

// OFFSET: 0x006FCF8F
// FUNCTION: fn_19161
void CMacroDetectorMgr::OnImageReceived(CPC* in_pPC)
{
	if (in_pPC == NULL || in_pPC->m_macroDetector.m_isWaiting == true)
		return;
	in_pPC->SetEffective(EFST_MACRO_DETECTOR_ANSWER_WAITING, 45000, in_pPC->GetAccountID(), timeGetTime(), 0, 0);
	in_pPC->m_macroDetector.Start();
	PACKET_ZC_MACRO_DETECTOR_SHOW packet;
	packet.PacketType = 0xa5b;
	packet.tryCount = (char)in_pPC->m_macroDetector.m_TryCount;
	packet.time = CPCMacroDetector::ANSWER_TIME;
	in_pPC->ForceSend(sizeof(packet), (char*)&packet);
	TIME_EVENT_NOTIFY::CTimeEventNotifyMgr::GetObj()->AddEvent(CPCMacroDetector::ANSWER_TIME,
		TIME_EVENT_NOTIFY::EVENT_MACRO_DETECTOR, in_pPC->GetAccountID(), in_pPC->m_macroDetector.m_LimitTime);
}

// OFFSET: 0x006FCE26
// FUNCTION: fn_19160
void CMacroDetectorMgr::OnAnswer(CPC* in_pPC, const char* in_Answer)
{
	if (in_pPC == NULL)
		return;
	if (!in_pPC->m_macroDetector.m_isWaiting)
	{
		CLogDBWorkPtr workPtr = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CMacroDetectorLogDB"));
		CMacroDetectorLogDB* const work = static_cast<CMacroDetectorLogDB*>(workPtr.get());
		if (work != NULL)
		{
			work->SetLog(LOG_NOT_WAITING, in_pPC->GetAccountID(), in_pPC->GetCharacterID(), in_pPC->m_characterInfo.characterName,
				in_pPC->m_macroDetector.GetImageID(), in_Answer, in_pPC->GetMapName(),
				static_cast<int>(in_pPC->GetParameterValue64(VAR_CURXPOS)), static_cast<int>(in_pPC->GetParameterValue64(VAR_CURYPOS)));
			CAdvancedDBLogMgr::GetObj()->Request(workPtr);
		}
		return;
	}
	NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::CheckMacroDetectorAnswer);
	if (work.Get() == NULL)
		return;
	static_cast<CCheckMacroDetectorAnswerADBWork*>(work.Get())->Init(in_pPC->GetAccountID(),
		in_pPC->m_macroDetector.GetImageID(), in_Answer);
	CAsyncWorkMgr::GetObj()->Request(work);
}

// OFFSET: 0x006FC75F
// FUNCTION: fn_19153
void CMacroDetectorMgr::OnAnswerChecked(int in_AID, bool in_isCorrect, const char* in_Answer)
{
	CPC* const pc = (CPC*)InstanceCCharacterMgr()->FindCharacter(in_AID, PC_TYPE);
	if (pc == NULL || !pc->m_macroDetector.m_isWaiting)
		return;
	const std::string mapName(pc->GetMapName());
	const int x = static_cast<int>(pc->GetParameterValue64(VAR_CURXPOS));
	const int y = static_cast<int>(pc->GetParameterValue64(VAR_CURYPOS));
	if (in_isCorrect == true)
	{
		{
			CLogDBWorkPtr workPtr = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CMacroDetectorLogDB"));
			CMacroDetectorLogDB* const work = static_cast<CMacroDetectorLogDB*>(workPtr.get());
			if (work != NULL)
			{
				work->SetLog(LOG_SUCCESS, pc->GetAccountID(), pc->GetCharacterID(), pc->m_characterInfo.characterName,
					pc->m_macroDetector.GetImageID(), in_Answer, mapName, x, y);
				CAdvancedDBLogMgr::GetObj()->Request(workPtr);
			}
		}
		pc->m_macroDetector.Init();
		pc->ResetEffective(EFST_MACRO_DETECTOR_ANSWER_WAITING, 0);
		// a full recovery, and Increase Agility, Blessing and Kyrie Eleison of level 10
		pc->UpdateParameterValue(VAR_HP, pc->GetMaxHP());
		pc->UpdateParameterValue(VAR_SP, pc->GetMaxSP());
		pc->m_pcSkill.AddSkillFromItemServer(SKID_AL_INCAGI, 10, 2, 4);
		pc->m_pcSkill.AddSkillFromItemServer(SKID_AL_BLESSING, 10, 2, 4);
		pc->m_pcSkill.AddSkillFromItemServer(SKID_PR_KYRIE, 10, 2, 4);
		g_SendStatus(pc, 2);
	}
	else
	{
		{
			CLogDBWorkPtr workPtr = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CMacroDetectorLogDB"));
			CMacroDetectorLogDB* const work = static_cast<CMacroDetectorLogDB*>(workPtr.get());
			if (work != NULL)
			{
				work->SetLog(LOG_WRONG, pc->GetAccountID(), pc->GetCharacterID(), pc->m_characterInfo.characterName,
					pc->m_macroDetector.GetImageID(), in_Answer, mapName, x, y);
				CAdvancedDBLogMgr::GetObj()->Request(workPtr);
			}
		}
		pc->m_macroDetector.ExtendTime();
		pc->m_macroDetector.DecreaseTry();
		if (pc->m_macroDetector.m_TryCount <= 0)
		{
			g_SendStatus(pc, 1);
			pc->m_macroDetector.Init();
			pc->AddErrorCnt(g_File, 0x1a9, 4, timeGetTime());
		}
		else
			ShowAnswerWindow(pc);
	}
}

// OFFSET: 0x006FC5C3
// FUNCTION: fn_19152
void CMacroDetectorMgr::OnTimeout(CPC* in_pPC)
{
	if (in_pPC == NULL)
		return;
	in_pPC->m_macroDetector.ExtendTime();
	in_pPC->m_macroDetector.DecreaseTry();
	CLogDBWorkPtr workPtr = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CMacroDetectorLogDB"));
	CMacroDetectorLogDB* const work = static_cast<CMacroDetectorLogDB*>(workPtr.get());
	if (work != NULL)
	{
		work->SetLog(LOG_TIMEOUT, in_pPC->GetAccountID(), in_pPC->GetCharacterID(), in_pPC->m_characterInfo.characterName,
			in_pPC->m_macroDetector.GetImageID(), "", in_pPC->GetMapName(),
			static_cast<int>(in_pPC->GetParameterValue64(VAR_CURXPOS)), static_cast<int>(in_pPC->GetParameterValue64(VAR_CURYPOS)));
		CAdvancedDBLogMgr::GetObj()->Request(workPtr);
	}
	const int tryCount = in_pPC->m_macroDetector.m_TryCount;
	if (tryCount <= 0)
	{
		in_pPC->m_macroDetector.Init();
		g_SendStatus(in_pPC, 0);
		in_pPC->AddErrorCnt(g_File, 0x236, 4, timeGetTime());
	}
	else
		ShowAnswerWindow(in_pPC);
}

// OFFSET: 0x006FD376
// FUNCTION: fn_19164
void CMacroDetectorMgr::StartUpload(CPC* in_pPC, const char* in_Answer, short in_ImageSize)
{
	if (in_pPC == NULL)
		return;
	PACKET_ZC_CAPTCHA_UPLOAD_REQUEST packet = { 0 };
	packet.PacketType = 0xa53;
	if (strlen(in_Answer) < 4)
		packet.result = 1;
	else
	{
		_snprintf_s(m_UploadAnswer, sizeof(m_UploadAnswer), _TRUNCATE, "%s", in_Answer);
		m_UploadRemain = in_ImageSize;
		m_Upload.Clear();
		memcpy_s(m_UploadKey, sizeof(m_UploadKey), MakeKey().c_str(), sizeof(m_UploadKey));
		memcpy_s(packet.key, sizeof(packet.key), m_UploadKey, sizeof(m_UploadKey));
		packet.result = 0;
	}
	in_pPC->Send(sizeof(packet), (const char*)&packet);
}

// OFFSET: 0x006FD43A
// FUNCTION: fn_19165
void CMacroDetectorMgr::Upload(CPC* in_pPC, const char* in_Key, const char* in_pData, int in_Size)
{
	if (in_pPC == NULL || strncmp(m_UploadKey, in_Key, sizeof(m_UploadKey)) != 0)
		return;
	m_UploadRemain -= (short)in_Size;
	m_Upload.Append(in_pData, in_Size);
	if (0 != m_UploadRemain)
		return;
	if (m_Upload.GetSize() >= MAX_IMAGE_SIZE)
	{
		DebugMessage(in_pPC, "size error!!!!!!!");
		return;
	}

	PACKET_ZC_CAPTCHA_UPLOAD_COMPLETE packet;
	packet.PacketType = 0xa55;
	in_pPC->Send(sizeof(packet), (const char*)&packet);
	NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::InsertMacroDetector);
	if (work.Get() == NULL)
		return;
	static_cast<CInsertMacroDetectorADBWork*>(work.Get())->Init(in_pPC->GetAccountID(), in_pPC->GetCharacterID(),
		m_UploadAnswer, m_Upload);
	CAsyncWorkMgr::GetObj()->Request(work);
}

// OFFSET: 0x006FD299
// FUNCTION: fn_19163
void CMacroDetectorMgr::ReqPreview(CPC* in_pPC, int in_ImageID)
{
	if (in_pPC == NULL)
		return;
	if (in_ImageID < 0 || in_ImageID > m_ImageID)
	{
		PACKET_ZC_CAPTCHA_PREVIEW packet = { 0 };
		packet.PacketType = 0xa6a;
		packet.result = 1;
		in_pPC->Send(sizeof(packet), (const char*)&packet);
	}
	else if (in_ImageID == m_ImageID)
		SendPreview(in_pPC->GetAccountID(), m_Captcha);
	else
	{
		NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::GetMacroDetector);
		if (work.Get() != NULL)
		{
			static_cast<CGetMacroDetectorADBWork*>(work.Get())->Init(CGetMacroDetectorADBWork::TYPE_PREVIEW, in_ImageID,
				in_pPC->GetAccountID());
			CAsyncWorkMgr::GetObj()->Request(work);
		}
	}
}

// OFFSET: 0x006FD5BA
// FUNCTION: fn_19167
void CMacroDetectorMgr::SendPreview(int in_AID, const CCaptcha& in_Captcha)
{
	CPC* const pc = (CPC*)InstanceCCharacterMgr()->FindCharacter(in_AID, PC_TYPE);
	if (pc == NULL)
		return;
	PACKET_ZC_CAPTCHA_PREVIEW packet = { 0 };
	packet.PacketType = 0xa6a;
	packet.imageSize = (short)in_Captcha.GetSize();
	packet.result = 0;
	const std::string key = MakeKey();
	memcpy_s(packet.key, sizeof(packet.key), key.c_str(), sizeof(packet.key));
	pc->Send(sizeof(packet), (const char*)&packet);
	pc->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(
		new (std::nothrow) CTask_Send_MACRO_DETECTOR_CAPTCHA(in_Captcha, key, CTask_Send_MACRO_DETECTOR_CAPTCHA::TYPE_PREVIEW)));
}

// OFFSET: 0x006FD53F
// FUNCTION: fn_19166
void CMacroDetectorMgr::OnNewImage(int in_ImageID)
{
	if (m_ImageID == in_ImageID)
		return;
	NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::GetMacroDetector);
	if (work.Get() == NULL)
		return;
	static_cast<CGetMacroDetectorADBWork*>(work.Get())->Init(CGetMacroDetectorADBWork::TYPE_USE, in_ImageID, 0);
	CAsyncWorkMgr::GetObj()->Request(work);
}

// OFFSET: 0x006FCAF8
// FUNCTION: fn_19156
void CMacroDetectorMgr::SetImage(int in_ImageID, const CCaptcha& in_Captcha)
{
	if (m_ImageID == in_ImageID)
		return;
	m_ImageID = in_ImageID;
	m_Captcha.Set(in_Captcha.GetData(), in_Captcha.GetSize());
}
