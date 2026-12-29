// CHPAmount (CHPAmount.cpp, base build PDB): a character's HP, which can't rise while recovery is prohibited.
// operator int is in no unit of the base build: inline here.
#pragma once

class CHPAmount
{
public:
	operator int() { return m_Amount; }
	CHPAmount& operator+=(const int in_Amount);
	CHPAmount& operator=(const int in_Amount);
	void Init();
	void RecoveryProhibitionSet();
	void RecoveryProhibitionReset();
	void SetForceAmout(const int in_Amount);

public:
	CHPAmount();
	virtual ~CHPAmount();

private:
	friend class CPC;  // ours
	int m_Amount;
	int m_RecoveryProhibitionRefCnt;
};
