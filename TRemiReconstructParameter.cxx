//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		Parameter class for position reconstruction
//----------------------------------------------------------------

#include "TRemiReconstructParameter.h"

#include "Riostream.h"

/**
 * \brief Default constructor
 */
//***********************************************************
TRemiReconstructParameter::TRemiReconstructParameter() 
: TGo4Parameter("RemiReconstructParameter")
{ 
	Init();
}
//***********************************************************

/**
 * \brief Constructor with name
 */
TRemiReconstructParameter::TRemiReconstructParameter(const char* name) 
: TGo4Parameter(name)
{ 
	Init ();
}

/**
 * \brief Initialise parameter values
 */
void TRemiReconstructParameter::Init()
{
	useTsumCheckHits = kFALSE;
	TsumCheckLastHit = 1;
	useRecoDelayline = kFALSE;
	useRecoMCP = kFALSE;
	TsumCenter1 = 0;
	TsumCenter2 = 0;
	TsumCenter3 = 0;
}

//***********************************************************
TRemiReconstructParameter::~TRemiReconstructParameter() 
{ 
}
//***********************************************************

//-----------------------------------------------------------
Int_t TRemiReconstructParameter::PrintParameter(Text_t * n, Int_t)
{
	cout << "Parameter " << GetName()<<":" <<endl; 
	cout << " useTsumCheckHits=" << useTsumCheckHits << endl;
	cout << " TsumCheckLastHit=" << TsumCheckLastHit << endl;
	cout << " useRecoDelayline=" << useRecoDelayline << endl;
	cout << " useRecoMCP=" << useRecoMCP << endl;
	cout << " TsumCenter1=" << TsumCenter1 << endl;
	cout << " TsumCenter2=" << TsumCenter2 << endl;
	cout << " TsumCenter3=" << TsumCenter3 << endl;
	return 0;
}
//-----------------------------------------------------------
Bool_t TRemiReconstructParameter::UpdateFrom(TGo4Parameter *pp)
{
	if(pp->InheritsFrom("TRemiReconstructParameter"))
	{
		TRemiReconstructParameter * from;
		from = (TRemiReconstructParameter *) pp;
		cout << "**** TRemiReconstructParameter " << GetName() << " updated from auto save file" << endl;
		useTsumCheckHits = from->useTsumCheckHits;
		TsumCheckLastHit = from->TsumCheckLastHit;
		useRecoDelayline = from->useRecoDelayline;
		useRecoMCP = from->useRecoMCP;
		TsumCenter1 = from->TsumCenter1;
		TsumCenter2 = from->TsumCenter2;
		TsumCenter3 = from->TsumCenter3;
	}
	else
		cout << "Wrong parameter object: " << pp->ClassName() << endl;
	return kTRUE;
}

ClassImp(TRemiReconstructParameter);



//----------------------------END OF GO4 SOURCE FILE ---------------------


