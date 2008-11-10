#ifndef SXY_H
#define SXY_H

#include "TMath.h"
#include "Te2ePoint.h"

/**
 * \brief Simple class to create objects with X and Y properties
 * \todo Implement Rotate-function
 */
class Te2eXY : public Te2ePoint<Double_t, 2>
{
	public :
		Te2eXY ();
		Te2eXY (Bool_t flag);
		Te2eXY (Double_t xvalue, Double_t yvalue, Bool_t flag=kTRUE);
		
		Te2eXY& operator= (const Te2ePoint<Double_t, 2> &xy2);
				
		Double_t X () const;
		Double_t Y () const; 
		
		void Rotate (Double_t angle);
		
		void SetX (Double_t xvalue);
		void SetY (Double_t yvalue);
		
		Double_t Phi () const;
//		Double_t R ();
};

#endif
