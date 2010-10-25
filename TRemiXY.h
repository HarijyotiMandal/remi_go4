//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		Class for two-dimensional position vectors
//----------------------------------------------------------------

#ifndef SXY_H
#define SXY_H

#include "TMath.h"
#include "TRemiPoint.h"

/**
 * \brief Simple class to create objects with X and Y properties
 */
class TRemiXY : public TRemiPoint<Double_t, 2>
{
	public :
		TRemiXY ();
		TRemiXY (Bool_t flag);
		TRemiXY (Double_t xvalue, Double_t yvalue, Bool_t flag=kTRUE);
		
		virtual ~TRemiXY();
		
		TRemiXY& operator= (const TRemiPoint<Double_t, 2> &xy2);
				
		Double_t X () const;
		Double_t Y () const; 
		
		void Rotate (Double_t angle);
		
		void SetX (Double_t xvalue);
		void SetY (Double_t yvalue);
		void SetXY (Double_t xvalue, Double_t yvalue);
		
		Double_t Phi () const;
		Double_t R () const;
		
	ClassDef(TRemiXY, 1);
};

#endif
