#ifndef STOF_H
#define STOF_H

#include "TString.h"
#include "TH1I.h"

#include "Te2eTofParameter.h"

/**
 * \brief Basic class for event extraction from raw data of one detector
 * 
 * Provides method for time of flight calculation
 */

class Te2eUnpackTof
{
	public :
		Te2eUnpackTof(); 
		Te2eUnpackTof(TString sname, TString lname); 
		virtual ~Te2eUnpackTof();
		Double_t* GetTof();
		Te2eTofParameter *fParaTof; //!< User parameter for the Tof calculation 
	
	protected :
		void InitTof();
		TString ShortName; //!< Is added to the internal name of all created analysis objects for this detector 
		TString LongName; //!< Is added to the internatl descripton of all created analysis objects for this detector 
		Double_t* Tof //!< Current time-of-flight
		TH1I** fTof; //!< Basic histograms for time-of-flight 
};

#endif
