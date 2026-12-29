// CFixedSKcastingTMvar: the fixed part of a player's casting time (FixedSKcastingTMvar.cpp, base build PDB).
#pragma once
#include "SKcastingTMvar.h"

class CFixedSKcastingTMvar : public CSKcastingTMvar
{
public:
	virtual int Get(const int in_castingTM, const int in_SKID);
	CFixedSKcastingTMvar();
	virtual ~CFixedSKcastingTMvar();
};
