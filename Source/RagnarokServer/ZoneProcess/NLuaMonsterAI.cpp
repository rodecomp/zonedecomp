#include "NLuaMonsterAI.h"
#include "../../common/luautility/NLuaThread.h"
#include <new>

// OFFSET: 0x0073C689
// FUNCTION: fn_20916
NLuaMonsterAI::NLuaMonsterAI(const int in_ID, const unsigned long in_AID, const bool in_bForceProcessing)
	: m_pThread(NULL), m_Name(""), m_ID(in_ID), m_AID(in_AID), m_bForceProcessing(in_bForceProcessing)
{
}

// OFFSET: 0x0073C800
// FUNCTION: fn_20921
NLuaMonsterAI::~NLuaMonsterAI()
{
	if (m_pThread != NULL)
	{
		delete m_pThread;
		m_pThread = NULL;
	}
}

// OFFSET: 0x0073CA1D
// FUNCTION: fn_20928
lua_State* NLuaMonsterAI::GetStatePtr()
{
	return m_pThread->GetStatePtr();
}

// OFFSET: 0x0073C967
// FUNCTION: fn_20927
std::pair<bool, std::tr1::shared_ptr<LuaMonsterAIStuff::NMSG> > NLuaMonsterAI::GetAsyncMsg()
{
	if (m_MessageQueue.empty())
		return std::make_pair(false, std::tr1::shared_ptr<LuaMonsterAIStuff::NMSG>((LuaMonsterAIStuff::NMSG*)NULL));

	std::tr1::shared_ptr<LuaMonsterAIStuff::NMSG> msg = m_MessageQueue.front();
	m_MessageQueue.pop_front();
	return std::make_pair(true, msg);
}

// OFFSET: 0x0073CA24
// FUNCTION: fn_20929
void NLuaMonsterAI::InsertMSG_ATTACKED(const unsigned long in_AID, const int in_Damage)
{
	std::tr1::shared_ptr<LuaMonsterAIStuff::NMSG> msg(new (std::nothrow) LuaMonsterAIStuff::NMSG_ATTACKED(in_AID, in_Damage));
	if (msg.get() != NULL)
		m_MessageQueue.push_back(msg);
}

// OFFSET: 0x0073CAA7
// FUNCTION: fn_20930
void NLuaMonsterAI::InsertMSG_DEAD(const unsigned long in_AID)
{
	std::tr1::shared_ptr<LuaMonsterAIStuff::NMSG> msg(new (std::nothrow) LuaMonsterAIStuff::NMSG_DEAD(in_AID));
	if (msg.get() != NULL)
		m_MessageQueue.push_back(msg);
}
