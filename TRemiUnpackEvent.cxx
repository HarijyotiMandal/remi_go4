//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		This class defines the interface object between the Unpack and the Calculate step
//----------------------------------------------------------------

#include "TRemiUnpackEvent.h"

#include "Riostream.h"

#include "TGo4FileSource.h"
#include "TRemiUnpackProc.h"


/** \brief Default constructor */
TRemiUnpackEvent::TRemiUnpackEvent() 
  :TRemiEventElement()
{ 
	finum_elec = DEFAULT_NUM_ION;
	finum_ion = DEFAULT_NUM_ION;
	InitArrays();
}

/** \brief Constructor with object name */
TRemiUnpackEvent::TRemiUnpackEvent(const char* name) 
  :TRemiEventElement(name)
{ 
	finum_elec = DEFAULT_NUM_ELEC;
	finum_ion = DEFAULT_NUM_ION;
	InitArrays();
}
//***********************************************************
TRemiUnpackEvent::~TRemiUnpackEvent() 
{ 
}
//***********************************************************

/**
* \brief Checks if internal arrays are large enough for communication with step processors
* \param mNumElec Required electron number
* \param mNumIon Required ion number
*
*/
void TRemiUnpackEvent::CheckSizes(Int_t numElec , Int_t numIon )
{
	if (finum_elec < numElec)
	{
		finum_elec = numElec;
		fiFlage.Set(finum_elec);
		fiTe.Set(finum_elec);
		fiXe.Set(finum_elec);
		fiYe.Set(finum_elec);
	}
	if (finum_ion < numIon)
	{
		finum_ion = numIon;
		fiFlagr.Set(finum_ion);
		fiTr.Set(finum_ion);
		fiXr.Set(finum_ion);
		fiYr.Set(finum_ion);
	}
}

/** 
* \brief Init arrays
*/
void TRemiUnpackEvent::InitArrays()
{
	fiFlage = TArrayC(finum_elec);
	fiTe = TArrayF(finum_elec);
	fiXe = TArrayF(finum_elec);
	fiYe = TArrayF(finum_elec);
	fiFlagr = TArrayC(finum_ion);
	fiTr = TArrayF(finum_ion);
	fiXr = TArrayF(finum_ion);
	fiYr = TArrayF(finum_ion);
}


/**
 * \brief Clear event contents
 */
void  TRemiUnpackEvent::Clear(Option_t *t)
{ 
	Int_t i;
	for (i=0; i<finum_elec; i++)
	{
		fiFlage[i] = 0;
		fiTe[i] = 0;
		fiXe[i] = 0;
		fiYe[i] = 0;
	}
	for (i=0; i<finum_ion; i++)
	{
		fiFlagr[i] = 0;
		fiTr[i] = 0;
		fiXr[i] = 0;
		fiYr[i] = 0;
	}
}




//----------------------------END OF GO4 SOURCE FILE ---------------------

