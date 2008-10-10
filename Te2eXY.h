#ifndef SXY_H
#define SXY_H

#include "TMath.h"

/**
 * \brief Simple class to create objects with X and Y properties
 */
class Te2eXY
{
	public :
		Te2eXY (Double_t xvalue, Double_t yvalue, Bool_t flag=kTRUE) 
			{ X=xvalue; Y=yvalue; Enabled=flag; } //!< Create new 2D object with coordinates xvalue and yvalue 
		Double_t X; //!< X position 
		Double_t Y; //!< Y position 
		Bool_t Enabled; //!< Flag if object is used or not
		Double_t Phi () { return atan (Y/X); } //!< returns azimuthal angle
		Double_t R () { return sqrt (X*X + Y*Y); } //!< returns radius
		void Enable() { Enabled=kTRUE; } //!< Enable object
		void Disable() { Enabled=kFALSE; } //!< Disable object
};

#endif
