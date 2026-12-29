
#include "../../stdafx.h"
#include "N2FTAVar.h"

#include <stdlib.h>
#include <assert.h>


N2FTAVar::N2FTAVar(void) :
// OFFSET: 0x0076C5BA
// FUNCTION: fn_22435
m_Type(TYPE_INT),
m_intData(0),
m_floatData(0.0f),
m_strData("")
{

}

N2FTAVar::N2FTAVar(const int in_intData) :
m_Type(TYPE_INT),
m_intData(in_intData),
m_floatData(0.0f),
m_strData("")
{

}

N2FTAVar::N2FTAVar(const float in_floatData) :
m_Type(TYPE_FLOAT),
m_intData(0),
m_floatData(in_floatData),
m_strData("")
{

}


N2FTAVar::N2FTAVar(const string in_strData) :
// OFFSET: 0x0076C55A
// FUNCTION: fn_22434
m_Type(TYPE_STRING),
m_intData(0),
m_floatData(0.0f),
m_strData(in_strData)
{

}


// OFFSET: 0x0076C600
// FUNCTION: fn_22436
N2FTAVar::~N2FTAVar(void)
{

}


// OFFSET: 0x0076C7BB
// FUNCTION: fn_22440
N2FTAVar::operator int()
{
	switch(m_Type){
		case TYPE_INT: return (int)m_intData;
		case TYPE_FLOAT: return (int)m_floatData;
		case TYPE_STRING: return (int)atof(m_strData.c_str());
	}
	assert(false);
	return 0;
}

N2FTAVar::operator float()
{
	switch(m_Type){
		case TYPE_INT: return (float)m_intData;
		case TYPE_FLOAT: return (float)m_floatData;
		case TYPE_STRING: return (float)atof(m_strData.c_str());
	}
	assert(false);
	return 0.0f;
}

// OFFSET: 0x0076C707
// FUNCTION: fn_22439
N2FTAVar::operator string()
{
	char buffer[NUMBER_CONVERT_BUFFER_MAXBYTES]={0};

	switch(m_Type){
		case TYPE_INT:    
			_snprintf(buffer,NUMBER_CONVERT_BUFFER_MAXBYTES,"%I64d",m_intData); 
			return buffer;
		case TYPE_FLOAT:  
			_snprintf(buffer,NUMBER_CONVERT_BUFFER_MAXBYTES,"%lf",m_floatData); 
			return buffer;
		case TYPE_STRING: 
			return m_strData;
	}			
	assert(false);
	return "";
}


void N2FTAVar::operator=(const int in_intData)
{
	m_Type = TYPE_INT;
	m_intData = in_intData;
}

void N2FTAVar::operator=(const float in_floatData)
{
	m_Type = TYPE_FLOAT;
	m_floatData = in_floatData;
}

void N2FTAVar::operator=(const string in_strData)
{
	m_Type = TYPE_STRING;
	m_strData = in_strData;
}


N2FTAVar N2FTAVar::operator+(N2FTAVar& in_Var) const
{
	N2FTAVar temp = *this;
	switch(temp.m_Type){
		case TYPE_INT:
			temp.m_intData += (int)in_Var;
			break;
		case TYPE_FLOAT:
			temp.m_floatData += (float)in_Var;
			break;
		case TYPE_STRING:
			temp.m_strData += (string)in_Var;
			break;
		default:
			assert(false);
			break;
	}
	return temp;
}



N2FTAVar N2FTAVar::operator-(N2FTAVar& in_Var) const
{
	N2FTAVar temp = *this;
	switch(temp.m_Type){
		case TYPE_INT:
			temp.m_intData -= (int)in_Var;
			break;
		case TYPE_FLOAT:
			temp.m_floatData -= (float)in_Var;
			break;

		case TYPE_STRING:
		default:
			assert(false);
			break;
		
	}
	return temp;
}

N2FTAVar N2FTAVar::operator*(N2FTAVar& in_Var) const
{
	N2FTAVar temp = *this;
	switch(temp.m_Type){
		case TYPE_INT:
			temp.m_intData *= (int)in_Var;
			break;
		case TYPE_FLOAT:
			temp.m_floatData *= (float)in_Var;
			break;

		case TYPE_STRING:
		default:
			assert(false);
			break;
		
	}
	return temp;
}

N2FTAVar N2FTAVar::operator/(N2FTAVar& in_Var) const
{
	N2FTAVar temp = *this;
	switch(temp.m_Type){
		case TYPE_INT:
			temp.m_intData /= (int)in_Var;
			break;
		case TYPE_FLOAT:
			temp.m_floatData /= (float)in_Var;
			break;

		case TYPE_STRING:
		default:
			assert(false);
			break;
		
	}
	return temp;
}

N2FTAVar N2FTAVar::operator%(N2FTAVar& in_Var) const
{
	N2FTAVar temp = *this;
	switch(temp.m_Type){
		case TYPE_INT:
			temp.m_intData %= (int)in_Var;
			break;

		case TYPE_FLOAT:
		case TYPE_STRING:
		default:
			assert(false);
			break;
		
	}
	return temp;
}


// OFFSET: 0x0076C645
// FUNCTION: fn_22437
bool N2FTAVar::operator==(const N2FTAVar& in_rhs)
{
	if(m_Type != in_rhs.m_Type) return false;
	switch(m_Type){
		case TYPE_INT:
			return (m_intData == in_rhs.m_intData);
		case TYPE_FLOAT:
			return (m_floatData == in_rhs.m_floatData);
		case TYPE_STRING:
			return (m_strData == in_rhs.m_strData);
	}
	return false;
}

// OFFSET: 0x0076C6A3
// FUNCTION: fn_22438
bool N2FTAVar::operator!=(const N2FTAVar& in_rhs)
{
	if(m_Type != in_rhs.m_Type) return true;
	switch(m_Type){
		case TYPE_INT:
			return (m_intData != in_rhs.m_intData);
		case TYPE_FLOAT:
			return (m_floatData != in_rhs.m_floatData);
		case TYPE_STRING:
			return (m_strData != in_rhs.m_strData);
	}
	return true;
}



