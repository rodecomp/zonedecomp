// LTCG passes CNode's `this` on the stack to its constructor and DeleteNode, in eax to Init, in esi to Clear, in edx
// to Set (the ident in edi) and in edi to GetALLList; CPCHuntIndex's in eax to EraseHuntIdent, in ecx to AddHuntList,
// in esi to Clear and GetHuntAllInfo (the monster in eax). Clear goes, in the base build, by CPCHuntMissionMgr::Reset's
// copy (identical, ICF).
#include <new>
#include "AegisBuilds.h"
#include "PCHuntIndex.h"
#include "NCriticalErrorLog.h"

// OFFSET: 0x006BED0F
// FUNCTION: fn_17549
CNode::CNode()
{
	this->Clear();
}

// OFFSET: 0x006BED9B
// FUNCTION: fn_17552
CNode::~CNode()
{
	this->Clear();
}

// OFFSET: 0x006BF204
// FUNCTION: fn_17571
void CNode::Init(unsigned long mobGID)
{
	this->Clear();
	m_mobGID = mobGID;
}

// OFFSET: 0x006BF034
// FUNCTION: fn_17561
void CNode::Clear()
{
	m_map.clear();
	m_mobGID = 0;
}

// OFFSET: 0x006BF0DE
// FUNCTION: fn_17566
void CNode::DeleteNode(unsigned int questID, QUEST_HUNT_IDENT ident)
{
	m_map.erase(ident);
}

// OFFSET: 0x006BF21A
// FUNCTION: fn_17572
bool CNode::Set(unsigned long questID, QUEST_HUNT_IDENT ident)
{
	if (ident < 1)
		return false;

	std::map<QUEST_HUNT_IDENT, unsigned int>::const_iterator iter = m_map.find(ident);
	if (iter != m_map.end())
		return false;

	m_map.insert(std::make_pair(ident, questID));
	return true;
}

// OFFSET: 0x006BF14C
// FUNCTION: fn_17568
int CNode::GetALLList(std::map<QUEST_HUNT_IDENT, unsigned int>& out)
{
	int count = 0;
	for (std::map<QUEST_HUNT_IDENT, unsigned int>::iterator iter = m_map.begin(); iter != m_map.end(); ++iter)
	{
		out.insert(std::make_pair(iter->first, iter->second));
		++count;
	}
	return count;
}

// OFFSET: 0x006BED45
// FUNCTION: fn_17550
CPCHuntIndex::CPCHuntIndex()
{
}

// OFFSET: 0x006BEDF4
// FUNCTION: fn_17553
CPCHuntIndex::~CPCHuntIndex()
{
}

// OFFSET: 0x006BF045
// FUNCTION: fn_17562
void CPCHuntIndex::Clear()
{
	for (std::map<unsigned long, CNode*>::iterator iter = m_map.begin(); iter != m_map.end(); ++iter)
	{
		if (iter->second != NULL)
			delete iter->second;
	}
	m_map.clear();
}

// OFFSET: 0x006BF0F1
// FUNCTION: fn_17567
void CPCHuntIndex::EraseHuntIdent(unsigned long mobGID, unsigned int questID, QUEST_HUNT_IDENT ident)
{
	std::map<unsigned long, CNode*>::const_iterator iter = m_map.find(mobGID);
	if (iter == m_map.end())
		return;

	CNode* node = iter->second;
	if (node == NULL)
		return;

	node->DeleteNode(questID, ident);
	if (node->GetCount() <= 0)
	{
		delete node;
		m_map.erase(mobGID);
	}
}

// OFFSET: 0x006BEF16
// FUNCTION: fn_17559
bool CPCHuntIndex::AddHuntList(unsigned int questID, unsigned long mobGID, QUEST_HUNT_IDENT ident)
{
	std::map<unsigned long, CNode*>::const_iterator iter = m_map.find(mobGID);
	if (iter != m_map.end())
	{
		CNode* node = iter->second;
		if (node != NULL)
		{
			node->Set(questID, ident);
			return true;
		}
	}
	else
	{
		CNode* node = new(std::nothrow) CNode();
		if (node != NULL)
		{
			node->Init(mobGID);
			node->Set(questID, ident);
			m_map.insert(std::make_pair(mobGID, node));
			return true;
		}
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pchuntindex.cpp", 200, "Memory Alloc Fail!!(q_21)");
	}
	return false;
}

// OFFSET: 0x006BF1AE
// FUNCTION: fn_17569
int CPCHuntIndex::GetHuntAllInfo(unsigned long mobGID, std::map<QUEST_HUNT_IDENT, unsigned int>& out)
{
	std::map<unsigned long, CNode*>::const_iterator iter = m_map.find(mobGID);
	if (iter != m_map.end())
	{
		CNode* node = iter->second;
		if (node != NULL)
			return node->GetALLList(out);
	}
	return 0;
}
// OFFSET: 0x006BF099
// FUNCTION: fn_17565
void CPCHuntIndexEX::EraseQuest(unsigned int questID)
{
	for (std::map<__int64, unsigned int>::iterator iter = m_map.begin(); iter != m_map.end();)
	{
		if (iter->second == questID)
			iter = m_map.erase(iter);
		else
			++iter;
	}
}

// OFFSET: 0x006BEFF4
// FUNCTION: fn_17560
bool CPCHuntIndexEX::Insert(__int64 ident, unsigned int questID)
{
	m_map.insert(std::make_pair(ident, questID));
	return true;
}

// OFFSET: 0x006BF07E
// FUNCTION: fn_17563
void CPCHuntIndexEX::Clear()
{
	m_map.clear();
}

// OFFSET: 0x006BF086
// FUNCTION: fn_17564
void CPCHuntIndexEX::Erase(__int64 ident)
{
	m_map.erase(ident);
}

// OFFSET: 0x006BF1EA
// FUNCTION: fn_17570
int CPCHuntIndexEX::GetAll(std::map<__int64, unsigned int>& out) const
{
	out = m_map;
	return m_map.size();
}

int CPCHuntIndexEX::GetCount() const
{
	return m_map.size();
}
