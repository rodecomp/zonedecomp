// The two item lists a player's mails need (RODEX, ASB7): the items of the mail that is being written, which stay in
// the inventory until the mail goes, and the items of a mail that is being taken. Members of CPCItemInventoryMgr; the
// class names are the target's (RTTI), the rest is ours. ASB7 only.
#pragma once
#include "../AegisBuilds.h"

#include "../PCItemInventory.h"
#include <map>
#include <vector>

class CPCItemInventoryMgr;
class IVItItem;

class CPCTemporaryWriteMail  // ASB7 0x14 bytes, at +0xa8 of the inventory
{
public:
	enum { MAX_WEIGHT = 20000 };
	enum enumADD { ADD_OK = 0, ADD_WEIGHT = 1, ADD_COUNT = -1 };

	// OFFSET: 0x00436EBA
	// FUNCTION: fn_01706
	CPCTemporaryWriteMail() { Init(); }  // 0x436eba
	// OFFSET: 0x00436EF0
	// FUNCTION: fn_01707
	virtual ~CPCTemporaryWriteMail() { Clear(); }  // 0x436ef0
	void Init();  // 0x43713f
	void SetOwner(CPCItemInventoryMgr* in_owner);  // 0x43720b

	int GetCount(const unsigned short in_index) const;  // 0x437110
	void Add(const unsigned short in_index, const unsigned short in_count);  // 0x436f6b
	bool Remove(const unsigned short in_index, const unsigned short in_count);  // 0x4371ae
	void AddWeight(const int in_weight);
	bool IsValid() const;  // 0x437154: the inventory still has all of it
	std::vector<CARItemPtr> Take();  // 0x436fb3: out of the inventory, with a log
	void Clear();  // 0x4371fa
	int GetSize() const;
	int GetWeight() const { return m_weight; }

private:
	int m_weight;  // +4
	CPCItemInventoryMgr* m_owner;  // +8
	std::map<unsigned short, unsigned short> m_items;  // +0xc: the item's index -> how many of it
};

class CPCTemporaryReadMail : public CPCItemInventory  // ASB7 0x1c bytes, at +0xbc of the inventory
{
public:
	enum enumCHECK { CHECK_OK = 0, CHECK_ARROW = 1, CHECK_FULL = 2 };

	// OFFSET: 0x00436768
	// FUNCTION: fn_01695
	CPCTemporaryReadMail() { Init(); }  // 0x436768
	virtual ~CPCTemporaryReadMail();

	// FOLDED: fn_01694
	virtual void Reset() { CPCItemInventory::Clear(); }  // 0x436763
	enumCHECK Check() const;  // 0x436931: whether the player can take all of it
	void MoveToBody(const __int64 in_mailID);  // 0x43680e: into the inventory, with a log

private:
	CPCTemporaryReadMail(const CPCTemporaryReadMail&);
	CPCTemporaryReadMail& operator=(const CPCTemporaryReadMail&);
};

