// The zone's N3Object, after the lobby server's N2Object (shared/N2System/N2Object.h): the N3 system numbers its
// objects with a counter of its own (N3Object.cpp) instead of N2IDAllocator's groups.
#ifndef _N3_OBJECT_H
#define _N3_OBJECT_H

class N3Object
{
	public:
		// the N3 objects' kinds (base build PDB): the high word of their messages' IDs (N3MSGID)
		enum
		{
			NetworkWorkThread = 0,
			ProcessMgr = 1,
			ClientMgr = 2,
			ClientWorkThread = 3,
			SteamObject = 4,
			InterServerClient = 5,
			GlobalDBMgr = 6,
			GlobalWorkThread = 7,
			CInstantMapMgr = 8,
			CInstantMap = 9,
			CMemorialDungeonMgr = 10,
			CMemorialDungeon = 11,
			PrivateDungeon = 12,
			PrivateDungeonWorkerThread = 13,
			CLogDBManager = 14,
			LogDBThread = 15,
			CInstantMapWorkerThread = 100,
			CInstantMapCtrl = 101,
			CZsvrMgr = 102,
			CZsvrAcceptThread = 103,
			CMsvrMgr = 104,
			CMsvrAcceptThread = 105,
			CNpcProvideExpInfoMgr = 106,
			CharacterWorkThread = 107,
			CharacterDBMgr = 108,
			ItemTradeLogMgr = 109,
			ItemTradeLogThread = 110,
			CASyncDBLogMgr = 111,
		};

	private:
		const unsigned int  m_MyID;
	public:
		const unsigned int GetMyID(void) const{ return m_MyID; };

	public:
		N3Object(void);
		virtual ~N3Object(void);
};


// an N3 message's ID: the receiving object's kind and the message (the base build's code has the products, a literal
// has "N3MSGID( N3Object::SteamObject, MSG_DISCONNECT )")
#define N3MSGID(in_Object, in_Msg) (((in_Object) << 16) | (in_Msg))

#endif
