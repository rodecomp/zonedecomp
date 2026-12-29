// Its stream's constructor's sizes (10 MB each) are constants LTCG propagates into CAsyncStream's. The base build
// keeps N3IPAddr's vftable, RTTI and scalar deleting destructor here (the by-value address).
#include "C2Client.h"
#include "NCriticalErrorLog.h"

// OFFSET: 0x00746708
// FUNCTION: fn_21300
C2Client::C2Client(const char* in_pName, N3IPAddr in_ServerIPAddr, int in_ServerPortNum)
	: m_pName(in_pName), m_ServerIPAddr(in_ServerIPAddr), m_ServerPortNum(in_ServerPortNum),
	  m_asyncStream(in_pName, this->GetMyID(), 1024 * 1000 * 10, 1024 * 1000 * 10), m_DisconnectReqCnt(0)
{
}

// OFFSET: 0x007467A0
// FUNCTION: fn_21301
C2Client::~C2Client()
{
}

// FOLDED: fn_00591
void C2Client::Process()
{
}

// OFFSET: 0x007468A8
// FUNCTION: fn_21306
bool C2Client::Init(const unsigned int in_hSocket, CPacketHandler* in_cpPacketHandler)
{
	m_asyncStream.Init(in_cpPacketHandler);
	if (!m_asyncStream.Open(in_hSocket))
	{
		closesocket(in_hSocket);
		return false;
	}
	m_DisconnectReqCnt = 0;
	return true;
}

// OFFSET: 0x00746875
// FUNCTION: fn_21304
void C2Client::AddDisconnectReqCnt(const char* in_pSourceFileName, const int in_SourceLineNum)
{
	++m_DisconnectReqCnt;
	NCriticalErrorLog::GetObj()->WriteFmt(in_pSourceFileName, in_SourceLineNum, "m_DisconnectReqCnt(%d)", m_DisconnectReqCnt);
}

// OFFSET: 0x007468A1
// FUNCTION: fn_21305
int C2Client::GetDisconnectReqCnt() const
{
	return m_DisconnectReqCnt;
}

// OFFSET: 0x007468E5
// FUNCTION: fn_21307
void C2Client::Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam)
{
	m_MessageQueue.Put(in_Msg, in_wParam, in_lParam);
}
