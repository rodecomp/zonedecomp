// Not Gravity's: stands in for the base build's own/NODBCHandlerEx.obj, NODBCHandlerEx (log/nodbchandlerex.cpp), whose
// code the base build's linker dropped (/OPT:REF: nothing called it). What the base build keeps of the unit is the
// string literal "%s, %d, %s, %d", which its code used and NODBCCtrl and N3ODBCCtrl use too: the first object linked
// keeps a literal (/GF), and this unit came first. Gravity's code isn't recovered: no build's PDB has its code. The
// function below only uses the literal, so that this unit keeps it: nothing calls it, and the test image's linker drops
// it as Gravity's dropped theirs. The check compares the literal with the base build's.

#include <stdio.h>

void AegisNODBCHandlerExLiterals(char* buffer, int size, const char* file, int line)
{
	_snprintf_s(buffer, size, _TRUNCATE, "%s, %d, %s, %d", file, line, file, line);
}
