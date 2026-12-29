// CMEventDB: the mobile event's rewards (zeny, items, coupons) in the database, through stored procedures (CODBCV2).
// Types and names from the base build's PDB.
#pragma once
#include "ODBCV2.h"
#include <vector>

struct _MEventItemInfo
{
	int MNum;
	int AID;
	int money;
	int ItemID;
	short ItemCount;
	int couponNum;
	int remark;
	SYSTEMTIME expireTime;
	int hireTime;
};

class CMEventDB  // no connection of its own (pooled sessions)
{
private:
	static CMEventDB* m_cpSelf;  // ASB6 0x8607f0
	bool m_bOK;  // +0x4

public:
	static bool CreateInstance();  // ASB6 0x41237e
	static void DestroyInstance();  // ASB6 0x412366
	static CMEventDB* GetObj() { return m_cpSelf; }

public:
	bool LoadV2(int in_aid, std::vector<_MEventItemInfo>& io_zenyList, std::vector<_MEventItemInfo>& io_itemList,
		std::vector<_MEventItemInfo>& io_couponList);
	bool LoadV2_Type3(int in_aid, int in_gid, int in_mapID, const char* in_mapName,
		std::vector<_MEventItemInfo>& io_zenyList, std::vector<_MEventItemInfo>& io_itemList,
		std::vector<_MEventItemInfo>& io_couponList);
	bool LoadV2_Type4(int in_aid, int in_gid, int in_mapID, const char* in_mapName,
		std::vector<_MEventItemInfo>& io_zenyList, std::vector<_MEventItemInfo>& io_itemList);
	bool LoadV2_Type5(int in_aid, int in_gid, int in_mapID, const char* in_mapName,
		std::vector<_MEventItemInfo>& io_zenyList, std::vector<_MEventItemInfo>& io_itemList, int);
	bool DeleteV2(int in_MNum, int in_GID, int in_mapID, const char* in_mapName, int);

	CMEventDB();
	virtual ~CMEventDB();
};

inline CMEventDB* InstanceCMEventDB() { return CMEventDB::GetObj(); }
