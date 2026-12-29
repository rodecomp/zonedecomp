// NRecvPacketHistory: see NRecvPacketHistory.h.
#include "AegisChanges.h"
#include <stdio.h>
#include "NRecvPacketHistory.h"

// OFFSET: 0x00770212
// FUNCTION: fn_22557
NRecvPacketHistory::NRecvPacketHistory(const unsigned int in_MaxCount) : m_MaxCount(in_MaxCount)
{
}

// OFFSET: 0x00770248
// FUNCTION: fn_22558
NRecvPacketHistory::~NRecvPacketHistory()
{
}

// OFFSET: 0x007702AF
// FUNCTION: fn_22560
std::string NRecvPacketHistory::GetText() const
{
	std::string text;
	for (std::deque<std::pair<int, int> >::const_iterator it = m_History.begin(); it != m_History.end(); ++it)
	{
		const std::pair<int, int>& item = *it;
		char entry[100] = { 0 };
		_snprintf_s(entry, sizeof(entry), _TRUNCATE, "(%d:%d)", item.first, item.second);
		text += std::string(entry);
	}
	return text;
}

// OFFSET: 0x007703B9
// FUNCTION: fn_22561
void NRecvPacketHistory::Add(const int in_Header, const int in_Length)
{
	m_History.push_back(std::make_pair(in_Header, in_Length));
	if (m_History.size() > m_MaxCount)
		m_History.pop_front();
}
