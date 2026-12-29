// CPCStore (ASB6, name from its RTTI; vftable 0x7862c0, constructor 0x652889, Init 0x6528ba): how the player's storage was
// opened. The members' names are ours.
#pragma once

class CPCStore
{
	bool m_isTakeOnly;  // +0x4: opened by the script's numbered storage command with this set (0x633324): items can be taken out only

public:
	CPCStore();
	virtual ~CPCStore();
	void Init();
	bool IsTakeOnly() const { return m_isTakeOnly; }
	void SetTakeOnly(const bool in_isTakeOnly) { m_isTakeOnly = in_isTakeOnly; }
};
