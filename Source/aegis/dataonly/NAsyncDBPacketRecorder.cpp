// Not Gravity's: stands in for the base build's own/NAsyncDBPacketRecorder.obj, NAsyncDBPacketRecorder
// (asyncdbwork/nasyncdbpacketrecorder.cpp), whose code the base build's linker dropped (/OPT:REF: nothing called it).
// What the base build keeps of the unit is the string literal "%02X ", which its code used and
// MyMiniDumpUnhandledExceptionHandler uses too: the first
// object linked keeps a literal (/GF), and this unit came first. Gravity's code isn't recovered: no build's PDB has its
// code. The function below only uses the literal, so that this unit keeps it: nothing calls it, and the test image's
// linker drops it as Gravity's dropped theirs. The check compares the literal with the base build's.

#include <stdio.h>

void AegisNAsyncDBPacketRecorderLiterals(char* buffer, int size, unsigned char byte)
{
	_snprintf_s(buffer, size, _TRUNCATE, "%02X ", byte);
}
