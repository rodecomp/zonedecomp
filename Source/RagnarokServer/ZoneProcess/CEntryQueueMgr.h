// The battlefield's entry queues and lobbies (ASB6 only, AEGIS_ASB6), kept by the zone whose scripts made them. Players of
// every zone apply through the inter server (IZ_NOTIFY_ENTRY_QUEUE_APPLY); the script takes the first group of a queue, or
// fills a lobby with several groups, asks them (EQ_NotifyAdmission, Lobby_NotifyAdmission) and moves those who accepted.
// CEntryQueueMgr (0x860be0) and CEntryLobbyMgr (0x860bdc) are Gravity's names (strings of ZsvrStartup5st); the names of the
// members, of the methods and of the result codes are ours.
#pragma once
#include <hash_map>
#include <list>
#include <map>
#include <set>
#include <string>

#pragma pack(push, 1)
struct PACKET_ENTRY_QUEUE_NAME { short PacketType; unsigned long AID; unsigned long GID; char EntryQueueName[24]; };  // to the inter server
struct PACKET_LOBBY_NAME { short PacketType; unsigned long AID; unsigned long GID; char EntryQueueName[24]; char LobbyName[24]; };
#pragma pack(pop)

// What the two managers answer; the client gets the code in the ACK packets
enum enumEntryQueueResult
{
	EQ_RESULT_OK = 1,
	EQ_RESULT_NO_QUEUE = 3,  // no queue or lobby of that name
	EQ_RESULT_WRONG_TYPE = 4,  // alone, party or guild: not what the queue takes
	EQ_RESULT_TOO_MANY = 5,  // the group has more members than the queue takes
	EQ_RESULT_WRONG_LEVEL = 6,
	EQ_RESULT_ALREADY = 7,  // someone waits already; or has accepted already
	EQ_RESULT_WRONG_JOB = 10,
	EQ_RESULT_NO_USER = 11,
	EQ_RESULT_NO_GROUP = 12,  // no group yet, or not everyone is in the lobby
	EQ_RESULT_NOT_READY = 13  // someone has not accepted, or too few wait
};

struct ENTRY_QUEUE_USER  // 0x70 bytes, ctor 0x5f4aba
{
	// OFFSET: 0x0067E4DD
	// FUNCTION: fn_15969
	explicit ENTRY_QUEUE_USER(const unsigned long in_GID, const unsigned long in_AID = 0, const std::string in_name = "", const int in_job = 0,
		const short in_level = 0, const std::string in_queueName = "", const std::string in_preMapName = "", const int in_x = 0,
		const int in_y = 0, const bool in_isReady = false)
		: GID(in_GID), AID(in_AID), name(in_name), job(in_job), level(in_level), queueName(in_queueName), preMapName(in_preMapName),
		  x(in_x), y(in_y), isReady(in_isReady)
	{
	}
	// OFFSET: 0x0067E67C
	// FUNCTION: fn_15975
	~ENTRY_QUEUE_USER() {}
	bool operator==(const ENTRY_QUEUE_USER& in_rhs) const { return GID == in_rhs.GID; }

	unsigned long GID;
	unsigned long AID;
	std::string name;  // +0x8
	int job;  // +0x24
	short level;  // +0x28
	std::string queueName;  // +0x2c, only in a lobby: the queue the player came from
	std::string preMapName;  // +0x48, where the player was when they accepted
	int x;  // +0x64
	int y;  // +0x68
	bool isReady;  // +0x6c, has accepted
};
typedef std::list<ENTRY_QUEUE_USER> ENTRY_QUEUE_USERS;

struct ENTRY_QUEUE_APPLY_RESULT
{
	ENTRY_QUEUE_APPLY_RESULT(const int in_code, const int in_value) : code(in_code), value(in_value) {}
	// INLINED
	~ENTRY_QUEUE_APPLY_RESULT() {}
	int code;  // enumEntryQueueResult
	int value;  // the wrong type, number, level or job; the number of groups after a good apply
};

// The players a script has put together from several groups of a queue
class CEntryLobby
{
public:
	CEntryLobby() {}
	// INLINED
	~CEntryLobby() {}
	bool IsExist(const unsigned long in_GID);
	bool AddUser(const ENTRY_QUEUE_USER& in_user);
	int Cancel(const unsigned long in_GID, const bool in_isQueueToo);
	int GetUserCount() const { return (int)m_users.size(); }
	int AcceptAdmission(const unsigned long in_GID, const std::string in_mapName, const int in_x, const int in_y);
	bool NotifyAdmission(const std::string in_lobbyName, const std::string in_camp, const int in_x, const int in_y);
	int IsReady(const int in_count);
	bool MoveToRoom(const std::string in_mapName, const int in_x, const int in_y);
	void ReturnToPreSpace(const unsigned long in_GID);
	void Init();

private:
	ENTRY_QUEUE_USERS m_users;
};

class CEntryQueue
{
public:
	struct GROUP  // who applied together
	{
		// OFFSET: 0x00744832
		// FUNCTION: fn_21235
		GROUP(const unsigned long in_applyTime, const ENTRY_QUEUE_USERS& in_users, const bool in_isInLobby = false) : applyTime(in_applyTime), users(in_users), isInLobby(in_isInLobby) {}
		~GROUP() {}
		bool operator<(const GROUP& in_rhs) const { return applyTime < in_rhs.applyTime; }
		bool operator==(const GROUP& in_rhs) const;  // have a player in common
		unsigned long applyTime;
		ENTRY_QUEUE_USERS users;  // +0x4
		bool isInLobby;  // +0x10
	};
	typedef std::multiset<GROUP> GROUPS;  // the oldest first

public:
	// OFFSET: 0x007448D4
	// FUNCTION: fn_21237
	CEntryQueue(const int in_applyTypes, const int in_maxUser, const short in_minLevel, const short in_maxLevel)
		: m_applyTypes(in_applyTypes), m_maxUser(in_maxUser), m_minLevel(in_minLevel), m_maxLevel(in_maxLevel)
	{
	}
	// OFFSET: 0x00744BE9
	// FUNCTION: fn_21248
	~CEntryQueue() {}

	ENTRY_QUEUE_APPLY_RESULT Apply(const int in_applyType, const ENTRY_QUEUE_USERS& in_users);
	int Cancel(const unsigned long in_GID);
	int GetRanking(const unsigned long in_GID);
	int CheckUser(const int in_count);
	bool NotifyAdmission(const std::string in_queueName);
	int AcceptAdmission(const unsigned long in_GID, const std::string in_mapName, const int in_x, const int in_y);
	int IsReady();
	bool MoveToRoom(const std::string in_mapName, const int in_x, const int in_y);
	void ReturnToPreSpace(const unsigned long in_GID);
	int MoveToLobby(const std::string in_queueName, const std::string in_lobbyName, const int in_count);
	bool JobControl(int in_jobGroup);
	void LeaveLobby(const ENTRY_QUEUE_USERS& in_users);

private:
	// OFFSET: 0x00745751
	// FUNCTION: fn_21268
	bool IsInLevelRange(const short in_level) const { return in_level >= m_minLevel && in_level <= m_maxLevel; }  // 0x745751
	bool IsRestrictedJob(const int in_job);

private:
	int m_applyTypes;  // 1 alone, 2 party, 4 guild
	int m_maxUser;  // +0x4, of a group and of a lobby
	short m_minLevel;  // +0x8
	short m_maxLevel;  // +0xa
	std::set<int> m_jobGroups;  // +0xc, EQ_JobControl: the jobs the queue doesn't take
	GROUPS m_groups;  // +0x1c
};

class CEntryQueueMgr
{
public:
	static bool CreateInstance();
	static void DestroyInstance();
	static CEntryQueueMgr* GetObj() { return m_cpSelf; }
	~CEntryQueueMgr();
	bool IsOK() const { return m_isOK; }

public:
	bool Make(const std::string in_queueName, const int in_applyTypes, const int in_maxUser, const short in_minLevel, const short in_maxLevel);
	ENTRY_QUEUE_APPLY_RESULT Apply(const std::string in_queueName, const int in_applyType, const ENTRY_QUEUE_USERS& in_users);
	int Cancel(const std::string in_queueName, const unsigned long in_GID);
	int GetRanking(const std::string in_queueName, const unsigned long in_GID);
	int CheckUser(const std::string in_queueName, const int in_count);
	bool NotifyAdmission(const std::string in_queueName);
	int AcceptAdmission(const std::string in_queueName, const unsigned long in_GID, const std::string in_mapName, const int in_x, const int in_y);
	int RefuseAdmission(const std::string in_queueName, const unsigned long in_GID);
	int IsReady(const std::string in_queueName);
	bool MoveToRoom(const std::string in_queueName, const std::string in_mapName, const int in_x, const int in_y);
	void ReturnToPreSpace(const std::string in_queueName, const unsigned long in_GID);
	int MoveToLobby(const std::string in_queueName, const std::string in_lobbyName, const int in_count);
	bool JobControl(const std::string in_queueName, const unsigned int in_jobGroup);
	bool IsExist(const std::string in_queueName);
	void GetNames(std::list<std::string>& out_names);
	void LeaveLobby(const std::string in_queueName, const ENTRY_QUEUE_USERS& in_users);

private:
	CEntryQueueMgr();
	bool Init();

private:
	typedef stdext::hash_map<std::string, CEntryQueue> QUEUES;
	static CEntryQueueMgr* m_cpSelf;
	bool m_isOK;
	QUEUES m_queues;  // +0x4
};

class CEntryLobbyMgr
{
public:
	static bool CreateInstance();
	static void DestroyInstance();
	static CEntryLobbyMgr* GetObj() { return m_cpSelf; }
	~CEntryLobbyMgr();
	bool IsOK() const { return m_isOK; }

public:
	bool Make(const std::string in_lobbyName);
	bool AddUser(const std::string in_queueName, const std::string in_lobbyName, const unsigned long in_GID, const unsigned long in_AID,
		const std::string in_name, const short in_job, const short in_level);
	int Cancel(const std::string in_lobbyName, const unsigned long in_GID, const bool in_isQueueToo);
	int AcceptAdmission(const std::string in_lobbyName, const unsigned long in_GID, const std::string in_mapName, const int in_x, const int in_y);
	int RefuseAdmission(const std::string in_lobbyName, const unsigned long in_GID);
	int GetUserCount(const std::string in_lobbyName);
	bool NotifyAdmission(const std::string in_lobbyName, const std::string in_camp, const int in_x, const int in_y);
	int IsReady(const std::string in_lobbyName, const int in_count);
	bool MoveToRoom(const std::string in_lobbyName, const std::string in_mapName, const int in_x, const int in_y);
	void ReturnToPreSpace(const std::string in_lobbyName, const unsigned long in_GID);
	void Logout(const unsigned long in_GID);
	void Init(const std::string in_lobbyName);
	bool IsExist(const std::string in_lobbyName);
	void GetNames(std::list<std::string>& out_names);

private:
	CEntryLobbyMgr();
	bool Init();

private:
	typedef stdext::hash_map<std::string, CEntryLobby> LOBBIES;
	static CEntryLobbyMgr* m_cpSelf;
	bool m_isOK;
	LOBBIES m_lobbies;  // +0x4
};
