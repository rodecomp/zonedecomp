// Not Gravity's: stands in for the base build's own/SvrIO.obj, CSvrIO (svrio.cpp), whose code the base build's linker
// dropped (/OPT:REF: nothing called it). What the base build keeps of the unit is the string literal "_beginthreadex()
// failed", which its code used and CNewLogRecoder uses too:
// the first object linked keeps a literal (/GF), and this unit came first. Gravity's code isn't recovered: the France
// 2013-03-25 build's PDB lists CSvrIO's functions (Init, ProcMsg, Connect...). The function below only uses the
// literal, so that this unit keeps it: nothing calls it, and the test image's linker drops it as Gravity's dropped
// theirs. The check compares the literal with the base build's.

#include <windows.h>

void AegisSvrIOLiterals()
{
	MessageBoxA(NULL, "_beginthreadex() failed", NULL, MB_OK);
}
