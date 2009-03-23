#include "TRemiAnlParameter.h"

#include "Riostream.h"

/**
 * \brief Default constructor
 */
TRemiAnlParameter::TRemiAnlParameter() 
	: TGo4Parameter("AnlParameter")
{
	Init ();
}

/**
 * \brief Constructor with name
 */
TRemiAnlParameter::TRemiAnlParameter(const char* name)
	: TGo4Parameter (name)
{
	Init();
}

/**
 * \brief Destructor
 */
TRemiAnlParameter::~TRemiAnlParameter()
{
}

/**
 * \brief Set initial values to parameters
 */
void TRemiAnlParameter::Init()
{
}

/**
 * \brief Print parameter values
 */
Int_t TRemiAnlParameter::PrintParameter(Text_t * n, Int_t) const
{
	cout << "Parameter " << GetName()<<":" <<endl; 
	return 0;
}

/**
 * \brief Update parameter object from user interface
 */
Bool_t TRemiAnlParameter::UpdateFrom(TGo4Parameter *pp)
{
	if(pp->InheritsFrom("TRemiAnlParameter"))
	{
		TRemiAnlParameter * from;
		from = (TRemiAnlParameter *) pp;
		cout << "**** TRemiAnlParameter " << GetName() << " updated from auto save file" << endl;
	}
	else
		cout << "Wrong parameter object: " << pp->ClassName() << endl;
	return kTRUE;
}


ClassImp(TRemiAnlParameter);
