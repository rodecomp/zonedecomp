// PC3rd2_WandererMinstrel.obj (base build PDB): packs and splits an effect state value (two shorts in one int).
#pragma once

int PAR_COMBINE_INT(short in_High, short in_Low);
int PAR_SEGREATE_INT_HIGH(int in_Value);
int PAR_SEGREATE_INT_LOW(int in_Value);
