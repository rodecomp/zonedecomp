// CFixedSKcastingTMvar (base build: FixedSKcastingTMvar.obj).
#include "FixedSKcastingTMvar.h"
#include "SkillID.h"

CFixedSKcastingTMvar::CFixedSKcastingTMvar()
{
}

CFixedSKcastingTMvar::~CFixedSKcastingTMvar()
{
}

int CFixedSKcastingTMvar::Get(const int in_castingTM, const int in_SKID)
{
	if (in_SKID == SKID_SA_CASTCANCEL)  // SKID_SA_CASTCANCEL: no modifier
		return in_castingTM;
	return CSKcastingTMvar::Get(in_castingTM, in_SKID);
}
