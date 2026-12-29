// CUIDGenerator (UIDGeneratorV4.cpp, base build PDB): the items' unique identity numbers, the server's boot
// sequence number from the character database in the high half and a running number in the low one.
#pragma once

class CUIDGenerator
{
public:
	__int64 Get();
	bool isOK() const;
	bool Init();
	static bool CreateInstance();
	static void DestroyInstance();
	static CUIDGenerator* GetObj() { return m_cpSelf; }  // inline: the PDB has no function for it
private:
	bool LoadBootingSequenceNum();
	CUIDGenerator();
	virtual ~CUIDGenerator();

	static CUIDGenerator* m_cpSelf;
	unsigned long m_ServerBootSequeceNum;  // +0x4
	unsigned long m_SequenceNum;  // +0x8
	bool m_bOK;  // +0xc
};
