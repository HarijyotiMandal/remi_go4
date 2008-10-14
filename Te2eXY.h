#ifndef SXY_H
#define SXY_H

#include "TMath.h"
#include "Te2ePoint.h"

/**
 * \brief Simple class to create objects with X and Y properties
 */
class Te2eXY : public Te2ePoint<Double_t>
{
	public :
		Te2eXY (Double_t xvalue, Double_t yvalue, Bool_t flag=kTRUE) 
			: Te2ePoint<Double_t> (2, flag, xvalue, yvalue)
			{} //!< Create new 2D object with coordinates xvalue and yvalue 
		Double_t X ()
			{ return mData[0]; } //!< Returns X position 
		Double_t Y () 
			{ return mData[1]; } //!< Returns Y position 
		void SetX (Double_t xvalue)
			{ mData[0] = xvalue; } ///< Sets X position
		void SetY (Double_t yvalue)
			{ mData[1] = yvalue; } ///< Sets Y position
		Double_t Phi () { return atan (mData[1]/mData[0]); } //!< returns azimuthal angle
//		Double_t R () { return sqrt (X*X + Y*Y); } //!< returns radius
};

#endif
