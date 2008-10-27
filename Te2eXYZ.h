#ifndef SXYZ_H
#define SXYZ_H

#include "TMath.h"
#include "Te2ePoint.h"

/**
 * \brief Simple class to create objects with X, Y and Z properties
 * 
 * \note The angle returning functions may not work properly in this class, as this is at the moment no longer developed. Instead Te2ePxyz was designed to especially serve for three-dimensional momentum vectors.
 */
class Te2eXYZ : public Te2ePoint<Double_t, 3>
{
	public :
		Te2eXYZ ();
		Te2eXYZ (Bool_t flag);
		Te2eXYZ (Double_t xvalue, Double_t yvalue, Double_t zvalue, Bool_t flag=kTRUE);
		
		Te2eXYZ& operator= (const Te2ePoint<Double_t, 3> &xyz2);
				
		Double_t X () const;
		Double_t Y () const; 
		Double_t Z () const; 
		
		void SetX (Double_t xvalue);
		void SetY (Double_t yvalue);
		void SetZ (Double_t yvalue);
		
		Double_t Phi () const;
		Double_t Theta () const;
		Double_t Theta2Pi () const;
		Double_t Rho () const;
};

#endif
