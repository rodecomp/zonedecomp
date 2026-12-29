// CInstantMapMgr (Instant Map\InstantMapMgr.cpp, base build PDB): the instant maps' controls by ID, a singleton. Made
// with the configuration and the worker thread; the inter server's notices (Add, Remove, SetPlayerEnter) update the
// map table and the characters' manager; each control is processed from the main loop until it reaches step 3.
#pragma once
#include <map>
#include <string>

class CInstantMapCtrl;

class CInstantMapMgr
{
public:
	enum
	{
		MSG_REQ_DESTROY = 2,
	};
private:
	static CInstantMapMgr* m_cpSelf;
	std::map<unsigned int, CInstantMapCtrl*> m_Ctrls;  // +0x4
	bool m_bOK;  // +0x14
	bool Create();
	void Destory();
public:
	void Process();
	bool Start();
	void Stop();
	bool RequestCreate(const unsigned int in_hRequester, const int in_mapID, const std::string in_mapName,
		const int in_mapType, const int in_PartyID);
	bool IsPartyMap(const int in_PartyID, const char* in_mapName) const;  // 0x73a880, name ours: one of the party's maps here
	void RequestDestory(const int in_mapID, const std::string in_mapName);
	void Add(const int in_ZSID, const std::string in_mapName, const int in_mapID, const int in_mapType,
		const bool in_bPlayerEnter);
	void Remove(const int in_ZSID, const std::string in_mapName, const int in_mapID);
	void SetPlayerEnter(const int in_mapID, const bool in_bPlayerEnter);
	void DisconnectISVR();
	static bool CreateInstance();
	static void DestoryInstance();
	static CInstantMapMgr* GetObj() { return m_cpSelf; }
private:
	CInstantMapMgr();
	virtual ~CInstantMapMgr();
};

namespace InstantMap
{
	void SendPacket_ZI_INSTANTMAP_CREATE_RES(const unsigned int in_hRequester, const std::string in_mapName,
		const int in_result, const bool in_bSuccess);
}
