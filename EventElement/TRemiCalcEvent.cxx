//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		This class describes the interface between the Calc and the finish step
//----------------------------------------------------------------
#include "TRemiCalcEvent.h"



/** \brief Default constructor */
TRemiCalcEvent::TRemiCalcEvent() 
  :TRemiEventElement()
{ 
	fiNumElecMomenta = 0;
	fiNumIonMomenta = 0;
	InitArrays();
}

/** \brief Constructor with object name */
TRemiCalcEvent::TRemiCalcEvent(const char* name) 
  :TRemiEventElement(name)
{ 
	fiNumElecMomenta = 0;
	fiNumIonMomenta = 0;
	InitArrays();
}
//***********************************************************
TRemiCalcEvent::~TRemiCalcEvent() 
{ 
}

/**
* \brief Clear event contents
*/
void TRemiCalcEvent::Clear(Option_t *t)
{ 
	Int_t i;
	for (i=0; i<fiNumElecMomenta; i++)
	{
		fiFlage[i] = 0;
		fiPxe[i] = 0;
		fiPye[i] = 0;
		fiPze[i] = 0;
	}
	for (i=0; i<fiNumIonMomenta; i++)
	{
		fiFlagr[i] = 0;
		fiPxr[i] = 0;
		fiPyr[i] = 0;
		fiPzr[i] = 0;
	}
}

/** 
* \brief Check sizes of data arrays
*/
void TRemiCalcEvent::CheckSizes ( Int_t numElec, Int_t numIon )
{
	if (fiNumElecMomenta != numElec)
	{
		fiNumElecMomenta = numElec;
		fiFlage.Set(fiNumElecMomenta);
		fiPxe.Set(fiNumElecMomenta);
		fiPye.Set(fiNumElecMomenta);
		fiPze.Set(fiNumElecMomenta);
	}
	if (fiNumIonMomenta != numIon)
	{
		fiNumIonMomenta = numIon;
		fiFlagr.Set(fiNumIonMomenta);
		fiPxr.Set(fiNumIonMomenta);
		fiPyr.Set(fiNumIonMomenta);
		fiPzr.Set(fiNumIonMomenta);
	}
}

/**
* \brief Initalise arrays
*/
void TRemiCalcEvent::InitArrays()
{
	fiFlage = TArrayC(fiNumElecMomenta);
	fiPxe = TArrayF(fiNumElecMomenta);
	fiPye = TArrayF(fiNumElecMomenta);
	fiPze = TArrayF(fiNumElecMomenta);
	fiFlagr = TArrayC(fiNumIonMomenta);
	fiPxr = TArrayF(fiNumIonMomenta);
	fiPyr = TArrayF(fiNumIonMomenta);
	fiPzr = TArrayF(fiNumIonMomenta);
}



//----------------------------END OF GO4 SOURCE FILE ---------------------

