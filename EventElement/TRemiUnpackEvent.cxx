//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		This class defines the interface object between the Unpack and the Calculate step
//----------------------------------------------------------------

#include "TRemiUnpackEvent.h"


/** \brief Default constructor */
TRemiUnpackEvent::TRemiUnpackEvent() 
  :TRemiEventElement()
{ 
	finumElecHits = 0;
	finumIonHits = 0;
	InitArrays();
}

/** \brief Constructor with object name */
TRemiUnpackEvent::TRemiUnpackEvent(const char* name) 
  :TRemiEventElement(name)
{ 
	finumElecHits = 0;
	finumIonHits = 0;
	InitArrays();
}
//***********************************************************
TRemiUnpackEvent::~TRemiUnpackEvent() 
{ 
}
//***********************************************************

/**
* \brief Checks if internal arrays are large enough for communication with step processors
* \param numElec Required electron number
* \param numIon Required ion number
*
*/
void TRemiUnpackEvent::CheckSizes(Int_t numElec , Int_t numIon )
{
	if (finumElecHits != numElec)
	{
		finumElecHits = numElec;
		fiFlage.Set(finumElecHits);
		fiTe.Set(finumElecHits);
		fiXe.Set(finumElecHits);
		fiYe.Set(finumElecHits);
	}
	if (finumIonHits != numIon)
	{
		finumIonHits = numIon;
		fiFlagr.Set(finumIonHits);
		fiTr.Set(finumIonHits);
		fiXr.Set(finumIonHits);
		fiYr.Set(finumIonHits);
	}
}

/** 
* \brief Init arrays
*/
void TRemiUnpackEvent::InitArrays()
{
	fiFlage = TArrayC(finumElecHits);
	fiTe = TArrayF(finumElecHits);
	fiXe = TArrayF(finumElecHits);
	fiYe = TArrayF(finumElecHits);
	fiFlagr = TArrayC(finumIonHits);
	fiTr = TArrayF(finumIonHits);
	fiXr = TArrayF(finumIonHits);
	fiYr = TArrayF(finumIonHits);
}


/**
 * \brief Clear event contents
 */
void  TRemiUnpackEvent::Clear(Option_t *t)
{ 
	Int_t i;
	for (i=0; i<finumElecHits; i++)
	{
		fiFlage[i] = 0;
		fiTe[i] = 0;
		fiXe[i] = 0;
		fiYe[i] = 0;
	}
	finumElecHits= 0;
	for (i=0; i<finumIonHits; i++)
	{
		fiFlagr[i] = 0;
		fiTr[i] = 0;
		fiXr[i] = 0;
		fiYr[i] = 0;
	}
	finumIonHits=0;
}




//----------------------------END OF GO4 SOURCE FILE ---------------------

