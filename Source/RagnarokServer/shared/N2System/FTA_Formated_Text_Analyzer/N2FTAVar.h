
#pragma once
#include <string>
using namespace std;


class N2FTAVar  
{
	private:
		enum enumType{
			TYPE_INT,
			TYPE_FLOAT,
			TYPE_STRING,
		};
		enum{
			NUMBER_CONVERT_BUFFER_MAXBYTES=30,
		};
		enum enumType	m_Type;
		string			m_strData;
		__int64         m_intData;
		double			m_floatData;
	

	public:
			   operator int();
			   operator float();
			   operator string();

		void   operator=(const int in_intData);
		void   operator=(const float in_floatData);
		void   operator=(const string in_strData);

		bool   operator==(const N2FTAVar& in_rhs);
		bool   operator!=(const N2FTAVar& in_rhs);

		N2FTAVar operator+(N2FTAVar& in_Var) const;
		N2FTAVar operator-(N2FTAVar& in_Var) const;
		N2FTAVar operator*(N2FTAVar& in_Var) const;
		N2FTAVar operator/(N2FTAVar& in_Var) const;
		N2FTAVar operator%(N2FTAVar& in_Var) const;
		

	public:
		N2FTAVar(void);
		N2FTAVar(const int in_intData);
		N2FTAVar(const float in_floatData);
		N2FTAVar(const string in_strData);
		virtual ~N2FTAVar(void);
};


