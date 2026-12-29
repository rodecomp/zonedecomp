// CSPAmount (CSPAmount.cpp, base build PDB): a character's SP, which can't rise while recovery is prohibited.
// operator int is in no unit of the base build: inline here.
#pragma once

class CSPAmount
{
public:
	operator int() { return m_Amount; }
	CSPAmount& operator+=(const int in_Amount);
	CSPAmount& operator=(const int in_Amount);
	void Init();
	void RecoveryProhibitionSet();
	void RecoveryProhibitionReset();
	void SetForceAmout(const int in_Amount);

public:
	CSPAmount();
	virtual ~CSPAmount();

private:
	friend class CPC;  // ours
	int m_Amount;
	int m_RecoveryProhibitionRefCnt;
};
