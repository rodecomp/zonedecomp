// DisappearAmount and DisappearAmountPrority (base build PDB): the HP and SP an item takes away over time, CPC's
// m_disappearHP_ItemList and m_disappearSP_ItemList, ordered by the time the next loss is due
// (base 0x48c96b compares +0x8, unsigned): CheckStateSpecialItem looks at the first one only.
#pragma once

struct DisappearAmount
{
	unsigned long ITEMID;
	int msTime;  // +0x4
	unsigned long stampTime;  // +0x8
	int Amount;  // +0xc
	DisappearAmount() {}
	// member by member, as the set's node is filled in the base (0x48cac6)
	DisappearAmount(const DisappearAmount& in_rhs)
		: ITEMID(in_rhs.ITEMID), msTime(in_rhs.msTime), stampTime(in_rhs.stampTime), Amount(in_rhs.Amount)
	{
	}
};

struct DisappearAmountPrority
{
	bool operator()(const DisappearAmount& in_lhs, const DisappearAmount& in_rhs) const
	{
		return in_lhs.stampTime < in_rhs.stampTime;
	}
};
