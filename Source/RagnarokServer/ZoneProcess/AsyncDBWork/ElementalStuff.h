// ElementalStuff: the elemental code's kinds, scales and summary (header not identified: what the DB works need of it).
#pragma once

namespace ElementalStuff
{
	enum enumKind
	{
		KIND_AGNI = 1,
		KIND_AQUA = 2,
		KIND_VENTUS = 3,
		KIND_TERA = 4,
	};

	enum enumScale
	{
		SCALE_SMALL = 1,
		SCALE_MEDIUM = 2,
		SCALE_BIG = 3,
	};

	enum enumMODE
	{
		MODE_PASSIVE = 1,
		MODE_DEFENSIVE = 2,
	};

	class ESummaryData
	{
	public:
		int m_hp;
		int m_maxhp;
		int m_sp;
		int m_maxsp;
		int m_atk;
		int m_attackMT;
		int m_def;
		int m_mdef;
		int m_flee;
		int m_hit;
		int m_matk;
	};
}
