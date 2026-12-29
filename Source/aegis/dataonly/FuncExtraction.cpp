// Not Gravity's: stands in for the base build's own/FuncExtraction.obj, CFuncExtraction (funcextraction.cpp), whose
// code the base build's linker dropped (/OPT:REF: nothing called it). What the base build keeps of the unit is the
// string literals "(" and ")", which its code used and N2FTALexicalAnalyzer uses too: the first object linked keeps a
// literal (/GF), and this unit came first. Gravity's code isn't recovered: the France 2013-03-25 build's PDB lists
// CFuncExtraction's functions (GetFuncValue, SetData...). The function below only uses the literals, so that this unit
// keeps them: nothing calls it, and the test image's linker drops it as Gravity's dropped theirs. The check compares
// the literals with the base build's.

#include <string.h>

const char* AegisFuncExtractionLiterals(const char* text)
{
	const char* open = strstr(text, "(");
	return open != NULL ? strstr(open, ")") : NULL;
}
