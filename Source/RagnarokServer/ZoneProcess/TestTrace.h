// The trace of the skills' random numbers (ASB7). The released program has an empty function here, but still makes the text's
// arguments and calls it (0x40fca3, folded with the other empty ones). The texts are Gravity's, the name is ours.
#pragma once

class CCharacter;

void TestTrace(CCharacter*, const char*, ...);  // MSGparAsb7.cpp: the callers don't see that it is empty
