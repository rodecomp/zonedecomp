#include "stdafx.h"

#include "N3Object.h"

namespace
{
	class N3ObjectIDGenerator
	{
		private:
			unsigned int m_ID;
		public:
			unsigned int Alloc(void){ return ++m_ID; };

		public:
			N3ObjectIDGenerator(void) : m_ID(0){};
			virtual ~N3ObjectIDGenerator(void){};
	};

	N3ObjectIDGenerator InstanceN3ObjectIDGenerator;
};

N3Object::N3Object(void) :
// OFFSET: 0x007550AC
// FUNCTION: fn_21836
m_MyID(InstanceN3ObjectIDGenerator.Alloc())
{

}

// OFFSET: 0x007550C3
// FUNCTION: fn_21837
N3Object::~N3Object(void)
{
}
