#ifndef __CODE_ENUM__
#define __CODE_ENUM__

//	codeenum
//	========

//

//	Revision History
//	2002.07.04	unwook		source coding style changes

enum {
	CODE_END,		// end		

	CODE_MOV,		// mov var var/data
	CODE_ADD,		// add var var/data
	CODE_SUB,		// sub var var/data
	CODE_MUL,		// mul var var/data
	CODE_DIV,		// div var var/data

	CODE_MOD,		// mod var var/data
	CODE_INC,		// inc var 
	CODE_DEC,		// dec var 
	CODE_CMP,		// cmp var notgotoblock
	CODE_GOTO,		// goto block

	CODE_FUNC,
	CODE_CASE,
	CODE_PUSH,
	CODE_POP,
};

#endif
