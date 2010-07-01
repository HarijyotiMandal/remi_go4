//---------------------------------------------------------------
//        Go4 Release Package v2.8-0 (build 20800) 
//                      23-Sep-2004
//---------------------------------------------------------------
//	 The GSI Online Offline Object Oriented (Go4) Project
//	 Experiment Data Processing at DVEE department, GSI
//---------------------------------------------------------------
//
//Copyright (C) 2000- Gesellschaft f. Schwerionenforschung, GSI
//                    Planckstr. 1, 64291 Darmstadt, Germany
//Contact:            http://go4.gsi.de
//----------------------------------------------------------------
//This software can be used under the license agreements as stated
//in Go4License.txt file which is part of the distribution.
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
	TsumCheckFirstHit = 1;
	TsumCheckLastHit = 1;
	useTsumCheckHitsDoubleMCP = kFALSE;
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
	cout << " TsumCheckFirstHit=" << TsumCheckFirstHit << endl;
	cout << " TsumCheckLastHit=" << TsumCheckLastHit << endl;
	cout << " useTsumCheckHitsDoubleMCP" << useTsumCheckHitsDoubleMCP << endl;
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
		TsumCheckFirstHit = from->TsumCheckFirstHit;
		TsumCheckLastHit = from->TsumCheckLastHit;
		useTsumCheckHitsDoubleMCP = from->useTsumCheckHitsDoubleMCP;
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


