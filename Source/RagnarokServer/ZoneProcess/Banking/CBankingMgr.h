// CBankingMgr (ASB7, name from its RTTI): the bank, an account's zeny that all of its characters reach (packets 0x9a6 to
// 0x9ab, 0x9b6 to 0x9b9). The packets post it a message, which it takes at the end of the main loop's turn. ASB7 only.
#pragma once
#include "../AegisBuilds.h"

#include "../AmpLogonPermit.h"  // CAsyncMonopolyProcess
#include "../CRemainderProcess.h"
#include "../../shared/N3Inter.h"
#include "../../shared/N3MessageQueue.h"
#include "../../shared/N3Object.h"

class CPC;

// runs while the player waits for the database's answer (0x4104d2): one bank work at a time
class CAmpBankingPermit : public CAsyncMonopolyProcess
{
public:
	enum { TYPE = 3 };

	// OFFSET: 0x004104D2
	// FUNCTION: fn_00604
	CAmpBankingPermit(CPC* const in_cpPC) : CAsyncMonopolyProcess(TYPE), m_cpPC(in_cpPC) {}
	virtual ~CAmpBankingPermit();
	virtual bool operator()();  // 0x410556: until the player saves and leaves

private:
	CPC* m_cpPC;  // +0x8
};

// packet headers' names ours
enum
{
	HEADER_ZC_BANKING_CHECK = 0x9a6,
	HEADER_CZ_REQ_BANKING_DEPOSIT = 0x9a7,
	HEADER_ZC_ACK_BANKING_DEPOSIT = 0x9a8,
	HEADER_CZ_REQ_BANKING_WITHDRAW = 0x9a9,
	HEADER_ZC_ACK_BANKING_WITHDRAW = 0x9aa,
	HEADER_CZ_REQ_BANKING_CHECK = 0x9ab,
	HEADER_CZ_REQ_OPEN_BANKING = 0x9b6,
	HEADER_ZC_ACK_OPEN_BANKING = 0x9b7,
	HEADER_CZ_REQ_CLOSE_BANKING = 0x9b8,
	HEADER_ZC_ACK_CLOSE_BANKING = 0x9b9,
};

#pragma pack(push, 1)
struct PACKET_ZC_BANKING_CHECK  // 0x9a6, 12 bytes
{
	short PacketType;
	__int64 balance;
	short result;  // 0 done, 1 the database failed or another work runs, 2 a script runs
};
struct PACKET_ZC_ACK_BANKING  // 0x9a8 and 0x9aa, 16 bytes
{
	short PacketType;
	short result;  // 0 done; deposit: 1 failed, 2 not enough zeny, 3 the bank is full, 4 not now; withdraw: 1 not that
		// much there, 2 failed, 3 not now
	__int64 balance;
	int money;  // the character's
};
struct PACKET_CZ_REQ_BANKING  // 0x9a7 and 0x9a9, 10 bytes; 0x9b6 and 0x9b8 end after AID
{
	short PacketType;
	unsigned long AID;
	int amount;
};
struct PACKET_CZ_REQ_BANKING_AID  // 0x9ab, 6 bytes
{
	short PacketType;
	unsigned long AID;
};
#pragma pack(pop)

class CBankingMgr : public N3Object, public N3Inter, public CRemainderProcess  // 0x4c bytes
{
public:
	enum { OBJECT_KIND = 112 };  // of N3MSGID; name ours
	enum { MSG_DEPOSIT = 0, MSG_WITHDRAW = 1, MSG_CHECK = 2 };  // wParam: the account, lParam: the amount; names ours

	static bool CreateInstance();  // 0x41dabd
	static void DestroyInstance();  // 0x41db27
	static CBankingMgr* GetObj() { return m_cpSelf; }

	virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);  // 0x41e02c
	virtual void Process();  // 0x41e038
	virtual std::string GetName() const;  // 0x41dc4a

private:
	CBankingMgr();  // 0x41d986
	virtual ~CBankingMgr();  // 0x41d9fa
	void Check(const unsigned long in_AID);  // 0x41dc7d
	void Deposit(const unsigned long in_AID, const int in_Amount);  // 0x41dcde
	void Withdraw(const unsigned long in_AID, const int in_Amount);  // 0x41de70

private:
	static CBankingMgr* m_cpSelf;  // 0x976780

	bool m_bOK;  // +0x10
	N3MessageQueue m_MessageQueue;  // +0x14
};
