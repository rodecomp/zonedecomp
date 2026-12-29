// Not Gravity's: stands in for the base build's own/QuestArlimiTxt.obj, CQuestArlimiTxt (questarlimitxt.cpp), whose
// code the base build's linker dropped (/OPT:REF: nothing called it). What the base build keeps of the unit is the
// string literal "NOTIFYQUEST ERROR", which its code used and CQuestProviso2 (no source: a stand-in for it in
// Gravity's code isn't recovered: the France 2013-03-25 build's PDB lists CQuestArlimiTxt's functions (LoadTxt,
// GetNextFuncData...). The function below only uses the literal, so that this unit keeps it: nothing calls it, and the
// test image's linker drops it as Gravity's dropped theirs. The check compares the literal with the base build's.

#include <windows.h>

void AegisQuestArlimiTxtLiterals(const char* text)
{
	MessageBoxA(NULL, text, "NOTIFYQUEST ERROR", MB_OK);
}
