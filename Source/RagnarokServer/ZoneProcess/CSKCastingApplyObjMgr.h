// CSKCastingApplyObjMgr (SKCastingApplyObjMgr.cpp, base build PDB): the appliers (which skills a casting time item
// applies to), loaded from SKCastingApplyObj.lua's ApplyObjTbl: entry N (1000 and up) is a list of skill names; the
// reserved numbers 0 to 2 are made in code. A singleton made by the zone's startup.
#pragma once

#include <map>
#include <string>
#include <tuple>
#include <utility>
#include "SKcastingTMvar.h"
#include "AegisBuilds.h"

class SK_WL_RADIUS;

class CSKCastingApplyObjMgr
{
	friend class SK_WL_RADIUS;
	friend class ESTATE_FROSTMISTY;
	friend class ESTATE_MANDRAGORA;
	friend class ESTATE_FIXEDCASTINGTM_REDUCE;
	friend class ESTATE_AB_SECRAMENT;
	friend class ESTATE_DANCE_WITH_WUG;
	friend class ESTATE_IZAYOI;
	friend class ESTATE_GUST_OPTION;
	friend class ESTATE_BLAST_OPTION;
	friend class ESTATE_WILD_STORM_OPTION;
	friend class ESTATE_HEAT_BARREL;
	friend class AegisPcmsgApplyer;
	static CSKCastingApplyObjMgr* m_cpSelf;

	enum
	{
		APPLYER_ANYTING = 0,
		APPLYER_WL_RADIUS = 1,
		APPLYER_RK_DEATHBOUND = 2,
	};

	std::map<unsigned int, SKcastingTMvarStuff::CApply*> m_mapApplyer;
	SKcastingTMvarStuff::CApply* m_cpAnytingApply;
	bool m_bOK;
public:
	const SKcastingTMvarStuff::CApply* GetApplyer(unsigned int in_Type) const;
	static bool CreateInstance();
	static void DestroyInstance();
	static CSKCastingApplyObjMgr* GetObj() { return m_cpSelf; }
private:
	std::tr1::tuple<bool, std::string> LoadFile(std::string in_FileName);
	std::pair<bool, std::string> InsertReservedApplyer();
	bool Create();
	CSKCastingApplyObjMgr();
	virtual ~CSKCastingApplyObjMgr();
};
