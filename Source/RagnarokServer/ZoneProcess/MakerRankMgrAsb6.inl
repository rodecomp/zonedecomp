// The crafters' rankings of ASB6 (its Ranking\\CRankingMgr.cpp), included by MakerRankMgr.cpp; the queries are in
// MakerRankDBAsb6.inc.
#include <algorithm>

// 0x67c981
// OFFSET: 0x0074B9F0
// FUNCTION: fn_21479
MAKER_RANKING::MAKER_RANKING(unsigned long in_GID, std::string in_Name, int in_Point) : GID(in_GID), name(in_Name), point(in_Point)
{
}

// 0x67c9c9: ten empty places
// OFFSET: 0x0074B943
// FUNCTION: fn_21477
MAKER_RANKING_LIST::MAKER_RANKING_LIST()
{
	list.assign(10, MAKER_RANKING(0, "", 0));
}

// OFFSET: 0x0074BDF4
// FUNCTION: fn_21493
bool CMakerRankMgr::Init()
{
	m_rankings.insert(std::pair<const int, MAKER_RANKING_LIST>(0, MAKER_RANKING_LIST()));
	m_rankings.insert(std::pair<const int, MAKER_RANKING_LIST>(1, MAKER_RANKING_LIST()));
	m_rankings.insert(std::pair<const int, MAKER_RANKING_LIST>(2, MAKER_RANKING_LIST()));
	m_rankings.insert(std::pair<const int, MAKER_RANKING_LIST>(3, MAKER_RANKING_LIST()));
	return true;
}

// OFFSET: 0x0074BA40
// FUNCTION: fn_21480
CMakerRankMgr::CMakerRankMgr()
{
}

// OFFSET: 0x0074BBBE
// FUNCTION: fn_21486
CMakerRankMgr::~CMakerRankMgr()
{
}

// OFFSET: 0x0074BCA5
// FUNCTION: fn_21490
bool CMakerRankMgr::CreateInstance()
{
	return GetObj()->Init();
}

// OFFSET: 0x0074C1C9
// FUNCTION: fn_21496
void CMakerRankMgr::SetMakerRankList(const PACKET_IZ_NOTIFY_MAKERRANK& in_packet)
{
	std::map<int, MAKER_RANKING_LIST>::iterator iter = m_rankings.find(in_packet.type);
	if (iter == m_rankings.end())
		return;

	std::vector<MAKER_RANKING> list(10, MAKER_RANKING(0, "", 0));
	for (int i = 0; i < 10; ++i)
	{
		if (in_packet.GID[i] == 0)
			break;
		list[i] = MAKER_RANKING(in_packet.GID[i], in_packet.charname[i], in_packet.point[i]);
	}
	iter->second.list = list;
}

// OFFSET: 0x0074C2DF
// FUNCTION: fn_21497
void CMakerRankMgr::UpdateMakerRank(CPC* pc, int type, int point)
{
	std::map<int, MAKER_RANKING_LIST>::iterator iter = m_rankings.find(type);
	if (iter == m_rankings.end())
		return;

	int add = 0;
	switch (type)
	{
	case 0:
		switch (point)
		{
		case 1: add = 1; break;
		case 2: add = 25; break;
		case 3: add = 1000; break;
		case 5: add = 10; break;
		default: return;
		}
		break;
	case 1:
		if (point >= 100)
			add = point - 100;
		else
		{
			switch (point)
			{
			case 3: add = 1; break;
			case 5: add = 3; break;
			case 7: add = 10; break;
			case 10: add = 50; break;
			default: return;
			}
		}
		break;
	case 2:
		add = 1;
		break;
	case 3:
		add = point;
		break;
	default:
		return;
	}
	// only the last ranking's points can go below zero
	const int total = type == 3 ? pc->m_makerRankPoint[type] + add : __max(0, pc->m_makerRankPoint[type] + add);

	if (g_makerRankDB.UpdateMakerRank(pc->GetCharacterID(), pc->m_characterInfo.characterName, type, total) != true)
		return;
	pc->m_makerRankPoint[type] = total;

	{
		PACKET_ZC_UPDATE_RANKING_POINT ack = {0};
		ack.PacketType = HEADER_ZC_UPDATE_RANKING_POINT;
		ack.type = (short)type;
		ack.Point = add;
		ack.TotalPoint = total;
		pc->Send(sizeof(ack), (char*)&ack);
	}

	// the inter server hears of a player who is in the list already, and of one with more points than the tenth
	std::vector<MAKER_RANKING>& list = iter->second.list;
	std::vector<MAKER_RANKING>::iterator found = std::find(list.begin(), list.end(), pc->GetCharacterID());
	if (found == list.end() && total <= list[9].point)
		return;
	PACKET_ZI_UPDATE_MAKERRANK packet = {0};
	packet.PacketType = HEADER_ZI_UPDATE_MAKERRANK;
	packet.type = (short)type;
	packet.GID = pc->GetCharacterID();
	packet.point = total;
	strncpy_s(packet.charname, sizeof(packet.charname), pc->m_characterInfo.characterName, _TRUNCATE);
	CCharacterMgr::GetObj()->SendToIServer(sizeof(packet), (const char*)&packet);
}

void CMakerRankMgr::GetMakerRank(unsigned long GID, std::map<int, int>& out_points)
{
	g_makerRankDB.GetRankings(GID, out_points);
}

// OFFSET: 0x0074BD7B
// FUNCTION: fn_21492
int CMakerRankMgr::GetRankFromTop10(unsigned long GID, int type)
{
	std::map<int, MAKER_RANKING_LIST>::iterator iter = m_rankings.find(type);
	if (iter == m_rankings.end())
		return 0;

	std::vector<MAKER_RANKING> list = iter->second.list;
	for (size_t i = 0, count = list.size(); i < count; ++i)
	{
		if (GID == list[i].GID)
			return i + 1;
	}
	return 0;
}

// OFFSET: 0x0074BD17
// FUNCTION: fn_21491
int CMakerRankMgr::GetMakerPower(unsigned long GID, int type)
{
	std::map<int, MAKER_RANKING_LIST>::iterator iter = m_rankings.find(type);
	if (iter == m_rankings.end())
		return 0;
	if (GID == 0)  // 0x74bd3b
		return 0;
	if (std::find(iter->second.list.begin(), iter->second.list.end(), GID) == iter->second.list.end())
		return 0;

	switch (type)
	{
	case 0:
		return 10;
	case 1:
		return 50;
	case 2:
	case 3:
		return 1;
	}
	return 0;
}

// OFFSET: 0x0074C095
// FUNCTION: fn_21495
void CMakerRankMgr::SendRanking(CPC* pc, int type)
{
	std::map<int, MAKER_RANKING_LIST>::iterator iter = m_rankings.find(type);
	if (iter == m_rankings.end())
		return;

	PACKET_ZC_ACK_RANKING packet = {0};
	packet.PacketType = HEADER_ZC_ACK_RANKING;
	packet.type = (short)type;
	std::vector<MAKER_RANKING> list = iter->second.list;
	int count = 10;
	if (list.size() < 10)
		count = list.size();
	for (int i = 0; i < count; ++i)
	{
		if (list[i].GID == 0)
			break;
		strncpy_s(packet.charname[i], sizeof(packet.charname[i]), list[i].name.c_str(), _TRUNCATE);
		packet.point[i] = list[i].point;
	}
	packet.myPoint = pc->m_makerRankPoint[type];
	pc->Send(sizeof(packet), (char*)&packet);
}
