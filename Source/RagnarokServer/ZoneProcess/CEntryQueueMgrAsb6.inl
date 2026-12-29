// CEntryQueueMgr and CEntryLobbyMgr (see CEntryQueueMgr.h), ASB6 0x673a88-0x6771f3, and the inter server's packets that call
// them (0x5f8a64-0x5f93b1). Included by ISvrIOPacketHandler.cpp before its handlers.

CEntryQueueMgr* CEntryQueueMgr::m_cpSelf = NULL;
CEntryLobbyMgr* CEntryLobbyMgr::m_cpSelf = NULL;

bool IsFirstJob(int job);
bool IsSecondJob(int job);

#pragma pack(push, 1)
struct PACKET_ZI_ENTRY_QUEUE_ADMISSION { short PacketType; unsigned long AID; unsigned long GID; char EntryQueueName[24]; };
struct PACKET_ZI_LOBBY_ADMISSION_V2
{
	short PacketType;
	unsigned long AID;
	unsigned long GID;
	char EntryQueueName[24];
	char LobbyName[24];
	char CampCode;
	short xPos;
	short yPos;
};
struct PACKET_ZI_ENTRY_QUEUE_MOVE_ROOM { short PacketType; unsigned long AID; unsigned long GID; char mapName[16]; int xPos; int yPos; };
struct PACKET_ZI_ENTRY_QUEUE_DELETE_GID { short PacketType; unsigned long GID; };
struct PACKET_ZC_ENTRY_QUEUE_INIT { short PacketType; };
#pragma pack(pop)

// ---- One lobby

// 0x67395b
// OFFSET: 0x0074367E
// FUNCTION: fn_21188
bool CEntryLobby::IsExist(const unsigned long in_GID)
{
	return std::find(m_users.begin(), m_users.end(), ENTRY_QUEUE_USER(in_GID)) != m_users.end();
}

// 0x673a88
// OFFSET: 0x00743096
// FUNCTION: fn_21175
bool CEntryLobby::AddUser(const ENTRY_QUEUE_USER& in_user)
{
	if (IsExist(in_user.GID) == true)
		return false;
	m_users.push_back(in_user);
	return true;
}

// 0x673aa7
// OFFSET: 0x00743422
// FUNCTION: fn_21181
int CEntryLobby::Cancel(const unsigned long in_GID, const bool in_isQueueToo)
{
	ENTRY_QUEUE_USERS::iterator it = std::find(m_users.begin(), m_users.end(), ENTRY_QUEUE_USER(in_GID));
	if (it == m_users.end())
		return EQ_RESULT_NO_USER;
	if (in_isQueueToo == true)
		CEntryQueueMgr::GetObj()->Cancel(it->queueName, in_GID);
	m_users.erase(it);
	return EQ_RESULT_OK;
}

// 0x673c04
// OFFSET: 0x00743200
// FUNCTION: fn_21177
int CEntryLobby::AcceptAdmission(const unsigned long in_GID, const std::string in_mapName, const int in_x, const int in_y)
{
	ENTRY_QUEUE_USERS::iterator it = std::find(m_users.begin(), m_users.end(), ENTRY_QUEUE_USER(in_GID));
	if (it == m_users.end())
		return EQ_RESULT_NO_USER;
	if (it->isReady == true)
		return EQ_RESULT_ALREADY;
	it->preMapName = in_mapName;
	it->x = in_x;
	it->y = in_y;
	it->isReady = true;
	return EQ_RESULT_OK;
}

// 0x673ce7: asks everyone through the inter server, players of this zone too. The camp and the place are what
// CPC::SetBattleFieldInfo gets.
// OFFSET: 0x00743A0C
// FUNCTION: fn_21195
bool CEntryLobby::NotifyAdmission(const std::string in_lobbyName, const std::string in_camp, const int in_x, const int in_y)
{
	for (ENTRY_QUEUE_USERS::iterator it = m_users.begin(); it != m_users.end(); ++it)
	{
		if (it->isReady == true)
			continue;
		PACKET_ZI_LOBBY_ADMISSION_V2 packet = {0};
		packet.PacketType = (short)HEADER_ZI_LOBBY_ADMISSION_V2;
		packet.AID = it->AID;
		packet.GID = it->GID;
		strncpy_s(packet.EntryQueueName, 24, it->queueName.c_str(), _TRUNCATE);
		strncpy_s(packet.LobbyName, 24, in_lobbyName.c_str(), _TRUNCATE);
		packet.CampCode = *in_camp.c_str();
		packet.xPos = (short)in_x;
		packet.yPos = (short)in_y;
		C2InterServerClient::GetObj()->Send(sizeof(packet), (const char*)&packet);
	}
	return true;
}

// 0x673dd9
// OFFSET: 0x00743759
// FUNCTION: fn_21190
int CEntryLobby::IsReady(const int in_count)
{
	int count = 0;
	for (ENTRY_QUEUE_USERS::iterator it = m_users.begin(); it != m_users.end(); ++it)
	{
		if (it->isReady == false)
			return EQ_RESULT_NOT_READY;
		++count;
	}
	return count == in_count ? EQ_RESULT_OK : EQ_RESULT_NO_GROUP;
}

// 0x673e09: those who accepted go to the battlefield and leave their queue; they stay in the lobby
// OFFSET: 0x0074384E
// FUNCTION: fn_21193
bool CEntryLobby::MoveToRoom(const std::string in_mapName, const int in_x, const int in_y)
{
	for (ENTRY_QUEUE_USERS::iterator it = m_users.begin(); it != m_users.end(); ++it)
	{
		if (it->isReady == false)
			continue;
		CPC* pc = CCharacterMgr::GetObj()->FindPCByGID(it->GID);
		if (pc == NULL)
		{
			PACKET_ZI_ENTRY_QUEUE_MOVE_ROOM packet = {0};
			packet.PacketType = HEADER_ZI_LOBBY_MOVE_ROOM;
			packet.AID = it->AID;
			packet.GID = it->GID;
			strncpy_s(packet.mapName, 16, in_mapName.c_str(), _TRUNCATE);
			packet.xPos = in_x;
			packet.yPos = in_y;
			C2InterServerClient::GetObj()->Send(sizeof(packet), (const char*)&packet);
		}
		else
		{
			MAPMOVE_MSG msg = {0};
			msg.Set(in_mapName.c_str(), in_x, in_y, pc->GetAccountID());
			CCharacterMgr::GetObj()->SendMsg(NULL, pc, CM_MAPMOVE, (int)&msg, 3, 0, MSGpar::CVar());
		}
		CEntryQueueMgr::GetObj()->Cancel(it->queueName, it->GID);
	}
	return true;
}

// 0x673f5c
// OFFSET: 0x00743B91
// FUNCTION: fn_21197
void CEntryLobby::ReturnToPreSpace(const unsigned long in_GID)
{
	ENTRY_QUEUE_USERS::iterator it = std::find(m_users.begin(), m_users.end(), ENTRY_QUEUE_USER(in_GID));
	if (it == m_users.end())
		return;
	CPC* pc = CCharacterMgr::GetObj()->FindPCByGID(it->GID);
	if (pc != NULL)
	{
		MAPMOVE_MSG msg = {0};
		msg.Set(it->preMapName.c_str(), (unsigned short)it->x, (unsigned short)it->y, pc->m_lastNPCAID);
		CCharacterMgr::GetObj()->SendMsg(NULL, pc, CM_MAPMOVE, (int)&msg, 3, 0, MSGpar::CVar());
	}
	m_users.erase(it);
	PACKET_ZI_ENTRY_QUEUE_DELETE_GID packet = {0};
	packet.PacketType = HEADER_ZI_ENTRY_QUEUE_DELETE_GID;
	packet.GID = in_GID;
	C2InterServerClient::GetObj()->Send(sizeof(packet), (const char*)&packet);
}

// 0x674136: empties the lobby. Only the queue of its first player gets its groups back.
// OFFSET: 0x007435E8
// FUNCTION: fn_21186
void CEntryLobby::Init()
{
	if (m_users.empty())
		return;
	CEntryQueueMgr::GetObj()->LeaveLobby(m_users.front().queueName, m_users);
	m_users.clear();
}

// ---- The lobbies

// 0x67417e
// OFFSET: 0x00742E68
// FUNCTION: fn_21167
CEntryLobbyMgr::CEntryLobbyMgr()
{
	m_isOK = false;
	if (Init())
		m_isOK = true;
}

// 0x674217
// OFFSET: 0x00743050
// FUNCTION: fn_21174
CEntryLobbyMgr::~CEntryLobbyMgr()
{
}

// FOLDED: fn_00608
bool CEntryLobbyMgr::Init()
{
	return true;
}

// 0x674242
// OFFSET: 0x007433AE
// FUNCTION: fn_21180
bool CEntryLobbyMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CEntryLobbyMgr;
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->IsOK())
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

// 0x6742b1
// OFFSET: 0x00743559
// FUNCTION: fn_21183
void CEntryLobbyMgr::DestroyInstance()
{
	if (m_cpSelf == NULL)
		return;
	delete m_cpSelf;
	m_cpSelf = NULL;
}

// 0x6742d3: false when the lobby is there already
// OFFSET: 0x007437D8
// FUNCTION: fn_21192
bool CEntryLobbyMgr::Make(const std::string in_lobbyName)
{
	return m_lobbies.insert(LOBBIES::value_type(in_lobbyName, CEntryLobby())).second;
}

// 0x674409
// OFFSET: 0x007430C1
// FUNCTION: fn_21176
bool CEntryLobbyMgr::AddUser(const std::string in_queueName, const std::string in_lobbyName, const unsigned long in_GID,
	const unsigned long in_AID, const std::string in_name, const short in_job, const short in_level)
{
	if (CEntryQueueMgr::GetObj()->IsExist(in_queueName) == false)
		return false;
	LOBBIES::iterator it = m_lobbies.find(in_lobbyName);
	if (m_lobbies.end() == it)
		return false;
	return it->second.AddUser(ENTRY_QUEUE_USER(in_GID, in_AID, in_name, in_job, in_level, in_queueName));
}

// 0x6745fc
// OFFSET: 0x00743504
// FUNCTION: fn_21182
int CEntryLobbyMgr::Cancel(const std::string in_lobbyName, const unsigned long in_GID, const bool in_isQueueToo)
{
	LOBBIES::iterator it = m_lobbies.find(in_lobbyName);
	if (m_lobbies.end() == it)
		return EQ_RESULT_NO_QUEUE;
	return it->second.Cancel(in_GID, in_isQueueToo);
}

// 0x6746b4
// OFFSET: 0x007432D1
// FUNCTION: fn_21178
int CEntryLobbyMgr::AcceptAdmission(const std::string in_lobbyName, const unsigned long in_GID, const std::string in_mapName,
	const int in_x, const int in_y)
{
	LOBBIES::iterator it = m_lobbies.find(in_lobbyName);
	if (m_lobbies.end() == it)
		return EQ_RESULT_NO_QUEUE;
	return it->second.AcceptAdmission(in_GID, in_mapName, in_x, in_y);
}

// 0x674799
// OFFSET: 0x00743359
// FUNCTION: fn_21179
int CEntryLobbyMgr::RefuseAdmission(const std::string in_lobbyName, const unsigned long in_GID)
{
	return Cancel(in_lobbyName, in_GID, true);
}

// 0x6747eb
// OFFSET: 0x00743D34
// FUNCTION: fn_21199
int CEntryLobbyMgr::GetUserCount(const std::string in_lobbyName)
{
	LOBBIES::iterator it = m_lobbies.find(in_lobbyName);
	if (m_lobbies.end() == it)
		return -1;
	return it->second.GetUserCount();
}

// 0x674896
// OFFSET: 0x00743AEC
// FUNCTION: fn_21196
bool CEntryLobbyMgr::NotifyAdmission(const std::string in_lobbyName, const std::string in_camp, const int in_x, const int in_y)
{
	LOBBIES::iterator it = m_lobbies.find(in_lobbyName);
	if (m_lobbies.end() == it)
		return false;
	return it->second.NotifyAdmission(in_lobbyName, in_camp, in_x, in_y);
}

// 0x67498c
// OFFSET: 0x00743786
// FUNCTION: fn_21191
int CEntryLobbyMgr::IsReady(const std::string in_lobbyName, const int in_count)
{
	LOBBIES::iterator it = m_lobbies.find(in_lobbyName);
	if (m_lobbies.end() == it)
		return EQ_RESULT_NO_QUEUE;
	return it->second.IsReady(in_count);
}

// 0x674a41
// OFFSET: 0x00743988
// FUNCTION: fn_21194
bool CEntryLobbyMgr::MoveToRoom(const std::string in_lobbyName, const std::string in_mapName, const int in_x, const int in_y)
{
	LOBBIES::iterator it = m_lobbies.find(in_lobbyName);
	if (m_lobbies.end() == it)
		return false;
	return it->second.MoveToRoom(in_mapName, in_x, in_y);
}

// 0x674b22
// OFFSET: 0x00743CEB
// FUNCTION: fn_21198
void CEntryLobbyMgr::ReturnToPreSpace(const std::string in_lobbyName, const unsigned long in_GID)
{
	LOBBIES::iterator it = m_lobbies.find(in_lobbyName);
	if (m_lobbies.end() != it)
		it->second.ReturnToPreSpace(in_GID);
}

// 0x674bcf: out of the first lobby that has the player; the queue is left alone
// OFFSET: 0x0074357E
// FUNCTION: fn_21184
void CEntryLobbyMgr::Logout(const unsigned long in_GID)
{
	for (LOBBIES::iterator it = m_lobbies.begin(); it != m_lobbies.end(); ++it)
	{
		if (it->second.IsExist(in_GID) == true)
		{
			it->second.Cancel(in_GID, false);
			break;
		}
	}
}

// 0x674c0d
// OFFSET: 0x00743638
// FUNCTION: fn_21187
void CEntryLobbyMgr::Init(const std::string in_lobbyName)
{
	LOBBIES::iterator it = m_lobbies.find(in_lobbyName);
	if (m_lobbies.end() != it)
		it->second.Init();
}

// 0x677122 (one body with the queues' IsExist)
// FOLDED: fn_21189
bool CEntryLobbyMgr::IsExist(const std::string in_lobbyName)
{
	return m_lobbies.find(in_lobbyName) != m_lobbies.end();
}

// 0x6771cc (one body with the queues' GetNames)
// OFFSET: 0x007435B9
// FUNCTION: fn_21185
void CEntryLobbyMgr::GetNames(std::list<std::string>& out_names)
{
	for (LOBBIES::iterator it = m_lobbies.begin(); it != m_lobbies.end(); ++it)
		out_names.push_back(it->first);
}

// ---- One queue. A set's elements can't be changed: a group is copied, taken out and put back.

// 0x67518a
// OFFSET: 0x00744C8D
// FUNCTION: fn_21250
bool CEntryQueue::GROUP::operator==(const GROUP& in_rhs) const
{
	for (ENTRY_QUEUE_USERS::const_iterator it = users.begin(); it != users.end(); ++it)
	{
		if (std::find(in_rhs.users.begin(), in_rhs.users.end(), ENTRY_QUEUE_USER(it->GID)) != in_rhs.users.end())
			return true;
	}
	return false;
}

// 0x6752f1
// OFFSET: 0x00744DB0
// FUNCTION: fn_21252
ENTRY_QUEUE_APPLY_RESULT CEntryQueue::Apply(const int in_applyType, const ENTRY_QUEUE_USERS& in_users)
{
	if ((m_applyTypes & in_applyType) == 0)
		return ENTRY_QUEUE_APPLY_RESULT(EQ_RESULT_WRONG_TYPE, in_applyType);
	if (in_users.size() > (size_t)m_maxUser)
		return ENTRY_QUEUE_APPLY_RESULT(EQ_RESULT_TOO_MANY, (int)in_users.size());
	for (ENTRY_QUEUE_USERS::const_iterator it = in_users.begin(); it != in_users.end(); ++it)
	{
		if (IsInLevelRange(it->level) == false)
			return ENTRY_QUEUE_APPLY_RESULT(EQ_RESULT_WRONG_LEVEL, it->level);
		if (IsRestrictedJob(it->job) == true)
			return ENTRY_QUEUE_APPLY_RESULT(EQ_RESULT_WRONG_JOB, it->job);
	}
	if (std::find(m_groups.begin(), m_groups.end(), GROUP(0, in_users)) != m_groups.end())
		return ENTRY_QUEUE_APPLY_RESULT(EQ_RESULT_ALREADY, 0);
	m_groups.insert(GROUP(timeGetTime(), in_users));
	return ENTRY_QUEUE_APPLY_RESULT(EQ_RESULT_OK, (int)m_groups.size());
}

// 0x675447
// OFFSET: 0x007453BC
// FUNCTION: fn_21262
int CEntryQueue::Cancel(const unsigned long in_GID)
{
	GROUPS::iterator it = std::find(m_groups.begin(), m_groups.end(), GROUP(0, ENTRY_QUEUE_USERS(1, ENTRY_QUEUE_USER(in_GID))));
	if (m_groups.end() == it)
		return EQ_RESULT_NO_USER;
	GROUP group = *it;
	ENTRY_QUEUE_USERS::iterator user = std::find(group.users.begin(), group.users.end(), ENTRY_QUEUE_USER(in_GID));
	if (group.users.end() == user)
		return EQ_RESULT_NO_USER;
	group.users.erase(user);
	m_groups.erase(it);
	if (!group.users.empty())
		m_groups.insert(GROUP(group));
	return EQ_RESULT_OK;
}

// 0x675764: the group's place in the queue, from 1; 0 when the player isn't in it
// OFFSET: 0x0074517B
// FUNCTION: fn_21257
int CEntryQueue::GetRanking(const unsigned long in_GID)
{
	int ranking = 0;
	for (GROUPS::iterator it = m_groups.begin(); it != m_groups.end(); ++it)
	{
		++ranking;
		if (std::find(it->users.begin(), it->users.end(), ENTRY_QUEUE_USER(in_GID)) != it->users.end())
			return ranking;
	}
	return 0;
}

// 0x6758c0: do enough players wait who aren't in a lobby yet?
// OFFSET: 0x007452AF
// FUNCTION: fn_21259
int CEntryQueue::CheckUser(const int in_count)
{
	int count = 0;
	for (GROUPS::iterator it = m_groups.begin(); it != m_groups.end(); ++it)
	{
		if (it->isInLobby == true)
			continue;
		count += (int)it->users.size();
		if (count >= in_count)
			return EQ_RESULT_OK;
	}
	return EQ_RESULT_NOT_READY;
}

// 0x6758fd: asks the first group
// OFFSET: 0x00745D1F
// FUNCTION: fn_21276
bool CEntryQueue::NotifyAdmission(const std::string in_queueName)
{
	GROUPS::iterator it = m_groups.begin();
	if (m_groups.end() == it || it->users.empty())
		return false;
	for (ENTRY_QUEUE_USERS::const_iterator user = it->users.begin(); user != it->users.end(); ++user)
	{
		if (user->isReady == true)
			continue;
		CPC* pc = CCharacterMgr::GetObj()->FindPCByGID(user->GID);
		if (pc == NULL)
		{
			PACKET_ZI_ENTRY_QUEUE_ADMISSION packet = {0};
			packet.PacketType = HEADER_ZI_ENTRY_QUEUE_ADMISSION;
			packet.AID = user->AID;
			packet.GID = user->GID;
			strncpy_s(packet.EntryQueueName, 24, in_queueName.c_str(), _TRUNCATE);
			C2InterServerClient::GetObj()->Send(sizeof(packet), (const char*)&packet);
		}
		else
			pc->NotifyEntryQueueAdmission(in_queueName);
	}
	return true;
}

// 0x675a0f
// OFFSET: 0x00744F3A
// FUNCTION: fn_21254
int CEntryQueue::AcceptAdmission(const unsigned long in_GID, const std::string in_mapName, const int in_x, const int in_y)
{
	GROUPS::iterator it = m_groups.begin();
	if (m_groups.end() == it)
		return EQ_RESULT_NO_USER;
	GROUP group = *it;
	if (group.users.empty())
		return EQ_RESULT_NO_USER;
	ENTRY_QUEUE_USERS::iterator user = std::find(group.users.begin(), group.users.end(), ENTRY_QUEUE_USER(in_GID));
	if (group.users.end() == user)
		return EQ_RESULT_NO_USER;
	if (user->isReady == true)
		return EQ_RESULT_ALREADY;
	user->preMapName = in_mapName;
	user->x = in_x;
	user->y = in_y;
	user->isReady = true;
	m_groups.erase(it);
	m_groups.insert(GROUP(group));
	return EQ_RESULT_OK;
}

// 0x675bb8
// OFFSET: 0x007456D4
// FUNCTION: fn_21266
int CEntryQueue::IsReady()
{
	GROUPS::iterator it = m_groups.begin();
	if (m_groups.end() == it || it->users.empty())
		return EQ_RESULT_NO_GROUP;
	for (ENTRY_QUEUE_USERS::const_iterator user = it->users.begin(); user != it->users.end(); ++user)
	{
		if (user->isReady == false)
			return EQ_RESULT_NOT_READY;
	}
	return EQ_RESULT_OK;
}

// 0x675be6
// OFFSET: 0x00745B71
// FUNCTION: fn_21274
bool CEntryQueue::MoveToRoom(const std::string in_mapName, const int in_x, const int in_y)
{
	GROUPS::iterator it = m_groups.begin();
	if (m_groups.end() == it || it->users.empty())
		return false;
	for (ENTRY_QUEUE_USERS::const_iterator user = it->users.begin(); user != it->users.end(); ++user)
	{
		if (user->isReady == false)
			continue;
		CPC* pc = CCharacterMgr::GetObj()->FindPCByGID(user->GID);
		if (pc == NULL)
		{
			PACKET_ZI_ENTRY_QUEUE_MOVE_ROOM packet = {0};
			packet.PacketType = HEADER_ZI_ENTRY_QUEUE_MOVE_ROOM;
			packet.AID = user->AID;
			packet.GID = user->GID;
			strncpy_s(packet.mapName, 16, in_mapName.c_str(), _TRUNCATE);
			packet.xPos = in_x;
			packet.yPos = in_y;
			C2InterServerClient::GetObj()->Send(sizeof(packet), (const char*)&packet);
		}
		else
		{
			MAPMOVE_MSG msg = {0};
			msg.Set(in_mapName.c_str(), in_x, in_y, pc->GetAccountID());
			CCharacterMgr::GetObj()->SendMsg(NULL, pc, CM_MAPMOVE, (int)&msg, 3, 0, MSGpar::CVar());
		}
	}
	return true;
}

// 0x675d42: a player of the first group goes back to where the invitation was accepted, and leaves the queue
// OFFSET: 0x00746065
// FUNCTION: fn_21280
void CEntryQueue::ReturnToPreSpace(const unsigned long in_GID)
{
	GROUPS::iterator it = m_groups.begin();
	if (m_groups.end() == it)
		return;
	GROUP group = *it;
	if (group.users.empty())
		return;
	ENTRY_QUEUE_USERS::iterator user = std::find(group.users.begin(), group.users.end(), ENTRY_QUEUE_USER(in_GID));
	if (group.users.end() == user)
		return;
	CPC* pc = CCharacterMgr::GetObj()->FindPCByGID(user->GID);
	if (pc != NULL)
	{
		PACKET_ZC_ENTRY_QUEUE_INIT initPacket;
		initPacket.PacketType = HEADER_ZC_ENTRY_QUEUE_INIT;
		pc->Send(sizeof(initPacket), (const char*)&initPacket);
		MAPMOVE_MSG msg = {0};
		msg.Set(user->preMapName.c_str(), (unsigned short)user->x, (unsigned short)user->y, pc->m_lastNPCAID);
		CCharacterMgr::GetObj()->SendMsg(NULL, pc, CM_MAPMOVE, (int)&msg, 3, 0, MSGpar::CVar());
	}
	group.users.erase(user);
	m_groups.erase(it);
	if (!group.users.empty())
		m_groups.insert(GROUP(group));
	PACKET_ZI_ENTRY_QUEUE_DELETE_GID packet = {0};
	packet.PacketType = HEADER_ZI_ENTRY_QUEUE_DELETE_GID;
	packet.GID = in_GID;
	C2InterServerClient::GetObj()->Send(sizeof(packet), (const char*)&packet);
}

// 0x675fcb: fills the lobby with whole groups, the oldest first. Returns how many players went. in_count is only checked
// against the queue's limit; that limit is what the lobby is filled up to.
// OFFSET: 0x00745863
// FUNCTION: fn_21272
int CEntryQueue::MoveToLobby(const std::string in_queueName, const std::string in_lobbyName, const int in_count)
{
	if (in_count > m_maxUser)
		return 0;
	const int userCount = CEntryLobbyMgr::GetObj()->GetUserCount(in_lobbyName);
	if (userCount < 0)
		return 0;
	const int room = m_maxUser - userCount;
	if (room <= 0)
		return 0;
	int movedCount = 0;
	std::list<GROUP> movedGroups;
	GROUPS::iterator it = m_groups.begin();
	while (it != m_groups.end())
	{
		if (movedCount >= room)
			break;
		GROUP group = *it;
		if (group.users.empty())
		{
			it = m_groups.erase(it);
			continue;
		}
		if (group.isInLobby == true || movedCount + group.users.size() > (size_t)room)
		{
			++it;
			continue;
		}
		for (ENTRY_QUEUE_USERS::iterator user = group.users.begin(); user != group.users.end(); ++user)
		{
			if (CEntryLobbyMgr::GetObj()->AddUser(in_queueName, in_lobbyName, user->GID, user->AID, user->name, (short)user->job, user->level) == true)
				++movedCount;
		}
		movedGroups.push_back(group);
		++it;
	}
	for (std::list<GROUP>::iterator moved = movedGroups.begin(); moved != movedGroups.end(); ++moved)
	{
		GROUPS::iterator found = std::find(m_groups.begin(), m_groups.end(), *moved);
		if (found == m_groups.end())
			continue;
		GROUP group = *found;
		group.isInLobby = true;
		m_groups.erase(found);
		m_groups.insert(GROUP(group));
	}
	return movedCount;
}

// 0x676296
// OFFSET: 0x0074576E
// FUNCTION: fn_21269
bool CEntryQueue::JobControl(int in_jobGroup)
{
	return m_jobGroups.insert(in_jobGroup).second;
}

// 0x6762bc: the lobby was emptied; the groups of its players wait again
// OFFSET: 0x00745E81
// FUNCTION: fn_21278
void CEntryQueue::LeaveLobby(const ENTRY_QUEUE_USERS& in_users)
{
	for (ENTRY_QUEUE_USERS::const_iterator user = in_users.begin(); user != in_users.end(); ++user)
	{
		GROUPS::iterator it = std::find(m_groups.begin(), m_groups.end(), GROUP(0, ENTRY_QUEUE_USERS(1, ENTRY_QUEUE_USER(user->GID))));
		if (m_groups.end() == it)
			continue;
		GROUP group = *it;
		group.isInLobby = false;
		m_groups.erase(it);
		m_groups.insert(GROUP(group));
	}
}

// 0x6764eb: is the job in one of the groups EQ_JobControl named? Apply refuses those.
// OFFSET: 0x00745654
// FUNCTION: fn_21265
bool CEntryQueue::IsRestrictedJob(const int in_job)
{
	for (std::set<int>::iterator it = m_jobGroups.begin(); it != m_jobGroups.end(); ++it)
	{
		switch (*it)
		{
		case 1:
			if (IsFirstJob(in_job) == true)
				return true;
			break;
		case 2:
			if (IsSecondJob(in_job) == true)
				return true;
			break;
		case 3:  // the third jobs
			if ((unsigned short)(in_job - 0xfd6) <= 0x3a)
				return true;
			break;
		case 4:  // the novice, the super novice and its expanded form
			{
				const int job = GetPureJob(in_job);
				if (job == JT_NOVICE || job == JT_SUPERNOVICE || job == JT_SUPERNOVICE2)
					return true;
			}
			break;
		}
	}
	return false;
}

// ---- The queues

// 0x676558
// OFFSET: 0x00744922
// FUNCTION: fn_21238
CEntryQueueMgr::CEntryQueueMgr()
{
	m_isOK = false;
	if (Init())
		m_isOK = true;
}

// 0x6765f1
// OFFSET: 0x00744C47
// FUNCTION: fn_21249
CEntryQueueMgr::~CEntryQueueMgr()
{
}

// FOLDED: fn_00608
bool CEntryQueueMgr::Init()
{
	return true;
}

// 0x67661c
// OFFSET: 0x00745348
// FUNCTION: fn_21261
bool CEntryQueueMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CEntryQueueMgr;
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->IsOK())
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

// 0x67668b
// OFFSET: 0x0074562F
// FUNCTION: fn_21264
void CEntryQueueMgr::DestroyInstance()
{
	if (m_cpSelf == NULL)
		return;
	delete m_cpSelf;
	m_cpSelf = NULL;
}

// 0x6766ad: false when the queue is there already
// OFFSET: 0x007457E3
// FUNCTION: fn_21271
bool CEntryQueueMgr::Make(const std::string in_queueName, const int in_applyTypes, const int in_maxUser, const short in_minLevel, const short in_maxLevel)
{
	return m_queues.insert(QUEUES::value_type(in_queueName, CEntryQueue(in_applyTypes, in_maxUser, in_minLevel, in_maxLevel))).second;
}

// 0x676821
// OFFSET: 0x00744EDB
// FUNCTION: fn_21253
ENTRY_QUEUE_APPLY_RESULT CEntryQueueMgr::Apply(const std::string in_queueName, const int in_applyType, const ENTRY_QUEUE_USERS& in_users)
{
	QUEUES::iterator it = m_queues.find(in_queueName);
	if (m_queues.end() == it)
		return ENTRY_QUEUE_APPLY_RESULT(EQ_RESULT_NO_QUEUE, 0);
	return it->second.Apply(in_applyType, in_users);
}

// 0x6768ee
// OFFSET: 0x007455DD
// FUNCTION: fn_21263
int CEntryQueueMgr::Cancel(const std::string in_queueName, const unsigned long in_GID)
{
	QUEUES::iterator it = m_queues.find(in_queueName);
	if (m_queues.end() == it)
		return EQ_RESULT_NO_QUEUE;
	return it->second.Cancel(in_GID);
}

// 0x6769a3
// OFFSET: 0x0074525D
// FUNCTION: fn_21258
int CEntryQueueMgr::GetRanking(const std::string in_queueName, const unsigned long in_GID)
{
	QUEUES::iterator it = m_queues.find(in_queueName);
	if (m_queues.end() == it)
		return -1;
	return it->second.GetRanking(in_GID);
}

// 0x676a59
// OFFSET: 0x007452EC
// FUNCTION: fn_21260
int CEntryQueueMgr::CheckUser(const std::string in_queueName, const int in_count)
{
	if (in_count <= 0)
		return EQ_RESULT_NO_GROUP;
	QUEUES::iterator it = m_queues.find(in_queueName);
	if (m_queues.end() == it)
		return EQ_RESULT_NO_QUEUE;
	return it->second.CheckUser(in_count);
}

// 0x676b1e
// OFFSET: 0x00745E18
// FUNCTION: fn_21277
bool CEntryQueueMgr::NotifyAdmission(const std::string in_queueName)
{
	QUEUES::iterator it = m_queues.find(in_queueName);
	if (m_queues.end() == it)
		return false;
	return it->second.NotifyAdmission(in_queueName);
}

// 0x676beb
// OFFSET: 0x007450A0
// FUNCTION: fn_21255
int CEntryQueueMgr::AcceptAdmission(const std::string in_queueName, const unsigned long in_GID, const std::string in_mapName,
	const int in_x, const int in_y)
{
	QUEUES::iterator it = m_queues.find(in_queueName);
	if (m_queues.end() == it)
		return EQ_RESULT_NO_QUEUE;
	return it->second.AcceptAdmission(in_GID, in_mapName, in_x, in_y);
}

// 0x676cd0
// OFFSET: 0x00745128
// FUNCTION: fn_21256
int CEntryQueueMgr::RefuseAdmission(const std::string in_queueName, const unsigned long in_GID)
{
	return Cancel(in_queueName, in_GID);
}

// 0x676d20
// OFFSET: 0x00745702
// FUNCTION: fn_21267
int CEntryQueueMgr::IsReady(const std::string in_queueName)
{
	QUEUES::iterator it = m_queues.find(in_queueName);
	if (m_queues.end() == it)
		return EQ_RESULT_NO_QUEUE;
	return it->second.IsReady();
}

// 0x676dd2
// OFFSET: 0x00745C9B
// FUNCTION: fn_21275
bool CEntryQueueMgr::MoveToRoom(const std::string in_queueName, const std::string in_mapName, const int in_x, const int in_y)
{
	QUEUES::iterator it = m_queues.find(in_queueName);
	if (m_queues.end() == it)
		return false;
	return it->second.MoveToRoom(in_mapName, in_x, in_y);
}

// 0x676eb4
// OFFSET: 0x00746279
// FUNCTION: fn_21281
void CEntryQueueMgr::ReturnToPreSpace(const std::string in_queueName, const unsigned long in_GID)
{
	QUEUES::iterator it = m_queues.find(in_queueName);
	if (m_queues.end() != it)
		it->second.ReturnToPreSpace(in_GID);
}

// 0x676f61
// OFFSET: 0x00745AD3
// FUNCTION: fn_21273
int CEntryQueueMgr::MoveToLobby(const std::string in_queueName, const std::string in_lobbyName, const int in_count)
{
	QUEUES::iterator it = m_queues.find(in_queueName);
	if (m_queues.end() == it)
		return 0;
	return it->second.MoveToLobby(in_queueName, in_lobbyName, in_count);
}

// 0x677054
// OFFSET: 0x0074578F
// FUNCTION: fn_21270
bool CEntryQueueMgr::JobControl(const std::string in_queueName, const unsigned int in_jobGroup)
{
	QUEUES::iterator it;
	if (in_jobGroup > 4 || (it = m_queues.find(in_queueName)) == m_queues.end())
		return false;
	return it->second.JobControl(in_jobGroup);
}

// 0x677122
// OFFSET: 0x0074371A
// FUNCTION: fn_21189
bool CEntryQueueMgr::IsExist(const std::string in_queueName)
{
	return m_queues.find(in_queueName) != m_queues.end();
}

// 0x6771cc
// FOLDED: fn_21185
void CEntryQueueMgr::GetNames(std::list<std::string>& out_names)
{
	for (QUEUES::iterator it = m_queues.begin(); it != m_queues.end(); ++it)
		out_names.push_back(it->first);
}

// 0x6771f3
// OFFSET: 0x0074601B
// FUNCTION: fn_21279
void CEntryQueueMgr::LeaveLobby(const std::string in_queueName, const ENTRY_QUEUE_USERS& in_users)
{
	QUEUES::iterator it = m_queues.find(in_queueName);
	if (m_queues.end() != it)
		it->second.LeaveLobby(in_users);
}

// ---- The inter server's packets to the zone that has the queue or lobby
#pragma pack(push, 1)
struct ENTRY_QUEUE_APPLY_USER  // follows PACKET_IZ_NOTIFY_ENTRY_QUEUE_APPLY, once per member
{
	unsigned long AID;
	unsigned long GID;
	char name[24];
	short job;
	short level;
};
struct ENTRY_QUEUE_APPLY_ID { unsigned long AID; unsigned long GID; };
struct PACKET_ZI_INFO_ENTRY_QUEUE_APPLY  // ENTRY_QUEUE_APPLY_ID follows, once per member
{
	short PacketType;
	short PacketLength;
	unsigned char Result;
	char EntryQueueName[24];
	int Ranking;  // 0 unless Result is 1
};
struct PACKET_ZI_ENTRY_QUEUE_RESULT { short PacketType; unsigned long AID; unsigned long GID; unsigned char Result; char EntryQueueName[24]; };
struct PACKET_ZI_LOBBY_RESULT
{
	short PacketType;
	unsigned long AID;
	unsigned long GID;
	unsigned char Result;
	char EntryQueueName[24];
	char LobbyName[24];
};
struct PACKET_ZI_NOTIFY_ENTRY_QUEUE_RANKING { short PacketType; unsigned long AID; unsigned long GID; char EntryQueueName[24]; int Ranking; };
#pragma pack(pop)

namespace
{
// The answer to an application, with the players it was for
class lcInfoEntryQueueApply  // ctor 0x67e3df
{
public:
	lcInfoEntryQueueApply();
	PACKET_ZI_INFO_ENTRY_QUEUE_APPLY* GetPacket() { return (PACKET_ZI_INFO_ENTRY_QUEUE_APPLY*)&m_buf[0]; }
	size_t GetSize() const { return m_buf.size(); }
	void Add(const unsigned long in_GID, const unsigned long in_AID)
	{
		ENTRY_QUEUE_APPLY_ID id;
		id.AID = in_AID;
		id.GID = in_GID;
		m_buf.insert(m_buf.end(), (unsigned char*)&id, (unsigned char*)(&id + 1));
	}

private:
	std::vector<unsigned char> m_buf;
};

lcInfoEntryQueueApply::lcInfoEntryQueueApply() : m_buf(sizeof(PACKET_ZI_INFO_ENTRY_QUEUE_APPLY))
{
	m_buf.reserve(sizeof(PACKET_ZI_INFO_ENTRY_QUEUE_APPLY) + sizeof(ENTRY_QUEUE_APPLY_ID) * 100);
}
}

// 0x5f8a64
// OFFSET: 0x00681744
// FUNCTION: fn_16038
void CISvrIOPacketHandler::OnIZ_NOTIFY_ENTRY_QUEUE_APPLY(const PACKET_IZ_NOTIFY_ENTRY_QUEUE_APPLY& in_packet)
{
	if (!CEntryQueueMgr::GetObj()->IsExist(in_packet.EntryQueueName))
		return;
	const unsigned int length = in_packet.PacketLength - sizeof(in_packet);
	if (length % sizeof(ENTRY_QUEUE_APPLY_USER) != 0)
		return;
	const int count = length / sizeof(ENTRY_QUEUE_APPLY_USER);
	const ENTRY_QUEUE_APPLY_USER* user = (const ENTRY_QUEUE_APPLY_USER*)(&in_packet + 1);
	ENTRY_QUEUE_USERS users;
	for (int i = 0; i < count; ++i, ++user)
		users.push_back(ENTRY_QUEUE_USER(user->GID, user->AID, user->name, user->job, user->level));
	if (users.empty())
		return;
	ENTRY_QUEUE_APPLY_RESULT result = CEntryQueueMgr::GetObj()->Apply(in_packet.EntryQueueName, in_packet.ApplyType, users);
	PACKET_ZI_ENTRY_QUEUE_RESULT packet = {0};
	packet.PacketType = HEADER_ZI_RESULT_ENTRY_QUEUE_APPLY;
	packet.AID = in_packet.AID;
	packet.GID = in_packet.GID;
	packet.Result = (unsigned char)result.code;
	strncpy_s(packet.EntryQueueName, 24, in_packet.EntryQueueName, _TRUNCATE);
	C2InterServerClient::GetObj()->Send(sizeof(packet), (const char*)&packet);

	lcInfoEntryQueueApply info;
	info.GetPacket()->PacketType = HEADER_ZI_INFO_ENTRY_QUEUE_APPLY;
	info.GetPacket()->Result = (unsigned char)result.code;
	strncpy_s(info.GetPacket()->EntryQueueName, 24, in_packet.EntryQueueName, _TRUNCATE);
	info.GetPacket()->Ranking = result.code == EQ_RESULT_OK ? result.value : 0;
	for (ENTRY_QUEUE_USERS::iterator it = users.begin(); it != users.end(); ++it)
		info.Add(it->GID, it->AID);
	const size_t size = info.GetSize();
	if (size > sizeof(PACKET_ZI_INFO_ENTRY_QUEUE_APPLY))
	{
		info.GetPacket()->PacketLength = (short)size;
		C2InterServerClient::GetObj()->Send(info.GetPacket()->PacketLength, (const char*)info.GetPacket());
	}
}

// 0x5f8dcf
// OFFSET: 0x006819EE
// FUNCTION: fn_16039
void CISvrIOPacketHandler::OnIZ_NOTIFY_ENTRY_QUEUE_CANCEL(const PACKET_IZ_NOTIFY_ENTRY_QUEUE_CANCEL& in_packet)
{
	CEntryLobbyMgr::GetObj()->Logout(in_packet.GID);
	const int result = CEntryQueueMgr::GetObj()->Cancel(in_packet.EntryQueueName, in_packet.GID);
	PACKET_ZI_ENTRY_QUEUE_RESULT packet = {0};
	packet.PacketType = HEADER_ZI_RESULT_ENTRY_QUEUE_CANCEL;
	packet.AID = in_packet.AID;
	packet.GID = in_packet.GID;
	packet.Result = (unsigned char)result;
	strncpy_s(packet.EntryQueueName, 24, in_packet.EntryQueueName, _TRUNCATE);
	C2InterServerClient::GetObj()->Send(sizeof(packet), (const char*)&packet);
}

// 0x5f8e5e: no answer to a second accept
// OFFSET: 0x006815B8
// FUNCTION: fn_16036
void CISvrIOPacketHandler::OnIZ_NOTIFY_ENTRY_QUEUE_ADMISSION_ACCEPT(const PACKET_IZ_NOTIFY_ENTRY_QUEUE_ADMISSION_ACCEPT& in_packet)
{
	if (!CEntryQueueMgr::GetObj()->IsExist(in_packet.EntryQueueName))
		return;
	const int result = CEntryQueueMgr::GetObj()->AcceptAdmission(in_packet.EntryQueueName, in_packet.GID, in_packet.mapName,
		in_packet.xPos, in_packet.yPos);
	if (result == EQ_RESULT_ALREADY)
		return;
	PACKET_ZI_ENTRY_QUEUE_RESULT packet = {0};
	packet.PacketType = HEADER_ZI_RESULT_ENTRY_QUEUE_ADMISSION_ACCEPT;
	packet.AID = in_packet.AID;
	packet.GID = in_packet.GID;
	packet.Result = (unsigned char)result;
	strncpy_s(packet.EntryQueueName, 24, in_packet.EntryQueueName, _TRUNCATE);
	C2InterServerClient::GetObj()->Send(sizeof(packet), (const char*)&packet);
}

// 0x5f8f2b
// OFFSET: 0x00681690
// FUNCTION: fn_16037
void CISvrIOPacketHandler::OnIZ_NOTIFY_ENTRY_QUEUE_ADMISSION_REFUSE(const PACKET_IZ_NOTIFY_ENTRY_QUEUE_ADMISSION_REFUSE& in_packet)
{
	if (!CEntryQueueMgr::GetObj()->IsExist(in_packet.EntryQueueName))
		return;
	const int result = CEntryQueueMgr::GetObj()->RefuseAdmission(in_packet.EntryQueueName, in_packet.GID);
	PACKET_ZI_ENTRY_QUEUE_RESULT packet = {0};
	packet.PacketType = HEADER_ZI_RESULT_ENTRY_QUEUE_ADMISSION_REFUSE;
	packet.AID = in_packet.AID;
	packet.GID = in_packet.GID;
	packet.Result = (unsigned char)result;
	strncpy_s(packet.EntryQueueName, 24, in_packet.EntryQueueName, _TRUNCATE);
	C2InterServerClient::GetObj()->Send(sizeof(packet), (const char*)&packet);
}

// 0x5f90a6
// OFFSET: 0x00681A88
// FUNCTION: fn_16040
void CISvrIOPacketHandler::OnIZ_NOTIFY_LOBBY_ADMISSION_ACCEPT(const PACKET_IZ_NOTIFY_LOBBY_ADMISSION_ACCEPT& in_packet)
{
	if (!CEntryQueueMgr::GetObj()->IsExist(in_packet.EntryQueueName) || !CEntryLobbyMgr::GetObj()->IsExist(in_packet.LobbyName))
		return;
	const int result = CEntryLobbyMgr::GetObj()->AcceptAdmission(in_packet.LobbyName, in_packet.GID, in_packet.mapName,
		in_packet.xPos, in_packet.yPos);
	if (result == EQ_RESULT_ALREADY)
		return;
	PACKET_ZI_LOBBY_RESULT packet = {0};
	packet.PacketType = HEADER_ZI_RESULT_LOBBY_ADMISSION_ACCEPT;
	packet.AID = in_packet.AID;
	packet.GID = in_packet.GID;
	packet.Result = (unsigned char)result;
	strncpy_s(packet.EntryQueueName, 24, in_packet.EntryQueueName, _TRUNCATE);
	strncpy_s(packet.LobbyName, 24, in_packet.LobbyName, _TRUNCATE);
	C2InterServerClient::GetObj()->Send(sizeof(packet), (const char*)&packet);
}

// 0x5f9217
// OFFSET: 0x00681B9C
// FUNCTION: fn_16041
void CISvrIOPacketHandler::OnIZ_NOTIFY_LOBBY_ADMISSION_REFUSE(const PACKET_IZ_NOTIFY_LOBBY_ADMISSION_REFUSE& in_packet)
{
	if (!CEntryQueueMgr::GetObj()->IsExist(in_packet.EntryQueueName) || !CEntryLobbyMgr::GetObj()->IsExist(in_packet.LobbyName))
		return;
	const int result = CEntryLobbyMgr::GetObj()->RefuseAdmission(in_packet.LobbyName, in_packet.GID);
	PACKET_ZI_LOBBY_RESULT packet = {0};
	packet.PacketType = HEADER_ZI_RESULT_LOBBY_ADMISSION_REFUSE;
	packet.AID = in_packet.AID;
	packet.GID = in_packet.GID;
	packet.Result = (unsigned char)result;
	strncpy_s(packet.EntryQueueName, 24, in_packet.EntryQueueName, _TRUNCATE);
	strncpy_s(packet.LobbyName, 24, in_packet.LobbyName, _TRUNCATE);
	C2InterServerClient::GetObj()->Send(sizeof(packet), (const char*)&packet);
}

// 0x5f63df
 // OFFSET: 0x00680900
 // FUNCTION: fn_16015
 void CISvrIOPacketHandler::OnIZ_ENTRY_QUEUE_LOGOUT(const PACKET_IZ_ENTRY_QUEUE_LOGOUT& in_packet)
{
	CEntryLobbyMgr::GetObj()->Logout(in_packet.GID);
	CEntryQueueMgr::GetObj()->Cancel(in_packet.EntryQueueName, in_packet.GID);
}

// 0x5f938c
// OFFSET: 0x006809C8
// FUNCTION: fn_16017
void CISvrIOPacketHandler::OnIZ_ENTRY_QUEUE_RANKING(const PACKET_IZ_ENTRY_QUEUE_RANKING& in_packet)
{
	if (!CEntryQueueMgr::GetObj()->IsExist(in_packet.EntryQueueName))
		return;
	const int ranking = CEntryQueueMgr::GetObj()->GetRanking(in_packet.EntryQueueName, in_packet.GID);
	if (ranking <= 0)
		return;
	PACKET_ZI_NOTIFY_ENTRY_QUEUE_RANKING packet = {0};
	packet.PacketType = (short)HEADER_ZI_NOTIFY_ENTRY_QUEUE_RANKING;
	packet.AID = in_packet.AID;
	packet.GID = in_packet.GID;
	strncpy_s(packet.EntryQueueName, 24, in_packet.EntryQueueName, _TRUNCATE);
	packet.Ranking = ranking;
	C2InterServerClient::GetObj()->Send(sizeof(packet), (const char*)&packet);
}
