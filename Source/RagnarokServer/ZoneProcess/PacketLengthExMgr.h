#pragma once

#include <map>

class CPacketLengthExMgr
{
public:
	enum enumFixedPacketRet
	{
		UNKNOWN = -1,
		VARIABLE = 0,
		FIXED = 1,
	};
private:
	class CData
	{
	public:
		int m_Len;
		int m_Min;
		int m_ReplayFactor;

		CData(const int in_Len, const int in_Min, const int in_ReplayFactor)
			: m_Len(in_Len), m_Min(in_Min), m_ReplayFactor(in_ReplayFactor) {}
	};
	typedef std::map<int, CData> LENGTHMAP;
	mutable LENGTHMAP m_LengthMap;
public:
	std::pair<enumFixedPacketRet, int> IsFixedPacket(const int in_Header) const;
private:
	void Add(const int in_Header, const int in_Len, const int in_Min, const int in_ReplayFactor);
public:
private:
	void InitPacketLenWithClient();
	void InitPacketLenWithClientSecure();
	void InitPacketLen();
public:
	CPacketLengthExMgr();
	~CPacketLengthExMgr();
};

extern CPacketLengthExMgr g_packetLenMapEx;
