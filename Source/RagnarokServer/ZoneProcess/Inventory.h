// CInventory (Inventory.cpp, base build PDB). Request comes from the PDB; its member functions are left out until
// a unit that has them is in source.
#pragma once
#include "AegisChanges.h"

struct Request
{
	void SetID(int id) { m_requestID = id; }
	int GetID() { return m_requestID; }

	int par1;
	int par2;
	int par3;

protected:
	int m_requestID;
};

class CInventory
{
public:
	CInventory();
	virtual ~CInventory();
	virtual void Delete(Request* request);
	virtual void Load(Request* request);
	virtual void Save(Request* request);
	virtual int OnRequest(Request* request);
};
