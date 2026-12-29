// CExpVar, CJobExpVar (ASB6, names from its RTTI): the experience members of CharacterInfo. In ASB6 they hold their value
// between 0 and INT_MAX whatever is added to them; in the base build they are plain ints. Two classes of the same code
// (ASB6 0x40f2d3, 0x411f73; += 0x40f304, = 0x411fa4).
#pragma once
#include <limits.h>
#include "AegisBuilds.h"

const PARAMVALUE MAX_EXPVAR = 0x7fffffffffffffff;

class CExpVar
{
	PARAMVALUE m_value;

public:
	CExpVar() : m_value(0) {}
	void Init();  // 0x42dc64
	virtual ~CExpVar();
	operator PARAMVALUE() const { return m_value; }
	CExpVar& operator=(const PARAMVALUE in_Value);
	CExpVar& operator+=(const PARAMVALUE in_Amount);
};

class CJobExpVar
{
	PARAMVALUE m_value;

public:
	CJobExpVar() : m_value(0) {}
	void Init();  // 0x42dc64
	virtual ~CJobExpVar();
	operator PARAMVALUE() const { return m_value; }
	CJobExpVar& operator=(const PARAMVALUE in_Value);
	CJobExpVar& operator+=(const PARAMVALUE in_Amount);
};
