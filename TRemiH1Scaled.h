//
// C++ Interface: TRemiH1Scale
//
// Description: 
//
//
// Author: Arne Senftleben <arne.senftleben@mpi-hd.mpg.de>, (C) 2008
//
// Copyright: See COPYING file that comes with this distribution
//
//
#ifndef TREMIH1SCALET_H
#define TREMIH1SCALET_H

#include "TH1.h"

/**
 */
template <class HistoType>
class TRemiH1Scaled : public HistoType
{
	public:
		TRemiH1Scaled(); // note that constructors are not inherited automatically. One has to define them and link them with the corresponding constructors of the base classes. Additionally fUnweighted has to be built. one example:
		TRemiH1Scaled(const char* name, const char* title, Int_t nbinsx, Double_t xlow, Double_t xup);
	
		~TRemiH1Scaled();
		
		void FillScaled (Double_t xvalue, Double_t weight);
		
	private:
		HistoType* fUnweighted;
	
	ClassDef(TRemiH1Scaled, 1);
};


#include "TRemiH1Scaled.inline.h"
				 
template <class HistoType>
		TRemiH1Scaled<HistoType>::TRemiH1Scaled(const char* name, const char* title, Int_t nbinsx, Double_t xlow, Double_t xup) : HistoType (name, title, nbinsx, xlow, xup)
{
	// name should be changed here
	fUnweighted = new HistoType(name, title, nbinsx, xlow, xup);
}

template <class HistoType>
		void TRemiH1Scaled<HistoType>::FillScaled (Double_t xvalue, Double_t weight)
{
	this.Fill (xvalue, weight);
	fUnweighted->Fill(xvalue);
}

#endif
