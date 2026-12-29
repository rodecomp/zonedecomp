// NRecvPacketHistory (ASB7 alone; the class's name is in its RTTI, the functions' are ours): the last packets received,
// as header and length, for the logs of a connection that goes wrong.
#pragma once
#include <deque>
#include <string>
#include <utility>

class NRecvPacketHistory
{
public:
	NRecvPacketHistory(const unsigned int in_MaxCount);  // 0x770212
	virtual ~NRecvPacketHistory();
	void Add(const int in_Header, const int in_Length);  // 0x7703b9
	std::string GetText() const;  // 0x7702af: (header:length)(header:length)...
private:
	unsigned int m_MaxCount;
	std::deque<std::pair<int, int> > m_History;
};
