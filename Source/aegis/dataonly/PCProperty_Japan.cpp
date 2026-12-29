// Not Gravity's: stands in for the base build's own/PCProperty_Japan.obj (PCProperty_Japan.cpp), whose own code the
// base build's linker dropped (/OPT:REF: nothing called it; the PDB lists none of its functions). What the base build
// keeps of the unit is math.h's inline pow(double, int), which Actor's GetHandicapStateToleranceFactor calls with the
// exponent 2 (LTCG built it for that constant), and the double 1.0: the first object linked keeps an inline function
// and a literal, and this unit came first. The function below only uses both, so that this unit keeps them: nothing
// calls it, and the test image's linker drops it as Gravity's dropped theirs. The check compares pow and 1.0 with
// the base build's.

#include <math.h>

double AegisPCPropertyJapanCode(double value)
{
	return 1.0 + pow(value, 2);
}
