
#include "TRemiBasicParameter.h"

#include "Riostream.h"


/**
 * \brief Default constructor. Not advisable to be used
 */
TRemiBasicParameter::TRemiBasicParameter() 
: TGo4Parameter("TRemiBasicParameter")
{ 
	Init();
}

/**
 * \brief Principal constructor creating parameter object with name and title
 */
TRemiBasicParameter::TRemiBasicParameter(const char* name, const char* title) 
: TGo4Parameter(name, title)
{ 
	Init();
}

TRemiBasicParameter::~TRemiBasicParameter() 
{ 
}

/**
 * \brief Initialise values
 */
void TRemiBasicParameter::Init()
{
	Value = 0;
}

/**
 * \brief Necessary function to give out parameter values
 */
Int_t TRemiBasicParameter::PrintParameter(Text_t * n, Int_t)
{
	cout << "Parameter " << GetName()<<":" <<endl; 
	cout << " Value=" << Value <<endl;
	return 0;
}

/**
* \brief Necessary function to update parameter from analysis
*/
Bool_t TRemiBasicParameter::UpdateFrom(TGo4Parameter *pp)
{
	if(pp->InheritsFrom("TRemiBasicParameter"))
	{
		TRemiBasicParameter * from;
		from = (TRemiBasicParameter *) pp;
		cout << "**** TRemiBasicParameter " << GetName() << " updated from auto save file" << endl;
		Value = from->Value;
	}
	else
		cout << "Wrong parameter object: " << pp->ClassName() << endl;
	return kTRUE;
}
ClassImp(TRemiBasicParameter);




//----------------------------END OF GO4 SOURCE FILE ---------------------


