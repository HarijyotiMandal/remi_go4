//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.3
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

ClassImp(TRemiReconstructParameter);



//----------------------------END OF GO4 SOURCE FILE ---------------------


