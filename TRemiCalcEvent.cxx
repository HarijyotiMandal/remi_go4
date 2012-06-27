//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.3
//
//		This class defines the interface object between the Calc and the Fdcs step
//----------------------------------------------------------------
#include "TRemiCalcEvent.h"

#include "Riostream.h"

#include "TGo4FileSource.h"
#include "TRemiCalcProc.h"

/** \brief Default constructor */
TRemiCalcEvent::TRemiCalcEvent() 
  :TRemiEventElement()
{ 
	finum_elec = DEFAULT_NUM_ION;
	finum_ion = DEFAULT_NUM_ION;
	InitArrays();
}

/** \brief Constructor with object name */
TRemiCalcEvent::TRemiCalcEvent(const char* name) 
  :TRemiEventElement(name)
{ 
	finum_elec = DEFAULT_NUM_ION;
	finum_ion = DEFAULT_NUM_ION;
	InitArrays();
}

TRemiCalcEvent::~TRemiCalcEvent() 
{ 
}

/**
* \brief Clear event contents
*/
void TRemiCalcEvent::Clear(Option_t *t)
{ 
	Int_t i;
	for (i=0; i<finum_elec; i++)
	{
		fiFlage[i] = 0;
		fiPxe[i] = 0;
		fiPye[i] = 0;
		fiPze[i] = 0;
		fiRe[i] = 0;
	}
	for (i=0; i<finum_ion; i++)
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
	if (finum_elec < numElec)
	{
		finum_elec = numElec;
		fiFlage.Set(finum_elec);
		fiPxe.Set(finum_elec);
		fiPye.Set(finum_elec);
		fiPze.Set(finum_elec);
		fiRe.Set(finum_elec);
	}
	if (finum_ion < numIon)
	{
		finum_ion = numIon;
		fiFlagr.Set(finum_ion);
		fiPxr.Set(finum_ion);
		fiPyr.Set(finum_ion);
		fiPzr.Set(finum_ion);
	}
}

/**
* \brief Initalise arrays
*/
void TRemiCalcEvent::InitArrays()
{
	fiFlage = TArrayC(finum_elec);
	fiPxe = TArrayF(finum_elec);
	fiPye = TArrayF(finum_elec);
	fiPze = TArrayF(finum_elec);
	fiRe = TArrayF(finum_elec);
	fiFlagr = TArrayC(finum_ion);
	fiPxr = TArrayF(finum_ion);
	fiPyr = TArrayF(finum_ion);
	fiPzr = TArrayF(finum_ion);
}


//----------------------------END OF GO4 SOURCE FILE ---------------------

